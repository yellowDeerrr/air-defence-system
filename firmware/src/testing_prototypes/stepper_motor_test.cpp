// #include <Arduino.h>

// #define STEP_PIN 6
// #define DIR_PIN 7

// int stepsPerRevolution = 400;  // 200 * 2
// int startDelay = 10000;
// int minDelay   = 4000;
// int accelSteps = 160;          // 80 * 2

// void setup() {
//   pinMode(STEP_PIN, OUTPUT);
//   pinMode(DIR_PIN, OUTPUT);
//   digitalWrite(STEP_PIN, LOW);
//   digitalWrite(DIR_PIN, LOW);
// }

// void stepMotor(int delayMicros) {
//   digitalWrite(STEP_PIN, HIGH);
//   delayMicroseconds(delayMicros);
//   digitalWrite(STEP_PIN, LOW);
//   delayMicroseconds(delayMicros);
// }

// void setDirection(bool forward) {
//   digitalWrite(DIR_PIN, forward ? HIGH : LOW);
//   delayMicroseconds(10);
// }

// void spinMotorRamp() {

//   // ACCELERATION
//   for (int i = 0; i < accelSteps; i++) {
//     int d = map(i, 0, accelSteps, startDelay, minDelay);
//     stepMotor(d);
//   }

//   // CONSTANT SPEED
//   int flatSteps = max(0, stepsPerRevolution - 2 * accelSteps);
//   for (int i = 0; i < flatSteps; i++) {
//     stepMotor(minDelay);
//   }

//   // DECELERATION
//   for (int i = accelSteps - 1; i >= 0; i--) {
//     int d = map(i, 0, accelSteps, startDelay, minDelay);
//     stepMotor(d);
//   }
// }

// void loop() {

//   setDirection(true);
//   spinMotorRamp();
//   delay(500);

//   setDirection(false);
//   spinMotorRamp();
//   delay(500);
// }

// // #include <Arduino.h>
// // #define STEP_PIN 6
// // #define DIR_PIN 7

// // int stepDelay = 10000; // smaller = faster
// // int stepsPerRevolution = 200;

// // void setup() {
// //   pinMode(STEP_PIN, OUTPUT);
// //   pinMode(DIR_PIN, OUTPUT);
// // }

// // void spinMotor() {
// //   unsigned long startTime = millis();

// //   for (int step = 0; step < stepsPerRevolution; step++) {
// //     digitalWrite(STEP_PIN, HIGH);
// //     delayMicroseconds(stepDelay);
// //     digitalWrite(STEP_PIN, LOW);
// //     delayMicroseconds(stepDelay);
// //   }
// // }
// // void loop() {

// //   digitalWrite(DIR_PIN, HIGH);
// //   spinMotor();   // rotate for 2 seconds

// //   delay(2000);

// //   digitalWrite(DIR_PIN, LOW);
// //   spinMotor();

// //   delay(2000);
// // }