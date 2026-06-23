#pragma once

#include <Arduino.h>

#include "DifferentialDrive.h"
#include "RcReceiver.h"

namespace debug_log {
void begin();
void maybePrintStatus(unsigned long nowMs, const RcFrame &frame,
                      const DifferentialDrive &drive, bool holdingOutput,
                      bool armMode);
}  // namespace debug_log
