// #include <Arduino.h>
// #include <cmath>
// #define STEP_PIN 6
// #define DIR_PIN 7

// const int STEP_DELAY_US = 1000;
// const int MAX_STEPS_POSITION = 180;
// const int MIN_STEPS_POSITION = 0;

// int currentStepsPosition = 90;

// void setup()
// {
//     Serial.begin(115200);

//     pinMode(STEP_PIN, OUTPUT);
//     pinMode(DIR_PIN, OUTPUT);
// }

// void spinMotor(int targetPosition)
// {
//     targetPosition = constrain(targetPosition, MIN_STEPS_POSITION, MAX_STEPS_POSITION);

//     if (targetPosition == currentStepsPosition)
//         return;

//     digitalWrite(DIR_PIN, targetPosition > currentStepsPosition ? HIGH : LOW);
//     delayMicroseconds(5); // DIR setup time

//     int movingSteps = abs(targetPosition - currentStepsPosition);
//     for (int i = 0; i < movingSteps; i++)
//     {
//         digitalWrite(STEP_PIN, HIGH);
//         delayMicroseconds(STEP_DELAY_US);
//         digitalWrite(STEP_PIN, LOW);
//         delayMicroseconds(STEP_DELAY_US);
//     }

//     currentStepsPosition = targetPosition; // Fix: track actual position=

//     // int stepsUntillLimit = 0;
//     // if(direction && stepsPosition + steps > MAX_STEPS_POSITION)
//     //     stepsUntillLimit = stepsPosition + steps - MAX_STEPS_POSITION;
//     // else if(!direction && stepsPosition - steps < MIN_STEPS_POSITION)
//     //     stepsUntillLimit = stepsPosition;

//     // digitalWrite(DIR_PIN, direction);
//     // for (int step = 0; step < stepsUntillLimit; step++) {
//     //     digitalWrite(STEP_PIN, HIGH);
//     //     delayMicroseconds(stepDelay);
//     //     digitalWrite(STEP_PIN, LOW);
//     //     delayMicroseconds(stepDelay);
//     // }
// }
// void loop()
// {
//     if (Serial.available() > 0)
//     {
//         String incomingData = Serial.readStringUntil('\n');
//         incomingData.trim();

//         if (incomingData.length() > 0)
//         {
//             int targetPosition = incomingData.toInt();
//             spinMotor(targetPosition); // Fix: was never called
//         }
//     }
// }