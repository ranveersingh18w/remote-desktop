from fastapi import FastAPI, WebSocket, WebSocketDisconnect
from fastapi.middleware.cors import CORSMiddleware
from fastapi.responses import JSONResponse
import json
import logging

logging.basicConfig(level=logging.INFO)
logger = logging.getLogger(__name__)

app = FastAPI()

# CORS middleware for Vercel deployment
app.add_middleware(
    CORSMiddleware,
    allow_origins=["*"],
    allow_credentials=True,
    allow_methods=["*"],
    allow_headers=["*"],
)

# Store active connections
connections = {
    "streamers": [],  # C++ clients streaming
    "viewers": []     # Browser viewers
}

@app.get("/")
async def root():
    return {"status": "WebRTC Signaling Server Running"}

@app.get("/api/health")
async def health():
    return {
        "status": "healthy",
        "streamers": len(connections["streamers"]),
        "viewers": len(connections["viewers"])
    }

@app.websocket("/ws/streamer")
async def streamer_endpoint(websocket: WebSocket):
    await websocket.accept()
    connections["streamers"].append(websocket)
    logger.info(f"Streamer connected. Total: {len(connections['streamers'])}")
    
    try:
        while True:
            data = await websocket.receive_text()
            message = json.loads(data)
            
            # Forward to all viewers
            for viewer in connections["viewers"]:
                try:
                    await viewer.send_text(json.dumps({
                        "type": "streamer_message",
                        "data": message
                    }))
                except:
                    pass
                    
    except WebSocketDisconnect:
        connections["streamers"].remove(websocket)
        logger.info(f"Streamer disconnected. Total: {len(connections['streamers'])}")

@app.websocket("/ws/viewer")
async def viewer_endpoint(websocket: WebSocket):
    await websocket.accept()
    connections["viewers"].append(websocket)
    logger.info(f"Viewer connected. Total: {len(connections['viewers'])}")
    
    try:
        while True:
            data = await websocket.receive_text()
            message = json.loads(data)
            
            # Forward to all streamers
            for streamer in connections["streamers"]:
                try:
                    await streamer.send_text(json.dumps({
                        "type": "viewer_message",
                        "data": message
                    }))
                except:
                    pass
                    
    except WebSocketDisconnect:
        connections["viewers"].remove(websocket)
        logger.info(f"Viewer disconnected. Total: {len(connections['viewers'])}")
