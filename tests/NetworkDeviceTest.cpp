
#include <gtest/gtest.h>
#include <stdexcept>
#include <string>
#include <vector>

#include "NetworkDevice.hpp"

using df::NetworkDevice;

// ============================================================
// Constructors
// ============================================================

TEST(NetworkDeviceTest, DefaultConstructorSetsValues) {
    NetworkDevice device;

    EXPECT_EQ(device.getName(), "Unknown");
    EXPECT_EQ(device.getIpAddress(), "0.0.0.0");
    EXPECT_EQ(device.getType(), "Unknown");
    EXPECT_EQ(device.getStatus(), "Unknown");
    EXPECT_EQ(device.getLastCheck(), "Unknown");
}

TEST(NetworkDeviceTest, ParameterizedConstructorSetsValues) {
    NetworkDevice device("Router", "192.168.1.1", "Router");

    EXPECT_EQ(device.getName(), "Router");
    EXPECT_EQ(device.getIpAddress(), "192.168.1.1");
    EXPECT_EQ(device.getType(), "Router");
    EXPECT_EQ(device.getStatus(), "Unknown");
    EXPECT_EQ(device.getLastCheck(), "Unknown");
}

TEST(NetworkDeviceTest, ConstructorAcceptsDifferentDevices) {
    NetworkDevice router("Router", "192.168.1.1", "Router");
    NetworkDevice switchDevice("Switch", "10.0.0.2", "Switch");
    NetworkDevice server("Server", "172.16.0.10", "Server");

    EXPECT_EQ(router.getIpAddress(), "192.168.1.1");
    EXPECT_EQ(switchDevice.getIpAddress(), "10.0.0.2");
    EXPECT_EQ(server.getIpAddress(), "172.16.0.10");
}

TEST(NetworkDeviceTest, ConstructorRejectsEmptyName) {
    EXPECT_THROW(
        NetworkDevice("", "192.168.1.1", "Router"),
        std::invalid_argument
    );
}

TEST(NetworkDeviceTest, ConstructorRejectsEmptyType) {
    EXPECT_THROW(
        NetworkDevice("Router", "192.168.1.1", ""),
        std::invalid_argument
    );
}

TEST(NetworkDeviceTest, ConstructorRejectsInvalidIp) {
    EXPECT_THROW(
        NetworkDevice("Router", "999.999.999.999", "Router"),
        std::invalid_argument
    );
}

// ============================================================
// Name setter
// ============================================================

TEST(NetworkDeviceTest, SetNameChangesName) {
    NetworkDevice device;

    device.setName("Main Router");

    EXPECT_EQ(device.getName(), "Main Router");
}

TEST(NetworkDeviceTest, SetNameRejectsEmptyString) {
    NetworkDevice device;

    EXPECT_THROW(
        device.setName(""),
        std::invalid_argument
    );
}

TEST(NetworkDeviceTest, SetNamePreservesOldValueAfterException) {
    NetworkDevice device("Router", "192.168.1.1", "Router");

    EXPECT_THROW(
        device.setName(""),
        std::invalid_argument
    );

    EXPECT_EQ(device.getName(), "Router");
}

TEST(NetworkDeviceTest, SetNameAllowsSpacesAndSpecialCharacters) {
    NetworkDevice device;

    device.setName("Router #1 - Main");

    EXPECT_EQ(device.getName(), "Router #1 - Main");
}

// ============================================================
// Type setter
// ============================================================

TEST(NetworkDeviceTest, SetTypeChangesType) {
    NetworkDevice device;

    device.setType("Switch");

    EXPECT_EQ(device.getType(), "Switch");
}

TEST(NetworkDeviceTest, SetTypeRejectsEmptyString) {
    NetworkDevice device;

    EXPECT_THROW(
        device.setType(""),
        std::invalid_argument
    );
}

TEST(NetworkDeviceTest, SetTypePreservesOldValueAfterException) {
    NetworkDevice device("Router", "192.168.1.1", "Router");

    EXPECT_THROW(
        device.setType(""),
        std::invalid_argument
    );

    EXPECT_EQ(device.getType(), "Router");
}

TEST(NetworkDeviceTest, SetTypeAcceptsCustomValue) {
    NetworkDevice device;

    device.setType("Firewall");

    EXPECT_EQ(device.getType(), "Firewall");
}

// ============================================================
// Valid IPv4 addresses
// ============================================================

TEST(NetworkDeviceTest, AcceptsValidIpAddresses) {
    const std::vector<std::string> validIps = {
        "192.168.1.1",
        "10.0.0.1",
        "172.16.0.10",
        "8.8.8.8",
        "1.1.1.1",
        "127.0.0.1",
        "192.168.0.254",
        "1.0.0.0",
        "254.254.254.254",
        "255.255.255.254",
        "0.1.2.3"
    };

    for (const auto& ip : validIps) {
        SCOPED_TRACE(ip);

        EXPECT_NO_THROW({
            NetworkDevice device("Test", ip, "Test");
            EXPECT_EQ(device.getIpAddress(), ip);
        });
    }
}

// ============================================================
// Invalid IPv4 addresses
// ============================================================

TEST(NetworkDeviceTest, RejectsInvalidIpAddresses) {
    const std::vector<std::string> invalidIps = {
        "",
        "Unknown",
        "abc",
        "localhost",

        // Incorrect number of octets
        "192",
        "192.168",
        "192.168.1",
        "192.168.1.1.1",

        // Empty octets
        ".192.168.1.1",
        "192..168.1",
        "192.168..1",
        "192.168.1.",
        "192.168.1..",

        // Values outside 0-255
        "256.1.1.1",
        "192.256.1.1",
        "192.168.256.1",
        "192.168.1.256",
        "999.999.999.999",

        // Negative values
        "-1.1.1.1",
        "192.-1.1.1",
        "192.168.-1.1",
        "192.168.1.-1",

        // Letters and special characters
        "a.b.c.d",
        "192.abc.1.1",
        "192.168.1.a",
        "192.168.1@1",
        "192.168.1,1",
        "192.168.1/1",
        "192.168.1 1",
        "192.168.1\n1",

        // Leading zeros
        "01.2.3.4",
        "1.02.3.4",
        "1.2.003.4",
        "1.2.3.004",
        "001.002.003.004",

        // Additional characters
        "192.168.1.1 ",
        " 192.168.1.1",
        "192.168.1.1abc",
        "192.168.1.1:80",

        // Special addresses rejected by project rules
        "0.0.0.0",
        "255.255.255.255"
    };

    for (const auto& ip : invalidIps) {
        SCOPED_TRACE(ip);

        EXPECT_THROW(
            NetworkDevice("Test", ip, "Test"),
            std::invalid_argument
        );
    }
}

// ============================================================
// IP setter
// ============================================================

TEST(NetworkDeviceTest, SetIpAddressChangesAddress) {
    NetworkDevice device("Router", "192.168.1.1", "Router");

    device.setIpAddress("10.0.0.1");

    EXPECT_EQ(device.getIpAddress(), "10.0.0.1");
}

TEST(NetworkDeviceTest, SetIpAddressRejectsInvalidAddress) {
    NetworkDevice device("Router", "192.168.1.1", "Router");

    EXPECT_THROW(
        device.setIpAddress("300.1.1.1"),
        std::invalid_argument
    );
}

TEST(NetworkDeviceTest, SetIpAddressPreservesOldValueAfterException) {
    NetworkDevice device("Router", "192.168.1.1", "Router");

    EXPECT_THROW(
        device.setIpAddress("invalid"),
        std::invalid_argument
    );

    EXPECT_EQ(device.getIpAddress(), "192.168.1.1");
}

TEST(NetworkDeviceTest, DefaultDeviceCanReceiveValidIp) {
    NetworkDevice device;

    device.setIpAddress("192.168.1.100");

    EXPECT_EQ(device.getIpAddress(), "192.168.1.100");
}

TEST(NetworkDeviceTest, SetIpAddressAllowsSameValue) {
    NetworkDevice device("Router", "192.168.1.1", "Router");

    EXPECT_NO_THROW(
        device.setIpAddress("192.168.1.1")
    );

    EXPECT_EQ(device.getIpAddress(), "192.168.1.1");
}

// ============================================================
// Status update
// ============================================================

TEST(NetworkDeviceTest, InitialStatusIsUnknown) {
    NetworkDevice device("Router", "192.168.1.1", "Router");

    EXPECT_EQ(device.getStatus(), "Unknown");
    EXPECT_EQ(device.getLastCheck(), "Unknown");
}

TEST(NetworkDeviceTest, StatusCanBeSetOnline) {
    NetworkDevice device;

    device.updateStatus("Online", "2026-11-28 18:00");

    EXPECT_EQ(device.getStatus(), "Online");
    EXPECT_EQ(device.getLastCheck(), "2026-11-28 18:00");
}

TEST(NetworkDeviceTest, StatusCanBeSetOffline) {
    NetworkDevice device;

    device.updateStatus("Offline", "2026-11-28 18:01");

    EXPECT_EQ(device.getStatus(), "Offline");
    EXPECT_EQ(device.getLastCheck(), "2026-11-28 18:01");
}

TEST(NetworkDeviceTest, StatusCanBeSetUnknown) {
    NetworkDevice device;

    device.updateStatus("Unknown", "2026-11-28 18:02");

    EXPECT_EQ(device.getStatus(), "Unknown");
}

TEST(NetworkDeviceTest, StatusCanBeUpdatedMultipleTimes) {
    NetworkDevice device;

    device.updateStatus("Online", "2026-11-28 18:00");
    device.updateStatus("Offline", "2026-11-28 18:05");
    device.updateStatus("Online", "2026-11-28 18:10");

    EXPECT_EQ(device.getStatus(), "Online");
    EXPECT_EQ(device.getLastCheck(), "2026-11-28 18:10");
}

TEST(NetworkDeviceTest, RejectsInvalidStatus) {
    NetworkDevice device;

    const std::vector<std::string> invalidStatuses = {
        "",
        "online",
        "OFFLINE",
        "Success",
        "Failed",
        "Error",
        "Connected",
        "Disconnected",
        "ABC"
    };

    for (const auto& status : invalidStatuses) {
        SCOPED_TRACE(status);

        EXPECT_THROW(
            device.updateStatus(status, "2026-11-28 18:00"),
            std::invalid_argument
        );
    }
}

TEST(NetworkDeviceTest, RejectsEmptyTimestamp) {
    NetworkDevice device;

    EXPECT_THROW(
        device.updateStatus("Online", ""),
        std::invalid_argument
    );
}

TEST(NetworkDeviceTest, InvalidStatusPreservesPreviousState) {
    NetworkDevice device;

    device.updateStatus("Online", "2026-11-28 18:00");

    EXPECT_THROW(
        device.updateStatus("INVALID", "2026-11-28 19:00"),
        std::invalid_argument
    );

    EXPECT_EQ(device.getStatus(), "Online");
    EXPECT_EQ(device.getLastCheck(), "2026-11-28 18:00");
}

TEST(NetworkDeviceTest, EmptyTimestampPreservesPreviousState) {
    NetworkDevice device;

    device.updateStatus("Offline", "2026-11-28 18:00");

    EXPECT_THROW(
        device.updateStatus("Online", ""),
        std::invalid_argument
    );

    EXPECT_EQ(device.getStatus(), "Offline");
    EXPECT_EQ(device.getLastCheck(), "2026-11-28 18:00");
}

// ============================================================
// Equality operator
// ============================================================

TEST(NetworkDeviceTest, SameIpMeansEqualDevices) {
    NetworkDevice first("Router1", "192.168.1.1", "Router");
    NetworkDevice second("Router2", "192.168.1.1", "Switch");

    EXPECT_TRUE(first == second);
    EXPECT_FALSE(first != second);
}

TEST(NetworkDeviceTest, DifferentIpMeansDifferentDevices) {
    NetworkDevice first("Router", "192.168.1.1", "Router");
    NetworkDevice second("Router", "192.168.1.2", "Router");

    EXPECT_FALSE(first == second);
    EXPECT_TRUE(first != second);
}

TEST(NetworkDeviceTest, DeviceEqualsItself) {
    NetworkDevice device("Router", "192.168.1.1", "Router");

    EXPECT_TRUE(device == device);
    EXPECT_FALSE(device != device);
}

TEST(NetworkDeviceTest, EqualityIsSymmetric) {
    NetworkDevice first("A", "10.0.0.1", "Router");
    NetworkDevice second("B", "10.0.0.1", "Switch");

    EXPECT_EQ(first == second, second == first);
    EXPECT_EQ(first != second, second != first);
}

TEST(NetworkDeviceTest, EqualityIsTransitive) {
    NetworkDevice first("A", "10.0.0.1", "Router");
    NetworkDevice second("B", "10.0.0.1", "Switch");
    NetworkDevice third("C", "10.0.0.1", "Server");

    EXPECT_TRUE(first == second);
    EXPECT_TRUE(second == third);
    EXPECT_TRUE(first == third);
}

TEST(NetworkDeviceTest, EqualityChangesAfterIpUpdate) {
    NetworkDevice first("A", "192.168.1.1", "Router");
    NetworkDevice second("B", "192.168.1.2", "Router");

    EXPECT_NE(first, second);

    second.setIpAddress("192.168.1.1");

    EXPECT_EQ(first, second);
}

TEST(NetworkDeviceTest, DifferentStatusDoesNotAffectEquality) {
    NetworkDevice first("A", "192.168.1.1", "Router");
    NetworkDevice second("B", "192.168.1.1", "Switch");

    first.updateStatus("Online", "2026-11-28 18:00");
    second.updateStatus("Offline", "2026-11-28 18:01");

    EXPECT_EQ(first, second);
}

TEST(NetworkDeviceTest, ConstDevicesCanBeCompared) {
    const NetworkDevice first("A", "10.0.0.1", "Router");
    const NetworkDevice second("B", "10.0.0.1", "Switch");

    EXPECT_TRUE(first == second);
    EXPECT_FALSE(first != second);
}

// ============================================================
// Copying and independence
// ============================================================

TEST(NetworkDeviceTest, CopyConstructorCopiesAllFields) {
    NetworkDevice original("Router", "192.168.1.1", "Router");
    original.updateStatus("Online", "2026-11-28 18:00");

    NetworkDevice copy(original);

    EXPECT_EQ(copy.getName(), original.getName());
    EXPECT_EQ(copy.getIpAddress(), original.getIpAddress());
    EXPECT_EQ(copy.getType(), original.getType());
    EXPECT_EQ(copy.getStatus(), original.getStatus());
    EXPECT_EQ(copy.getLastCheck(), original.getLastCheck());
}

TEST(NetworkDeviceTest, CopiesAreIndependent) {
    NetworkDevice original("Router", "192.168.1.1", "Router");
    NetworkDevice copy = original;

    copy.setName("Another Router");
    copy.setIpAddress("192.168.1.2");

    EXPECT_EQ(original.getName(), "Router");
    EXPECT_EQ(original.getIpAddress(), "192.168.1.1");

    EXPECT_EQ(copy.getName(), "Another Router");
    EXPECT_EQ(copy.getIpAddress(), "192.168.1.2");
}

TEST(NetworkDeviceTest, AssignmentCopiesAllFields) {
    NetworkDevice first("Router", "192.168.1.1", "Router");
    first.updateStatus("Online", "2026-11-28 18:00");

    NetworkDevice second;

    second = first;

    EXPECT_EQ(second.getName(), first.getName());
    EXPECT_EQ(second.getIpAddress(), first.getIpAddress());
    EXPECT_EQ(second.getType(), first.getType());
    EXPECT_EQ(second.getStatus(), first.getStatus());
    EXPECT_EQ(second.getLastCheck(), first.getLastCheck());
}
