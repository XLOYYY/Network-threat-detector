#pragma once

#include <vector>

#include "httpEvent.h"
#include "Threat.h"
#include "SignatureDetector.h"


class DetectionEngine {
public:

    DetectionEngine();

    std::vector<Threat> analyze( const httpRequestEvent& event);

private:

    SignatureDetector signatureDetector;


};