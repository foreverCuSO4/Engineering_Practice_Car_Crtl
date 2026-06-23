#include <Arduino.h>

#include "ChassisController.h"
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
SignalFailsafe rcFailsafe;
}  // namespace

ISR(PCINT0_vect) {
  if (rc_receiver::kStickInterruptGroup == 0) {
    rc_receiver::handleStickInterrupt();
  }
  if (rc_receiver::kPusherControlInterruptGroup == 0) {
    rc_receiver::handlePusherControlInterrupt();
  }
}

ISR(PCINT1_vect) {
  if (rc_receiver::kStickInterruptGroup == 1) {
    rc_receiver::handleStickInterrupt();
  }
  if (rc_receiver::kPusherControlInterruptGroup == 1) {
    rc_receiver::handlePusherControlInterrupt();
  }
}

ISR(PCINT2_vect) {
  if (rc_receiver::kStickInterruptGroup == 2) {
    rc_receiver::handleStickInterrupt();
  }
  if (rc_receiver::kPusherControlInterruptGroup == 2) {
    rc_receiver::handlePusherControlInterrupt();
  }
}

void setup() {
  chassisDrive.begin();
  liftingServos.begin();
  pusherServo.begin();
  debug_log::begin();
  rc_receiver::begin();
}

void loop() {
  const unsigned long nowMicros = micros();
  const unsigned long nowMs = millis();
  const RcFrame rcFrame = rc_receiver::read(nowMicros);
  bool holdingOutput = false;

  liftingServos.setEnabled(true);
  pusherServo.setEnabled(true);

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
                              false);
}
