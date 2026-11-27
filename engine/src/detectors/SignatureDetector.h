#pragma once

#include <string>
#include <vector>

#include "Threat.h"
#include "httpEvent.h"

class SignatureDetector {
public:
    SignatureDetector();

    std::vector<Threat> detect(const httpRequestEvent& event);

private:
    struct Signature {
        std::string pattern;
        std::string type;
        std::string description;
        std::string level;
    };

    std::vector<Signature> signatures;
};