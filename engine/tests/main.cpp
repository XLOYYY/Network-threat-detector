
#include <iostream>
#include <string>

#include "DetectionEngine.h"
#include "httpEvent.h"

// Creates a test HTTP request

httpRequestEvent makeRequest(
    const std::string& uri,
    const std::string& body,
    uint64_t timestamp = 1000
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
        timestamp
    );
}


// Executes one test and checks the result


bool runTest(
    const std::string& testName,
    const httpRequestEvent& event,
    DetectionEngine& engine,
    size_t expectedThreats
) {
    auto incident = engine.analyze(event);

    size_t actualThreats = 0;
    bool passed = true;

    if (incident.has_value()) {
        actualThreats = incident->getThreats().size();

        // Проверка IP и timestamp
        passed = passed &&
            incident->getIp() == event.getAddr();

        passed = passed &&
            incident->getTimestamp() == event.getTime();

        // Проверка количества угроз
        passed = passed &&
            actualThreats == expectedThreats;

        // Проверка severity
        if (actualThreats > 0) {
            std::string expectedSeverity = "Low";

            for (const auto& threat : incident->getThreats()) {
                if (threat.getLevel() == "High") {
                    expectedSeverity = "High";
                    break;
                }

                if (threat.getLevel() == "Medium") {
                    expectedSeverity = "Medium";
                }
            }

            passed = passed &&
                incident->getSeverity() == expectedSeverity;
        }
    } else {
        // Если инцидента нет, ожидаем отсутствие угроз
        passed = expectedThreats == 0;
    }

    std::cout << "\nTest: " << testName << "\n";

    std::cout << "  Expected threats: " << expectedThreats << "\n";
    std::cout << "  Actual threats:   " << actualThreats << "\n";

    if (incident.has_value()) {
        std::cout << "  IP: " << incident->getIp() << "\n";
        std::cout << "  Timestamp: " << incident->getTimestamp() << "\n";
        std::cout << "  Severity: " << incident->getSeverity() << "\n";
    } else {
        std::cout << "  Incident: not created\n";
    }

    std::cout << "  RESULT: "
              << (passed ? "PASSED" : "FAILED")
              << "\n";

    return passed;
}



int main() {

    DetectionEngine engine;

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
        engine,
        0
    )) passedTests++;

    // Test 2: SQL Injection in URI
    if (runTest(
        "SQL Injection in URI",
        makeRequest("/login?id=UNION SELECT password", ""),
        engine,
        1
    )) passedTests++;

    // Test 3: SQL Injection in Body
    if (runTest(
        "SQL Injection in Body",
        makeRequest("/login", "username=admin OR 1=1"),
        engine,
        1
    )) passedTests++;

    // Test 4: XSS in Body
    if (runTest(
        "XSS script detection",
        makeRequest("/comment", "<script>alert(1)</script>"),
        engine,
        1
    )) passedTests++;

    // Test 5: JavaScript URL detection
    if (runTest(
        "JavaScript URL detection",
        makeRequest("/profile", "url=javascript:alert(1)"),
        engine,
        1
    )) passedTests++;

    // Test 6: Multiple threats in one request
    if (runTest(
        "Multiple threats detection",
        makeRequest(
            "/login?query=union select",
            "<script>alert(1)</script>"
        ),
        engine,
        2
    )) passedTests++;

    // Test 7: Case-insensitive detection
    if (runTest(
        "Case-insensitive detection",
        makeRequest("/search?query=UNION SELECT", ""),
        engine,
        1
    )) passedTests++;

    // Test 8: Empty request fields
    if (runTest(
        "Empty URI and Body",
        makeRequest("", ""),
        engine,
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
