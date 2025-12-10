#include <Servo.h>

// create servo objects
Servo servoLeft;
Servo servoRight;

// pins
const int servoLeftPin = 9;
const int servoRightPin = 6;

void setup() {
  Serial.begin(9600);
  // servoLeft.attach(servoLeftPin);
  servoRight.attach(servoRightPin);

  Serial.println("Servo Calibration Started");

  int maxAngle = 0;  // change this to your desired max angle

  // move servos to max angle once
  //servoLeft.write(maxAngle);
  servoRight.write(maxAngle);
  Serial.print("Servo moved to angle: ");
  Serial.println(maxAngle);
}

void loop() {
  // nothing here — servo stays at maxAngle
}
