// #include "USB.h"
// #include "USBCDC.h"
// #include <debug_compressed.h>

// USBCDC USBSerial;

// // ─── Frame format ────────────────────────────────────────────────────────────
// // [0xAA][0x55]                  2 bytes  sync header
// // [frameID_hi][frameID_lo]      2 bytes  frame counter
// // [len_b3..len_b0]              4 bytes  payload length (big-endian)
// // [ts_b3..ts_b0]                4 bytes  ESP32 millis() at send start
// // [...payload...]               N bytes  JPEG data
// // [0xBB]                        1 byte   end marker
// // ─────────────────────────────────────────────────────────────────────────────

// static const uint8_t SYNC_A   = 0xAA;
// static const uint8_t SYNC_B   = 0x55;
// static const uint8_t END_MARK = 0xBB;
// static const size_t  CHUNK    = 256;    // safe chunk size for CDC TX buffer (~512 B)

// static uint16_t frameNum = 0;

// void sendImageUSB(const uint8_t* data, size_t len) {
//     uint32_t ts = millis();             // timestamp right before we start pushing bytes

//     uint8_t hdr[12] = {
//         SYNC_A, SYNC_B,
//         (uint8_t)(frameNum >> 8),  (uint8_t)(frameNum & 0xFF),
//         (uint8_t)(len >> 24),      (uint8_t)(len >> 16),
//         (uint8_t)(len >>  8),      (uint8_t)(len & 0xFF),
//         (uint8_t)(ts  >> 24),      (uint8_t)(ts  >> 16),
//         (uint8_t)(ts  >>  8),      (uint8_t)(ts  & 0xFF)
//     };

//     USBSerial.write(hdr, sizeof(hdr));

//     // Chunked write — avoids overflowing the 512-byte CDC TX buffer
//     size_t offset = 0;
//     while (offset < len) {
//         size_t n = min(CHUNK, len - offset);
//         USBSerial.write(data + offset, n);
//         USBSerial.flush();              // block until chunk is handed to USB stack
//         offset += n;
//     }

//     USBSerial.write(&END_MARK, 1);
//     USBSerial.flush();

//     frameNum++;
// }

// void setup() {
//     USB.begin();
//     USBSerial.begin(0);                 // baud is irrelevant for USB CDC
//     delay(1500);                        // give host time to enumerate
// }

// void loop() {
//     if (!USBSerial) {                   // don't send if no PC is connected
//         delay(100);
//         return;
//     }

//     sendImageUSB(one_compressed, one_compressed_len);

//     delay(33);                          // ~30 fps cap — adjust as needed
// }