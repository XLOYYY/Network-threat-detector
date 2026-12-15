#pragma once

#include <vector>
#include <string>
#include <cstdint>
#include <utility>

#include "Threat.h"


class Incident {
public:

    Incident(std::string ip, uint64_t time, std::vector<Threat> threatsList, std::string level)
    : ip_addr(std::move(ip)), timestamp(time), threats(std::move(threatsList)), severity(std::move(level))
    {}

    
     const std::string& getIp() const {
        return ip_addr;
    }

    uint64_t getTimestamp() const {
        return timestamp;
    }

    const std::vector<Threat>& getThreats() const {
        return threats;
    }

    const std::string& getSeverity() const {
        return severity;
    }

private:

    std::string ip_addr;
    uint64_t timestamp;
    std::vector<Threat> threats;
    std::string severity;


};

