// #include <Arduino.h>
// #include <WiFi.h>
// #include <WiFiUdp.h>
// #include <Adafruit_NeoPixel.h>
// #include <debug_compressed.h>

// #define RGB_PIN     48
// #define NUM_PIXELS  1

// Adafruit_NeoPixel pixel(NUM_PIXELS, RGB_PIN, NEO_GRB + NEO_KHZ800);

// const char* ssid = "DESKTOP-SLCUC36 2972";
// const char* password = "Wf0072<5";

// const IPAddress laptopIPAddr(192, 168, 137, 1);
// const int videoPort = 8080;

// WiFiUDP udp;
// uint16_t frameNum = 0;

// const int MAX_PACKET_SIZE = 1400;
// const int HEADER_SIZE = 4;
// const int MAX_DATA_PER_CHUNK = MAX_PACKET_SIZE - HEADER_SIZE;

// void sendImageChunked(const uint8_t* imageData, size_t imageLen, uint16_t frameId) {
//     // Calculate total chunks needed
//     int totalChunks = (imageLen + MAX_DATA_PER_CHUNK - 1) / MAX_DATA_PER_CHUNK;

//     // if (totalChunks > 255) {
//     //     Serial.println("[ERROR] Image too large! Max 255 chunks");
//     //     return;
//     // }

//     Serial.printf("[Frame %u] Sending %u bytes in %d chunks\n", frameId, imageLen, totalChunks);

//     uint8_t packetBuffer[MAX_PACKET_SIZE];

//     for (int chunkIdx = 0; chunkIdx < totalChunks; chunkIdx++) {
//         // Calculate data for this chunk
//         int dataOffset = chunkIdx * MAX_DATA_PER_CHUNK;
//         int dataLen = min((int)(imageLen - dataOffset), MAX_DATA_PER_CHUNK);

//         // Build header: [frameID_high, frameID_low, totalChunks, chunkIdx]
//         packetBuffer[0] = (frameId >> 8) & 0xFF;   // High byte of frame ID
//         packetBuffer[1] = frameId & 0xFF;          // Low byte of frame ID
//         packetBuffer[2] = (uint8_t)totalChunks;
//         packetBuffer[3] = (uint8_t)chunkIdx;

//         // Copy image data after header
//         memcpy(packetBuffer + HEADER_SIZE, imageData + dataOffset, dataLen);

//         udp.beginPacket(laptopIPAddr, videoPort);
//         udp.write(packetBuffer, HEADER_SIZE + dataLen);
//         int result = udp.endPacket();

//         if (result != 1) {
//             Serial.printf("[WARN] Chunk %d send failed\n", chunkIdx);
//         }

//         // Small delay to avoid overwhelming the network
//         delayMicroseconds(500);
//     }

//     Serial.printf("[Frame %u] ✓ Sent all chunks\n", frameId);
// }

// void setup() {
//     Serial.begin(115200);
//     delay(1000);

//     pixel.begin();
//     pixel.setBrightness(2);
//     pixel.setPixelColor(0, 0xFFFF00);
//     pixel.show();

//     pixel.clear();
//     pixel.show();

//     pixel.setBrightness(2);
//     pixel.setPixelColor(0, 0xFFFF00);
//     pixel.show();

//     pinMode(0, INPUT_PULLUP);

//     while (digitalRead(0))
//     {
//       delay(10);
//     }

//     pixel.setPixelColor(0, 0x00FF00);
//     pixel.show();

//     Serial.println("\n========================================");
//     Serial.println("  ESP32-S3 UDP Video Sender");
//     Serial.println("========================================\n");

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
//         Serial.println("✗ WiFi connection failed!");
//         delay(5000);
//         ESP.restart();
//     }

//     Serial.println("✓ WiFi connected!");
//     Serial.print("ESP32 IP: ");
//     Serial.println(WiFi.localIP());
//     Serial.println();

//     // Start UDP
//     udp.begin(videoPort);

//     Serial.println("Ready to send frames!");
//     Serial.println("========================================\n");
// }

// byte screenNum = 1;
// const byte MAX_SCREENSHOTS = 5;

// void loop() {
//   unsigned long sendTime = 0;
//   unsigned long startTime = 0;
//   switch (screenNum)
//   {
//   case 1:
//     startTime = millis();
//     sendImageChunked(one_compressed, one_compressed_len, frameNum);
//     sendTime = millis() - startTime;
//     break;
//   case 2:
//     startTime = millis();
//     sendImageChunked(two_compressed, two_compressed_len, frameNum);
//     sendTime = millis() - startTime;
//     break;
//   case 3:
//     startTime = millis();
//     sendImageChunked(three_compressed, three_compressed_len, frameNum);
//     sendTime = millis() - startTime;
//     break;

//   case 4:
//     startTime = millis();
//     sendImageChunked(four_compressed, four_compressed_len, frameNum);
//     sendTime = millis() - startTime;
//     break;

//   case 5:
//     startTime = millis();
//     sendImageChunked(five_compressed, five_compressed_len, frameNum);
//     sendTime = millis() - startTime;
//     break;
//   }
//   screenNum++;
//   if(screenNum > MAX_SCREENSHOTS)
//     screenNum = 0;

//   Serial.printf("Frame %u sent in %lu ms\n\n", frameNum, sendTime);

//   frameNum++;
//   delay(20);
// }