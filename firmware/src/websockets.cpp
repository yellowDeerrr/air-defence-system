// #include <Arduino.h>
// #include <WiFi.h>
// #include <WebSocketsClient.h>
// #include <debug_image.h>

// // WiFi credentials
// const char* ssid = "DESKTOP-SLCUC36 2972";
// const char* password = "Wf0072<5";

// const char* ws_host = "192.168.137.1";
// const uint16_t ws_port = 8080;

// // const char* ssid = "TP-Link_67C6";
// // const char* password = "tarik34379387";

// // // WebSocket server
// // const char* ws_host = "192.168.0.236";
// // const uint16_t ws_port = 8080;

// WebSocketsClient webSocket;
// unsigned long lastSendTime = 0;
// unsigned long lastConnectAttempt = 0;
// const unsigned long SEND_INTERVAL = 100;
// const unsigned long RECONNECT_INTERVAL = 3000;
// bool wasConnected = false;

// void webSocketEvent(WStype_t type, uint8_t * payload, size_t length) {
//     switch(type) {
//         case WStype_DISCONNECTED:
//             Serial.println("[WS] ✗ Disconnected");
//             wasConnected = false;
//             break;
            
//         case WStype_CONNECTED:
//             Serial.printf("[WS] ✓ CONNECTED to ws://%s:%d/\n", ws_host, ws_port);
//             wasConnected = true;
//             break;
            
//         case WStype_TEXT:
//             Serial.printf("[WS] ← %s\n", payload);
//             break;
            
//         case WStype_ERROR:
//             Serial.println("[WS] ✗ ERROR");
//             break;
            
//         default:
//             break;
//     }
// }

// void connectWebSocket() {
//     Serial.printf("[WS] Connecting to ws://%s:%d/\n", ws_host, ws_port);
    
//     webSocket.disconnect();
//     delay(100);
    
//     webSocket.begin(ws_host, ws_port, "/");
//     webSocket.onEvent(webSocketEvent);
//     webSocket.setReconnectInterval(5000);
    
//     lastConnectAttempt = millis();
// }

// void setup() {
//     Serial.begin(115200);
//     delay(1000);
    
//     Serial.println("\n========================================");
//     Serial.println("  ESP32-S3 Air Defence - WebSocket");
//     Serial.println("========================================\n");
    
//     Serial.printf("Debug image: %u bytes\n\n", debug_image_len);
    
//     // WiFi
//     Serial.printf("Connecting to: %s\n", ssid);
//     WiFi.mode(WIFI_STA);
//     WiFi.begin(ssid, password);
    
//     int attempts = 0;
//     while (WiFi.status() != WL_CONNECTED && attempts < 30) {
//         delay(500);
//         Serial.print(".");
//         attempts++;
//     }
//     Serial.println();
    
//     if (WiFi.status() != WL_CONNECTED) {
//         Serial.println("✗ WiFi FAILED!");
//         delay(5000);
//         ESP.restart();
//     }
    
//     Serial.println("✓ WiFi OK!");
//     Serial.print("IP: ");
//     Serial.println(WiFi.localIP());
//     Serial.println();
    
//     // WebSocket
//     connectWebSocket();
    
//     Serial.println("========================================\n");
// }

// void loop() {
//     webSocket.loop();
    
//     // Reconnect if needed
//     if (!webSocket.isConnected() && (millis() - lastConnectAttempt > RECONNECT_INTERVAL)) {
//         Serial.println(wasConnected ? "[WS] Lost, reconnecting..." : "[WS] Retrying...");
//         connectWebSocket();
//     }
    
//     // Send frames
//     unsigned long currentTime = millis();
//     if (currentTime - lastSendTime >= SEND_INTERVAL) {
//         if (webSocket.isConnected()) {
//             unsigned long sendStart = millis();
//             bool success = webSocket.sendBIN(debug_image, debug_image_len);
//             unsigned long sendTime = millis() - sendStart;
            
//             if (success) {
//                 Serial.printf("[%lu] → Sent %u bytes (took %lu ms)\n", 
//                               currentTime, debug_image_len, sendTime);
//             } else {
//                 Serial.println("[ERROR] Send failed!");
//             }
//         }
//         lastSendTime = currentTime;
//     }
// }

// #include <WiFi.h>
// #include <debug_image.h>

// const char* ssid = "DESKTOP-SLCUC36 2972";
// const char* password = "Wf0072<5";

// byte mine[] = {0xff, 0xd8, 0xff, 0xe0, 0x00, 0x10, 0x4a, 0x46, 0x49, 0x46, 0x00, 0x01, 0xff, 0xd9};
// int mineLength = 14;

// const IPAddress laptopIPAddr(192, 168, 137, 1);
// const int videoPort = 8080;

// WiFiUDP udp;

// // Frame counter
// uint16_t frameNum = 0;

// // // Function to send image in chunks with headers
// // void sendImageChunked(const uint8_t* imageData, size_t imageLen, uint16_t frameId) {
// //   const int chunkSize = 1400;          // UDP payload size including header
// //   const int headerSize = 4;             // bytes for header
// //   const int maxDataPerChunk = chunkSize - headerSize;

// //   int totalChunks = (imageLen + maxDataPerChunk - 1) / maxDataPerChunk;
// //   if (totalChunks > 255) {
// //     Serial.println("Error: too many chunks");
// //     return;
// //   }

// //   uint8_t packetBuffer[chunkSize];

// //   for (int chunkIdx = 0; chunkIdx < totalChunks; chunkIdx++) {
// //     int dataOffset = chunkIdx * maxDataPerChunk;
// //     int dataLen = (chunkIdx == totalChunks - 1) ? (imageLen - dataOffset) : maxDataPerChunk;

// //     // Build header
// //     packetBuffer[0] = (frameId >> 8) & 0xFF;  // high byte of frame number
// //     packetBuffer[1] = frameId & 0xFF;         // low byte
// //     packetBuffer[2] = (uint8_t)totalChunks;
// //     packetBuffer[3] = (uint8_t)chunkIdx;

// //     // Copy image data after header
// //     memcpy(packetBuffer + headerSize, imageData + dataOffset, dataLen);

// //     // Send packet
// //     udp.beginPacket(laptopIPAddr, videoPort);
// //     udp.write(packetBuffer, headerSize + dataLen);
// //     udp.endPacket();

// //     // Optional small delay between chunks to avoid flooding
// //     delay(20);
// //   }
// // }

// void setup() {
//   Serial.begin(115200);
//   WiFi.begin(ssid, password);
//   while (WiFi.status() != WL_CONNECTED) {
//     delay(500);
//     Serial.print(".");
//   }
//   Serial.println();
//   Serial.print("WiFi connected, IP: ");
//   Serial.println(WiFi.localIP());

//   // Optional: open local port (not strictly needed for sending)
//   udp.begin(videoPort);
// }

// void loop() {
//   // sendImageChunked(debug_image, debug_image_len, frameNum);
//   udp.beginPacket(laptopIPAddr, videoPort);
//   udp.write(mine, mineLength);
//   udp.endPacket();
//   Serial.println("Sent");
  
//   frameNum++;
//   delay(1000);  // 0.1s
// }