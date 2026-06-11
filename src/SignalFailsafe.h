#pragma once

#include <Arduino.h>

class SignalFailsafe {
 public:
  void markValidCommand(unsigned long nowMs);
  bool shouldStop(unsigned long nowMs) const;
  void clear();
  bool hasValidCommand() const;

 private:
  unsigned long lastValidCommandMs_ = 0;
  bool haveValidCommand_ = false;
};
