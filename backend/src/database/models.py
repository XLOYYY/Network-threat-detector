
from sqlalchemy import (
    Column,
    BigInteger,
    Integer,
    String,
    Text,
    ForeignKey
)
from sqlalchemy.orm import relationship

from src.database.connection import Base


class Incident(Base):
    __tablename__ = "incidents"

    id = Column(BigInteger, primary_key=True, autoincrement=True)

    source_ip = Column(String(45), nullable=False)
    timestamp = Column(BigInteger, nullable=False)
    severity = Column(String(10), nullable=False)

    threats = relationship(
        "IncidentThreat",
        back_populates="incident",
        cascade="all, delete-orphan"
    )


class IncidentThreat(Base):
    __tablename__ = "incident_threats"

    id = Column(BigInteger, primary_key=True, autoincrement=True)

    incident_id = Column(
        BigInteger,
        ForeignKey("incidents.id", ondelete="CASCADE"),
        nullable=False
    )

    type = Column(String(100), nullable=False)
    description = Column(Text, nullable=False)
    level = Column(String(10), nullable=False)

    incident = relationship(
        "Incident",
        back_populates="threats"
    )
