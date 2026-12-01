
#include <gtest/gtest.h>

#include <climits>
#include <memory>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <vector>

#include "diagnostics/PingTool.hpp"
#include "diagnostics/DiagnosticTool.hpp"
#include "DiagnosticResult.hpp"

using df::PingTool;
using df::DiagnosticTool;
using df::DiagnosticResult;

// ============================================================
// Helper class for testing protected parseResult()
// ============================================================

class TestablePingTool : public PingTool {
public:
    using PingTool::PingTool;

    DiagnosticResult parseForTest(
        const std::string& rawOutput
    ) {
        return parseResult(rawOutput);
    }
};

// ============================================================
// 1. Inheritance and class properties
// ============================================================

TEST(PingToolTest, InheritsFromDiagnosticTool) {
    EXPECT_TRUE((
        std::is_base_of_v<DiagnosticTool, PingTool>
    ));
}

TEST(PingToolTest, PingToolIsNotAbstract) {
    EXPECT_FALSE(std::is_abstract_v<PingTool>);
}

TEST(PingToolTest, HasVirtualDestructor) {
    EXPECT_TRUE(
        std::has_virtual_destructor_v<PingTool>
    );
}

TEST(PingToolTest, CanBeStoredInBaseClassPointer) {
    std::unique_ptr<DiagnosticTool> tool =
        std::make_unique<PingTool>(4, 3000);

    ASSERT_NE(tool, nullptr);

    EXPECT_EQ(tool->getToolName(), "Ping");
    EXPECT_EQ(tool->getTimeout(), 3000);
}

TEST(PingToolTest, CanBeAccessedThroughBaseReference) {
    PingTool ping(4, 3000);
    DiagnosticTool& tool = ping;

    EXPECT_EQ(tool.getToolName(), "Ping");
    EXPECT_EQ(tool.getTimeout(), 3000);
}

// ============================================================
// 2. Constructors
// ============================================================

TEST(PingToolTest, DefaultConstructorCreatesValidState) {
    PingTool ping;

    EXPECT_EQ(ping.getToolName(), "Ping");
    EXPECT_GT(ping.getPacketCount(), 0);
    EXPECT_GT(ping.getTimeout(), 0);
}

TEST(PingToolTest, ParameterizedConstructorSetsValues) {
    PingTool ping(4, 3000);

    EXPECT_EQ(ping.getToolName(), "Ping");
    EXPECT_EQ(ping.getPacketCount(), 4);
    EXPECT_EQ(ping.getTimeout(), 3000);
}

TEST(PingToolTest, ConstructorAcceptsSinglePacket) {
    PingTool ping(1, 1000);

    EXPECT_EQ(ping.getPacketCount(), 1);
    EXPECT_EQ(ping.getTimeout(), 1000);
}

TEST(PingToolTest, ConstructorAcceptsDifferentParameters) {
    PingTool first(2, 1000);
    PingTool second(8, 5000);
    PingTool third(16, 10000);

    EXPECT_EQ(first.getPacketCount(), 2);
    EXPECT_EQ(second.getPacketCount(), 8);
    EXPECT_EQ(third.getPacketCount(), 16);

    EXPECT_EQ(first.getTimeout(), 1000);
    EXPECT_EQ(second.getTimeout(), 5000);
    EXPECT_EQ(third.getTimeout(), 10000);
}

TEST(PingToolTest, ConstructorRejectsZeroPacketCount) {
    EXPECT_THROW(
        PingTool(0, 3000),
        std::invalid_argument
    );
}

TEST(PingToolTest, ConstructorRejectsNegativePacketCount) {
    EXPECT_THROW(
        PingTool(-1, 3000),
        std::invalid_argument
    );
}

TEST(PingToolTest, ConstructorRejectsZeroTimeout) {
    EXPECT_THROW(
        PingTool(4, 0),
        std::invalid_argument
    );
}

TEST(PingToolTest, ConstructorRejectsNegativeTimeout) {
    EXPECT_THROW(
        PingTool(4, -1000),
        std::invalid_argument
    );
}

TEST(PingToolTest, ConstructorAcceptsBoundaryValues) {
    PingTool ping(1, 1);

    EXPECT_EQ(ping.getPacketCount(), 1);
    EXPECT_EQ(ping.getTimeout(), 1);
}

TEST(PingToolTest, ConstructorAcceptsMaximumPacketCount) {
    PingTool ping(100, 3000);

    EXPECT_EQ(ping.getPacketCount(), 100);
    EXPECT_EQ(ping.getTimeout(), 3000);
}

TEST(PingToolTest, ConstructorRejectsPacketCountAboveMaximum) {
    EXPECT_THROW(
        PingTool(101, 3000),
        std::invalid_argument
    );
}

// ============================================================
// 3. Packet count setter
// ============================================================

TEST(PingToolTest, SetPacketCountChangesValue) {
    PingTool ping(4, 3000);

    ping.setPacketCount(8);

    EXPECT_EQ(ping.getPacketCount(), 8);
}

TEST(PingToolTest, SetPacketCountAcceptsOne) {
    PingTool ping(4, 3000);

    ping.setPacketCount(1);

    EXPECT_EQ(ping.getPacketCount(), 1);
}

TEST(PingToolTest, SetPacketCountAcceptsMaximumValue) {
    PingTool ping(4, 3000);

    ping.setPacketCount(100);

    EXPECT_EQ(ping.getPacketCount(), 100);
}

TEST(PingToolTest, SetPacketCountRejectsAboveMaximum) {
    PingTool ping(4, 3000);

    EXPECT_THROW(
        ping.setPacketCount(101),
        std::invalid_argument
    );

    EXPECT_EQ(ping.getPacketCount(), 4);
}

TEST(PingToolTest, SetPacketCountRejectsZero) {
    PingTool ping(4, 3000);

    EXPECT_THROW(
        ping.setPacketCount(0),
        std::invalid_argument
    );
}

TEST(PingToolTest, SetPacketCountRejectsNegativeValue) {
    PingTool ping(4, 3000);

    EXPECT_THROW(
        ping.setPacketCount(-5),
        std::invalid_argument
    );
}

TEST(PingToolTest, SetPacketCountRejectsMinimumInteger) {
    PingTool ping(4, 3000);

    EXPECT_THROW(
        ping.setPacketCount(INT_MIN),
        std::invalid_argument
    );
}

TEST(PingToolTest, InvalidPacketCountPreservesOldValue) {
    PingTool ping(4, 3000);

    EXPECT_THROW(
        ping.setPacketCount(-1),
        std::invalid_argument
    );

    EXPECT_EQ(ping.getPacketCount(), 4);
}

TEST(PingToolTest, PacketCountCanBeChangedRepeatedly) {
    PingTool ping(4, 3000);

    ping.setPacketCount(1);
    ping.setPacketCount(10);
    ping.setPacketCount(5);

    EXPECT_EQ(ping.getPacketCount(), 5);
}

TEST(PingToolTest, PacketCountDoesNotChangeTimeout) {
    PingTool ping(4, 3000);

    ping.setPacketCount(10);

    EXPECT_EQ(ping.getTimeout(), 3000);
}

TEST(PingToolTest, PacketCountDoesNotChangeToolName) {
    PingTool ping(4, 3000);

    ping.setPacketCount(10);

    EXPECT_EQ(ping.getToolName(), "Ping");
}

// ============================================================
// 4. Inherited timeout methods
// ============================================================

TEST(PingToolTest, InheritsSetTimeout) {
    PingTool ping(4, 3000);

    ping.setTimeout(5000);

    EXPECT_EQ(ping.getTimeout(), 5000);
}

TEST(PingToolTest, SetTimeoutRejectsZero) {
    PingTool ping(4, 3000);

    EXPECT_THROW(
        ping.setTimeout(0),
        std::invalid_argument
    );
}

TEST(PingToolTest, SetTimeoutRejectsNegativeValue) {
    PingTool ping(4, 3000);

    EXPECT_THROW(
        ping.setTimeout(-100),
        std::invalid_argument
    );
}

TEST(PingToolTest, InvalidTimeoutPreservesOldValue) {
    PingTool ping(4, 3000);

    EXPECT_THROW(
        ping.setTimeout(-1),
        std::invalid_argument
    );

    EXPECT_EQ(ping.getTimeout(), 3000);
}

TEST(PingToolTest, TimeoutDoesNotChangePacketCount) {
    PingTool ping(4, 3000);

    ping.setTimeout(8000);

    EXPECT_EQ(ping.getPacketCount(), 4);
}

TEST(PingToolTest, SettersWorkTogether) {
    PingTool ping;

    ping.setPacketCount(6);
    ping.setTimeout(2500);

    EXPECT_EQ(ping.getToolName(), "Ping");
    EXPECT_EQ(ping.getPacketCount(), 6);
    EXPECT_EQ(ping.getTimeout(), 2500);
}

// ============================================================
// 5. Getters and object independence
// ============================================================

TEST(PingToolTest, GettersWorkOnConstObject) {
    const PingTool ping(4, 3000);

    EXPECT_EQ(ping.getPacketCount(), 4);
    EXPECT_EQ(ping.getTimeout(), 3000);
    EXPECT_EQ(ping.getToolName(), "Ping");
}

TEST(PingToolTest, MultipleObjectsAreIndependent) {
    PingTool first(4, 3000);
    PingTool second(8, 5000);

    first.setPacketCount(2);
    first.setTimeout(1000);

    EXPECT_EQ(first.getPacketCount(), 2);
    EXPECT_EQ(first.getTimeout(), 1000);

    EXPECT_EQ(second.getPacketCount(), 8);
    EXPECT_EQ(second.getTimeout(), 5000);
}

TEST(PingToolTest, InvalidUpdatesPreserveAllFields) {
    PingTool ping(4, 3000);

    EXPECT_THROW(
        ping.setPacketCount(0),
        std::invalid_argument
    );

    EXPECT_THROW(
        ping.setTimeout(-1),
        std::invalid_argument
    );

    EXPECT_EQ(ping.getToolName(), "Ping");
    EXPECT_EQ(ping.getPacketCount(), 4);
    EXPECT_EQ(ping.getTimeout(), 3000);
}

// ============================================================
// 6. Parsing raw output
// ============================================================

TEST(PingToolTest, ParseReturnsDiagnosticResult) {
    TestablePingTool ping(4, 3000);

    const std::string output = "Test output";

    DiagnosticResult result = ping.parseForTest(output);

    EXPECT_EQ(result.getToolName(), "Ping");
    EXPECT_EQ(result.getOutput(), output);
}

TEST(PingToolTest, ParsePreservesMultilineOutput) {
    TestablePingTool ping(4, 3000);

    const std::string output =
        "Pinging 127.0.0.1\n"
        "Reply from 127.0.0.1: time<1ms\n"
        "Packets: Sent = 1, Received = 1, Lost = 0\n";

    DiagnosticResult result = ping.parseForTest(output);

    EXPECT_EQ(result.getOutput(), output);
}

TEST(PingToolTest, ParsePreservesWhitespace) {
    TestablePingTool ping(4, 3000);

    const std::string output = "  Ping output \r\n ";

    DiagnosticResult result = ping.parseForTest(output);

    EXPECT_EQ(result.getOutput(), output);
}

TEST(PingToolTest, ParseReturnsAllowedStatus) {
    TestablePingTool ping(4, 3000);

    DiagnosticResult result =
        ping.parseForTest("Unrecognized ping output");

    const std::string status = result.getStatus();

    EXPECT_TRUE(
        status == "Successful" ||
        status == "Failed" ||
        status == "Error"
    );
}

TEST(PingToolTest, ParsedResultSuccessFlagMatchesStatus) {
    TestablePingTool ping(4, 3000);

    DiagnosticResult result =
        ping.parseForTest("Unrecognized ping output");

    EXPECT_EQ(
        result.isSuccessful(),
        result.getStatus() == "Successful"
    );
}

TEST(PingToolTest, ParsePreservesLongOutput) {
    TestablePingTool ping(4, 3000);

    const std::string output(10000, 'A');

    DiagnosticResult result = ping.parseForTest(output);

    EXPECT_EQ(result.getOutput(), output);
}

TEST(PingToolTest, ParseHandlesEmptyOutput) {
    TestablePingTool ping(4, 3000);

    DiagnosticResult result = ping.parseForTest("");

    EXPECT_EQ(result.getOutput(), "");
    EXPECT_FALSE(result.isSuccessful());
}

// ============================================================
// 7. Polymorphic storage
// ============================================================

TEST(PingToolTest, MultiplePingToolsInBaseVector) {
    std::vector<std::unique_ptr<DiagnosticTool>> tools;

    tools.push_back(std::make_unique<PingTool>(1, 1000));
    tools.push_back(std::make_unique<PingTool>(4, 3000));
    tools.push_back(std::make_unique<PingTool>(8, 5000));

    ASSERT_EQ(tools.size(), 3u);

    EXPECT_EQ(tools[0]->getTimeout(), 1000);
    EXPECT_EQ(tools[1]->getTimeout(), 3000);
    EXPECT_EQ(tools[2]->getTimeout(), 5000);

    EXPECT_EQ(tools[0]->getToolName(), "Ping");
    EXPECT_EQ(tools[1]->getToolName(), "Ping");
    EXPECT_EQ(tools[2]->getToolName(), "Ping");
}

// ============================================================
// 8. Optional integration tests (Windows)
// ============================================================

// Run with GoogleTest's --gtest_also_run_disabled_tests
// only when you want to test the real operating system.

#ifdef _WIN32

TEST(PingToolIntegrationTest, PingLocalhost) {
    PingTool ping(1, 1000);

    DiagnosticResult result = ping.execute("127.0.0.1");

    EXPECT_EQ(result.getToolName(), "Ping");
    EXPECT_EQ(result.getTarget(), "127.0.0.1");
    EXPECT_EQ(result.getStatus(), "Successful");
    EXPECT_TRUE(result.isSuccessful());
    EXPECT_FALSE(result.getOutput().empty());
    EXPECT_FALSE(result.getTimestamp().empty());
}

TEST(PingToolIntegrationTest, PingInvalidHostname) {
    PingTool ping(1, 1000);

    DiagnosticResult result =
        ping.execute("invalid-hostname.invalid");

    EXPECT_EQ(result.getToolName(), "Ping");
    EXPECT_EQ(result.getTarget(), "invalid-hostname.invalid");
    EXPECT_FALSE(result.isSuccessful());
}

#endif
