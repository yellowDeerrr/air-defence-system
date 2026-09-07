// #include "Adafruit_VL53L0X.h"
// #include <Wire.h>

// const int I2C_SDA_PIN = 42;
// const int I2C_SCL_PIN = 41;

// Adafruit_VL53L0X lox = Adafruit_VL53L0X();

// void setup() {
//   Serial.begin(115200);

//   // wait until serial port opens for native USB devices
//   while (! Serial) {
//     delay(1);
//   }

//   Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);

//   delay(1500);

//   Serial.println("Adafruit VL53L0X test.");
//   if (!lox.begin()) {
//     Serial.println(F("Failed to boot VL53L0X"));
//     while(1);
//   }
//   // power
//   Serial.println(F("VL53L0X API Continuous Ranging example\n\n"));

//   // start continuous ranging
//   lox.startRangeContinuous();
// }

// void loop() {
//   if (lox.isRangeComplete()) {
//     Serial.print("Distance in mm: ");
//     Serial.println(lox.readRange());
//   }
// }