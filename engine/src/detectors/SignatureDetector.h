#pragma once

#include <string>
#include <vector>
#include <string_view>

#include "Threat.h"
#include "httpEvent.h"
#include "RabinKarp.h"

class SignatureDetector {
public:
    SignatureDetector();

    std::vector<Threat> detect(const httpRequestEvent& event);





private:

    RabinKarp rabinKarp;

    struct Signature {
        std::string pattern;
        std::string type;
        std::string description;
        std::string level;
    };

    std::vector<Signature> signatures;
};