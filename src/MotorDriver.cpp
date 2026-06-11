#include "MotorDriver.h"

MotorDriver::MotorDriver(uint8_t dirPin, uint8_t speedPin, bool inverted)
    : dirPin_(dirPin), speedPin_(speedPin), inverted_(inverted) {}

void MotorDriver::begin() {
  pinMode(dirPin_, OUTPUT);
  pinMode(speedPin_, OUTPUT);
  stop();
}

void MotorDriver::drive(int command) {
  if (inverted_) {
    command = -command;
  }

  const bool forward = command >= 0;
  const int speed = constrain(abs(command), 0, 255);

  digitalWrite(dirPin_, forward ? HIGH : LOW);
  analogWrite(speedPin_, speed);
}

void MotorDriver::stop() {
  analogWrite(speedPin_, 0);
}
