#pragma once

#include <Arduino.h>
#include <Servo.h>

#include "RcReceiver.h"

class PusherServoController {
 public:
  void begin();
  void setEnabled(bool enabled);
  void update(unsigned long nowMs, const RcFrame &frame);

  int positionUs() const;

 private:
  void writePosition();

  Servo servo_;
  unsigned long lastStepMs_ = 0;
  int positionUs_ = 0;
  bool enabled_ = true;
};
