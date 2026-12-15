
#include "DetectionEngine.h"

DetectionEngine::DetectionEngine() = default;

std::vector<Threat> DetectionEngine::analyze(const httpRequestEvent& event) {
    
    std::vector<Threat> threats;

    
    auto signatureThreats = signatureDetector.detect(event);

    
    threats.insert(
        threats.end(),
        signatureThreats.begin(),
        signatureThreats.end()
    );

    return threats;
}




