
cmake_minimum_required(VERSION 3.16)

project(NetPulse LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Main library
add_library(netpulse_core
    src/NetworkDevice.cpp
    src/DiagnosticResult.cpp
    src/diagnostics/DiagnosticTool.cpp
    src/diagnostics/PingTool.cpp
    src/diagnostics/TracerouteTool.cpp
    src/diagnostics/IpConfigTool.cpp
    src/FileManager.cpp
)

target_include_directories(netpulse_core PUBLIC include)

# Main application
add_executable(NetPulse src/main.cpp)
target_link_libraries(NetPulse PRIVATE netpulse_core)

# Unit tests
include(CTest)

if(BUILD_TESTING)
    include(FetchContent)

    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )

    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

    FetchContent_MakeAvailable(googletest)

    add_executable(netpulse_tests
        tests/NetworkDeviceTest.cpp
        tests/DiagnosticResultTest.cpp
        tests/DiagnosticToolTest.cpp
        tests/PingToolTest.cpp
        tests/TracerouteToolTest.cpp
        tests/IpConfigToolTest.cpp
        tests/FileManagerTest.cpp
    )

    target_link_libraries(netpulse_tests
        PRIVATE netpulse_core GTest::gtest_main
    )

    include(GoogleTest)
    gtest_discover_tests(netpulse_tests DISCOVERY_MODE PRE_TEST)
endif()
