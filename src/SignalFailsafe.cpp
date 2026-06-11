#include "SignalFailsafe.h"

#include "ChassisConfig.h"

void SignalFailsafe::markValidCommand(unsigned long nowMs) {
  lastValidCommandMs_ = nowMs;
  haveValidCommand_ = true;
}

bool SignalFailsafe::shouldStop(unsigned long nowMs) const {
  return !haveValidCommand_ ||
         static_cast<unsigned long>(nowMs - lastValidCommandMs_) >
             chassis_config::kRcLossTimeoutMs;
}

void SignalFailsafe::clear() {
  haveValidCommand_ = false;
}

bool SignalFailsafe::hasValidCommand() const {
  return haveValidCommand_;
}
