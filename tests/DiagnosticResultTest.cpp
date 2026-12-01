
#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

#include "DiagnosticResult.hpp"

using df::DiagnosticResult;

// ============================================================
// Test helpers
// ============================================================

static DiagnosticResult makeResult() {
    return DiagnosticResult(
        "Ping",
        "192.168.1.1",
        "Successful",
        "Reply from 192.168.1.1",
        "2026-11-28 18:00:00"
    );
}

// ============================================================
// 1. Constructors
// ============================================================

TEST(DiagnosticResultTest, DefaultConstructorSetsUnknownValues) {
    DiagnosticResult result;

    EXPECT_EQ(result.getToolName(), "Unknown");
    EXPECT_EQ(result.getTarget(), "Unknown");
    EXPECT_EQ(result.getStatus(), "Unknown");
    EXPECT_EQ(result.getOutput(), "Unknown");
    EXPECT_EQ(result.getTimestamp(), "Unknown");
}

TEST(DiagnosticResultTest, DefaultResultIsNotSuccessful) {
    DiagnosticResult result;

    EXPECT_FALSE(result.isSuccessful());
}

TEST(DiagnosticResultTest, ParameterizedConstructorSetsAllFields) {
    DiagnosticResult result = makeResult();

    EXPECT_EQ(result.getToolName(), "Ping");
    EXPECT_EQ(result.getTarget(), "192.168.1.1");
    EXPECT_EQ(result.getStatus(), "Successful");
    EXPECT_EQ(result.getOutput(), "Reply from 192.168.1.1");
    EXPECT_EQ(result.getTimestamp(), "2026-11-28 18:00:00");
}

TEST(DiagnosticResultTest, ConstructorAcceptsSuccessfulStatus) {
    EXPECT_NO_THROW({
        DiagnosticResult result(
            "Ping", "192.168.1.1",
            "Successful", "OK", "2026-11-28"
        );
        EXPECT_TRUE(result.isSuccessful());
    });
}

TEST(DiagnosticResultTest, ConstructorAcceptsFailedStatus) {
    DiagnosticResult result(
        "Ping", "192.168.1.1",
        "Failed", "Request timed out", "2026-11-28"
    );

    EXPECT_EQ(result.getStatus(), "Failed");
    EXPECT_FALSE(result.isSuccessful());
}

TEST(DiagnosticResultTest, ConstructorAcceptsErrorStatus) {
    DiagnosticResult result(
        "Ping", "192.168.1.1",
        "Error", "Command execution failed", "2026-11-28"
    );

    EXPECT_EQ(result.getStatus(), "Error");
    EXPECT_FALSE(result.isSuccessful());
}

TEST(DiagnosticResultTest, ConstructorAcceptsEmptyOutput) {
    DiagnosticResult result(
        "Ping", "192.168.1.1",
        "Error", "", "2026-11-28"
    );

    EXPECT_EQ(result.getOutput(), "");
}

TEST(DiagnosticResultTest, ConstructorRejectsEmptyToolName) {
    EXPECT_THROW(
        DiagnosticResult(
            "", "192.168.1.1",
            "Successful", "OK", "2026-11-28"
        ),
        std::invalid_argument
    );
}

TEST(DiagnosticResultTest, ConstructorRejectsEmptyTarget) {
    EXPECT_THROW(
        DiagnosticResult(
            "Ping", "",
            "Successful", "OK", "2026-11-28"
        ),
        std::invalid_argument
    );
}

TEST(DiagnosticResultTest, ConstructorRejectsEmptyStatus) {
    EXPECT_THROW(
        DiagnosticResult(
            "Ping", "192.168.1.1",
            "", "OK", "2026-11-28"
        ),
        std::invalid_argument
    );
}

TEST(DiagnosticResultTest, ConstructorRejectsEmptyTimestamp) {
    EXPECT_THROW(
        DiagnosticResult(
            "Ping", "192.168.1.1",
            "Successful", "OK", ""
        ),
        std::invalid_argument
    );
}

TEST(DiagnosticResultTest, ConstructorRejectsInvalidStatus) {
    EXPECT_THROW(
        DiagnosticResult(
            "Ping", "192.168.1.1",
            "Online", "OK", "2026-11-28"
        ),
        std::invalid_argument
    );
}

TEST(DiagnosticResultTest, ConstructorCanBeCalledMultipleTimes) {
    DiagnosticResult first(
        "Ping", "192.168.1.1",
        "Successful", "Reply", "Time1"
    );

    DiagnosticResult second(
        "Traceroute", "8.8.8.8",
        "Failed", "Timeout", "Time2"
    );

    EXPECT_EQ(first.getToolName(), "Ping");
    EXPECT_EQ(second.getToolName(), "Traceroute");
    EXPECT_EQ(first.getStatus(), "Successful");
    EXPECT_EQ(second.getStatus(), "Failed");
}

// ============================================================
// 2. Tool name
// ============================================================

TEST(DiagnosticResultTest, SetToolNameChangesValue) {
    DiagnosticResult result = makeResult();

    result.setToolName("Traceroute");

    EXPECT_EQ(result.getToolName(), "Traceroute");
}

TEST(DiagnosticResultTest, SetToolNameRejectsEmptyValue) {
    DiagnosticResult result = makeResult();

    EXPECT_THROW(
        result.setToolName(""),
        std::invalid_argument
    );
}

TEST(DiagnosticResultTest, InvalidToolNamePreservesOldValue) {
    DiagnosticResult result = makeResult();

    EXPECT_THROW(
        result.setToolName(""),
        std::invalid_argument
    );

    EXPECT_EQ(result.getToolName(), "Ping");
}

TEST(DiagnosticResultTest, ToolNameAcceptsCustomTools) {
    DiagnosticResult result = makeResult();

    const std::vector<std::string> names = {
        "Ping",
        "Traceroute",
        "IpConfig",
        "DNS Lookup",
        "TCP Port Check",
        "Custom Tool #1"
    };

    for (const auto& name : names) {
        SCOPED_TRACE(name);

        EXPECT_NO_THROW(result.setToolName(name));
        EXPECT_EQ(result.getToolName(), name);
    }
}

// ============================================================
// 3. Target
// ============================================================

TEST(DiagnosticResultTest, SetTargetChangesValue) {
    DiagnosticResult result = makeResult();

    result.setTarget("8.8.8.8");

    EXPECT_EQ(result.getTarget(), "8.8.8.8");
}

TEST(DiagnosticResultTest, SetTargetRejectsEmptyValue) {
    DiagnosticResult result = makeResult();

    EXPECT_THROW(
        result.setTarget(""),
        std::invalid_argument
    );
}

TEST(DiagnosticResultTest, InvalidTargetPreservesOldValue) {
    DiagnosticResult result = makeResult();

    EXPECT_THROW(
        result.setTarget(""),
        std::invalid_argument
    );

    EXPECT_EQ(result.getTarget(), "192.168.1.1");
}

TEST(DiagnosticResultTest, TargetAcceptsDifferentFormats) {
    DiagnosticResult result = makeResult();

    const std::vector<std::string> targets = {
        "192.168.1.1",
        "8.8.8.8",
        "example.com",
        "localhost",
        "server.local",
        "2001:db8::1",
        "192.168.1.1:443"
    };

    for (const auto& target : targets) {
        SCOPED_TRACE(target);

        EXPECT_NO_THROW(result.setTarget(target));
        EXPECT_EQ(result.getTarget(), target);
    }
}

// ============================================================
// 4. Status
// ============================================================

TEST(DiagnosticResultTest, SetStatusAcceptsSuccessful) {
    DiagnosticResult result = makeResult();

    result.setStatus("Successful");

    EXPECT_EQ(result.getStatus(), "Successful");
    EXPECT_TRUE(result.isSuccessful());
}

TEST(DiagnosticResultTest, SetStatusAcceptsFailed) {
    DiagnosticResult result = makeResult();

    result.setStatus("Failed");

    EXPECT_EQ(result.getStatus(), "Failed");
    EXPECT_FALSE(result.isSuccessful());
}

TEST(DiagnosticResultTest, SetStatusAcceptsError) {
    DiagnosticResult result = makeResult();

    result.setStatus("Error");

    EXPECT_EQ(result.getStatus(), "Error");
    EXPECT_FALSE(result.isSuccessful());
}

TEST(DiagnosticResultTest, SetStatusRejectsInvalidValues) {
    DiagnosticResult result = makeResult();

    const std::vector<std::string> invalidStatuses = {
        "",
        "Unknown",
        "Online",
        "Offline",
        "Success",
        "Failure",
        "ERROR",
        "SUCCESSFUL",
        "successful",
        "failed",
        "error",
        "Successful ",
        " Successful",
        "TimedOut",
        "OK",
        "0",
        "1"
    };

    for (const auto& status : invalidStatuses) {
        SCOPED_TRACE(status);

        EXPECT_THROW(
            result.setStatus(status),
            std::invalid_argument
        );
    }
}

TEST(DiagnosticResultTest, InvalidStatusPreservesOldValue) {
    DiagnosticResult result = makeResult();

    EXPECT_THROW(
        result.setStatus("Invalid"),
        std::invalid_argument
    );

    EXPECT_EQ(result.getStatus(), "Successful");
    EXPECT_TRUE(result.isSuccessful());
}

TEST(DiagnosticResultTest, StatusTransitionsWorkCorrectly) {
    DiagnosticResult result = makeResult();

    result.setStatus("Failed");
    EXPECT_FALSE(result.isSuccessful());

    result.setStatus("Error");
    EXPECT_FALSE(result.isSuccessful());

    result.setStatus("Successful");
    EXPECT_TRUE(result.isSuccessful());

    result.setStatus("Failed");
    EXPECT_FALSE(result.isSuccessful());
}

TEST(DiagnosticResultTest, IsSuccessfulDoesNotChangeState) {
    DiagnosticResult result = makeResult();

    const std::string oldStatus = result.getStatus();

    EXPECT_TRUE(result.isSuccessful());
    EXPECT_TRUE(result.isSuccessful());

    EXPECT_EQ(result.getStatus(), oldStatus);
}

TEST(DiagnosticResultTest, IsSuccessfulWorksOnConstObject) {
    const DiagnosticResult result(
        "Ping", "127.0.0.1",
        "Successful", "Reply", "2026-11-28"
    );

    EXPECT_TRUE(result.isSuccessful());
}

// ============================================================
// 5. Output
// ============================================================

TEST(DiagnosticResultTest, SetOutputChangesValue) {
    DiagnosticResult result = makeResult();

    result.setOutput("New diagnostic output");

    EXPECT_EQ(result.getOutput(), "New diagnostic output");
}

TEST(DiagnosticResultTest, SetOutputAcceptsEmptyString) {
    DiagnosticResult result = makeResult();

    EXPECT_NO_THROW(result.setOutput(""));
    EXPECT_EQ(result.getOutput(), "");
}

TEST(DiagnosticResultTest, OutputAcceptsMultilineText) {
    DiagnosticResult result = makeResult();

    const std::string output =
        "Pinging 192.168.1.1\n"
        "Reply from 192.168.1.1\n"
        "Packets: Sent = 4, Received = 4\n";

    result.setOutput(output);

    EXPECT_EQ(result.getOutput(), output);
}

TEST(DiagnosticResultTest, OutputPreservesWhitespace) {
    DiagnosticResult result = makeResult();

    const std::string output = "  Reply \t OK  \n";

    result.setOutput(output);

    EXPECT_EQ(result.getOutput(), output);
}

TEST(DiagnosticResultTest, OutputAcceptsLongText) {
    DiagnosticResult result = makeResult();

    const std::string longOutput(100000, 'A');

    result.setOutput(longOutput);

    EXPECT_EQ(result.getOutput(), longOutput);
    EXPECT_EQ(result.getOutput().size(), 100000u);
}

TEST(DiagnosticResultTest, ChangingOutputDoesNotChangeStatus) {
    DiagnosticResult result = makeResult();

    result.setOutput("Request timed out");

    EXPECT_EQ(result.getStatus(), "Successful");
    EXPECT_TRUE(result.isSuccessful());
}

// ============================================================
// 6. Timestamp
// ============================================================

TEST(DiagnosticResultTest, SetTimestampChangesValue) {
    DiagnosticResult result = makeResult();

    result.setTimestamp("2026-11-28 19:30:00");

    EXPECT_EQ(result.getTimestamp(), "2026-11-28 19:30:00");
}

TEST(DiagnosticResultTest, SetTimestampRejectsEmptyString) {
    DiagnosticResult result = makeResult();

    EXPECT_THROW(
        result.setTimestamp(""),
        std::invalid_argument
    );
}

TEST(DiagnosticResultTest, InvalidTimestampPreservesOldValue) {
    DiagnosticResult result = makeResult();

    EXPECT_THROW(
        result.setTimestamp(""),
        std::invalid_argument
    );

    EXPECT_EQ(result.getTimestamp(), "2026-11-28 18:00:00");
}

TEST(DiagnosticResultTest, TimestampIsStoredWithoutModification) {
    DiagnosticResult result = makeResult();

    const std::string timestamp = "2026-01-01T12:30:45Z";

    result.setTimestamp(timestamp);

    EXPECT_EQ(result.getTimestamp(), timestamp);
}

TEST(DiagnosticResultTest, TimestampCanBeCustomText) {
    DiagnosticResult result = makeResult();

    // No date-format validation is required by the current contract.
    result.setTimestamp("Manual test");

    EXPECT_EQ(result.getTimestamp(), "Manual test");
}

// ============================================================
// 7. Getters and field independence
// ============================================================

TEST(DiagnosticResultTest, GettersWorkOnConstObject) {
    const DiagnosticResult result(
        "Ping", "8.8.8.8",
        "Successful", "Reply", "2026-11-28"
    );

    EXPECT_EQ(result.getToolName(), "Ping");
    EXPECT_EQ(result.getTarget(), "8.8.8.8");
    EXPECT_EQ(result.getStatus(), "Successful");
    EXPECT_EQ(result.getOutput(), "Reply");
    EXPECT_EQ(result.getTimestamp(), "2026-11-28");
}

TEST(DiagnosticResultTest, SettersDoNotModifyOtherFields) {
    DiagnosticResult result = makeResult();

    result.setToolName("Traceroute");
    result.setTarget("8.8.8.8");

    EXPECT_EQ(result.getToolName(), "Traceroute");
    EXPECT_EQ(result.getTarget(), "8.8.8.8");

    EXPECT_EQ(result.getStatus(), "Successful");
    EXPECT_EQ(result.getOutput(), "Reply from 192.168.1.1");
    EXPECT_EQ(result.getTimestamp(), "2026-11-28 18:00:00");
}

TEST(DiagnosticResultTest, AllSettersWorkAfterDefaultConstructor) {
    DiagnosticResult result;

    result.setToolName("Ping");
    result.setTarget("1.1.1.1");
    result.setStatus("Successful");
    result.setOutput("Reply");
    result.setTimestamp("2026-11-28");

    EXPECT_EQ(result.getToolName(), "Ping");
    EXPECT_EQ(result.getTarget(), "1.1.1.1");
    EXPECT_EQ(result.getStatus(), "Successful");
    EXPECT_EQ(result.getOutput(), "Reply");
    EXPECT_EQ(result.getTimestamp(), "2026-11-28");
    EXPECT_TRUE(result.isSuccessful());
}

TEST(DiagnosticResultTest, SettersCanBeCalledRepeatedly) {
    DiagnosticResult result = makeResult();

    for (int i = 0; i < 100; ++i) {
        const std::string value = std::to_string(i);

        result.setToolName("Tool" + value);
        result.setTarget("Target" + value);
        result.setOutput("Output" + value);
        result.setTimestamp("Time" + value);
    }

    EXPECT_EQ(result.getToolName(), "Tool99");
    EXPECT_EQ(result.getTarget(), "Target99");
    EXPECT_EQ(result.getOutput(), "Output99");
    EXPECT_EQ(result.getTimestamp(), "Time99");
}

TEST(DiagnosticResultTest, FailedValidationPreservesAllFields) {
    DiagnosticResult result = makeResult();

    EXPECT_THROW(result.setToolName(""), std::invalid_argument);
    EXPECT_THROW(result.setTarget(""), std::invalid_argument);
    EXPECT_THROW(result.setStatus("Wrong"), std::invalid_argument);
    EXPECT_THROW(result.setTimestamp(""), std::invalid_argument);

    EXPECT_EQ(result.getToolName(), "Ping");
    EXPECT_EQ(result.getTarget(), "192.168.1.1");
    EXPECT_EQ(result.getStatus(), "Successful");
    EXPECT_EQ(result.getOutput(), "Reply from 192.168.1.1");
    EXPECT_EQ(result.getTimestamp(), "2026-11-28 18:00:00");
}

// ============================================================
// 8. Copy constructor and assignment
// ============================================================

TEST(DiagnosticResultTest, CopyConstructorCopiesAllFields) {
    DiagnosticResult original = makeResult();
    DiagnosticResult copy(original);

    EXPECT_EQ(copy.getToolName(), original.getToolName());
    EXPECT_EQ(copy.getTarget(), original.getTarget());
    EXPECT_EQ(copy.getStatus(), original.getStatus());
    EXPECT_EQ(copy.getOutput(), original.getOutput());
    EXPECT_EQ(copy.getTimestamp(), original.getTimestamp());
}

TEST(DiagnosticResultTest, CopyIsIndependent) {
    DiagnosticResult original = makeResult();
    DiagnosticResult copy(original);

    copy.setToolName("Traceroute");
    copy.setTarget("8.8.8.8");
    copy.setStatus("Failed");

    EXPECT_EQ(original.getToolName(), "Ping");
    EXPECT_EQ(original.getTarget(), "192.168.1.1");
    EXPECT_EQ(original.getStatus(), "Successful");

    EXPECT_EQ(copy.getToolName(), "Traceroute");
    EXPECT_EQ(copy.getTarget(), "8.8.8.8");
    EXPECT_EQ(copy.getStatus(), "Failed");
}

TEST(DiagnosticResultTest, CopyAssignmentCopiesAllFields) {
    DiagnosticResult original = makeResult();
    DiagnosticResult copy;

    copy = original;

    EXPECT_EQ(copy.getToolName(), original.getToolName());
    EXPECT_EQ(copy.getTarget(), original.getTarget());
    EXPECT_EQ(copy.getStatus(), original.getStatus());
    EXPECT_EQ(copy.getOutput(), original.getOutput());
    EXPECT_EQ(copy.getTimestamp(), original.getTimestamp());
}

TEST(DiagnosticResultTest, AssignmentDoesNotLinkObjects) {
    DiagnosticResult original = makeResult();
    DiagnosticResult copy;

    copy = original;
    copy.setOutput("Different output");

    EXPECT_EQ(original.getOutput(), "Reply from 192.168.1.1");
    EXPECT_EQ(copy.getOutput(), "Different output");
}

TEST(DiagnosticResultTest, SelfAssignmentPreservesValues) {
    DiagnosticResult result = makeResult();

    DiagnosticResult& reference = result;
    result = reference;

    EXPECT_EQ(result.getToolName(), "Ping");
    EXPECT_EQ(result.getTarget(), "192.168.1.1");
    EXPECT_EQ(result.getStatus(), "Successful");
    EXPECT_EQ(result.getOutput(), "Reply from 192.168.1.1");
    EXPECT_EQ(result.getTimestamp(), "2026-11-28 18:00:00");
}

// ============================================================
// 9. Move operations
// ============================================================

TEST(DiagnosticResultTest, MoveConstructionPreservesValues) {
    DiagnosticResult original = makeResult();
    DiagnosticResult moved(std::move(original));

    EXPECT_EQ(moved.getToolName(), "Ping");
    EXPECT_EQ(moved.getTarget(), "192.168.1.1");
    EXPECT_EQ(moved.getStatus(), "Successful");
    EXPECT_EQ(moved.getOutput(), "Reply from 192.168.1.1");
    EXPECT_EQ(moved.getTimestamp(), "2026-11-28 18:00:00");
}

TEST(DiagnosticResultTest, MoveAssignmentPreservesValues) {
    DiagnosticResult original = makeResult();
    DiagnosticResult destination;

    destination = std::move(original);

    EXPECT_EQ(destination.getToolName(), "Ping");
    EXPECT_EQ(destination.getTarget(), "192.168.1.1");
    EXPECT_EQ(destination.getStatus(), "Successful");
    EXPECT_EQ(destination.getOutput(), "Reply from 192.168.1.1");
    EXPECT_EQ(destination.getTimestamp(), "2026-11-28 18:00:00");
}

// ============================================================
// 10. Integration scenarios
// ============================================================

TEST(DiagnosticResultTest, PingSuccessScenario) {
    DiagnosticResult result(
        "Ping",
        "192.168.1.1",
        "Successful",
        "Packets: Sent = 4, Received = 4, Lost = 0",
        "2026-11-28 18:00:00"
    );

    EXPECT_TRUE(result.isSuccessful());
    EXPECT_EQ(result.getToolName(), "Ping");
}

TEST(DiagnosticResultTest, PingTimeoutScenario) {
    DiagnosticResult result(
        "Ping",
        "192.168.1.1",
        "Failed",
        "Request timed out",
        "2026-11-28 18:00:00"
    );

    EXPECT_FALSE(result.isSuccessful());
    EXPECT_EQ(result.getStatus(), "Failed");
}

TEST(DiagnosticResultTest, TracerouteScenario) {
    DiagnosticResult result(
        "Traceroute",
        "8.8.8.8",
        "Successful",
        "1 192.168.1.1\n2 10.0.0.1\n3 8.8.8.8",
        "2026-11-28 18:00:00"
    );

    EXPECT_TRUE(result.isSuccessful());
    EXPECT_EQ(result.getToolName(), "Traceroute");
    EXPECT_NE(result.getOutput().find('\n'), std::string::npos);
}

TEST(DiagnosticResultTest, IpConfigScenario) {
    DiagnosticResult result(
        "IpConfig",
        "localhost",
        "Successful",
        "IPv4 Address: 192.168.1.100",
        "2026-11-28 18:00:00"
    );

    EXPECT_TRUE(result.isSuccessful());
    EXPECT_EQ(result.getTarget(), "localhost");
}

TEST(DiagnosticResultTest, CommandErrorScenario) {
    DiagnosticResult result(
        "Ping",
        "example.com",
        "Error",
        "Unable to execute diagnostic command",
        "2026-11-28 18:00:00"
    );

    EXPECT_FALSE(result.isSuccessful());
    EXPECT_EQ(result.getStatus(), "Error");
}

TEST(DiagnosticResultTest, ResultsCanBeStoredInVector) {
    std::vector<DiagnosticResult> history;

    history.emplace_back(
        "Ping", "192.168.1.1",
        "Successful", "Reply", "Time1"
    );

    history.emplace_back(
        "Ping", "192.168.1.2",
        "Failed", "Timeout", "Time2"
    );

    history.emplace_back(
        "Traceroute", "8.8.8.8",
        "Error", "Execution error", "Time3"
    );

    ASSERT_EQ(history.size(), 3u);

    EXPECT_TRUE(history[0].isSuccessful());
    EXPECT_FALSE(history[1].isSuccessful());
    EXPECT_FALSE(history[2].isSuccessful());

    EXPECT_EQ(history[0].getTarget(), "192.168.1.1");
    EXPECT_EQ(history[1].getStatus(), "Failed");
    EXPECT_EQ(history[2].getToolName(), "Traceroute");
}

TEST(DiagnosticResultTest, ResultsAreIndependentInVector) {
    std::vector<DiagnosticResult> history;

    history.push_back(makeResult());
    history.push_back(makeResult());

    history[1].setStatus("Failed");
    history[1].setTarget("10.0.0.1");

    EXPECT_EQ(history[0].getStatus(), "Successful");
    EXPECT_EQ(history[0].getTarget(), "192.168.1.1");

    EXPECT_EQ(history[1].getStatus(), "Failed");
    EXPECT_EQ(history[1].getTarget(), "10.0.0.1");
}
