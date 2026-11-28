#pragma once
#include <string>
#include <vector>
#include "NetworkDevice.hpp"
#include "DiagnosticResult.hpp"

namespace df {
    /**
     * @brief
     */
    class FileManager {
    private:
        std::string dataDirectory;
        std::string devicesFileName;
        std::string historyFileName;
    public:
        //Constructors
        /**
         * @brief
         */
        FileManager();
        /**
         * @brief
         * 
         * @param
         * @param
         * @param
         */
        FileManager(
            std::string dataDirectory,
            std::string devicesFileName,
            std::string historyFileName
        );

        //Setters
        /**
         * @brief
         * 
         * @param
         */
        void setDataDirectory(std::string dataDirectory);
        /**
         * @brief
         * 
         * @param
         */
        void setDevicesFileName(std::string devicesFileName);
        /**
         * @brief
         * 
         * @param
         */
        void setHistoryFileName(std::string historyFileName);

        //Getters
        /**
         * @brief
         * 
         * @return
         */
        std::string getDataDirectory() const;
        /**
         * @brief
         * 
         * @return
         */
        std::string getDevicesFileName() const;
        /**
         * @brief
         * 
         * @return
         */
        std::string getHistoryFileName() const;

        //Methods
        /**
         * @brief
         */
        bool saveDevices(const std::vector<NetworkDevice>& devices) const;
        /**
         * @brief
         */
        std::vector<NetworkDevice> loadDevices() const;
        /**
         * @brief
         */
        bool saveHistory(const std::vector<DiagnosticResult>& history) const;
        /**
         * @brief
         */
        std::vector<DiagnosticResult> loadHistory() const;
        /**
         * @brief
         */
        bool fileExists(const std::string& filename) const;
        /**
         * @brief
         */
        bool clearHistoryFile() const;
    };
}