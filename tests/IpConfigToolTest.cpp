#include <gtest/gtest.h>

#include <memory>
#include <string>
#include <type_traits>

#include "diagnostics/IpConfigTool.hpp"
#include "diagnostics/DiagnosticTool.hpp"
#include "DiagnosticResult.hpp"

namespace {

class TestableIpConfigTool : public df::IpConfigTool {
public:
    using df::IpConfigTool::IpConfigTool;
    using df::IpConfigTool::parseResult;
};

const std::string kEnglishBasic =
    "Windows IP Configuration\n\n"
    "Ethernet adapter Ethernet:\n"
    "   IPv4 Address. . . . . . . . . . . : 192.168.1.15\n"
    "   Subnet Mask . . . . . . . . . . . : 255.255.255.0\n";

const std::string kEnglishDetailed =
    "Windows IP Configuration\n\n"
    "   Host Name . . . . . . . . . . . . : DESKTOP-EXAMPLE\n"
    "   DNS Suffix Search List. . . . . : example.local\n"
    "Ethernet adapter Ethernet:\n"
    "   Physical Address. . . . . . . . : 00-11-22-33-44-55\n"
    "   DHCP Enabled. . . . . . . . . . : Yes\n";

const std::string kPolishBasic =
    "Konfiguracja IP systemu Windows\n\n"
    "Karta Ethernet Ethernet:\n"
    "   Adres IPv4. . . . . . . . . . . : 192.168.1.15\n";

TEST(IpConfigToolConstructorTest, DefaultDisablesDetailedInfo) {
    df::IpConfigTool tool;
    EXPECT_FALSE(tool.getShowDetailedInfo());
}

TEST(IpConfigToolConstructorTest, DefaultSetsToolName) {
    df::IpConfigTool tool;
    EXPECT_EQ(tool.getToolName(), "Ipconfig");
}

TEST(IpConfigToolConstructorTest, DefaultSetsInheritedTimeoutToOne) {
    df::IpConfigTool tool;
    EXPECT_EQ(tool.getTimeout(), 1);
}

TEST(IpConfigToolConstructorTest, ExplicitFalseDisablesDetailedInfo) {
    df::IpConfigTool tool(false);
    EXPECT_FALSE(tool.getShowDetailedInfo());
}

TEST(IpConfigToolConstructorTest, ExplicitTrueEnablesDetailedInfo) {
    df::IpConfigTool tool(true);
    EXPECT_TRUE(tool.getShowDetailedInfo());
}

TEST(IpConfigToolConstructorTest, ParameterizedConstructorSetsToolName) {
    df::IpConfigTool tool(true);
    EXPECT_EQ(tool.getToolName(), "Ipconfig");
}

TEST(IpConfigToolConstructorTest, ParameterizedConstructorSetsInheritedTimeoutToOne) {
    df::IpConfigTool tool(true);
    EXPECT_EQ(tool.getTimeout(), 1);
}

TEST(IpConfigToolSetterTest, EnablesDetailedInfo) {
    df::IpConfigTool tool;
    tool.setShowDetailedInfo(true);
    EXPECT_TRUE(tool.getShowDetailedInfo());
}

TEST(IpConfigToolSetterTest, DisablesDetailedInfo) {
    df::IpConfigTool tool(true);
    tool.setShowDetailedInfo(false);
    EXPECT_FALSE(tool.getShowDetailedInfo());
}

TEST(IpConfigToolSetterTest, CanToggleMultipleTimes) {
    df::IpConfigTool tool;
    tool.setShowDetailedInfo(true);
    EXPECT_TRUE(tool.getShowDetailedInfo());
    tool.setShowDetailedInfo(false);
    EXPECT_FALSE(tool.getShowDetailedInfo());
    tool.setShowDetailedInfo(true);
    EXPECT_TRUE(tool.getShowDetailedInfo());
}

TEST(IpConfigToolSetterTest, SettingSameValueIsSafe) {
    df::IpConfigTool tool(true);
    EXPECT_NO_THROW(tool.setShowDetailedInfo(true));
    EXPECT_TRUE(tool.getShowDetailedInfo());
}

TEST(IpConfigToolTypeTest, IsDerivedFromDiagnosticTool) {
    EXPECT_TRUE((std::is_base_of_v<df::DiagnosticTool, df::IpConfigTool>));
}

TEST(IpConfigToolTypeTest, SupportsPolymorphicOwnership) {
    std::unique_ptr<df::DiagnosticTool> tool = std::make_unique<df::IpConfigTool>(true);
    ASSERT_NE(tool, nullptr);
    EXPECT_EQ(tool->getToolName(), "Ipconfig");
}

TEST(IpConfigToolParserTest, EnglishBasicOutputIsSuccessful) {
    TestableIpConfigTool tool;
    EXPECT_EQ(tool.parseResult(kEnglishBasic).getStatus(), "Successful");
}

TEST(IpConfigToolParserTest, EnglishDetailedOutputIsSuccessful) {
    TestableIpConfigTool tool(true);
    EXPECT_EQ(tool.parseResult(kEnglishDetailed).getStatus(), "Successful");
}

TEST(IpConfigToolParserTest, PolishBasicOutputIsSuccessful) {
    TestableIpConfigTool tool;
    EXPECT_EQ(tool.parseResult(kPolishBasic).getStatus(), "Successful");
}

TEST(IpConfigToolParserTest, UppercaseEnglishHeaderIsSuccessful) {
    TestableIpConfigTool tool;
    EXPECT_EQ(tool.parseResult("WINDOWS IP CONFIGURATION").getStatus(), "Successful");
}

TEST(IpConfigToolParserTest, MixedCaseEnglishHeaderIsSuccessful) {
    TestableIpConfigTool tool;
    EXPECT_EQ(tool.parseResult("WiNdOwS Ip CoNfIgUrAtIoN").getStatus(), "Successful");
}

TEST(IpConfigToolParserTest, HeaderInsideLargerOutputIsSuccessful) {
    TestableIpConfigTool tool;
    EXPECT_EQ(tool.parseResult("Some extra line\n" + kEnglishBasic + "End\n").getStatus(), "Successful");
}

TEST(IpConfigToolParserTest, HeaderWithCrLfIsSuccessful) {
    TestableIpConfigTool tool;
    EXPECT_EQ(tool.parseResult("Windows IP Configuration\r\n\r\nEthernet adapter:\r\n").getStatus(), "Successful");
}

TEST(IpConfigToolParserTest, EmptyOutputIsError) {
    TestableIpConfigTool tool;
    EXPECT_EQ(tool.parseResult("").getStatus(), "Error");
}

TEST(IpConfigToolParserTest, WhitespaceOnlyOutputIsError) {
    TestableIpConfigTool tool;
    EXPECT_EQ(tool.parseResult(" \t \n \r").getStatus(), "Error");
}

TEST(IpConfigToolParserTest, UnrelatedTextIsError) {
    TestableIpConfigTool tool;
    EXPECT_EQ(tool.parseResult("Completely unrelated output").getStatus(), "Error");
}

TEST(IpConfigToolParserTest, CommandNotRecognizedIsError) {
    TestableIpConfigTool tool;
    EXPECT_EQ(tool.parseResult("'ipconfig' is not recognized as an internal or external command").getStatus(), "Error");
}

TEST(IpConfigToolParserTest, AccessDeniedWithoutHeaderIsError) {
    TestableIpConfigTool tool;
    EXPECT_EQ(tool.parseResult("Access is denied.").getStatus(), "Error");
}

TEST(IpConfigToolParserTest, Ipv4AddressAloneIsNotSufficientForSuccess) {
    TestableIpConfigTool tool;
    EXPECT_EQ(tool.parseResult("IPv4 Address: 192.168.1.15").getStatus(), "Error");
}

TEST(IpConfigToolParserTest, InterfaceLabelAloneIsNotSufficientForSuccess) {
    TestableIpConfigTool tool;
    EXPECT_EQ(tool.parseResult("Ethernet adapter Ethernet:").getStatus(), "Error");
}

TEST(IpConfigToolParserTest, HeaderAloneIsAcceptedByCurrentParser) {
    TestableIpConfigTool tool;
    EXPECT_EQ(tool.parseResult("Windows IP Configuration").getStatus(), "Successful");
}

TEST(IpConfigToolParserTest, RawOutputIsPreservedExactly) {
    TestableIpConfigTool tool;
    const std::string raw = "WINDOWS IP CONFIGURATION\r\nIPv6: ::1\r\n";
    EXPECT_EQ(tool.parseResult(raw).getOutput(), raw);
}

TEST(IpConfigToolParserTest, EmptyRawOutputIsPreserved) {
    TestableIpConfigTool tool;
    EXPECT_EQ(tool.parseResult("").getOutput(), "");
}

TEST(IpConfigToolParserTest, ResultContainsToolName) {
    TestableIpConfigTool tool;
    EXPECT_EQ(tool.parseResult(kEnglishBasic).getToolName(), "Ipconfig");
}

TEST(IpConfigToolParserTest, ResultContainsPlaceholderTarget) {
    TestableIpConfigTool tool;
    EXPECT_EQ(tool.parseResult(kEnglishBasic).getTarget(), "Unknown");
}

TEST(IpConfigToolParserTest, ResultContainsPlaceholderTimestamp) {
    TestableIpConfigTool tool;
    EXPECT_EQ(tool.parseResult(kEnglishBasic).getTimestamp(), "Unknown");
}

TEST(IpConfigToolParserTest, SuccessfulResultIsSuccessful) {
    TestableIpConfigTool tool;
    EXPECT_TRUE(tool.parseResult(kEnglishBasic).isSuccessful());
}

TEST(IpConfigToolParserTest, ErrorResultIsNotSuccessful) {
    TestableIpConfigTool tool;
    EXPECT_FALSE(tool.parseResult("").isSuccessful());
}

TEST(IpConfigToolParserTest, DetailedInfoFlagDoesNotChangeParserStatus) {
    TestableIpConfigTool basic(false);
    TestableIpConfigTool detailed(true);
    EXPECT_EQ(basic.parseResult(kEnglishBasic).getStatus(),
              detailed.parseResult(kEnglishBasic).getStatus());
}

// Tests calling the actual Windows command are disabled by default:
// enable with --gtest_also_run_disabled_tests.
TEST(IpConfigToolIntegrationTest, ExecuteBasicIpconfig) {
    df::IpConfigTool tool(false);
    const df::DiagnosticResult result = tool.execute("ignored-target");
    EXPECT_EQ(result.getToolName(), "Ipconfig");
    EXPECT_EQ(result.getTarget(), "localhost");
    EXPECT_FALSE(result.getOutput().empty());
    EXPECT_FALSE(result.getTimestamp().empty());
    EXPECT_TRUE(result.isSuccessful()) << result.getOutput();
}

TEST(IpConfigToolIntegrationTest, ExecuteDetailedIpconfig) {
    df::IpConfigTool tool(true);
    const df::DiagnosticResult result = tool.execute("ignored-target");
    EXPECT_EQ(result.getToolName(), "Ipconfig");
    EXPECT_EQ(result.getTarget(), "localhost");
    EXPECT_FALSE(result.getOutput().empty());
    EXPECT_FALSE(result.getTimestamp().empty());
    EXPECT_TRUE(result.isSuccessful()) << result.getOutput();
}

TEST(IpConfigToolIntegrationTest, ExecuteIgnoresTarget) {
    df::IpConfigTool tool;
    const df::DiagnosticResult result = tool.execute("not-a-host;ignored");
    EXPECT_EQ(result.getTarget(), "localhost");
    EXPECT_TRUE(result.isSuccessful()) << result.getOutput();
}

} // namespace
