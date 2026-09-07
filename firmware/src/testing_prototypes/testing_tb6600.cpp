// #include <Arduino.h>

// int PUL = 17; //define Pulse pin
// int DIR = 16; //define Direction pin
// int ENA = 15; //define Enable Pin

// void setup() {
//   pinMode (PUL, OUTPUT);
//   pinMode (DIR, OUTPUT);
//   pinMode (ENA, OUTPUT);
// }

// void loop() {
//   for (int i = 0; i < 200; i++) // Forward 5000 steps
//   {
//     digitalWrite(DIR, LOW);
//     digitalWrite(ENA, HIGH);
//     digitalWrite(PUL, HIGH);
//     delayMicroseconds(50000);
//     digitalWrite(PUL, LOW);
//     delayMicroseconds(50000);
//   }
//   for (int i = 0; i < 200; i++) // Backward 5000 steps
//   {
//     digitalWrite(DIR, HIGH);
//     digitalWrite(ENA, HIGH);
//     digitalWrite(PUL, HIGH);
//     delayMicroseconds(50000);
//     digitalWrite(PUL, LOW);
//     delayMicroseconds(50000);
//   }
// }