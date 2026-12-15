
from pathlib import Path

from fastapi import FastAPI
from fastapi.staticfiles import StaticFiles
from fastapi.responses import FileResponse

from src.api.incidents import router as incidents_router

app = FastAPI(
    title="Network Threat Detector API",
    description="API for receiving and analyzing HTTP security events",
    version="1.0.0"
)

app.include_router(incidents_router)

PROJECT_ROOT = Path(__file__).resolve().parents[2]
FRONTEND_DIR = PROJECT_ROOT / "frontend"

app.mount(
    "/static",
    StaticFiles(directory=FRONTEND_DIR),
    name="static"
)


@app.get("/")
def dashboard():
    return FileResponse(FRONTEND_DIR / "index.html")
