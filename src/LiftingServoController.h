#pragma once

#include <Arduino.h>
#include <Servo.h>

#include "RcReceiver.h"

class LiftingServoController {
 public:
  void begin();
  void setEnabled(bool enabled);
  void update(unsigned long nowMs, const RcFrame &frame);

  int primaryPositionUs() const;
  int secondaryPositionUs() const;

 private:
  void writePositions();

  Servo primaryServo_;
  Servo secondaryServo_;
  unsigned long lastStepMs_ = 0;
  int primaryPositionUs_ = 0;
  bool enabled_ = true;
};
