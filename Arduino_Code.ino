#include <Servo.h>

Servo horizontalServo;
Servo verticalServo;

// Four LDR sensor pins
const int UL = A0;  // Upper Left
const int UR = A1;  // Upper Right
const int LL = A2;  // Lower Left
const int LR = A3;  // Lower Right

// Servo signal pins
const int horizontalPin = 9;
const int verticalPin = 10;

// Initial servo positions
int horizontalPosition = 90;
int verticalPosition = 90;

// Tracking settings
const int tolerance = 40;
const int stepSize = 1;

void setup() {
  Serial.begin(9600);

  horizontalServo.attach(horizontalPin);
  verticalServo.attach(verticalPin);

  horizontalServo.write(horizontalPosition);
  verticalServo.write(verticalPosition);

  delay(1000);
}

void loop() {
  // Read four LDR sensors
  int upperLeft = analogRead(UL);
  int upperRight = analogRead(UR);
  int lowerLeft = analogRead(LL);
  int lowerRight = analogRead(LR);

  // Calculate average light intensity
  int topAverage = (upperLeft + upperRight) / 2;
  int bottomAverage = (lowerLeft + lowerRight) / 2;

  int leftAverage = (upperLeft + lowerLeft) / 2;
  int rightAverage = (upperRight + lowerRight) / 2;

  // HORIZONTAL TRACKING
  int horizontalDifference = leftAverage - rightAverage;

  if (abs(horizontalDifference) > tolerance) {
    if (horizontalDifference > 0) {
      horizontalPosition += stepSize;
    } else {
      horizontalPosition -= stepSize;
    }
  }

  // VERTICAL TRACKING (REVERSED)
  int verticalDifference = topAverage - bottomAverage;

  if (abs(verticalDifference) > tolerance) {
    if (verticalDifference > 0) {
      verticalPosition += stepSize;
    } else {
      verticalPosition -= stepSize;
    }
  }

  // Restrict servo angles
  horizontalPosition = constrain(horizontalPosition, 0, 180);
  verticalPosition = constrain(verticalPosition, 0, 180);

  // Move both servos
  horizontalServo.write(horizontalPosition);
  verticalServo.write(verticalPosition);

  // Display sensor readings
  Serial.print("UL: ");
  Serial.print(upperLeft);

  Serial.print(" UR: ");
  Serial.print(upperRight);

  Serial.print(" LL: ");
  Serial.print(lowerLeft);

  Serial.print(" LR: ");
  Serial.println(lowerRight);

  delay(100);
}
