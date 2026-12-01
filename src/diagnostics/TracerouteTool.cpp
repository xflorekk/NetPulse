#include <stdexcept>
#include <ctime>
#include <sstream>
#include <iomanip>
#include <cstdio>
#include <algorithm>

#include "diagnostics/TracerouteTool.hpp"
#include "DiagnosticResult.hpp"
#include "diagnostics/DiagnosticTool.hpp"

namespace df{
    //Constructors
    TracerouteTool::TracerouteTool() 
    : DiagnosticTool("Traceroute", 1000) {
        maxHops = 30;
        resolveHostnames = false;
    }

    TracerouteTool::TracerouteTool(
        int maxHops,
        bool resolveHostnames,
        int timeout
    ) : DiagnosticTool("Traceroute", timeout) {
        setMaxHops(maxHops);
        setResolveHostnames(resolveHostnames);
    }

    //Setters
    void TracerouteTool::setMaxHops(int maxHops) {
        if(maxHops < 1 || maxHops > 255) {
            throw std::invalid_argument("Number of hops must be in between 1 and 255!");
        }
        this->maxHops = maxHops;
    }

    void TracerouteTool::setResolveHostnames(bool resolveHostnames) {
        this->resolveHostnames = resolveHostnames;
    }

    //Getters
    int TracerouteTool::getMaxHops() const {
        return maxHops;
    }

    bool TracerouteTool::getResolveHostnames() const {
        return resolveHostnames;
    }

    DiagnosticResult TracerouteTool::execute(const std::string& target) {
        if(target.empty() || target[0] == '-') {
            throw std::invalid_argument("Invalid tracert target!");
        }

        for(unsigned char c : target) {
            bool valid =
                (c >= 'a' && c <= 'z') ||
                (c >= 'A' && c <= 'Z') ||
                (c >= '0' && c <= '9') ||
                c == '.' ||
                c == '-' ||
                c == ':';

            if(!valid) {
                throw std::invalid_argument("Invalid tracert target!");
            }
        }
        std::string tracertCommand = "tracert ";
        if(!resolveHostnames) {
            tracertCommand += "-d ";
        }

        tracertCommand +=
             "-h " + std::to_string(maxHops) +
            " -w " + std::to_string(getTimeout()) +
            " " + target + " 2>&1";  

        std::time_t now = std::time(nullptr);
        std::tm timeInfo{};
        localtime_s(&timeInfo, &now);
        std::ostringstream timeStream;
        timeStream << std::put_time(
            &timeInfo,
            "%Y-%m-%d %H:%M:%S"
        );
        std::string timestamp = timeStream.str();

        FILE* pipe = _popen(tracertCommand.c_str(), "r");

        if(pipe == nullptr) {
            return DiagnosticResult(
                getToolName(),
                target,
                "Error",
                "Failed to execute tracert command!",
                timestamp
            );
        }

        char buffer[256];
        std::string output;

        while(fgets(buffer, sizeof(buffer), pipe) != nullptr) {
            output += buffer;
        }

        int exitCode = +_pclose(pipe);

        if(exitCode == -1) {
            return DiagnosticResult(
                getToolName(),
                target,
                "Error",
                output,
                timestamp
            );
        }

        DiagnosticResult result = parseResult(output);

        result.setTarget(target);
        result.setTimestamp(timestamp);

        if(exitCode != 0 && result.isSuccessful()) {
            result.setStatus("Failed");
        }

        return result;
    }

    DiagnosticResult TracerouteTool::parseResult(const std::string& rawOutput) {
        std::string status = "Error";
        std::string output = rawOutput;

        std::transform(
            output.begin(),
            output.end(),
            output.begin(),
            [](unsigned char c) {
                return static_cast<char>(std::tolower(c));
            }
        );

        if (
            output.find("trace complete.") != std::string::npos ||
            output.find("śledzenie zakończone.") != std::string::npos ||
            output.find("śledzenie zakończone") != std::string::npos
        ) {
            status = "Successful";
        }
        else if (
            output.find("request timed out") != std::string::npos ||
            output.find("upłynął limit czasu") != std::string::npos ||
            output.find("destination host unreachable") != std::string::npos ||
            output.find("destination net unreachable") != std::string::npos ||
            output.find("host docelowy jest nieosiągalny") != std::string::npos ||
            output.find("maximum of") != std::string::npos
        ) {
            status = "Failed";
        }
        else {
            status = "Error";
        }

         return DiagnosticResult(
            getToolName(),
            "Unknown",
            status,
            rawOutput,
            "Unknown"
        );
    }
}