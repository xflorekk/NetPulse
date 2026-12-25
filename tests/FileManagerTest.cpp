#include <gtest/gtest.h>

#include <atomic>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "FileManager.hpp"
#include "NetworkDevice.hpp"
#include "DiagnosticResult.hpp"

namespace fs = std::filesystem;
using df::FileManager;
using df::NetworkDevice;
using df::DiagnosticResult;

namespace {

class FileManagerTest : public ::testing::Test {
protected:
    fs::path testDirectory;

    void SetUp() override {
        static std::atomic<unsigned long long> counter{0};
        const auto ticks = std::chrono::steady_clock::now().time_since_epoch().count();
        testDirectory = fs::temp_directory_path() /
            ("netpulse_filemanager_test_" + std::to_string(ticks) + "_" +
             std::to_string(counter.fetch_add(1)));
        fs::create_directories(testDirectory);
    }

    void TearDown() override {
        std::error_code ec;
        fs::remove_all(testDirectory, ec);
    }

    FileManager makeManager() const {
        return FileManager(testDirectory.string(), "devices.txt", "history.txt");
    }

    fs::path devicesPath() const {
        return testDirectory / "devices.txt";
    }

    fs::path historyPath() const {
        return testDirectory / "history.txt";
    }

    static NetworkDevice makeDevice(
        const std::string& name = "Router1",
        const std::string& ip = "192.168.1.1",
        const std::string& type = "Router",
        const std::string& status = "Online",
        const std::string& lastCheck = "2026-12-25 12:00:00"
    ) {
        NetworkDevice device(name, ip, type);
        device.updateStatus(status, lastCheck);
        return device;
    }

    static DiagnosticResult makeResult(
        const std::string& output = "Reply from 127.0.0.1: time<1ms\n"
    ) {
        return DiagnosticResult(
            "Ping", "127.0.0.1", "Successful", output, "2026-12-25 12:00:00"
        );
    }
};

// Constructors and getters
TEST_F(FileManagerTest, DefaultConstructorUsesExpectedValues) {
    FileManager manager;
    EXPECT_EQ(manager.getDataDirectory(), "data");
    EXPECT_EQ(manager.getDevicesFileName(), "devices.txt");
    EXPECT_EQ(manager.getHistoryFileName(), "history.txt");
}

TEST_F(FileManagerTest, ParameterizedConstructorStoresValues) {
    FileManager manager(testDirectory.string(), "routers.csv", "logs.dat");
    EXPECT_EQ(manager.getDataDirectory(), testDirectory.string());
    EXPECT_EQ(manager.getDevicesFileName(), "routers.csv");
    EXPECT_EQ(manager.getHistoryFileName(), "logs.dat");
}

TEST_F(FileManagerTest, ConstructorRejectsEmptyDirectory) {
    EXPECT_THROW(FileManager("", "devices.txt", "history.txt"), std::invalid_argument);
}

TEST_F(FileManagerTest, ConstructorRejectsEmptyDevicesFileName) {
    EXPECT_THROW(FileManager(testDirectory.string(), "", "history.txt"), std::invalid_argument);
}

TEST_F(FileManagerTest, ConstructorRejectsEmptyHistoryFileName) {
    EXPECT_THROW(FileManager(testDirectory.string(), "devices.txt", ""), std::invalid_argument);
}

TEST_F(FileManagerTest, ConstructorAcceptsDirectoryThatDoesNotExistYet) {
    const fs::path future = testDirectory / "subdir";
    FileManager manager(future.string(), "devices.txt", "history.txt");
    EXPECT_EQ(manager.getDataDirectory(), future.string());
    EXPECT_FALSE(fs::exists(future));
}

TEST_F(FileManagerTest, ConstructorRejectsExistingFileAsDirectory) {
    const fs::path existingFile = testDirectory / "plain.txt";
    std::ofstream(existingFile) << "test";
    EXPECT_THROW(FileManager(existingFile.string(), "devices.txt", "history.txt"),
                 std::invalid_argument);
}

// Setters
TEST_F(FileManagerTest, SetDataDirectoryUpdatesValue) {
    auto manager = makeManager();
    const fs::path subdir = testDirectory / "another";
    manager.setDataDirectory(subdir.string());
    EXPECT_EQ(manager.getDataDirectory(), subdir.string());
}

TEST_F(FileManagerTest, SetDataDirectoryRejectsEmptyValueWithoutChangingOldValue) {
    auto manager = makeManager();
    EXPECT_THROW(manager.setDataDirectory(""), std::invalid_argument);
    EXPECT_EQ(manager.getDataDirectory(), testDirectory.string());
}

TEST_F(FileManagerTest, SetDevicesFileNameUpdatesValue) {
    auto manager = makeManager();
    manager.setDevicesFileName("network.csv");
    EXPECT_EQ(manager.getDevicesFileName(), "network.csv");
}

TEST_F(FileManagerTest, SetHistoryFileNameUpdatesValue) {
    auto manager = makeManager();
    manager.setHistoryFileName("diagnostics.dat");
    EXPECT_EQ(manager.getHistoryFileName(), "diagnostics.dat");
}

TEST_F(FileManagerTest, SetDevicesFileNameRejectsEmptyName) {
    auto manager = makeManager();
    EXPECT_THROW(manager.setDevicesFileName(""), std::invalid_argument);
    EXPECT_EQ(manager.getDevicesFileName(), "devices.txt");
}

TEST_F(FileManagerTest, SetHistoryFileNameRejectsEmptyName) {
    auto manager = makeManager();
    EXPECT_THROW(manager.setHistoryFileName(""), std::invalid_argument);
    EXPECT_EQ(manager.getHistoryFileName(), "history.txt");
}

TEST_F(FileManagerTest, SetDevicesFileNameRejectsIllegalCharacters) {
    auto manager = makeManager();
    for (const std::string name : {"devices?.txt", "bad/name.txt", "bad\\name.txt", "a:b.txt", "a|b.txt"}) {
        EXPECT_THROW(manager.setDevicesFileName(name), std::invalid_argument) << name;
    }
}

TEST_F(FileManagerTest, SetHistoryFileNameRejectsIllegalCharacters) {
    auto manager = makeManager();
    for (const std::string name : {"history?.txt", "bad/name.txt", "bad\\name.txt", "a:b.txt", "a|b.txt"}) {
        EXPECT_THROW(manager.setHistoryFileName(name), std::invalid_argument) << name;
    }
}

// Device file
TEST_F(FileManagerTest, SaveEmptyDevicesCreatesFile) {
    auto manager = makeManager();
    EXPECT_TRUE(manager.saveDevices({}));
    EXPECT_TRUE(fs::is_regular_file(devicesPath()));
    EXPECT_EQ(fs::file_size(devicesPath()), 0u);
}

TEST_F(FileManagerTest, LoadDevicesWhenFileDoesNotExistReturnsEmptyVector) {
    auto manager = makeManager();
    EXPECT_TRUE(manager.loadDevices().empty());
}

TEST_F(FileManagerTest, SaveDevicesCreatesMissingSubdirectory) {
    const fs::path nested = testDirectory / "nested" / "more";
    FileManager manager(nested.string(), "devices.txt", "history.txt");
    EXPECT_TRUE(manager.saveDevices({}));
    EXPECT_TRUE(fs::is_regular_file(nested / "devices.txt"));
}

TEST_F(FileManagerTest, SaveAndLoadOneDevicePreservesAllFields) {
    auto manager = makeManager();
    const NetworkDevice original = makeDevice();
    ASSERT_TRUE(manager.saveDevices({original}));
    const auto loaded = manager.loadDevices();
    ASSERT_EQ(loaded.size(), 1u);
    EXPECT_EQ(loaded[0].getName(), original.getName());
    EXPECT_EQ(loaded[0].getIpAddress(), original.getIpAddress());
    EXPECT_EQ(loaded[0].getType(), original.getType());
    EXPECT_EQ(loaded[0].getStatus(), original.getStatus());
    EXPECT_EQ(loaded[0].getLastCheck(), original.getLastCheck());
}

TEST_F(FileManagerTest, SaveAndLoadSeveralDevicesPreservesOrder) {
    auto manager = makeManager();
    const std::vector<NetworkDevice> original{
        makeDevice("Router1", "192.168.1.1", "Router", "Online", "2026-12-25 12:00:00"),
        makeDevice("Server1", "192.168.1.10", "Server", "Offline", "2026-12-25 12:05:00"),
        makeDevice("Workstation", "192.168.1.20", "Computer", "Online", "2026-12-25 12:10:00")
    };
    ASSERT_TRUE(manager.saveDevices(original));
    const auto loaded = manager.loadDevices();
    ASSERT_EQ(loaded.size(), original.size());
    for (std::size_t i = 0; i < original.size(); ++i) {
        EXPECT_EQ(loaded[i].getName(), original[i].getName()) << i;
        EXPECT_EQ(loaded[i].getIpAddress(), original[i].getIpAddress()) << i;
        EXPECT_EQ(loaded[i].getType(), original[i].getType()) << i;
        EXPECT_EQ(loaded[i].getStatus(), original[i].getStatus()) << i;
        EXPECT_EQ(loaded[i].getLastCheck(), original[i].getLastCheck()) << i;
    }
}

TEST_F(FileManagerTest, SaveDevicesOverwritesPreviousDevices) {
    auto manager = makeManager();
    ASSERT_TRUE(manager.saveDevices({makeDevice()}));
    ASSERT_TRUE(manager.saveDevices({}));
    EXPECT_TRUE(manager.loadDevices().empty());
    EXPECT_EQ(fs::file_size(devicesPath()), 0u);
}

TEST_F(FileManagerTest, SaveDevicesUsesSemicolonAndSpaceSeparator) {
    auto manager = makeManager();
    ASSERT_TRUE(manager.saveDevices({makeDevice()}));
    std::ifstream file(devicesPath());
    std::string line;
    ASSERT_TRUE(static_cast<bool>(std::getline(file, line)));
    EXPECT_EQ(line, "Router1; 192.168.1.1; Router; Online; 2026-12-25 12:00:00");
}

TEST_F(FileManagerTest, LoadDevicesSkipsRecordWithMissingFields) {
    auto manager = makeManager();
    {
        std::ofstream file(devicesPath());
        file << "Incomplete; 192.168.1.1; Router\n";
        file << "Router1; 192.168.1.1; Router; Online; 2026-12-25 12:00:00\n";
    }
    const auto loaded = manager.loadDevices();
    ASSERT_EQ(loaded.size(), 1u);
    EXPECT_EQ(loaded[0].getName(), "Router1");
}

TEST_F(FileManagerTest, LoadDevicesOfEmptyFileReturnsEmptyVector) {
    auto manager = makeManager();
    std::ofstream(devicesPath()).close();
    EXPECT_TRUE(manager.loadDevices().empty());
}

// History file
TEST_F(FileManagerTest, SaveEmptyHistoryCreatesFile) {
    auto manager = makeManager();
    EXPECT_TRUE(manager.saveHistory({}));
    EXPECT_TRUE(fs::is_regular_file(historyPath()));
    EXPECT_EQ(fs::file_size(historyPath()), 0u);
}

TEST_F(FileManagerTest, LoadHistoryWhenFileDoesNotExistReturnsEmptyVector) {
    auto manager = makeManager();
    EXPECT_TRUE(manager.loadHistory().empty());
}

TEST_F(FileManagerTest, SaveHistoryCreatesMissingSubdirectory) {
    const fs::path nested = testDirectory / "nested" / "more";
    FileManager manager(nested.string(), "devices.txt", "history.txt");
    EXPECT_TRUE(manager.saveHistory({}));
    EXPECT_TRUE(fs::is_regular_file(nested / "history.txt"));
}

TEST_F(FileManagerTest, SaveAndLoadOneHistoryResult) {
    auto manager = makeManager();
    const auto original = makeResult();
    ASSERT_TRUE(manager.saveHistory({original}));
    const auto loaded = manager.loadHistory();
    ASSERT_EQ(loaded.size(), 1u);
    EXPECT_EQ(loaded[0].getToolName(), original.getToolName());
    EXPECT_EQ(loaded[0].getTarget(), original.getTarget());
    EXPECT_EQ(loaded[0].getStatus(), original.getStatus());
    EXPECT_EQ(loaded[0].getOutput(), original.getOutput());
    EXPECT_EQ(loaded[0].getTimestamp(), original.getTimestamp());
}

TEST_F(FileManagerTest, SaveAndLoadSeveralHistoryResultsPreservesOrder) {
    auto manager = makeManager();
    const std::vector<DiagnosticResult> original{
        DiagnosticResult("Ping", "192.168.1.1", "Successful", "Reply\n", "2026-12-25 12:00:00"),
        DiagnosticResult("Traceroute", "192.168.1.2", "Failed", "Request timed out.\n", "2026-12-25 12:01:00"),
        DiagnosticResult("Ipconfig", "localhost", "Error", "Cannot run command\n", "2026-12-25 12:02:00")
    };
    ASSERT_TRUE(manager.saveHistory(original));
    const auto loaded = manager.loadHistory();
    ASSERT_EQ(loaded.size(), original.size());
    for (std::size_t i = 0; i < original.size(); ++i) {
        EXPECT_EQ(loaded[i].getToolName(), original[i].getToolName()) << i;
        EXPECT_EQ(loaded[i].getTarget(), original[i].getTarget()) << i;
        EXPECT_EQ(loaded[i].getStatus(), original[i].getStatus()) << i;
        EXPECT_EQ(loaded[i].getOutput(), original[i].getOutput()) << i;
        EXPECT_EQ(loaded[i].getTimestamp(), original[i].getTimestamp()) << i;
    }
}

TEST_F(FileManagerTest, SaveAndLoadMultilineOutputPreservesNewlines) {
    auto manager = makeManager();
    const std::string output = "Tracing route to localhost\n  1  ::1\n\nTrace complete.\n";
    ASSERT_TRUE(manager.saveHistory({makeResult(output)}));
    const auto loaded = manager.loadHistory();
    ASSERT_EQ(loaded.size(), 1u);
    EXPECT_EQ(loaded[0].getOutput(), output);
}

TEST_F(FileManagerTest, SaveAndLoadOutputWithSemicolonsPreservesContent) {
    auto manager = makeManager();
    const std::string output = "field1; field2; field3\nNext line; and more";
    ASSERT_TRUE(manager.saveHistory({makeResult(output)}));
    const auto loaded = manager.loadHistory();
    ASSERT_EQ(loaded.size(), 1u);
    EXPECT_EQ(loaded[0].getOutput(), output);
}

TEST_F(FileManagerTest, SaveAndLoadEmptyOutput) {
    auto manager = makeManager();
    ASSERT_TRUE(manager.saveHistory({makeResult("")}));
    const auto loaded = manager.loadHistory();
    ASSERT_EQ(loaded.size(), 1u);
    EXPECT_EQ(loaded[0].getOutput(), "");
}

TEST_F(FileManagerTest, SaveHistoryOverwritesPreviousHistory) {
    auto manager = makeManager();
    ASSERT_TRUE(manager.saveHistory({makeResult()}));
    ASSERT_TRUE(manager.saveHistory({}));
    EXPECT_TRUE(manager.loadHistory().empty());
}

TEST_F(FileManagerTest, LoadHistoryOfEmptyFileReturnsEmptyVector) {
    auto manager = makeManager();
    std::ofstream(historyPath(), std::ios::binary).close();
    EXPECT_TRUE(manager.loadHistory().empty());
}

TEST_F(FileManagerTest, LoadHistoryStopsOnMalformedHeader) {
    auto manager = makeManager();
    {
        std::ofstream file(historyPath(), std::ios::binary);
        file << "Malformed header\n";
    }
    EXPECT_TRUE(manager.loadHistory().empty());
}

TEST_F(FileManagerTest, LoadHistoryStopsWhenOutputIsTruncated) {
    auto manager = makeManager();
    {
        std::ofstream file(historyPath(), std::ios::binary);
        file << "Ping; 127.0.0.1; Successful; 2026-12-25 12:00:00; 100\nshort";
    }
    EXPECT_TRUE(manager.loadHistory().empty());
}

TEST_F(FileManagerTest, LoadHistoryRejectsNonNumericOutputLength) {
    auto manager = makeManager();
    {
        std::ofstream file(historyPath(), std::ios::binary);
        file << "Ping; 127.0.0.1; Successful; 2026-12-25 12:00:00; abc\n";
    }
    EXPECT_TRUE(manager.loadHistory().empty());
}

TEST_F(FileManagerTest, LoadHistoryRejectsOutputLongerThanTenMiB) {
    auto manager = makeManager();
    {
        std::ofstream file(historyPath(), std::ios::binary);
        file << "Ping; 127.0.0.1; Successful; 2026-12-25 12:00:00; 10485761\n";
    }
    EXPECT_TRUE(manager.loadHistory().empty());
}

// Auxiliary methods
TEST_F(FileManagerTest, FileExistsReturnsFalseForMissingFile) {
    auto manager = makeManager();
    EXPECT_FALSE(manager.fileExists("devices.txt"));
}

TEST_F(FileManagerTest, FileExistsReturnsTrueForRegularFile) {
    auto manager = makeManager();
    std::ofstream(devicesPath()) << "test";
    EXPECT_TRUE(manager.fileExists("devices.txt"));
}

TEST_F(FileManagerTest, FileExistsReturnsFalseForDirectory) {
    auto manager = makeManager();
    fs::create_directories(testDirectory / "nested");
    EXPECT_FALSE(manager.fileExists("nested"));
}

TEST_F(FileManagerTest, ClearHistoryEmptiesExistingFile) {
    auto manager = makeManager();
    ASSERT_TRUE(manager.saveHistory({makeResult()}));
    ASSERT_TRUE(manager.clearHistoryFile());
    EXPECT_TRUE(manager.fileExists("history.txt"));
    EXPECT_EQ(fs::file_size(historyPath()), 0u);
    EXPECT_TRUE(manager.loadHistory().empty());
}

TEST_F(FileManagerTest, ClearHistoryCreatesEmptyFileIfMissing) {
    auto manager = makeManager();
    ASSERT_FALSE(fs::exists(historyPath()));
    EXPECT_TRUE(manager.clearHistoryFile());
    EXPECT_TRUE(manager.fileExists("history.txt"));
    EXPECT_EQ(fs::file_size(historyPath()), 0u);
}

TEST_F(FileManagerTest, ClearingHistoryDoesNotModifyDevicesFile) {
    auto manager = makeManager();
    ASSERT_TRUE(manager.saveDevices({makeDevice()}));
    ASSERT_TRUE(manager.saveHistory({makeResult()}));
    ASSERT_TRUE(manager.clearHistoryFile());
    const auto loaded = manager.loadDevices();
    ASSERT_EQ(loaded.size(), 1u);
    EXPECT_EQ(loaded[0].getIpAddress(), "192.168.1.1");
}

} // namespace
