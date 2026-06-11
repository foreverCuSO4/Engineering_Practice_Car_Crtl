#pragma once

#include "ChassisController.h"
#include "MotorDriver.h"

class DifferentialDrive {
 public:
  DifferentialDrive();

  void begin();
  void drive(const MotorCommand &command);
  void stop();

  int lastLeft() const;
  int lastRight() const;

 private:
  MotorDriver leftMotor_;
  MotorDriver rightMotor_;
  int lastLeft_;
  int lastRight_;
};
