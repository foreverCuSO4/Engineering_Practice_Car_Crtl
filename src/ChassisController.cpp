#include "ChassisController.h"

#include "ChassisConfig.h"

namespace chassis_controller {
int pulseToSignedCommand(uint16_t pulseUs) {
  int offsetUs = static_cast<int>(pulseUs) - chassis_config::kPwmCenterUs;

  if (abs(offsetUs) <= chassis_config::kPwmDeadbandUs) {
    return 0;
  }

  if (offsetUs > 0) {
    offsetUs -= chassis_config::kPwmDeadbandUs;
  } else {
    offsetUs += chassis_config::kPwmDeadbandUs;
  }

  const long scaled =
      map(offsetUs, chassis_config::kPwmMinUs - chassis_config::kPwmCenterUs,
          chassis_config::kPwmMaxUs - chassis_config::kPwmCenterUs, -255, 255);
  return constrain(static_cast<int>(scaled), -255, 255);
}

ChassisCommand commandFromRc(const RcFrame &frame) {
  int throttleCmd = pulseToSignedCommand(frame.leftStickY.pulseUs);
  int steeringCmd = pulseToSignedCommand(frame.leftStickX.pulseUs);

  if (chassis_config::kInvertThrottle) {
    throttleCmd = -throttleCmd;
  }

  if (chassis_config::kInvertSteering) {
    steeringCmd = -steeringCmd;
  }

  return {throttleCmd, steeringCmd};
}

MotorCommand mixDifferential(const ChassisCommand &command) {
  return {
      constrain(command.throttle + command.steering, -255, 255),
      constrain(command.throttle - command.steering, -255, 255),
  };
}
}  // namespace chassis_controller
