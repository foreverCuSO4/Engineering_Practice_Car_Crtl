#include "PusherServoController.h"

#include "ChassisConfig.h"
#include "Pins.h"

void PusherServoController::begin() {
  positionUs_ = chassis_config::kPusherServoOutputCenterUs;
  servo_.attach(pins::kPusherServoPin);
  writePosition();
}

void PusherServoController::setEnabled(bool enabled) {
  enabled_ = enabled;
}

void PusherServoController::update(unsigned long nowMs, const RcFrame &frame) {
  if (!enabled_ || !frame.pusherControlRecent ||
      static_cast<unsigned long>(nowMs - lastStepMs_) <
          chassis_config::kPusherServoStepIntervalMs) {
    return;
  }

  const int inputUs =
      constrain(static_cast<int>(frame.pusherControl.pulseUs),
                chassis_config::kPusherServoInputMinUs,
                chassis_config::kPusherServoInputMaxUs);

  int direction = 0;
  if (inputUs <
      chassis_config::kPusherServoControlLowThresholdUs) {
    direction = -1;
  } else if (inputUs >
             chassis_config::kPusherServoControlHighThresholdUs) {
    direction = 1;
  }

  lastStepMs_ = nowMs;

  if (direction == 0) {
    return;
  }

  if (chassis_config::kInvertPusherServoDirection) {
    direction = -direction;
  }

  const int nextPosition =
      positionUs_ + direction * chassis_config::kPusherServoStepUs;
  positionUs_ =
      constrain(nextPosition, chassis_config::kPusherServoOutputMinUs,
                chassis_config::kPusherServoOutputMaxUs);
  writePosition();
}

int PusherServoController::positionUs() const {
  return positionUs_;
}

void PusherServoController::writePosition() {
  servo_.writeMicroseconds(positionUs_);
}
