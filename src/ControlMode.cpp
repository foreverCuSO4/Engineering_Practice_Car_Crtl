#include "ControlMode.h"

#include "ChassisConfig.h"

namespace control_mode {
namespace {
ControlMode currentMode = ControlMode::Normal;
}  // namespace

ControlMode updateFromRc(const RcFrame &frame) {
  if (frame.modeSwitchRecent) {
    currentMode =
        frame.modeSwitch.pulseUs >= chassis_config::kModeSwitchArmThresholdUs
            ? ControlMode::Arm
            : ControlMode::Normal;
  }

  return currentMode;
}

bool isArmMode(ControlMode mode) {
  return mode == ControlMode::Arm;
}
}  // namespace control_mode
