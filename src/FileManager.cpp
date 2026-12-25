#include <string>
#include <stdexcept>
#include <filesystem>
#include <fstream>
#include <vector>
#include <sstream>

#include "FileManager.hpp"
#include "NetworkDevice.hpp"
#include "DiagnosticResult.hpp"

namespace df {
    FileManager::FileManager() {
        dataDirectory = "data";
        devicesFileName = "devices.txt";
        historyFileName = "history.txt";
    }

    FileManager::FileManager(
        std::string dataDirectory,
        std::string devicesFileName,
        std::string historyFileName
    ) {
        setDataDirectory(dataDirectory);
        setDevicesFileName(devicesFileName);
        setHistoryFileName(historyFileName);
    }

    void FileManager::setDataDirectory(std::string dataDirectory) {
        if (dataDirectory.empty()) {
            throw std::invalid_argument("Data directory cannot be empty!");
        }

        if(std::filesystem::exists(dataDirectory) &&
            !std::filesystem::is_directory(dataDirectory)) {
            throw std::invalid_argument("Path is not a directory!");
        }
        
        this->dataDirectory = dataDirectory;
    }

    void FileManager::setDevicesFileName(std::string devicesFileName) {
        if (devicesFileName.empty()) {
            throw std::invalid_argument("Devices file name cannot be empty!");
        }

        if (devicesFileName.find_first_of("\\/:*?\"<>|") != std::string::npos) {
            throw std::invalid_argument("Invalid devices file name!");
        }


        this->devicesFileName = devicesFileName;
    }

    void FileManager::setHistoryFileName(std::string historyFileName) {
        if (historyFileName.empty()) {
            throw std::invalid_argument("History file name cannot be empty!");
        }

        if (historyFileName.find_first_of("\\/:*?\"<>|") != std::string::npos) {
            throw std::invalid_argument("Invalid history file name!");
        }

        this->historyFileName = historyFileName;
    }

    std::string FileManager::getDataDirectory() const {
        return dataDirectory;
    }

    std::string FileManager::getDevicesFileName() const {
        return devicesFileName;
    }

    std::string FileManager::getHistoryFileName() const {
        return historyFileName;
    }

    bool FileManager::saveDevices(const std::vector<NetworkDevice>& devices) const {
        std::filesystem::create_directories(dataDirectory);

        std::filesystem::path filePath = 
            std::filesystem::path(dataDirectory) / devicesFileName;

        std::ofstream file(filePath);

        if (!file.is_open()) {
            return false;
        }

        for (const NetworkDevice& device : devices) {
            file << device.getName() << "; "
                << device.getIpAddress() << "; "
                << device.getType() << "; "
                << device.getStatus() << "; "
                << device.getLastCheck() << "\n";
        }

        file.flush();

        if (!file) {
            return false;
        }

        return true;
    }

    std::vector<NetworkDevice> FileManager::loadDevices() const {
        std::vector<NetworkDevice> devices;

        std::filesystem::path filePath =
            std::filesystem::path(dataDirectory) / devicesFileName;

        std::ifstream file(filePath);

        if (!file.is_open()) {
            return devices;
        }

        std::string line;
        while (std::getline(file, line)) {
            std::stringstream ss(line);

            std::string name;
            std::string ipAddress;
            std::string type;
            std::string status;
            std::string lastCheck;

            if (!std::getline(ss, name, ';') ||
                !std::getline(ss, ipAddress, ';') ||
                !std::getline(ss, type, ';') ||
                !std::getline(ss, status, ';') ||
                !std::getline(ss, lastCheck)) {
                continue;
            }

            if (!ipAddress.empty() && ipAddress[0] == ' ') {
                ipAddress.erase(0, 1);
            }

            if (!type.empty() && type[0] == ' ') {
                type.erase(0, 1);
            }

            if (!status.empty() && status[0] == ' ') {
                status.erase(0, 1);
            }

            if (!lastCheck.empty() && lastCheck[0] == ' ') {
                lastCheck.erase(0, 1);
            }

            NetworkDevice device(name, ipAddress, type);
            device.updateStatus(status, lastCheck);
            
            devices.push_back(device);
        }

        return devices;
    }

    bool FileManager::saveHistory(const std::vector<DiagnosticResult>& history) const {
        std::filesystem::create_directories(dataDirectory);

        std::filesystem::path filePath =
            std::filesystem::path(dataDirectory) / historyFileName;
            
        std::ofstream file(filePath, std::ios::binary | std::ios::trunc);

        if( !file.is_open()) {
            return false;
        }

        for(const DiagnosticResult& result : history) {
            file << result.getToolName() << "; "
                << result.getTarget() << "; "
                << result.getStatus() << "; "
                << result.getTimestamp() << "; "
                << result.getOutput().size() << "\n";

            file << result.getOutput() << "\n";
        }

        file.flush();

        if (!file) {
            return false;
        }

        return true;

    }

    std::vector<DiagnosticResult> FileManager::loadHistory() const {
        std::vector<DiagnosticResult> history;

        std::filesystem::path filePath =
            std::filesystem::path(dataDirectory) / historyFileName;

        std::ifstream file(filePath, std::ios::binary);

        if (!file.is_open()) {
            return history;
        }

        std::string line;

        while (std::getline(file, line)) {
            std::stringstream ss(line);

            std::string toolName;
            std::string target;
            std::string status;
            std::string timestamp;
            std::string outputSize;

            if (!std::getline(ss, toolName, ';') ||
                !std::getline(ss, target, ';') ||
                !std::getline(ss, status, ';') ||
                !std::getline(ss, timestamp, ';') ||
                !std::getline(ss, outputSize)) {
                break;
            }

            if (!target.empty() && target[0] == ' ') {
                target.erase(0, 1);
            }

            if (!status.empty() && status[0] == ' ') {
                status.erase(0, 1);
            }

            if (!timestamp.empty() && timestamp[0] == ' ') {
                timestamp.erase(0, 1);
            }

            if (!outputSize.empty() && outputSize[0] == ' ') {
                outputSize.erase(0, 1);
            }

            std::size_t size;

            try {
                std::size_t position = 0;
                unsigned long long parsedSize = std::stoull(outputSize, &position);

                if (position != outputSize.size() ||
                    parsedSize > 10 * 1024 * 1024) {
                    break;
                }

                size = static_cast<std::size_t>(parsedSize);
            }
            catch (const std::exception&) {
                break;
            }

            std::string output(size, '\0');

            file.read(output.data(), static_cast<std::streamsize>(size));

            if (!file) {
                break;
            }

            if (file.get() != '\n') {
                break;
            }

            try {
                DiagnosticResult result(
                    toolName,
                    target,
                    status,
                    output,
                    timestamp
                );

                history.push_back(result);
            }
            catch (const std::invalid_argument&) {
                break;
            }
        }

        return history;
    }

    bool FileManager::fileExists(const std::string& filename) const {
        std::filesystem::path filePath =
            std::filesystem::path(dataDirectory) / filename;

        return std::filesystem::is_regular_file(filePath);
    }

    bool FileManager::clearHistoryFile() const {
        std::filesystem::path filePath =
            std::filesystem::path(dataDirectory) / historyFileName;

        std::ofstream file(filePath, std::ios::trunc);

        if (!file.is_open()) {
            return false;
        }

        file.close();

        return !file.fail();
    }
}