#pragma once

#include <Arduino.h>
#include <Servo.h>

#include "RcReceiver.h"

class ArmServoController {
 public:
  void begin();
  void update(unsigned long nowMs, const RcFrame &frame);

  int rotatePositionUs() const;
  int joint1PositionUs() const;
  int joint2PositionUs() const;
  int gripperPositionUs() const;

 private:
  void updateAxis(const RcReading &reading, bool recent, int minUs,
                  int maxUs, int &positionUs);
  void writePositions();
  void writeNextPosition(unsigned long nowMs);

  Servo rotateServo_;
  Servo joint1Servo_;
  Servo joint2Servo_;
  Servo gripperServo_;
  unsigned long lastStepMs_ = 0;
  unsigned long lastWriteMs_ = 0;
  uint8_t nextWriteServo_ = 0;
  int rotatePositionUs_ = 0;
  int joint1PositionUs_ = 0;
  int joint2PositionUs_ = 0;
  int gripperPositionUs_ = 0;
};
