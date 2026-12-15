
import json
import subprocess
from pathlib import Path

from fastapi import APIRouter, Depends, HTTPException
from pydantic import BaseModel, Field
from sqlalchemy.orm import Session, selectinload

from src.database.connection import SessionLocal
from src.database.models import Incident
from src.services.incident_service import create_incident

router = APIRouter(tags=["IDS"])

PROJECT_ROOT = Path(__file__).resolve().parents[3]
IDS_EXECUTABLE = PROJECT_ROOT / "build" / "ids_cli"


class HTTPEvent(BaseModel):
    ip: str = "192.168.1.100"
    method: str = "GET"
    uri: str = "/"
    host: str = "localhost"
    user_agent: str = "IDS-Dashboard"
    accept: str = "*/*"
    content_type: str = ""
    content_length: int = 0
    body: str = ""


def get_db():
    db = SessionLocal()
    try:
        yield db
    finally:
        db.close()


@router.post("/api/incidents/")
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
        raise HTTPException(status_code=422, detail="Invalid incident data")


@router.post("/api/analyze")
def analyze_event(event: HTTPEvent):
    if not IDS_EXECUTABLE.exists():
        raise HTTPException(
            status_code=500,
            detail="IDS executable not found. Build the C++ project first."
        )

    try:
        result = subprocess.run(
            [str(IDS_EXECUTABLE)],
            input=event.model_dump_json(),
            text=True,
            capture_output=True,
            timeout=10,
            cwd=str(PROJECT_ROOT)
        )

        output = result.stdout.strip()
        error = result.stderr.strip()

        if result.returncode not in (0, 2):
            raise HTTPException(
                status_code=500,
                detail=error or output or "IDS execution failed"
            )

        detected = "Threat detected!" in output

        return {
            "status": "threat" if detected else "safe",
            "ip": event.ip,
            "output": output,
            "error": error
        }

    except subprocess.TimeoutExpired:
        raise HTTPException(status_code=504, detail="IDS analysis timed out")


@router.get("/api/incidents/")
def get_incidents(db: Session = Depends(get_db)):
    incidents = (
        db.query(Incident)
        .options(selectinload(Incident.threats))
        .order_by(Incident.timestamp.desc())
        .limit(100)
        .all()
    )

    return [
        {
            "id": incident.id,
            "source_ip": incident.source_ip,
            "timestamp": incident.timestamp,
            "severity": incident.severity,
            "threats": [
                {
                    "type": threat.type,
                    "description": threat.description,
                    "level": threat.level
                }
                for threat in incident.threats
            ]
        }
        for incident in incidents
    ]
