#include <stdexcept>
#include <string>
#include <cstdio>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <cctype>

#include "diagnostics/PingTool.hpp"
#include "diagnostics/DiagnosticTool.hpp"
#include "DiagnosticResult.hpp"

namespace df {
    //Constructors
    PingTool::PingTool()
    : DiagnosticTool("Ping", 1000) {
        packetCount = 4;
    }

    PingTool::PingTool(
        int packetCount,
        int timeout
    ) : DiagnosticTool("Ping", timeout) {
        setPacketCount(packetCount);
    }

    void PingTool::setPacketCount(int packetCount) {
        if(packetCount < 1 || packetCount > 100) {
            throw std::invalid_argument("Packet count must be in between 1 and 100!");
        }
        this->packetCount = packetCount;
    }

    int PingTool::getPacketCount() const {
        return packetCount;
    }

    DiagnosticResult PingTool::execute(const std::string& target) {
        if(target.empty() || target[0] == '-') {
            throw std::invalid_argument("Invalid ping target!");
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
                throw std::invalid_argument("Invalid ping target!");
            }
        }

        std::string pingCommand = 
            "ping -n " + std::to_string(packetCount) +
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

        FILE* pipe = _popen(pingCommand.c_str(), "r");

        if(pipe == nullptr) {
            return DiagnosticResult(
            getToolName(),
            target,
            "Error",
            "Failed to execute ping commnad!",
            timestamp
            );
        }

        char buffer[256];
        std::string output;

        while(fgets(buffer, sizeof(buffer), pipe) != nullptr) {
            output += buffer;
        }

        int exitCode = _pclose(pipe);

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

    DiagnosticResult PingTool::parseResult(const std::string& rawOutput) {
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

        if(output.find("ttl=") != std::string::npos) {
            status = "Successful";
        }
        else if(
            output.find("request timed out") != std::string::npos ||
            output.find("upłynął limit czasu") != std::string::npos ||
            output.find("destination host unreachable") != std::string::npos ||
            output.find("destination net unreachable") != std::string::npos ||
            output.find("host docelowy jest nieosiągalny") != std::string::npos ||
            output.find("100% loss") != std::string::npos
        ) {
            status = "Error";
        }
        else if(
            output.find("could not find host") != std::string::npos ||
            output.find("general failure") != std::string::npos ||
            output.empty()
        ) {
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