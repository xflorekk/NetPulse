#pragma once
#include <string>

namespace df {
    /**
     * @brief Represents a single network device.
     * 
     * Stores information about a network device,
     * includes: name, IPv4 address, type,
     * current status & timestamp of last check.
     */
    class NetworkDevice {
    private:
        std::string name;
        std::string ipAddress;
        std::string type;
        std::string status;
        std::string lastCheck;

        bool isIpValid(const std::string& getIpAddress) const;
    public:
        //Constructors
        /**
         * @brief Constructs a network device with default values.
         */
        NetworkDevice();
        /**
         * @brief Constructs a network device with specified parameters.
         * 
         * @param name Name of the device.
         * @param ipAddress IPv4 address of the device.
         * @param type Type of the device.
         */
        NetworkDevice(
            std::string name,
            std::string ipAddress,
            std::string type
        );

        //Setters
        /**
         * @brief Sets name of the device.
         * 
         * @param name Name of the device.
         */
        void setName(std::string name);
        /**
         * @brief Sets IPv4 address of the device.
         * 
         * @param ipAddress IPv4 address of the device.
         */
        void setIpAddress(std::string ipAddress);
        /**
         * @brief Sets type of the device.
         * 
         * @param type Type of the device
         */
        void setType(std::string type);

        //Getters
        /**
         * @brief Returns name of the device.
         * 
         * @return Name of the device.
         */
        std::string getName() const;
        /**
         * @brief Returns IPv4 address of the device.
         * 
         * @return IPv4 address of the device.
         */
        std::string getIpAddress() const;
        /**
         * @brief Returns type of the device.
         * 
         * @return Type of the device.
         */
        std::string getType() const;
        /**
         * @brief Returns status of the device.
         * 
         * @return Current status of the device.
         */
        std::string getStatus() const;
        /**
         * @brief Returns timestamp of last check.
         * 
         * @return Date & time of last check.
         */
        std::string getLastCheck() const;

        //Status update
        /**
         * @brief Updates status and last check timestamp of the device.
         * 
         */
        void updateStatus(
            std::string status,
            std::string lastCheck
        );

        //Operators
        /**
         * @brief Compares 2 devices by their IPv4 addresses.
         * 
         * @param other Device to compare with.
         * 
         * @return True if the IPv4 addresses are the same,
         * otherwise false.
         */
        bool operator==(const NetworkDevice& other) const;
        /** 
         * @brief Compares 2 devices by their IPv4 addresses.
         * 
         * @param other Device to compare with.
         * 
         * @return False if the IPv4 addresses are the same,
         * otherwise true.
         */
        bool operator!=(const NetworkDevice& other) const;
    };
}
