#include <Stepper.h>

const int stepsPerRevolution = 2048; // 2048 steps = 360 degrees
Stepper myStepper(stepsPerRevolution, 8, 10, 9, 11); // IN1-IN4 pins connected to Arduino

void setup() {
  Serial.begin(9600);
  Serial.println("Stepper Motor Control Ready!");
  Serial.println("Type 'rotate 90' or 'rotate -180' to move the motor.");
  myStepper.setSpeed(10); // Speed in RPM
}

void loop() {
  if (Serial.available()) {
    String input = Serial.readString(); // Read user input
    input.trim(); // Remove spaces/newlines

    if (input.startsWith("rotate")) {
      // Extract the degree value after the word 'rotate'
      int angleIndex = input.indexOf(' ');
      String angleStr = input.substring(angleIndex + 1);
      int angle = angleStr.toInt();

      // Convert degrees to steps
      int stepsToMove = (angle / 360.0) * stepsPerRevolution;

      Serial.print("Rotating ");
      Serial.print(angle);
      Serial.println(" degrees...");

      myStepper.step(stepsToMove);

      Serial.println("Rotation complete!");
    }
  }
}
