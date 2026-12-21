#include <string>
#include <ctime>
#include <sstream>
#include <iomanip>
#include <cstdio>
#include <algorithm>
#include <cctype>

#include "diagnostics/IpConfigTool.hpp"
#include "diagnostics/DiagnosticTool.hpp"
#include "DiagnosticResult.hpp"

namespace df{
    IpConfigTool::IpConfigTool() 
    : DiagnosticTool("Ipconfig", 1) {
        showDetailedInfo = false;
    }

    IpConfigTool::IpConfigTool(bool showDetailedInfo)
    : DiagnosticTool("Ipconfig", 1) {
        setShowDetailedInfo(showDetailedInfo);
    }

    void IpConfigTool::setShowDetailedInfo(bool showDetailedInfo) {
        this->showDetailedInfo = showDetailedInfo;
    }

    bool IpConfigTool::getShowDetailedInfo() const {
        return showDetailedInfo;
    }

    DiagnosticResult IpConfigTool::execute(const std::string& /*target*/) {
        std::string ipConfigCommand = "ipconfig ";
        if(showDetailedInfo) {
            ipConfigCommand += "/all ";
        }
        ipConfigCommand += "2>&1";

        std::time_t now = std::time(nullptr);
        std::tm timeInfo{};
        localtime_s(&timeInfo, &now);
        std::ostringstream timeStream;
        timeStream << std::put_time(
            &timeInfo,
            "%Y-%m-%d %H:%M:%S"
        );
        std::string timestamp = timeStream.str();

        FILE* pipe = _popen(ipConfigCommand.c_str(), "r");

        if(pipe == nullptr) {
            return DiagnosticResult(
                getToolName(),
                "localhost",
                "Error",
                "Failed to execute ipconfig command!",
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
                "localhost",
                "Error",
                output,
                timestamp
            );
        }

        DiagnosticResult result = parseResult(output);

        result.setTarget("localhost");
        result.setTimestamp(timestamp);

        if(exitCode != 0) {
            result.setStatus("Error");
        }

        return result;
    }

    DiagnosticResult IpConfigTool::parseResult(const std::string& rawOutput) {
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
            output.empty() ||
            output.find("is not recognized") != std::string::npos ||
            output.find("the system cannot find") != std::string::npos ||
            output.find("access is denied") != std::string::npos ||
            output.find("nie jest rozpoznawany") != std::string::npos ||
            output.find("odmowa dostępu") != std::string::npos
        ) {
            status = "Error";
        }
        else if (
            output.find("windows ip configuration") != std::string::npos ||
            output.find("konfiguracja ip systemu windows") != std::string::npos
        ) {
            status = "Successful";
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