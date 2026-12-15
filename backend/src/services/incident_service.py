
from sqlalchemy.orm import Session

from src.database.models import Incident, IncidentThreat


def create_incident(
    db: Session,
    source_ip: str,
    timestamp: int,
    severity: str,
    threats: list[dict]
) -> Incident:

    try:
        # Создаём основной объект инцидента
        incident = Incident(
            source_ip=source_ip,
            timestamp=timestamp,
            severity=severity
        )

        db.add(incident)

        # Получаем ID инцидента до создания связанных угроз
        db.flush()

        # Добавляем угрозы
        for threat in threats:
            incident_threat = IncidentThreat(
                incident_id=incident.id,
                type=threat["type"],
                description=threat["description"],
                level=threat["level"]
            )

            db.add(incident_threat)

        # Сохраняем все изменения одной транзакцией
        db.commit()

        db.refresh(incident)

        return incident

    except Exception:
        db.rollback()
        raise
