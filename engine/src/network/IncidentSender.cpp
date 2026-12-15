#include "IncidentSender.h"

#include <curl/curl.h>
#include <nlohmann/json.hpp>

#include <iostream>

using json = nlohmann::json;

bool IncidentSender::send(const Incident& incident) {

    // 1. Convert Incident to JSON
    json data;

    data["source_ip"] = incident.getIp();
    data["timestamp"] = incident.getTimestamp();
    data["severity"] = incident.getSeverity();

    data["threats"] = json::array();

    for (const auto& threat : incident.getThreats()) {
        data["threats"].push_back({
            {"type", threat.getType()},
            {"description", threat.getDescription()},
            {"level", threat.getLevel()}
        });
    }

    std::string jsonData = data.dump();

    // 2. Initialize libcurl
    static const CURLcode initResult =
        curl_global_init(CURL_GLOBAL_DEFAULT);

    if (initResult != CURLE_OK) {
        std::cerr << "Failed to initialize libcurl\n";
        return false;
    }

    CURL* curl = curl_easy_init();

    if (!curl) {
        std::cerr << "Failed to create CURL handle\n";
        return false;
    }

    // 3. Set HTTP headers
    struct curl_slist* headers = nullptr;

    headers = curl_slist_append(
        headers,
        "Content-Type: application/json"
    );

    // 4. Configure HTTP POST
    curl_easy_setopt(
        curl,
        CURLOPT_URL,
        "http://127.0.0.1:8000/api/incidents/"
    );

    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_POST, 1L);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, jsonData.c_str());
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 5L);

    // 5. Send request
    CURLcode result = curl_easy_perform(curl);

    long responseCode = 0;

    if (result == CURLE_OK) {
        curl_easy_getinfo(
            curl,
            CURLINFO_RESPONSE_CODE,
            &responseCode
        );
    } else {
        std::cerr << "HTTP request failed: "
                  << curl_easy_strerror(result) << "\n";
    }

    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);

    if (result == CURLE_OK && responseCode >= 200 && responseCode < 300) {
        std::cout << "Incident successfully sent. HTTP "
                  << responseCode << "\n";
        return true;
    }

    std::cerr << "Server returned HTTP "
              << responseCode << "\n";

    return false;
}