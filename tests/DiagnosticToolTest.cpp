

#include <gtest/gtest.h>

#include <climits>
#include <memory>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <vector>

#include "diagnostics/DiagnosticTool.hpp"
#include "DiagnosticResult.hpp"

using df::DiagnosticTool;
using df::DiagnosticResult;

// ============================================================
// Mock class for testing the abstract base class
// ============================================================

class MockDiagnosticTool : public DiagnosticTool {
public:
    MockDiagnosticTool()
        : DiagnosticTool() {
    }

    MockDiagnosticTool(std::string name, int timeout)
        : DiagnosticTool(name, timeout) {
    }

    DiagnosticResult execute(
        const std::string& target
    ) override {
        return DiagnosticResult(
            getToolName(),
            target,
            "Successful",
            "Mock diagnostic output",
            "TestTime"
        );
    }

    DiagnosticResult testParseResult(
        const std::string& rawOutput
    ) {
        return parseResult(rawOutput);
    }

protected:
    DiagnosticResult parseResult(
        const std::string& rawOutput
    ) override {
        return DiagnosticResult(
            getToolName(),
            "mock-target",
            "Successful",
            rawOutput,
            "TestTime"
        );
    }
};

// ============================================================
// 1. Abstract class properties
// ============================================================

TEST(DiagnosticToolTest, BaseClassIsAbstract) {
    EXPECT_TRUE(std::is_abstract_v<DiagnosticTool>);
}

TEST(DiagnosticToolTest, DerivedClassIsConcrete) {
    EXPECT_FALSE(std::is_abstract_v<MockDiagnosticTool>);
}

TEST(DiagnosticToolTest, HasVirtualDestructor) {
    EXPECT_TRUE(
        std::has_virtual_destructor_v<DiagnosticTool>
    );
}

TEST(DiagnosticToolTest, CanUseBaseClassPointer) {
    std::unique_ptr<DiagnosticTool> tool =
        std::make_unique<MockDiagnosticTool>("Ping", 3000);

    ASSERT_NE(tool, nullptr);
    EXPECT_EQ(tool->getToolName(), "Ping");
    EXPECT_EQ(tool->getTimeout(), 3000);
}

TEST(DiagnosticToolTest, CanUseBaseClassReference) {
    MockDiagnosticTool derived("Traceroute", 5000);
    DiagnosticTool& base = derived;

    EXPECT_EQ(base.getToolName(), "Traceroute");
    EXPECT_EQ(base.getTimeout(), 5000);
}

// ============================================================
// 2. Constructors
// ============================================================

TEST(DiagnosticToolTest, DefaultConstructorCreatesValidState) {
    MockDiagnosticTool tool;

    EXPECT_FALSE(tool.getToolName().empty());
    EXPECT_GT(tool.getTimeout(), 0);
}

TEST(DiagnosticToolTest, ParameterizedConstructorSetsValues) {
    MockDiagnosticTool tool("Ping", 3000);

    EXPECT_EQ(tool.getToolName(), "Ping");
    EXPECT_EQ(tool.getTimeout(), 3000);
}

TEST(DiagnosticToolTest, ConstructorAcceptsDifferentNames) {
    const std::vector<std::string> names = {
        "Ping",
        "Traceroute",
        "IpConfig",
        "DnsLookup",
        "TcpPort",
        "Custom Tool"
    };

    for (const auto& name : names) {
        SCOPED_TRACE(name);

        MockDiagnosticTool tool(name, 2000);
        EXPECT_EQ(tool.getToolName(), name);
    }
}

TEST(DiagnosticToolTest, ConstructorRejectsEmptyName) {
    EXPECT_THROW(
        MockDiagnosticTool("", 3000),
        std::invalid_argument
    );
}

TEST(DiagnosticToolTest, ConstructorRejectsZeroTimeout) {
    EXPECT_THROW(
        MockDiagnosticTool("Ping", 0),
        std::invalid_argument
    );
}

TEST(DiagnosticToolTest, ConstructorRejectsNegativeTimeout) {
    EXPECT_THROW(
        MockDiagnosticTool("Ping", -100),
        std::invalid_argument
    );
}

TEST(DiagnosticToolTest, ConstructorAcceptsMinimumTimeout) {
    MockDiagnosticTool tool("Ping", 1);

    EXPECT_EQ(tool.getTimeout(), 1);
}

TEST(DiagnosticToolTest, ConstructorAcceptsLargeTimeout) {
    MockDiagnosticTool tool("Ping", INT_MAX);

    EXPECT_EQ(tool.getTimeout(), INT_MAX);
}

TEST(DiagnosticToolTest, MultipleInstancesAreIndependent) {
    MockDiagnosticTool first("Ping", 1000);
    MockDiagnosticTool second("Traceroute", 5000);

    EXPECT_EQ(first.getToolName(), "Ping");
    EXPECT_EQ(first.getTimeout(), 1000);

    EXPECT_EQ(second.getToolName(), "Traceroute");
    EXPECT_EQ(second.getTimeout(), 5000);
}

// ============================================================
// 3. Tool name setter
// ============================================================

TEST(DiagnosticToolTest, SetToolNameChangesValue) {
    MockDiagnosticTool tool("Ping", 3000);

    tool.setToolName("Traceroute");

    EXPECT_EQ(tool.getToolName(), "Traceroute");
}

TEST(DiagnosticToolTest, SetToolNameRejectsEmptyString) {
    MockDiagnosticTool tool("Ping", 3000);

    EXPECT_THROW(
        tool.setToolName(""),
        std::invalid_argument
    );
}

TEST(DiagnosticToolTest, InvalidNamePreservesOldValue) {
    MockDiagnosticTool tool("Ping", 3000);

    EXPECT_THROW(
        tool.setToolName(""),
        std::invalid_argument
    );

    EXPECT_EQ(tool.getToolName(), "Ping");
}

TEST(DiagnosticToolTest, SetToolNameAcceptsCustomNames) {
    MockDiagnosticTool tool("Ping", 3000);

    tool.setToolName("My Custom Diagnostic");

    EXPECT_EQ(
        tool.getToolName(),
        "My Custom Diagnostic"
    );
}

TEST(DiagnosticToolTest, SetToolNameAllowsRepeatedChanges) {
    MockDiagnosticTool tool("Ping", 3000);

    tool.setToolName("Traceroute");
    tool.setToolName("IpConfig");
    tool.setToolName("Ping");

    EXPECT_EQ(tool.getToolName(), "Ping");
}

TEST(DiagnosticToolTest, ChangingNameDoesNotChangeTimeout) {
    MockDiagnosticTool tool("Ping", 3000);

    tool.setToolName("Traceroute");

    EXPECT_EQ(tool.getTimeout(), 3000);
}

// ============================================================
// 4. Timeout setter
// ============================================================

TEST(DiagnosticToolTest, SetTimeoutChangesValue) {
    MockDiagnosticTool tool("Ping", 3000);

    tool.setTimeout(5000);

    EXPECT_EQ(tool.getTimeout(), 5000);
}

TEST(DiagnosticToolTest, SetTimeoutRejectsZero) {
    MockDiagnosticTool tool("Ping", 3000);

    EXPECT_THROW(
        tool.setTimeout(0),
        std::invalid_argument
    );
}

TEST(DiagnosticToolTest, SetTimeoutRejectsNegativeValue) {
    MockDiagnosticTool tool("Ping", 3000);

    EXPECT_THROW(
        tool.setTimeout(-1),
        std::invalid_argument
    );
}

TEST(DiagnosticToolTest, SetTimeoutRejectsLargeNegativeValue) {
    MockDiagnosticTool tool("Ping", 3000);

    EXPECT_THROW(
        tool.setTimeout(INT_MIN),
        std::invalid_argument
    );
}

TEST(DiagnosticToolTest, InvalidTimeoutPreservesOldValue) {
    MockDiagnosticTool tool("Ping", 3000);

    EXPECT_THROW(
        tool.setTimeout(-500),
        std::invalid_argument
    );

    EXPECT_EQ(tool.getTimeout(), 3000);
}

TEST(DiagnosticToolTest, SetTimeoutAcceptsMinimumValue) {
    MockDiagnosticTool tool("Ping", 3000);

    tool.setTimeout(1);

    EXPECT_EQ(tool.getTimeout(), 1);
}

TEST(DiagnosticToolTest, SetTimeoutAcceptsMaximumValue) {
    MockDiagnosticTool tool("Ping", 3000);

    tool.setTimeout(INT_MAX);

    EXPECT_EQ(tool.getTimeout(), INT_MAX);
}

TEST(DiagnosticToolTest, TimeoutCanBeChangedMultipleTimes) {
    MockDiagnosticTool tool("Ping", 3000);

    tool.setTimeout(1000);
    tool.setTimeout(5000);
    tool.setTimeout(10000);

    EXPECT_EQ(tool.getTimeout(), 10000);
}

TEST(DiagnosticToolTest, ChangingTimeoutDoesNotChangeName) {
    MockDiagnosticTool tool("Ping", 3000);

    tool.setTimeout(8000);

    EXPECT_EQ(tool.getToolName(), "Ping");
}

// ============================================================
// 5. Getters and const correctness
// ============================================================

TEST(DiagnosticToolTest, GettersWorkOnConstObject) {
    const MockDiagnosticTool tool("Ping", 3000);

    EXPECT_EQ(tool.getToolName(), "Ping");
    EXPECT_EQ(tool.getTimeout(), 3000);
}

TEST(DiagnosticToolTest, GettersDoNotModifyState) {
    MockDiagnosticTool tool("Ping", 3000);

    for (int i = 0; i < 100; ++i) {
        EXPECT_EQ(tool.getToolName(), "Ping");
        EXPECT_EQ(tool.getTimeout(), 3000);
    }
}

TEST(DiagnosticToolTest, SettersWorkAfterDefaultConstruction) {
    MockDiagnosticTool tool;

    tool.setToolName("Ping");
    tool.setTimeout(2500);

    EXPECT_EQ(tool.getToolName(), "Ping");
    EXPECT_EQ(tool.getTimeout(), 2500);
}

TEST(DiagnosticToolTest, InvalidOperationsPreserveAllFields) {
    MockDiagnosticTool tool("Ping", 3000);

    EXPECT_THROW(
        tool.setToolName(""),
        std::invalid_argument
    );

    EXPECT_THROW(
        tool.setTimeout(0),
        std::invalid_argument
    );

    EXPECT_EQ(tool.getToolName(), "Ping");
    EXPECT_EQ(tool.getTimeout(), 3000);
}

// ============================================================
// 6. Polymorphism and execute()
// ============================================================

TEST(DiagnosticToolTest, ExecuteReturnsDiagnosticResult) {
    MockDiagnosticTool tool("Ping", 3000);

    DiagnosticResult result = tool.execute("192.168.1.1");

    EXPECT_EQ(result.getToolName(), "Ping");
    EXPECT_EQ(result.getTarget(), "192.168.1.1");
    EXPECT_EQ(result.getStatus(), "Successful");
    EXPECT_TRUE(result.isSuccessful());
}

TEST(DiagnosticToolTest, ExecuteWorksThroughBasePointer) {
    std::unique_ptr<DiagnosticTool> tool =
        std::make_unique<MockDiagnosticTool>("Ping", 3000);

    DiagnosticResult result = tool->execute("8.8.8.8");

    EXPECT_EQ(result.getToolName(), "Ping");
    EXPECT_EQ(result.getTarget(), "8.8.8.8");
    EXPECT_TRUE(result.isSuccessful());
}

TEST(DiagnosticToolTest, ExecuteWorksThroughBaseReference) {
    MockDiagnosticTool derived("Traceroute", 5000);
    DiagnosticTool& base = derived;

    DiagnosticResult result = base.execute("example.com");

    EXPECT_EQ(result.getToolName(), "Traceroute");
    EXPECT_EQ(result.getTarget(), "example.com");
}

TEST(DiagnosticToolTest, ExecuteSupportsDifferentTargets) {
    MockDiagnosticTool tool("Ping", 3000);

    const std::vector<std::string> targets = {
        "192.168.1.1",
        "8.8.8.8",
        "example.com",
        "localhost",
        "2001:db8::1"
    };

    for (const auto& target : targets) {
        SCOPED_TRACE(target);

        DiagnosticResult result = tool.execute(target);

        EXPECT_EQ(result.getTarget(), target);
        EXPECT_TRUE(result.isSuccessful());
    }
}

TEST(DiagnosticToolTest, ExecuteUsesCurrentToolName) {
    MockDiagnosticTool tool("Ping", 3000);

    tool.setToolName("CustomTool");

    DiagnosticResult result = tool.execute("8.8.8.8");

    EXPECT_EQ(result.getToolName(), "CustomTool");
}

// ============================================================
// 7. parseResult()
// ============================================================

TEST(DiagnosticToolTest, ParseResultReturnsDiagnosticResult) {
    MockDiagnosticTool tool("Ping", 3000);

    DiagnosticResult result =
        tool.testParseResult("Reply from 192.168.1.1");

    EXPECT_EQ(result.getToolName(), "Ping");
    EXPECT_EQ(result.getOutput(), "Reply from 192.168.1.1");
    EXPECT_TRUE(result.isSuccessful());
}

TEST(DiagnosticToolTest, ParseResultAcceptsEmptyOutput) {
    MockDiagnosticTool tool("Ping", 3000);

    DiagnosticResult result = tool.testParseResult("");

    EXPECT_EQ(result.getOutput(), "");
}

TEST(DiagnosticToolTest, ParseResultPreservesMultilineOutput) {
    MockDiagnosticTool tool("Traceroute", 5000);

    const std::string rawOutput =
        "1 192.168.1.1\n"
        "2 10.0.0.1\n"
        "3 8.8.8.8\n";

    DiagnosticResult result =
        tool.testParseResult(rawOutput);

    EXPECT_EQ(result.getOutput(), rawOutput);
}

TEST(DiagnosticToolTest, ParseResultUsesCurrentToolName) {
    MockDiagnosticTool tool("Ping", 3000);

    tool.setToolName("Traceroute");

    DiagnosticResult result =
        tool.testParseResult("Test output");

    EXPECT_EQ(result.getToolName(), "Traceroute");
}

// ============================================================
// 8. Polymorphic destruction
// ============================================================

class DestructorTrackingTool : public MockDiagnosticTool {
private:
    bool& destroyed;

public:
    explicit DestructorTrackingTool(bool& destroyed)
        : MockDiagnosticTool("Test", 1000),
          destroyed(destroyed) {
    }

    ~DestructorTrackingTool() override {
        destroyed = true;
    }
};

TEST(DiagnosticToolTest, DerivedDestructorIsCalledThroughBasePointer) {
    bool destroyed = false;

    {
        std::unique_ptr<DiagnosticTool> tool =
            std::make_unique<DestructorTrackingTool>(destroyed);

        EXPECT_FALSE(destroyed);
    }

    EXPECT_TRUE(destroyed);
}

// ============================================================
// 9. Collection of diagnostic tools
// ============================================================

TEST(DiagnosticToolTest, DifferentToolsCanBeStoredInVector) {
    std::vector<std::unique_ptr<DiagnosticTool>> tools;

    tools.push_back(
        std::make_unique<MockDiagnosticTool>("Ping", 3000)
    );

    tools.push_back(
        std::make_unique<MockDiagnosticTool>("Traceroute", 5000)
    );

    tools.push_back(
        std::make_unique<MockDiagnosticTool>("IpConfig", 1000)
    );

    ASSERT_EQ(tools.size(), 3u);

    EXPECT_EQ(tools[0]->getToolName(), "Ping");
    EXPECT_EQ(tools[1]->getToolName(), "Traceroute");
    EXPECT_EQ(tools[2]->getToolName(), "IpConfig");

    EXPECT_EQ(tools[0]->getTimeout(), 3000);
    EXPECT_EQ(tools[1]->getTimeout(), 5000);
    EXPECT_EQ(tools[2]->getTimeout(), 1000);
}

TEST(DiagnosticToolTest, ExecuteMultipleToolsPolymorphically) {
    std::vector<std::unique_ptr<DiagnosticTool>> tools;

    tools.push_back(
        std::make_unique<MockDiagnosticTool>("Ping", 3000)
    );

    tools.push_back(
        std::make_unique<MockDiagnosticTool>("Traceroute", 5000)
    );

    for (const auto& tool : tools) {
        DiagnosticResult result = tool->execute("8.8.8.8");

        EXPECT_EQ(result.getToolName(), tool->getToolName());
        EXPECT_EQ(result.getTarget(), "8.8.8.8");
        EXPECT_TRUE(result.isSuccessful());
    }
}
