#include <string>
#include <stdexcept>
#include <filesystem>
#include <fstream>
#include <vector>
#include <sstream>

#include "FileManager.hpp"
#include "NetworkDevice.hpp"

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
        
    }

    std::vector<DiagnosticResult> FileManager::loadHistory() const {

    }

    bool FileManager::fileExists(const std::string& filename) const {

    }

    bool FileManager::clearHistoryFile() const {

    }
}