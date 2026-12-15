from src.database.connection import engine, Base
from src.database.models import Incident, IncidentThreat


def init_db():
    Base.metadata.create_all(bind=engine)
    print("Database tables created successfully!")


if __name__ == "__main__":
    init_db()