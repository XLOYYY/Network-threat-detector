
#include "DetectionEngine.h"

DetectionEngine::DetectionEngine() = default;

std::optional<Incident> DetectionEngine::analyze(
    const httpRequestEvent& event
) {
    // 1. Обнаруживаем угрозы
    std::vector<Threat> threats = signatureDetector.detect(event);

    // 2. Если угроз нет, инцидент не создаём
    if (threats.empty()) {
        return std::nullopt;
    }


    // Update IP statistics after detecting a threat.
    ipStatistics.insertOrUpdateThreat(event.getAddr()); 

    // 3. Определяем общий уровень критичности
    std::string severity = "Low";

    for (const auto& threat : threats) {
        if (threat.getLevel() == "High") {
            severity = "High";
            break;
        }

        if (threat.getLevel() == "Medium" && severity != "High") {
            severity = "Medium";
        }
    }

    // 4. Создаём инцидент
    return Incident(
        event.getAddr(),
        event.getTime(),
        std::move(threats),
        severity
    );
}
