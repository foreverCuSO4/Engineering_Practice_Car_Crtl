#pragma once

#include <Arduino.h>

class MotorDriver {
 public:
  MotorDriver(uint8_t dirPin, uint8_t speedPin, bool inverted);

  void begin();
  void drive(int command);
  void stop();

 private:
  uint8_t dirPin_;
  uint8_t speedPin_;
  bool inverted_;
};
