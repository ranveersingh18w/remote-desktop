# WebRTC Screen Streaming - Vercel Fullstack App

A fullstack WebRTC application for screen streaming with Python FastAPI backend and HTML/JavaScript frontend.

## 📋 What's Included

- **Backend**: FastAPI WebSocket signaling server (`main.py`)
- **Frontend**: Single-page WebRTC viewer (`index.html`)
- **Deployment**: Vercel configuration (`vercel.json`)

## 🚀 Deploy to Vercel

### Quick Deploy

1. Install Vercel CLI:
```bash
npm install -g vercel
```

2. Login to Vercel:
```bash
vercel login
```

3. Deploy:
```bash
cd vercel-app
vercel
```

Follow the prompts:
- **Set up and deploy?** → Yes
- **Which scope?** → Your account
- **Link to existing project?** → No
- **Project name?** → screen-streaming (or your choice)
- **Directory?** → ./
- **Override settings?** → No

### Production Deploy

```bash
vercel --prod
```

After deployment, you'll get a URL like: `https://your-app.vercel.app`

## 🏃 Local Development

### Backend Only

```bash
# Install dependencies
pip install -r requirements.txt

# Run server
uvicorn main:app --host 0.0.0.0 --port 8000 --reload
```

Server will be available at: `http://localhost:8000`

### Frontend Only

Simply open `index.html` in your browser, or serve it:

```bash
python -m http.server 3000
```

Then visit: `http://localhost:3000`

## 📁 File Structure

```
vercel-app/
├── main.py              # FastAPI signaling server
├── index.html           # WebRTC viewer frontend
├── requirements.txt     # Python dependencies
├── vercel.json         # Vercel deployment config
└── README.md           # This file
```

## 🔌 API Endpoints

### HTTP Endpoints

- `GET /` - Server status
- `GET /api/health` - Health check with connection stats

### WebSocket Endpoints

- `WS /ws/streamer` - For C++ streaming clients
- `WS /ws/viewer` - For browser viewers

## 🌐 Using the Deployed App

### 1. After Deployment

Note your Vercel URL: `https://your-app.vercel.app`

### 2. Open the Viewer

Visit: `https://your-app.vercel.app/index.html`

Or just: `https://your-app.vercel.app` (if you set index.html as default)

### 3. Connect the C++ Streamer

```powershell
.\streamer.exe wss://your-app.vercel.app
```

**Important:** Use `wss://` (not `ws://`) for Vercel deployments!

### 4. View the Stream

In the browser:
1. Enter server URL: `wss://your-app.vercel.app`
2. Click "Connect"
3. Wait for the stream to appear

## ⚙️ Configuration

### Update CORS (for production)

Edit `main.py`:

```python
app.add_middleware(
    CORSMiddleware,
    allow_origins=["https://your-domain.com"],  # Restrict origins
    allow_credentials=True,
    allow_methods=["*"],
    allow_headers=["*"],
)
```

### Environment Variables (Vercel)

In Vercel dashboard, you can add environment variables:
- Go to Project Settings → Environment Variables
- Add any configuration you need

## 🔧 How It Works

### Signaling Flow

1. **C++ Streamer** connects to `/ws/streamer`
2. **Browser Viewer** connects to `/ws/viewer`
3. **Server** forwards WebRTC signaling messages between them
4. **Direct P2P** connection established via WebRTC
5. **Stream** flows directly between streamer and viewer

### WebRTC Process

1. Viewer requests offer from streamer
2. Streamer creates offer and sends via server
3. Viewer receives offer, creates answer
4. ICE candidates exchanged for NAT traversal
5. Direct media connection established

## 🐛 Troubleshooting

### Deployment fails

- Check `vercel.json` syntax
- Ensure `requirements.txt` has correct versions
- Check Vercel build logs

### WebSocket connection fails

- Verify you're using `wss://` (not `ws://`)
- Check CORS settings
- Ensure Vercel deployment is complete

### Stream not appearing

- Check browser console for errors
- Verify C++ streamer is connected
- Check ICE connection state in stats
- May need TURN server for some networks

## 📊 Monitoring

### Check Server Status

Visit: `https://your-app.vercel.app/api/health`

Response:
```json
{
  "status": "healthy",
  "streamers": 1,
  "viewers": 2
}
```

### Browser Console

Open DevTools (F12) to see:
- WebSocket connection status
- WebRTC connection states
- ICE candidates
- Error messages

## 🔒 Security Recommendations

For production use:

1. **Authentication**: Add user authentication
2. **CORS**: Restrict allowed origins
3. **Rate Limiting**: Prevent abuse
4. **TURN Server**: For reliable NAT traversal
5. **Encryption**: Already handled by WSS/HTTPS
6. **Token-based**: Implement session tokens

## 📈 Scaling

Vercel serverless functions have limits:
- **Duration**: 10s for Hobby, 60s for Pro
- **Connections**: Limited concurrent WebSockets

For production:
- Consider dedicated WebSocket server
- Use Redis for connection state
- Implement connection pooling
- Add load balancing

## 🆘 Support

### Vercel Issues
- Check: https://vercel.com/docs
- Status: https://vercel-status.com

### WebRTC Issues
- Check ICE connection state
- Test with STUN servers
- May need TURN server for restrictive networks

## 📄 License

MIT License
