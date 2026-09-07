// #include <Arduino.h>
// #include <Adafruit_NeoPixel.h>
// #include <debug_compressed.h>

// #define RGB_PIN     48
// #define NUM_PIXELS  1

// Adafruit_NeoPixel pixel(NUM_PIXELS, RGB_PIN, NEO_GRB + NEO_KHZ800);

// // Frame format: [0xAA, 0x55, frameID_high, frameID_low, len_b3, len_b2, len_b1, len_b0, ...data...]
// void sendImageUART(const uint8_t* imageData, size_t imageLen, uint16_t frameId) {
//     // Serial.printf("[Frame %u] Sending %u bytes over UART\n", frameId, imageLen);

//     uint8_t header[8];
//     header[0] = 0xAA;                          // Sync byte 1
//     header[1] = 0x55;                          // Sync byte 2
//     header[2] = (frameId >> 8) & 0xFF;         // Frame ID high
//     header[3] = frameId & 0xFF;                // Frame ID low
//     header[4] = (imageLen >> 24) & 0xFF;       // Length byte 3
//     header[5] = (imageLen >> 16) & 0xFF;       // Length byte 2
//     header[6] = (imageLen >> 8)  & 0xFF;       // Length byte 1
//     header[7] = imageLen & 0xFF;               // Length byte 0

//     Serial.write(header, sizeof(header));
//     Serial.write(imageData, imageLen);
//     Serial.flush();

//     // Serial2.write(header, sizeof(header));
//     // Serial2.write(imageData, imageLen);
//     // Serial2.flush();

//     // Serial.printf("[Frame %u] ✓ Sent\n", frameId);
// }

// uint16_t frameNum = 0;
// byte screenNum = 1;
// const byte MAX_SCREENSHOTS = 5;

// void setup() {
//     // Serial.begin(115200);   // Debug
//     // Serial.begin(921600);   // Debug
//     Serial.begin(921600);   // Debug
//     // Serial2.begin(921600);  // Data TX — adjust pins/baud as needed
//     delay(1000);

//     pixel.begin();
//     pixel.setBrightness(2);
//     pixel.setPixelColor(0, 0xFFFF00);
//     pixel.show();

//     pinMode(0, INPUT_PULLUP);
//     while (digitalRead(0)) delay(10);

//     pixel.setPixelColor(0, 0x00FF00);
//     pixel.show();

//     // Serial.println("Ready to send frames over UART!");
// }

// void loop() {
//     unsigned long startTime = millis();

//     switch (screenNum) {
//         case 1: sendImageUART(one_compressed,   one_compressed_len,   frameNum); break;
//         case 2: sendImageUART(two_compressed,   two_compressed_len,   frameNum); break;
//         case 3: sendImageUART(three_compressed, three_compressed_len, frameNum); break;
//         case 4: sendImageUART(four_compressed,  four_compressed_len,  frameNum); break;
//         case 5: sendImageUART(five_compressed,  five_compressed_len,  frameNum); break;
//     }

//     // Serial.printf("Frame %u sent in %lu ms\n\n", frameNum, millis() - startTime);

//     screenNum++;
//     if (screenNum > MAX_SCREENSHOTS) screenNum = 1;

//     frameNum++;
//     // delay(20);
// }