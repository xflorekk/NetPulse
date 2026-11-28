#pragma once

namespace df {
    class NetworkStatistics {
    private:
        int totalDevices;
        int onlineDevices;
        int offlineDevices;
        int totalTests;
        int sucesfullTest;
        int failedTests;
        int errorTests;
    public:
        //Constructors
        /**
         * @brief
         */
        NetworkStatistics();
        /**
         * @brief
         * 
         * @param
         * @param
         * @param
         * @param
         * @param
         * @param
         * @param
         */
        NetworkStatistics(
            int totalDevices,
            int onlineDevices,
            int offlineDevices,
            int totalTests,
            int sucessfullTest,
            int failedTests,
            int errorTests
        );

        //Getters
        /**
         * @brief
         * 
         * @return
         */
        int getTotalDevices() const;
        /**
         * @brief
         * 
         * @return
         */
        int getOnlineDevices() const;
        /**
         * @brief
         * 
         * @return
         */
        int getOfflineDevices() const;
        /**
         * @brief
         * 
         * @return
         */
        int getTotalTests() const;
        /**
         * @brief
         * 
         * @return
         */
        int getSuccesfullTests() const;
        /**
         * @brief
         * 
         * @return
         */
        int getFailedTests() const;
        /**
         * @brief
         * 
         * @return
         */
        int getErrorTests() const;

        //Methods
        /**
         * @brief
         * 
         * @return
         */
        double getSuccessRate() const;
        /**
         * @brief
         * 
         * @return
         */
        double getFailureRate() const;

    };
}