#include <string>
#include <stdexcept>

#include "DiagnosticResult.hpp"

namespace df {
    //Constructors
    DiagnosticResult::DiagnosticResult() {
        toolName = "Unknown";
        target = "Unknown";
        status = "Unknown";
        output = "Unknown";
        timestamp = "Unknown";
    }

    DiagnosticResult::DiagnosticResult(
        std::string toolName,
        std::string target,
        std::string status,
        std::string output,
        std::string timestamp
    ) {
        setToolName(toolName);
        setTarget(target);
        setStatus(status);
        setOutput(output);
        setTimestamp(timestamp);
    }

    //Setters
    void DiagnosticResult::setToolName(std::string toolName) {
        if (toolName.empty()) {
            throw std::invalid_argument("There is no tool with provided name!");
        }
        this->toolName = toolName;
    }

    void DiagnosticResult::setTarget(std::string target) {
        if(target.empty()) {
            throw std::invalid_argument("Target cannot be empty!");
        }
        this->target = target;
    }

    void DiagnosticResult::setStatus(std::string status) {
        if (
            status != "Successful" &&
            status != "Failed" &&
            status != "Error"
        ) {
            throw std::invalid_argument("Status unrecognized!");
        }
        this->status = status;
    }

    void DiagnosticResult::setOutput(std::string output) {
        this->output = output;
    }

    void DiagnosticResult::setTimestamp(std::string timestamp) {
        if(timestamp.empty()) {
            throw std::invalid_argument("Timestamp cannot be empty!");
        }
        this->timestamp = timestamp;
    }

    std::string DiagnosticResult::getToolName() const {
        return toolName;
    }

    std::string DiagnosticResult::getTarget() const {
        return target;
    }
    
    std::string DiagnosticResult::getStatus() const {
        return status;
    }

    std::string DiagnosticResult::getOutput() const {
        return output;
    }

    std::string DiagnosticResult::getTimestamp() const {
        return timestamp;
    }

    bool DiagnosticResult::isSuccessful() const {
        if(status == "Successful") {
            return true;
        }
        return false;
    }


}