// #include "USB.h"
// #include "USBCDC.h"
// #include <debug_compressed.h>

// USBCDC USBSerial;

// // Frame format:
// // [0xAA][0x55]            2 bytes  sync
// // [frameID_hi][lo]        2 bytes
// // [len_b3..b0]            4 bytes  image length
// // [ts_b3..b0]             4 bytes  millis() at send start  <-- PC echoes ONLY these 4 bytes back
// // [...image data...]      N bytes
// // [0xBB]                  1 byte   end marker

// static const uint8_t SYNC_A   = 0xAA;
// static const uint8_t SYNC_B   = 0x55;
// static const uint8_t END_MARK = 0xBB;
// static const size_t  CHUNK    = 512;

// static uint16_t frameNum = 0;

// void sendImageUSB(const uint8_t* data, size_t len) {
//     uint32_t sentAt = millis();

//     uint8_t hdr[12] = {
//         SYNC_A, SYNC_B,
//         (uint8_t)(frameNum >> 8),  (uint8_t)(frameNum & 0xFF),
//         (uint8_t)(len >> 24),      (uint8_t)(len >> 16),
//         (uint8_t)(len >>  8),      (uint8_t)(len & 0xFF),
//         (uint8_t)(sentAt >> 24),   (uint8_t)(sentAt >> 16),
//         (uint8_t)(sentAt >>  8),   (uint8_t)(sentAt & 0xFF)
//     };
//     USBSerial.write(hdr, sizeof(hdr));

//     size_t offset = 0;
//     while (offset < len) {
//         size_t n = min(CHUNK, len - offset);
//         USBSerial.write(data + offset, n);
//         offset += n;
//     }

//     USBSerial.write(&END_MARK, 1);
//     USBSerial.flush();

//     // --- Wait for PC to echo back the 4-byte timestamp ---
//     uint8_t echo[4];
//     int received = 0;
//     while (received < 4) {
//         int b = USBSerial.read();
//         if (b != -1)
//             echo[received++] = (uint8_t)b;
//     }

//     uint32_t rtt    = millis() - sentAt;
//     uint32_t oneWay = rtt / 2;

//     USBSerial.printf("[Frame %u] size: %u B | RTT: %lu ms | One-way: %lu ms\n",
//                      frameNum, len, rtt, oneWay);
//     USBSerial.flush();

//     frameNum++;
// }

// void setup() {
//     USB.begin();
//     USBSerial.begin(0);
//     delay(1500);
// }

// void loop() {
//     if (!USBSerial) {
//         delay(100);
//         return;
//     }

//     sendImageUSB(one_compressed, one_compressed_len);

//     // delay(33);
// }