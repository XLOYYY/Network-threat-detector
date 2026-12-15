#pragma once

#include "Incident.h"

class IncidentSender {
public:
    bool send(const Incident& incident);
};