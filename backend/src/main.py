
from fastapi import FastAPI

from src.api.incidents import router as incidents_router

app = FastAPI(
    title="Network Threat Detector API",
    description="API for receiving and storing detected security incidents",
    version="1.0.0"
)

app.include_router(incidents_router)


@app.get("/")
def root():
    return {"message": "Network Threat Detector API is running"}
