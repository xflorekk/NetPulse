#pragma once
#include <vector>
#include <memory>
#include <string>
#include "NetworkDevice.hpp"
#include "DiagnosticResult.hpp"
#include "DiagnosticTool.hpp"
#include "NetworkDevice.hpp"
#include "NetworkStatistics.hpp"

namespace df {
    /**
     * @brief
     */
    class NetworkMonitor {
    private:
        std::vector<NetworkDevice> devices;
        std::vector<std::unique_ptr<DiagnosticTool>> tools;
        std::vector<DiagnosticResult> history;
    public:
        //Constructors
        /**
         * @brief
         */
        NetworkMonitor();
        /**
         * @brief
         * 
         * @param
         */
        NetworkMonitor(std::vector<NetworkDevice> devices);

        //Destructor
        /**
         * @brief
         */
        ~NetworkMonitor();

        //Getters
        /**
         * @brief
         */
        const std::vector<NetworkDevice>& getDevices() const;
        /**
         * @brief
         */
        const std::vector<DiagnosticResult>& getHistory() const;

        //Methods
        /**
         * @brief
         * 
         * @param
         */
        bool addDevice(const NetworkDevice& device);
        /**
         * @brief
         * 
         * @param
         */
        bool removeDevice(const std::string& ipAddress);
        /**
         * @brief
         * 
         * @param
         */
        void editDevice(const NetworkDevice& device);
        /**
         * @brief
         * 
         * @param
         */
        bool findDevice(const std::string& ipAddress) const;
        /**
         * @brief
         * 
         * @param
         */
        void registerTool(std::unique_ptr<DiagnosticTool> tool);
        /**
         * @brief
         * 
         * @param
         * @param
         */
        DiagnosticResult runDiagnostics(
            const std::string& toolName,
            const std::string& target 
        );
        /**
         * @brief
         * 
         * @param
         */
        void checkAllDevices();
        /**
         * @brief
         * 
         * @param
         */
        void clearHistory();
        /**
         * @brief
         * 
         * @return
         */
        NetworkStatistics getStatistics();
    };
}