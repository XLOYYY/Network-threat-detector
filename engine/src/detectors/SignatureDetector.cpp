
#include "SignatureDetector.h"


SignatureDetector::SignatureDetector() {
    signatures.push_back({
        "union select",
        "SQL Injection",
        "SQL injection pattern detected",
        "High"
    });

    signatures.push_back({
        "or 1=1",
        "SQL Injection",
        "SQL injection pattern detected",
        "High"
    });

    signatures.push_back({
        "<script",
        "XSS",
        "Script injection pattern detected",
        "High"
    });

    signatures.push_back({
        "javascript:",
        "XSS",
        "JavaScript URL pattern detected",
        "Medium"
    });
}



std::vector<Threat> SignatureDetector::detect(
    const httpRequestEvent& event) {

    std::vector<Threat> detectedThreats;

    
    std::string_view uri = event.getUri();
    std::string_view body = event.getBody();

    
    for (const auto& signature : signatures) {

        bool foundInUri = rabinKarp.search(
            uri, signature.pattern
        );

        bool foundInBody = rabinKarp.search(
            body, signature.pattern
        );

        if (foundInUri || foundInBody) {

            detectedThreats.emplace_back(
                signature.type,
                signature.description,
                signature.level
            );
        }
    }

    return detectedThreats;
}



