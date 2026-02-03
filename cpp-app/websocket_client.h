#ifndef WEBSOCKET_CLIENT_H
#define WEBSOCKET_CLIENT_H

#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <ws2tcpip.h>
#include <string>
#include <vector>

#pragma comment(lib, "ws2_32.lib")

class WebSocketClient {
private:
    std::string url;
    SOCKET sock;
    bool connected;

public:
    WebSocketClient(const std::string& serverUrl) : url(serverUrl), sock(INVALID_SOCKET), connected(false) {
        WSADATA wsaData;
        WSAStartup(MAKEWORD(2, 2), &wsaData);
    }

    ~WebSocketClient() {
        disconnect();
        WSACleanup();
    }

    bool connect() {
        // Parse URL
        std::string host = "localhost";
        int port = 8000;
        std::string path = "/ws/streamer";

        // Create socket
        sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (sock == INVALID_SOCKET) {
            return false;
        }

        // Connect
        sockaddr_in serverAddr;
        serverAddr.sin_family = AF_INET;
        serverAddr.sin_port = htons(port);
        inet_pton(AF_INET, host.c_str(), &serverAddr.sin_addr);

        if (::connect(sock, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
            closesocket(sock);
            return false;
        }

        // WebSocket handshake
        std::string handshake = 
            "GET " + path + " HTTP/1.1\r\n"
            "Host: " + host + ":" + std::to_string(port) + "\r\n"
            "Upgrade: websocket\r\n"
            "Connection: Upgrade\r\n"
            "Sec-WebSocket-Key: dGhlIHNhbXBsZSBub25jZQ==\r\n"
            "Sec-WebSocket-Version: 13\r\n"
            "\r\n";

        send(sock, handshake.c_str(), handshake.length(), 0);

        // Read response
        char buffer[1024];
        recv(sock, buffer, sizeof(buffer), 0);

        connected = true;
        return true;
    }

    void disconnect() {
        if (sock != INVALID_SOCKET) {
            closesocket(sock);
            sock = INVALID_SOCKET;
        }
        connected = false;
    }

    bool sendBinary(const std::vector<BYTE>& data) {
        if (!connected || data.empty()) return false;

        // WebSocket frame header for binary data
        std::vector<BYTE> frame;
        frame.push_back(0x82); // FIN + Binary frame

        size_t dataLen = data.size();
        if (dataLen < 126) {
            frame.push_back(static_cast<BYTE>(dataLen | 0x80)); // Mask bit set
        } else if (dataLen < 65536) {
            frame.push_back(126 | 0x80);
            frame.push_back((dataLen >> 8) & 0xFF);
            frame.push_back(dataLen & 0xFF);
        } else {
            frame.push_back(127 | 0x80);
            for (int i = 7; i >= 0; i--) {
                frame.push_back((dataLen >> (i * 8)) & 0xFF);
            }
        }

        // Masking key (required for client-to-server)
        BYTE maskKey[4] = {0x12, 0x34, 0x56, 0x78};
        frame.insert(frame.end(), maskKey, maskKey + 4);

        // Masked payload
        for (size_t i = 0; i < data.size(); i++) {
            frame.push_back(data[i] ^ maskKey[i % 4]);
        }

        int sent = send(sock, (char*)frame.data(), frame.size(), 0);
        return sent > 0;
    }

    bool sendText(const std::string& text) {
        std::vector<BYTE> data(text.begin(), text.end());
        return sendBinary(data);
    }
};

#endif // WEBSOCKET_CLIENT_H
