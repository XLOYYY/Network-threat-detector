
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

