#pragma once

#include <string>
#include <vector>
#include <string_view>
#include "Threat.h"
#include "httpEvent.h"

class SignatureDetector {
public:
    SignatureDetector();

    std::vector<Threat> detect(const httpRequestEvent& event);

    std::vector<Threat> detect(const httpRequestEvent& event) {

    }




private:

    bool containsPattern(
        std::string_view text,
        std::string_view pattern

    ) const;


    struct Signature {
        std::string pattern;
        std::string type;
        std::string description;
        std::string level;
    };

    std::vector<Signature> signatures;
};