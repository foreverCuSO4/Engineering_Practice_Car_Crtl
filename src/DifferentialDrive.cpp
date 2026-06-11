#include "DifferentialDrive.h"

#include "ChassisConfig.h"
#include "Pins.h"

DifferentialDrive::DifferentialDrive()
    : leftMotor_(pins::kLeftDirPin, pins::kLeftSpeedPin,
                 chassis_config::kInvertLeftMotor),
      rightMotor_(pins::kRightDirPin, pins::kRightSpeedPin,
                  chassis_config::kInvertRightMotor),
      lastLeft_(0),
      lastRight_(0) {}

void DifferentialDrive::begin() {
  leftMotor_.begin();
  rightMotor_.begin();
  stop();
}

void DifferentialDrive::drive(const MotorCommand &command) {
  leftMotor_.drive(command.left);
  rightMotor_.drive(command.right);
  lastLeft_ = command.left;
  lastRight_ = command.right;
}

void DifferentialDrive::stop() {
  leftMotor_.stop();
  rightMotor_.stop();
  lastLeft_ = 0;
  lastRight_ = 0;
}

int DifferentialDrive::lastLeft() const {
  return lastLeft_;
}

int DifferentialDrive::lastRight() const {
  return lastRight_;
}
