
from src.database.connection import SessionLocal
from src.services.incident_service import create_incident

db = SessionLocal()

try:
    incident = create_incident(
        db=db,
        source_ip="192.168.1.100",
        timestamp=1000,
        severity="High",
        threats=[
            {
                "type": "SQL Injection",
                "description": "SQL injection pattern detected",
                "level": "High"
            },
            {
                "type": "XSS",
                "description": "Cross-site scripting detected",
                "level": "High"
            }
        ]
    )

    print(f"Incident saved! ID: {incident.id}")
    print(f"Source IP: {incident.source_ip}")
    print(f"Severity: {incident.severity}")
    print(f"Threats: {len(incident.threats)}")

finally:
    db.close()
