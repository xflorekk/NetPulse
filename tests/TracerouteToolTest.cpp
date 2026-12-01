#include <gtest/gtest.h>

#include <climits>
#include <memory>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

#include "diagnostics/TracerouteTool.hpp"
#include "diagnostics/DiagnosticTool.hpp"
#include "DiagnosticResult.hpp"

using df::TracerouteTool;
using df::DiagnosticTool;
using df::DiagnosticResult;

// Expected interface:
// TracerouteTool();
// TracerouteTool(int maxHops, bool resolveHostnames, int timeout);
// int getMaxHops() const;
// bool getResolveHostnames() const;
// void setMaxHops(int maxHops);
// void setResolveHostnames(bool resolveHostnames);
// Inherited getTimeout(), setTimeout(), getToolName().

// Expose the protected parser only for tests. The production API stays protected.
class TestableTracerouteTool : public TracerouteTool {
public:
    using TracerouteTool::TracerouteTool;

    DiagnosticResult parseForTest(const std::string& rawOutput) {
        return parseResult(rawOutput);
    }
};

// ============================================================
// 1. Inheritance and polymorphism
// ============================================================

TEST(TracerouteToolTest, InheritsFromDiagnosticTool) {
    EXPECT_TRUE((std::is_base_of_v<DiagnosticTool, TracerouteTool>));
}

TEST(TracerouteToolTest, IsConcreteClass) {
    EXPECT_FALSE(std::is_abstract_v<TracerouteTool>);
}

TEST(TracerouteToolTest, HasVirtualDestructor) {
    EXPECT_TRUE(std::has_virtual_destructor_v<TracerouteTool>);
}

TEST(TracerouteToolTest, WorksThroughBasePointer) {
    std::unique_ptr<DiagnosticTool> tool =
        std::make_unique<TracerouteTool>(15, false, 2000);

    ASSERT_NE(tool, nullptr);
    EXPECT_EQ(tool->getToolName(), "Traceroute");
    EXPECT_EQ(tool->getTimeout(), 2000);
}

TEST(TracerouteToolTest, WorksThroughBaseReference) {
    TracerouteTool derived(12, true, 2500);
    DiagnosticTool& base = derived;

    EXPECT_EQ(base.getToolName(), "Traceroute");
    EXPECT_EQ(base.getTimeout(), 2500);
}

TEST(TracerouteToolTest, CanStoreMultipleToolsPolymorphically) {
    std::vector<std::unique_ptr<DiagnosticTool>> tools;
    tools.emplace_back(std::make_unique<TracerouteTool>(5, false, 1000));
    tools.emplace_back(std::make_unique<TracerouteTool>(20, true, 3000));

    ASSERT_EQ(tools.size(), 2u);
    EXPECT_EQ(tools[0]->getToolName(), "Traceroute");
    EXPECT_EQ(tools[0]->getTimeout(), 1000);
    EXPECT_EQ(tools[1]->getTimeout(), 3000);
}

// ============================================================
// 2. Constructors
// ============================================================

TEST(TracerouteToolTest, DefaultConstructorCreatesValidState) {
    TracerouteTool tool;

    EXPECT_EQ(tool.getToolName(), "Traceroute");
    EXPECT_GT(tool.getMaxHops(), 0);
    EXPECT_GT(tool.getTimeout(), 0);
}

TEST(TracerouteToolTest, ParameterizedConstructorSetsAllValues) {
    TracerouteTool tool(15, false, 2000);

    EXPECT_EQ(tool.getToolName(), "Traceroute");
    EXPECT_EQ(tool.getMaxHops(), 15);
    EXPECT_FALSE(tool.getResolveHostnames());
    EXPECT_EQ(tool.getTimeout(), 2000);
}

TEST(TracerouteToolTest, ConstructorAcceptsHostnameResolutionEnabled) {
    TracerouteTool tool(30, true, 3000);

    EXPECT_EQ(tool.getMaxHops(), 30);
    EXPECT_TRUE(tool.getResolveHostnames());
}

TEST(TracerouteToolTest, ConstructorAcceptsHostnameResolutionDisabled) {
    TracerouteTool tool(30, false, 3000);

    EXPECT_FALSE(tool.getResolveHostnames());
}

TEST(TracerouteToolTest, ConstructorAcceptsMinimumPositiveValues) {
    TracerouteTool tool(1, false, 1);

    EXPECT_EQ(tool.getMaxHops(), 1);
    EXPECT_EQ(tool.getTimeout(), 1);
}

TEST(TracerouteToolTest, ConstructorRejectsZeroMaxHops) {
    EXPECT_THROW(TracerouteTool(0, true, 1000), std::invalid_argument);
}

TEST(TracerouteToolTest, ConstructorRejectsNegativeMaxHops) {
    EXPECT_THROW(TracerouteTool(-1, false, 1000), std::invalid_argument);
}

TEST(TracerouteToolTest, ConstructorRejectsZeroTimeout) {
    EXPECT_THROW(TracerouteTool(10, true, 0), std::invalid_argument);
}

TEST(TracerouteToolTest, ConstructorRejectsNegativeTimeout) {
    EXPECT_THROW(TracerouteTool(10, false, -100), std::invalid_argument);
}

TEST(TracerouteToolTest, ConstructorRejectsMinimumIntegerMaxHops) {
    EXPECT_THROW(TracerouteTool(INT_MIN, true, 1000), std::invalid_argument);
}

TEST(TracerouteToolTest, DifferentInstancesAreIndependent) {
    TracerouteTool first(5, false, 1000);
    TracerouteTool second(20, true, 5000);

    EXPECT_EQ(first.getMaxHops(), 5);
    EXPECT_FALSE(first.getResolveHostnames());
    EXPECT_EQ(first.getTimeout(), 1000);
    EXPECT_EQ(second.getMaxHops(), 20);
    EXPECT_TRUE(second.getResolveHostnames());
    EXPECT_EQ(second.getTimeout(), 5000);
}

// ============================================================
// 3. maxHops setter
// ============================================================

TEST(TracerouteToolTest, SetMaxHopsChangesValue) {
    TracerouteTool tool(10, true, 1000);
    tool.setMaxHops(20);
    EXPECT_EQ(tool.getMaxHops(), 20);
}

TEST(TracerouteToolTest, SetMaxHopsAcceptsOne) {
    TracerouteTool tool(10, true, 1000);
    tool.setMaxHops(1);
    EXPECT_EQ(tool.getMaxHops(), 1);
}

TEST(TracerouteToolTest, SetMaxHopsAcceptsTypicalValues) {
    TracerouteTool tool(10, true, 1000);
    for (int hops : {1, 5, 15, 30}) {
        SCOPED_TRACE(hops);
        tool.setMaxHops(hops);
        EXPECT_EQ(tool.getMaxHops(), hops);
    }
}

TEST(TracerouteToolTest, SetMaxHopsRejectsZero) {
    TracerouteTool tool(10, true, 1000);
    EXPECT_THROW(tool.setMaxHops(0), std::invalid_argument);
}

TEST(TracerouteToolTest, SetMaxHopsRejectsNegative) {
    TracerouteTool tool(10, true, 1000);
    EXPECT_THROW(tool.setMaxHops(-5), std::invalid_argument);
}

TEST(TracerouteToolTest, SetMaxHopsRejectsMinimumInteger) {
    TracerouteTool tool(10, true, 1000);
    EXPECT_THROW(tool.setMaxHops(INT_MIN), std::invalid_argument);
}

TEST(TracerouteToolTest, InvalidMaxHopsPreservesPreviousValue) {
    TracerouteTool tool(10, true, 1000);
    EXPECT_THROW(tool.setMaxHops(0), std::invalid_argument);
    EXPECT_EQ(tool.getMaxHops(), 10);
}

TEST(TracerouteToolTest, ChangingMaxHopsDoesNotChangeOtherFields) {
    TracerouteTool tool(10, false, 2000);
    tool.setMaxHops(25);

    EXPECT_EQ(tool.getToolName(), "Traceroute");
    EXPECT_FALSE(tool.getResolveHostnames());
    EXPECT_EQ(tool.getTimeout(), 2000);
}

// ============================================================
// 4. Hostname resolution switch
// ============================================================

TEST(TracerouteToolTest, CanEnableHostnameResolution) {
    TracerouteTool tool(10, false, 2000);
    tool.setResolveHostnames(true);
    EXPECT_TRUE(tool.getResolveHostnames());
}

TEST(TracerouteToolTest, CanDisableHostnameResolution) {
    TracerouteTool tool(10, true, 2000);
    tool.setResolveHostnames(false);
    EXPECT_FALSE(tool.getResolveHostnames());
}

TEST(TracerouteToolTest, CanToggleHostnameResolutionRepeatedly) {
    TracerouteTool tool(10, false, 2000);
    tool.setResolveHostnames(true);
    EXPECT_TRUE(tool.getResolveHostnames());
    tool.setResolveHostnames(false);
    EXPECT_FALSE(tool.getResolveHostnames());
    tool.setResolveHostnames(true);
    EXPECT_TRUE(tool.getResolveHostnames());
}

TEST(TracerouteToolTest, HostnameResolutionDoesNotChangeOtherFields) {
    TracerouteTool tool(10, false, 2000);
    tool.setResolveHostnames(true);

    EXPECT_EQ(tool.getToolName(), "Traceroute");
    EXPECT_EQ(tool.getMaxHops(), 10);
    EXPECT_EQ(tool.getTimeout(), 2000);
}

// ============================================================
// 5. Inherited timeout, getters, and state consistency
// ============================================================

TEST(TracerouteToolTest, InheritsSetTimeout) {
    TracerouteTool tool(10, true, 1000);
    tool.setTimeout(5000);
    EXPECT_EQ(tool.getTimeout(), 5000);
}

TEST(TracerouteToolTest, TimeoutRejectsZero) {
    TracerouteTool tool(10, true, 1000);
    EXPECT_THROW(tool.setTimeout(0), std::invalid_argument);
}

TEST(TracerouteToolTest, TimeoutRejectsNegative) {
    TracerouteTool tool(10, true, 1000);
    EXPECT_THROW(tool.setTimeout(-1), std::invalid_argument);
}

TEST(TracerouteToolTest, InvalidTimeoutPreservesPreviousValue) {
    TracerouteTool tool(10, true, 1000);
    EXPECT_THROW(tool.setTimeout(-1), std::invalid_argument);
    EXPECT_EQ(tool.getTimeout(), 1000);
}

TEST(TracerouteToolTest, TimeoutDoesNotChangeTracerouteSettings) {
    TracerouteTool tool(10, false, 1000);
    tool.setTimeout(5000);

    EXPECT_EQ(tool.getMaxHops(), 10);
    EXPECT_FALSE(tool.getResolveHostnames());
    EXPECT_EQ(tool.getToolName(), "Traceroute");
}

TEST(TracerouteToolTest, GettersWorkOnConstObject) {
    const TracerouteTool tool(12, true, 2500);
    EXPECT_EQ(tool.getMaxHops(), 12);
    EXPECT_TRUE(tool.getResolveHostnames());
    EXPECT_EQ(tool.getTimeout(), 2500);
    EXPECT_EQ(tool.getToolName(), "Traceroute");
}

TEST(TracerouteToolTest, AllSettersWorkAfterDefaultConstruction) {
    TracerouteTool tool;
    tool.setMaxHops(12);
    tool.setResolveHostnames(false);
    tool.setTimeout(2500);

    EXPECT_EQ(tool.getToolName(), "Traceroute");
    EXPECT_EQ(tool.getMaxHops(), 12);
    EXPECT_FALSE(tool.getResolveHostnames());
    EXPECT_EQ(tool.getTimeout(), 2500);
}

TEST(TracerouteToolTest, InvalidSettersPreserveAllFields) {
    TracerouteTool tool(10, true, 2000);
    EXPECT_THROW(tool.setMaxHops(0), std::invalid_argument);
    EXPECT_THROW(tool.setTimeout(-100), std::invalid_argument);

    EXPECT_EQ(tool.getToolName(), "Traceroute");
    EXPECT_EQ(tool.getMaxHops(), 10);
    EXPECT_TRUE(tool.getResolveHostnames());
    EXPECT_EQ(tool.getTimeout(), 2000);
}

TEST(TracerouteToolTest, CopyConstructorPreservesConfiguration) {
    TracerouteTool original(15, false, 2000);
    TracerouteTool copy(original);

    EXPECT_EQ(copy.getMaxHops(), 15);
    EXPECT_FALSE(copy.getResolveHostnames());
    EXPECT_EQ(copy.getTimeout(), 2000);
}

TEST(TracerouteToolTest, CopiesCanBeModifiedIndependently) {
    TracerouteTool original(15, false, 2000);
    TracerouteTool copy(original);
    copy.setMaxHops(20);
    copy.setResolveHostnames(true);

    EXPECT_EQ(original.getMaxHops(), 15);
    EXPECT_FALSE(original.getResolveHostnames());
    EXPECT_EQ(copy.getMaxHops(), 20);
    EXPECT_TRUE(copy.getResolveHostnames());
}

// ============================================================
// 6. parseResult() - tests not dependent on OS language
// ============================================================

TEST(TracerouteToolTest, ParseReturnsDiagnosticResult) {
    TestableTracerouteTool tool(10, false, 1000);
    DiagnosticResult result = tool.parseForTest("Unrecognized output");

    EXPECT_EQ(result.getToolName(), "Traceroute");
    EXPECT_EQ(result.getOutput(), "Unrecognized output");
}

TEST(TracerouteToolTest, ParseReturnsAllowedStatus) {
    TestableTracerouteTool tool(10, false, 1000);
    const DiagnosticResult result = tool.parseForTest("Unrecognized output");
    const auto status = result.getStatus();

    EXPECT_TRUE(status == "Successful" || status == "Failed" || status == "Error");
}

TEST(TracerouteToolTest, IsSuccessfulAgreesWithStatus) {
    TestableTracerouteTool tool(10, false, 1000);
    const DiagnosticResult result = tool.parseForTest("Unrecognized output");

    EXPECT_EQ(result.isSuccessful(), result.getStatus() == "Successful");
}

TEST(TracerouteToolTest, ParsePreservesMultilineOutput) {
    TestableTracerouteTool tool(10, false, 1000);
    const std::string output =
        "Tracing route to 8.8.8.8\n"
        "  1  1 ms  1 ms  1 ms  192.168.1.1\n"
        "  2  8 ms  9 ms  8 ms  8.8.8.8\n"
        "Trace complete.\n";

    const DiagnosticResult result = tool.parseForTest(output);
    EXPECT_EQ(result.getOutput(), output);
}

TEST(TracerouteToolTest, ParsePreservesWhitespace) {
    TestableTracerouteTool tool(10, true, 1000);
    const std::string output = "  tracert result \r\n\t ";
    const DiagnosticResult result = tool.parseForTest(output);
    EXPECT_EQ(result.getOutput(), output);
}

TEST(TracerouteToolTest, ParsePreservesLongOutput) {
    TestableTracerouteTool tool(10, false, 1000);
    const std::string output(10000, 'A');
    const DiagnosticResult result = tool.parseForTest(output);
    EXPECT_EQ(result.getOutput(), output);
}

TEST(TracerouteToolTest, ParseHandlesEmptyOutput) {
    TestableTracerouteTool tool(10, false, 1000);
    const DiagnosticResult result = tool.parseForTest("");
    EXPECT_TRUE(result.getOutput().empty());
    EXPECT_FALSE(result.isSuccessful());
}

// ============================================================
// 7. Language-specific samples: tests for real parser behavior
// These are enabled deliberately. Adjust exact interpretation only
// after deciding on status semantics (especially partial traces).
// ============================================================

TEST(TracerouteToolTest, EnglishCompletedTraceIsSuccessful) {
    TestableTracerouteTool tool(10, false, 1000);
    const std::string output =
        "Tracing route to 8.8.8.8 over a maximum of 10 hops:\n"
        "  1    <1 ms   <1 ms   <1 ms  192.168.1.1\n"
        "  2    10 ms    9 ms   11 ms  8.8.8.8\n"
        "Trace complete.\n";

    EXPECT_EQ(tool.parseForTest(output).getStatus(), "Successful");
}

TEST(TracerouteToolTest, EnglishUnrecognizedHostIsError) {
    TestableTracerouteTool tool(10, false, 1000);
    const std::string output =
        "Unable to resolve target system name invalid-hostname.invalid.\n";

    EXPECT_EQ(tool.parseForTest(output).getStatus(), "Error");
}

TEST(TracerouteToolTest, EnglishAllHopTimeoutsAreNotSuccessful) {
    TestableTracerouteTool tool(3, false, 1000);
    const std::string output =
        "Tracing route to 203.0.113.1 over a maximum of 3 hops:\n"
        "  1     *        *        *     Request timed out.\n"
        "  2     *        *        *     Request timed out.\n"
        "  3     *        *        *     Request timed out.\n";

    EXPECT_FALSE(tool.parseForTest(output).isSuccessful());
}

// ============================================================
// 8. Optional integration tests: actual Windows tracert.exe
// Disabled because latency, DNS, policy and localized output
// can make them slow or environment-dependent.
// ============================================================

#ifdef _WIN32

TEST(TracerouteToolIntegrationTest, TraceLocalhostWithoutDns) {
    TracerouteTool tool(3, false, 1000);
    const DiagnosticResult result = tool.execute("127.0.0.1");

    EXPECT_EQ(result.getToolName(), "Traceroute");
    EXPECT_EQ(result.getTarget(), "127.0.0.1");
    EXPECT_FALSE(result.getOutput().empty());
    EXPECT_FALSE(result.getTimestamp().empty());
    EXPECT_TRUE(result.isSuccessful());
}

TEST(TracerouteToolIntegrationTest, InvalidHostnameIsNotSuccessful) {
    TracerouteTool tool(3, false, 1000);
    const DiagnosticResult result = tool.execute("invalid-hostname.invalid");

    EXPECT_EQ(result.getToolName(), "Traceroute");
    EXPECT_EQ(result.getTarget(), "invalid-hostname.invalid");
    EXPECT_FALSE(result.isSuccessful());
}

#endif
