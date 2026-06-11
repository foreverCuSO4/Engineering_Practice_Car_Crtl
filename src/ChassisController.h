#pragma once

#include <Arduino.h>

#include "RcReceiver.h"

struct ChassisCommand {
  int throttle;
  int steering;
};

struct MotorCommand {
  int left;
  int right;
};

namespace chassis_controller {
int pulseToSignedCommand(uint16_t pulseUs);
ChassisCommand commandFromRc(const RcFrame &frame);
MotorCommand mixDifferential(const ChassisCommand &command);
}  // namespace chassis_controller
