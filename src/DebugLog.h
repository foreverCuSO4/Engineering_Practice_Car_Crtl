#pragma once

#include <Arduino.h>

#include "ControlMode.h"
#include "DifferentialDrive.h"
#include "RcReceiver.h"

namespace debug_log {
void begin();
void maybePrintStatus(unsigned long nowMs, const RcFrame &frame,
                      const DifferentialDrive &drive, bool holdingOutput,
                      ControlMode controlMode);
}  // namespace debug_log
