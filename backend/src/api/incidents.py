
from fastapi import APIRouter, Depends, HTTPException
from sqlalchemy.orm import Session

from src.database.connection import SessionLocal
from src.services.incident_service import create_incident

router = APIRouter(prefix="/api/incidents", tags=["Incidents"])


def get_db():
    db = SessionLocal()
    try:
        yield db
    finally:
        db.close()


@router.post("/")
def receive_incident(data: dict, db: Session = Depends(get_db)):
    try:
        incident = create_incident(
            db=db,
            source_ip=data["source_ip"],
            timestamp=data["timestamp"],
            severity=data["severity"],
            threats=data["threats"]
        )

        return {
            "message": "Incident saved successfully",
            "incident_id": incident.id,
            "source_ip": incident.source_ip,
            "severity": incident.severity,
            "threats_count": len(incident.threats)
        }

    except (KeyError, TypeError):
        raise HTTPException(
            status_code=422,
            detail="Invalid incident data"
        )
