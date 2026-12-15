
#pragma once

#include <optional>

#include "httpEvent.h"
#include "Incident.h"
#include "SignatureDetector.h"

class DetectionEngine {
public:

    DetectionEngine();

    std::optional<Incident> analyze(const httpRequestEvent& event);

private:

    SignatureDetector signatureDetector;
};
