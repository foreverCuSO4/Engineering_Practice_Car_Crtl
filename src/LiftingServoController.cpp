#include "LiftingServoController.h"

#include "ChassisConfig.h"
#include "Pins.h"

void LiftingServoController::begin() {
  primaryPositionUs_ = chassis_config::kLiftingServoInitialPositionUs;
  primaryServo_.attach(pins::kLiftingPrimaryServoPin);
  secondaryServo_.attach(pins::kLiftingSecondaryServoPin);
  writePositions();
}

void LiftingServoController::setEnabled(bool enabled) {
  enabled_ = enabled;
}

void LiftingServoController::update(unsigned long nowMs, const RcFrame &frame) {
  if (!enabled_ || !frame.rightStickYRecent ||
      static_cast<unsigned long>(nowMs - lastStepMs_) <
          chassis_config::kLiftingServoStepIntervalMs) {
    return;
  }

  int direction = 0;
  if (frame.rightStickY.pulseUs >
      chassis_config::kLiftingServoControlHighThresholdUs) {
    direction = -1;
  } else if (frame.rightStickY.pulseUs <
             chassis_config::kLiftingServoControlLowThresholdUs) {
    direction = 1;
  }

  lastStepMs_ = nowMs;

  if (direction == 0) {
    return;
  }

  if (chassis_config::kInvertLiftingServoDirection) {
    direction = -direction;
  }

  const int nextPosition =
      primaryPositionUs_ + direction * chassis_config::kLiftingServoStepUs;
  primaryPositionUs_ =
      constrain(nextPosition, chassis_config::kLiftingServoMinUs,
                chassis_config::kLiftingServoMaxUs);
  writePositions();
}

int LiftingServoController::primaryPositionUs() const {
  return primaryPositionUs_;
}

int LiftingServoController::secondaryPositionUs() const {
  return chassis_config::kLiftingServoMinUs +
         chassis_config::kLiftingServoMaxUs - primaryPositionUs_;
}

void LiftingServoController::writePositions() {
  primaryServo_.writeMicroseconds(primaryPositionUs_);
  secondaryServo_.writeMicroseconds(secondaryPositionUs());
}
