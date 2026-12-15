#pragma once

#include <optional>

#include "httpEvent.h"
#include "Incident.h"
#include "SignatureDetector.h"
#include "HashTable.h"

class DetectionEngine {
public:
    DetectionEngine();

    std::optional<Incident> analyze(const httpRequestEvent& event);

    const HashTable& getIPStatistics() const {
        return ipStatistics;
    }

private:
    SignatureDetector signatureDetector;
    HashTable ipStatistics;
};