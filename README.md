# WebRTC Screen Streaming Application

A minimal WebRTC-based screen streaming application with Python backend and C++ client.

## 🏗️ Architecture

- **Backend**: FastAPI (Python) - WebSocket signaling server
- **Frontend**: Single HTML file with WebRTC
- **Streamer**: C++ client for screen capture

## 📁 Project Structure

```
hackiing/
├── backend/              # Python FastAPI signaling server
│   ├── main.py          # FastAPI app with WebSocket endpoints
│   ├── requirements.txt # Python dependencies
│   └── vercel.json      # Vercel deployment config
├── frontend/            # Browser viewer
│   └── index.html       # Single-file WebRTC viewer
└── cpp-streamer/        # C++ screen capture client
    ├── main.cpp         # Screen capture & streaming
    ├── websocket_client.h # WebSocket implementation
    └── CMakeLists.txt   # Build configuration
```

## 🚀 Quick Start

### 1. Backend (Python)

```powershell
cd backend
pip install -r requirements.txt
uvicorn main:app --host 0.0.0.0 --port 8000 --reload
```

### 2. Frontend (Browser)

Simply open `frontend/index.html` in your browser or serve it:

```powershell
cd frontend
python -m http.server 3000
```

Then visit: http://localhost:3000

### 3. C++ Streamer (Windows)

```powershell
cd cpp-streamer
mkdir build
cd build
cmake ..
cmake --build . --config Release
.\Release\streamer.exe ws://localhost:8000
```

## 🌐 Vercel Deployment

### Deploy Backend

```powershell
cd backend
vercel deploy
```

### Deploy Frontend

```powershell
cd frontend
vercel deploy
```

After deployment, update the server URL in the frontend to point to your Vercel backend URL (wss://your-backend.vercel.app).

## 📝 Usage

1. **Start the backend** signaling server
2. **Open the frontend** in a browser
3. **Run the C++ streamer** on the machine you want to stream from
4. **Connect** in the browser by clicking "Connect"
5. The screen stream should appear in the browser

## 🔧 Configuration

### Backend
- Edit `backend/main.py` to modify WebSocket endpoints
- CORS is configured to allow all origins (change for production)

### Frontend
- Default server URL: `ws://localhost:8000`
- Change in the input field or modify `frontend/index.html`

### C++ Streamer
- Default quality: 75 (JPEG compression)
- Default FPS: ~30
- Pass server URL as argument: `streamer.exe ws://your-server:8000`

## 🛠️ Technologies

- **Python**: FastAPI, Uvicorn, WebSockets
- **JavaScript**: WebRTC API, WebSocket API
- **C++**: GDI+, Winsock2, CMake

## 📦 Dependencies

### Python
- fastapi
- uvicorn[standard]
- websockets

### C++
- Windows SDK (GDI+)
- Winsock2
- CMake 3.10+

## 🔒 Security Notes

For production deployment:
1. Use WSS (WebSocket Secure) instead of WS
2. Implement authentication
3. Restrict CORS origins
4. Add rate limiting
5. Use TURN servers for NAT traversal

## 📄 License

MIT License
