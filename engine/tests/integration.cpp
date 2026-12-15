#include <iostream>
#include <string>

#include "DetectionEngine.h"
#include "IncidentSender.h"
#include "httpEvent.h"

int main() {

    // 1. Create HTTP event with SQL Injection
    httpRequestEvent event(
        "192.168.1.105",
        "GET",
        "/login?id=UNION SELECT password",
        "example.com",
        "IDS-Integration-Test",
        "*/*",
        "application/x-www-form-urlencoded",
        0,
        "",
        1700000000
    );

    // 2. Initialize detection engine
    DetectionEngine engine;

    // 3. Analyze HTTP event
    auto incident = engine.analyze(event);

    if (!incident.has_value()) {
        std::cerr << "No threats detected. Integration test failed.\n";
        return 1;
    }

    std::cout << "Threat detected!\n";
    std::cout << "IP: " << incident->getIp() << "\n";
    std::cout << "Severity: " << incident->getSeverity() << "\n";
    std::cout << "Threats: " << incident->getThreats().size() << "\n";

    // 4. Send incident to FastAPI
    IncidentSender sender;

    bool sent = sender.send(*incident);

    if (!sent) {
        std::cerr << "Failed to send incident.\n";
        return 1;
    }

    std::cout << "\nIntegration test completed successfully!\n";

    return 0;
}