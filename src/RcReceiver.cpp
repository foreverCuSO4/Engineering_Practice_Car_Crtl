#include "RcReceiver.h"

#include <util/atomic.h>

namespace {
struct RcChannelState {
  unsigned long riseMicros;
  uint16_t pulseUs;
  unsigned long lastUpdateMicros;
  bool valid;
  bool highLevel;
};

volatile RcChannelState steeringChannel = {};
volatile RcChannelState throttleChannel = {};
volatile uint8_t lastRcPortState = 0;

inline volatile uint8_t *rcInputRegister() {
  return portInputRegister(digitalPinToPort(pins::kSteeringPin));
}

void updateRcChannel(volatile RcChannelState &channel, bool wasHigh,
                     bool nowHigh, unsigned long nowMicros) {
  if (!wasHigh && nowHigh) {
    channel.riseMicros = nowMicros;
    channel.highLevel = true;
    return;
  }

  if (wasHigh && !nowHigh) {
    channel.highLevel = false;

    const unsigned long pulseUs = nowMicros - channel.riseMicros;
    if (pulseUs >= chassis_config::kRcSignalMinUs &&
        pulseUs <= chassis_config::kRcSignalMaxUs) {
      channel.pulseUs = static_cast<uint16_t>(pulseUs);
      channel.lastUpdateMicros = nowMicros;
      channel.valid = true;
    }
  }
}

RcReading snapshotChannel(const volatile RcChannelState &channel) {
  RcReading snapshot{};
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
    snapshot.pulseUs = channel.pulseUs;
    snapshot.lastUpdateMicros = channel.lastUpdateMicros;
    snapshot.valid = channel.valid;
  }
  return snapshot;
}

bool isRecentReading(const RcReading &reading, unsigned long nowMicros) {
  return reading.valid &&
         static_cast<unsigned long>(nowMicros - reading.lastUpdateMicros) <=
             chassis_config::kRcFrameTimeoutUs;
}
}  // namespace

namespace rc_receiver {
void begin() {
  pinMode(pins::kSteeringPin, INPUT);
  pinMode(pins::kThrottlePin, INPUT);

  if (digitalPinToPCICR(pins::kSteeringPin) == nullptr ||
      digitalPinToPCICR(pins::kThrottlePin) == nullptr) {
    return;
  }

  lastRcPortState = *rcInputRegister();
  *digitalPinToPCICR(pins::kSteeringPin) |= _BV(kInterruptGroup);
  *digitalPinToPCMSK(pins::kSteeringPin) |= kSteeringPinMask;
  *digitalPinToPCMSK(pins::kThrottlePin) |= kThrottlePinMask;
}

void handleInterrupt() {
  const unsigned long nowMicros = micros();
  const uint8_t portState = *rcInputRegister();
  const uint8_t changedBits = (portState ^ lastRcPortState) & kInputMask;

  if (changedBits & kSteeringPinMask) {
    const bool wasHigh = (lastRcPortState & kSteeringPinMask) != 0;
    const bool nowHigh = (portState & kSteeringPinMask) != 0;
    updateRcChannel(steeringChannel, wasHigh, nowHigh, nowMicros);
  }

  if (changedBits & kThrottlePinMask) {
    const bool wasHigh = (lastRcPortState & kThrottlePinMask) != 0;
    const bool nowHigh = (portState & kThrottlePinMask) != 0;
    updateRcChannel(throttleChannel, wasHigh, nowHigh, nowMicros);
  }

  lastRcPortState = portState;
}

RcFrame read(unsigned long nowMicros) {
  RcFrame frame{};
  frame.steering = snapshotChannel(steeringChannel);
  frame.throttle = snapshotChannel(throttleChannel);
  frame.steeringRecent = isRecentReading(frame.steering, nowMicros);
  frame.throttleRecent = isRecentReading(frame.throttle, nowMicros);
  return frame;
}
}  // namespace rc_receiver
