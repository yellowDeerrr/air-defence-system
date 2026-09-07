#include <AccelStepper.h>

#define DIR_PIN              2
#define STEP_PIN             3
#define MOTOR_INTERFACE_TYPE 1
#define STEPS_PER_REV        800

// Tunable: how many steps to move for a full-screen error (error = 1.0)
// Start with 100, increase if too sluggish, decrease if overshooting
#define GAIN 66

#define MAX_SPEED    2000
#define ACCELERATION 5000
// #define ACCELERATION 600

const long LIMIT_MIN = 0;
const long LIMIT_MAX = (long)(180.0f * (STEPS_PER_REV / 360.0f));
const long HOME      = (long)(90.0f  * (STEPS_PER_REV / 360.0f));

AccelStepper stepper(MOTOR_INTERFACE_TYPE, STEP_PIN, DIR_PIN);
String inputBuffer = "";

void setup() {
  Serial.begin(115200);
  stepper.setMaxSpeed(MAX_SPEED);
  stepper.setAcceleration(ACCELERATION);
  stepper.setCurrentPosition(HOME);
  stepper.setMinPulseWidth(5);
}

void loop() {
  while (Serial.available()) {
    char c = (char)Serial.read();
    if (c == '\n') {
      float error = inputBuffer.toFloat();
      inputBuffer = "";

      // ignore new commands if motor still has significant movement left
      if (abs(stepper.distanceToGo()) > 0) {
        // still moving, skip this correction
      } else {
        long correction = (long)(error * GAIN);
        long target = constrain(
          stepper.currentPosition() + correction,
          LIMIT_MIN, LIMIT_MAX
        );
        stepper.moveTo(target);
      }

    } else {
      inputBuffer += c;
    }
  }

  stepper.run();
}