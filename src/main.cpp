#include <Arduino.h>

#include "ChassisController.h"
#include "DebugLog.h"
#include "DifferentialDrive.h"
#include "RcReceiver.h"
#include "SignalFailsafe.h"

namespace {
DifferentialDrive chassisDrive;
SignalFailsafe rcFailsafe;
}  // namespace

ISR(PCINT0_vect) {
  if (rc_receiver::kInterruptGroup == 0) {
    rc_receiver::handleInterrupt();
  }
}

ISR(PCINT1_vect) {
  if (rc_receiver::kInterruptGroup == 1) {
    rc_receiver::handleInterrupt();
  }
}

ISR(PCINT2_vect) {
  if (rc_receiver::kInterruptGroup == 2) {
    rc_receiver::handleInterrupt();
  }
}

void setup() {
  chassisDrive.begin();
  debug_log::begin();
  rc_receiver::begin();
}

void loop() {
  const unsigned long nowMicros = micros();
  const unsigned long nowMs = millis();
  const RcFrame rcFrame = rc_receiver::read(nowMicros);
  bool holdingOutput = false;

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

  debug_log::maybePrintStatus(nowMs, rcFrame, chassisDrive, holdingOutput);
}
