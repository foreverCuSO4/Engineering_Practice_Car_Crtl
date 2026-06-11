#pragma once

#include "RcReceiver.h"

enum class ControlMode {
  Normal,
  Arm,
};

namespace control_mode {
ControlMode updateFromRc(const RcFrame &frame);
bool isArmMode(ControlMode mode);
}  // namespace control_mode
