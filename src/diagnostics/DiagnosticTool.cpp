#include <string>
#include <stdexcept>

#include "diagnostics/DiagnosticTool.hpp"

namespace df {
    //Contructors
    DiagnosticTool::DiagnosticTool() {
        toolName = "Unknown";
        timeout = 1;
    }

    DiagnosticTool::DiagnosticTool(
        std::string toolName,
        int timeout
    ) {
        setToolName(toolName);
        setTimeout(timeout);
    }

    //Setters
    void DiagnosticTool::setToolName(std::string toolName) {
        if(toolName.empty()) {
            throw std::invalid_argument("Name of tool cannot be empty!");
        }
        this->toolName = toolName;
    }

    void DiagnosticTool::setTimeout(int timeout) {
        if(timeout < 1) {
            throw std::invalid_argument("Timeout must be greater than 0!");
        }
        this->timeout = timeout;
    }

    std::string DiagnosticTool::getToolName() const {
        return toolName;
    }

    int DiagnosticTool::getTimeout() const {
        return timeout;
    }

}