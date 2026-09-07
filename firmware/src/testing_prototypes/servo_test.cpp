// #include <Arduino.h>
// #include <ESP32Servo.h>

// // ─── CONFIG ────────────────────────────────────────────────────────────────
// #define SERVO_PIN        14

// // How many milliseconds does the servo take to rotate 1 degree?
// // Calibrate this first! Start with ~5.5ms for a typical continuous servo.
// // Example: if TIME_PER_DEGREE = 5.5, then 90° takes ~495ms
// #define TIME_PER_DEGREE  2.95f   // ms per degree (CALIBRATE THIS)

// #define SPEED_STOP   90
// #define SPEED_LEFT   0          // Adjust closer to 90 (e.g. 70) to slow down
// #define SPEED_RIGHT  180        // Adjust closer to 90 (e.g. 110) to slow down
// // ───────────────────────────────────────────────────────────────────────────

// Servo servo;
// float currentDegrees = 90.0f;   // Assume servo starts at the midpoint (90°)

// void moveToTarget(float targetDegrees) {
//   // Clamp target to valid range
//   targetDegrees = constrain(targetDegrees, 0.0f, 180.0f);

//   float delta = targetDegrees - currentDegrees;

//   if (abs(delta) < 0.5f) {
//     Serial.println(">> Already at target position. No movement needed.");
//     return;
//   }

//   int moveDuration = (int)(abs(delta) * TIME_PER_DEGREE);

//   Serial.print(">> Current: ");
//   Serial.print(currentDegrees, 1);
//   Serial.print("°  |  Target: ");
//   Serial.print(targetDegrees, 1);
//   Serial.print("°  |  Delta: ");
//   Serial.print(delta, 1);
//   Serial.print("°  |  Duration: ");
//   Serial.print(moveDuration);
//   Serial.println("ms");

//   if (delta > 0) {
//     Serial.println(">> Direction: RIGHT");
//     servo.write(SPEED_RIGHT);
//   } else {
//     Serial.println(">> Direction: LEFT");
//     servo.write(SPEED_LEFT);
//   }

//   delay(moveDuration);
//   servo.write(SPEED_STOP);

//   // Update tracked position
//   currentDegrees = targetDegrees;
//   Serial.print(">> Reached: ");
//   Serial.print(currentDegrees, 1);
//   Serial.println("°. Waiting for next command...");
// }

// void setup() {
//   Serial.begin(115200);

//   servo.attach(SERVO_PIN);
//   servo.write(SPEED_STOP);   // Make sure it's stopped on boot
//   delay(500);

//   Serial.println("=== Continuous Servo Position Tracker ===");
//   Serial.println("Send a value from 0.0 to 1.0");
//   Serial.println("  0.0  → 0°  (full left)");
//   Serial.println("  0.5  → 90° (center)");
//   Serial.println("  1.0  → 180° (full right)");
//   Serial.println("Assumed starting position: 90°");
// }

// void loop() {
//   if (Serial.available() > 0) {
//     String input = Serial.readStringUntil('\n');
//     input.trim();

//     // Validate and parse float
//     bool isValid = true;
//     for (int i = 0; i < input.length(); i++) {
//       char c = input.charAt(i);
//       if (!isDigit(c) && c != '.' && c != '-') {
//         isValid = false;
//         break;
//       }
//     }

//     if (!isValid || input.length() == 0) {
//       Serial.println("!! Invalid input. Send a float between 0.0 and 1.0");
//       return;
//     }

//     float inputVal = input.toFloat();

//     if (inputVal < 0.0f || inputVal > 1.0f) {
//       Serial.println("!! Out of range. Value must be between 0.0 and 1.0");
//       return;
//     }

//     // Map 0.0→1.0 to 0°→180°
//     float targetDegrees = inputVal * 180.0f;
//     moveToTarget(targetDegrees);
//   }
// }