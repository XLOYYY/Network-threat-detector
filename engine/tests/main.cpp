
#include <iostream>
#include <string>

#include "SignatureDetector.h"
#include "httpEvent.h"

// Creates a test HTTP request
httpRequestEvent makeRequest(
    const std::string& uri,
    const std::string& body
) {
    return httpRequestEvent(
        "192.168.1.100",
        "GET",
        uri,
        "example.com",
        "IDS-Test-Agent",
        "*/*",
        "application/x-www-form-urlencoded",
        body.size(),
        body,
        0
    );
}

// Executes one test and checks the result
bool runTest(
    const std::string& testName,
    const httpRequestEvent& event,
    SignatureDetector& detector,
    size_t expectedThreats
) {
    std::vector<Threat> threats = detector.detect(event);

    bool passed = threats.size() == expectedThreats;

    std::cout << "\nTest: " << testName << "\n";

    for (const auto& threat : threats) {
        std::cout << "  Detected: "
                  << threat.getType()
                  << " | Level: "
                  << threat.getLevel()
                  << "\n";
    }

    std::cout << "  Expected threats: " << expectedThreats << "\n";
    std::cout << "  Actual threats:   " << threats.size() << "\n";

    if (passed) {
        std::cout << "  Result: PASSED\n";
    } else {
        std::cout << "  Result: FAILED\n";
    }

    return passed;
}

int main() {

    SignatureDetector detector;

    int passedTests = 0;
    const int totalTests = 8;

    std::cout << "====================================\n";
    std::cout << "     NETWORK THREAT DETECTOR\n";
    std::cout << "          TEST SUITE\n";
    std::cout << "====================================\n";

    // Test 1: Normal HTTP request
    if (runTest(
        "Normal HTTP request",
        makeRequest("/movies", ""),
        detector,
        0
    )) passedTests++;

    // Test 2: SQL Injection in URI
    if (runTest(
        "SQL Injection in URI",
        makeRequest("/login?id=UNION SELECT password", ""),
        detector,
        1
    )) passedTests++;

    // Test 3: SQL Injection in Body
    if (runTest(
        "SQL Injection in Body",
        makeRequest("/login", "username=admin OR 1=1"),
        detector,
        1
    )) passedTests++;

    // Test 4: XSS in Body
    if (runTest(
        "XSS script detection",
        makeRequest("/comment", "<script>alert(1)</script>"),
        detector,
        1
    )) passedTests++;

    // Test 5: JavaScript URL detection
    if (runTest(
        "JavaScript URL detection",
        makeRequest("/profile", "url=javascript:alert(1)"),
        detector,
        1
    )) passedTests++;

    // Test 6: Multiple threats in one request
    if (runTest(
        "Multiple threats detection",
        makeRequest(
            "/login?query=union select",
            "<script>alert(1)</script>"
        ),
        detector,
        2
    )) passedTests++;

    // Test 7: Case-insensitive detection
    if (runTest(
        "Case-insensitive detection",
        makeRequest("/search?query=UNION SELECT", ""),
        detector,
        1
    )) passedTests++;

    // Test 8: Empty request fields
    if (runTest(
        "Empty URI and Body",
        makeRequest("", ""),
        detector,
        0
    )) passedTests++;

    // Final test report
    std::cout << "\n====================================\n";
    std::cout << "           TEST SUMMARY\n";
    std::cout << "====================================\n";

    std::cout << "Passed: " << passedTests << "/" << totalTests << "\n";
    std::cout << "Failed: " << totalTests - passedTests << "\n";

    if (passedTests == totalTests) {
        std::cout << "\nAll tests passed successfully!\n";
    } else {
        std::cout << "\nSome tests failed. Check the implementation.\n";
    }

    return passedTests == totalTests ? 0 : 1;
}
