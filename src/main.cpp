#include <Arduino.h>

#include "ArmServoController.h"
#include "ChassisController.h"
#include "ControlMode.h"
#include "DebugLog.h"
#include "DifferentialDrive.h"
#include "LiftingServoController.h"
#include "PusherServoController.h"
#include "RcReceiver.h"
#include "SignalFailsafe.h"

namespace {
DifferentialDrive chassisDrive;
LiftingServoController liftingServos;
PusherServoController pusherServo;
ArmServoController armServos;
SignalFailsafe rcFailsafe;
}  // namespace

ISR(PCINT0_vect) {
  if (rc_receiver::kStickInterruptGroup == 0) {
    rc_receiver::handleStickInterrupt();
  }
  if (rc_receiver::kModeSwitchInterruptGroup == 0) {
    rc_receiver::handleModeSwitchInterrupt();
  }
}

ISR(PCINT1_vect) {
  if (rc_receiver::kStickInterruptGroup == 1) {
    rc_receiver::handleStickInterrupt();
  }
  if (rc_receiver::kModeSwitchInterruptGroup == 1) {
    rc_receiver::handleModeSwitchInterrupt();
  }
}

ISR(PCINT2_vect) {
  if (rc_receiver::kStickInterruptGroup == 2) {
    rc_receiver::handleStickInterrupt();
  }
  if (rc_receiver::kModeSwitchInterruptGroup == 2) {
    rc_receiver::handleModeSwitchInterrupt();
  }
}

void setup() {
  chassisDrive.begin();
  liftingServos.begin();
  pusherServo.begin();
  armServos.begin();
  debug_log::begin();
  rc_receiver::begin();
}

void loop() {
  const unsigned long nowMicros = micros();
  const unsigned long nowMs = millis();
  const RcFrame rcFrame = rc_receiver::read(nowMicros);
  bool holdingOutput = false;
  const ControlMode controlMode = control_mode::updateFromRc(rcFrame);
  const bool armMode = control_mode::isArmMode(controlMode);

  liftingServos.setEnabled(!armMode);
  pusherServo.setEnabled(!armMode);

  if (armMode) {
    chassisDrive.stop();
    rcFailsafe.clear();
    armServos.update(nowMs, rcFrame);
    debug_log::maybePrintStatus(nowMs, rcFrame, chassisDrive, holdingOutput,
                                controlMode);
    return;
  }

  liftingServos.update(nowMs, rcFrame);
  pusherServo.update(nowMs, rcFrame);
  if (rcFrame.fresh()) {
    const ChassisCommand chassisCommand =
        chassis_controller::commandFromRc(rcFrame);
    const MotorCommand motorCommand =
        chassis_controller::mixDifferential(chassisCommand);

    chassisDrive.drive(motorCommand);
    rcFailsafe.markValidCommand(nowMs);
  } else if (rcFailsafe.shouldStop(nowMs)) {
    chassisDrive.stop();
    rcFailsafe.clear();
  } else {
    holdingOutput = true;
  }

  debug_log::maybePrintStatus(nowMs, rcFrame, chassisDrive, holdingOutput,
                              controlMode);
}
