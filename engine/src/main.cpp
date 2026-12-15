
#include <iostream>
#include <string>
#include <ctime>
#include <nlohmann/json.hpp>

#include "httpEvent.h"
#include "DetectionEngine.h"
#include "IncidentSender.h"

using json = nlohmann::json;

int main() {
    try {
        // Read HTTP event from stdin
        std::string input(
            (std::istreambuf_iterator<char>(std::cin)),
            std::istreambuf_iterator<char>()
        );

        if (input.empty()) {
            std::cerr << "No input received\n";
            return 1;
        }

        json data = json::parse(input);

        httpRequestEvent event(
            data.value("ip", std::string("127.0.0.1")),
            data.value("method", std::string("GET")),
            data.value("uri", std::string("/")),
            data.value("host", std::string("localhost")),
            data.value("user_agent", std::string("IDS-Middleware")),
            data.value("accept", std::string("*/*")),
            data.value("content_type", std::string("")),
            data.value("content_length", size_t(0)),
            data.value("body", std::string("")),
            data.value("timestamp",
                       static_cast<uint64_t>(std::time(nullptr)))
        );

        DetectionEngine engine;
        auto incident = engine.analyze(event);

        if (!incident.has_value()) {
            std::cout << "No threats detected\n";
            return 0;
        }

        std::cout << "Threat detected!\n";
        std::cout << "IP: " << incident->getIp() << '\n';
        std::cout << "Severity: " << incident->getSeverity() << '\n';

        IncidentSender sender;

        if (!sender.send(*incident)) {
            std::cerr << "Failed to send incident\n";
            return 2;
        }

        return 0;

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
}
