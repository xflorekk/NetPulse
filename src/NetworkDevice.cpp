#include <string>
#include <stdexcept>
#include <sstream>
#include <cctype>

#include "NetworkDevice.hpp"

namespace df {

    //Constructors
    NetworkDevice::NetworkDevice(){
        name = "Unknown";
        ipAddress = "0.0.0.0";
        type = "Unknown";
        status = "Unknown";
        lastCheck = "Unknown";
    }

    NetworkDevice::NetworkDevice(
        std::string name,
        std::string ipAddress,
        std::string type
    ) : status("Unknown"),
        lastCheck("Unknown") {
        
        setName(name);
        setIpAddress(ipAddress);
        setType(type);
        
    }

    //Setters
    void NetworkDevice::setName(std::string name) {
        if(name.empty()) {
            throw std::invalid_argument("Name cannot be empty!");
        }

        this->name = name;
    }

    void NetworkDevice::setIpAddress(std::string ipAddress) {
        if(!isIpValid(ipAddress)) {
            throw std::invalid_argument("IPv4 address is invalid!");
        }

        this->ipAddress = ipAddress;
    }

    void NetworkDevice::setType(std::string type) {
        if(type.empty()){
            throw std::invalid_argument("Type must be specified");
        }

        this->type = type;
    }

    //Getters
    std::string NetworkDevice::getName() const {
        return name;
    }

    std::string NetworkDevice::getIpAddress() const {
        return ipAddress;
    }

    std::string NetworkDevice::getType() const {
        return type;
    }

    std::string NetworkDevice::getStatus() const {
        return status;
    }

    std::string NetworkDevice::getLastCheck() const {
        return lastCheck;
    }

    //Methods
    bool NetworkDevice::isIpValid(const std::string& ipAddress) const {
        std::stringstream ss(ipAddress);
        std::string octet;
        int count = 0;

        while(std::getline(ss, octet, '.')) {
            
            if(octet.empty() || octet.size() > 3) {
                return false;
            }

            for(char c:octet) {
                if (!std::isdigit(static_cast<unsigned char>(c))) {
                    return false;
                }
            }

            int value = std::stoi(octet);

            if(value < 0 || value > 255) {
                return false;
            }

            if (octet.size() > 1 && octet[0] == '0') {
                return false;
            }

            count++;
        }
        
        if(count != 4 || ipAddress.back() == '.') {
            return false;
        }

        if(ipAddress == "0.0.0.0") {
            return false;
        }

        if(ipAddress == "255.255.255.255") {
            return false;
        }

        return true;
    }

    void NetworkDevice::updateStatus(
        std::string status, 
        std::string lastCheck
    ) {

        if(
            status != "Online" &&
            status != "Offline" &&
            status != "Unknown"
        ) {
            throw std::invalid_argument("Invalid device status!");
        }

        if(lastCheck.empty()) {
            throw std::invalid_argument("Last check timesamp cannot be empty!");
        }

        this->status = status;
        this->lastCheck = lastCheck;    
    }

    //Operators
    bool NetworkDevice::operator==(const NetworkDevice& other) const {
        return ipAddress == other.ipAddress;
            
    }

    bool NetworkDevice::operator!=(const NetworkDevice& other) const{
       return !(*this == other);
    }

}