#include "jump_detector.h"

namespace {
constexpr float G = 9.81f;  // m/s^2
}

float JumpDetector::heightFromFlightCm(uint32_t flightUs) {
  const float t = flightUs / 1e6f;
  return G * t * t / 8.0f * 100.0f;
}

bool JumpDetector::onEdge(bool contact, uint32_t tUs, JumpResult& out) {
  if (contact == contact_) return false;  // keine echte Aenderung
  contact_ = contact;

  switch (state_) {
    case JumpState::Empty:
      if (contact) {
        state_ = JumpState::Settling;
        contactSinceUs_ = tUs;
      }
      return false;

    case JumpState::Settling:
      if (!contact) state_ = JumpState::Empty;  // wieder runter, bevor bereit
      return false;

    case JumpState::Ready:
      if (!contact) {
        state_ = JumpState::Airborne;
        takeoffUs_ = tUs;
      }
      return false;

    case JumpState::Airborne: {
      if (!contact) return false;
      const uint32_t flight = tUs - takeoffUs_;
      if (flight < cfg_.minFlightUs) {
        // Folie hat nur geprellt: weiter auf der Matte
        state_ = JumpState::Ready;
        return false;
      }
      state_ = JumpState::Landed;
      landedUs_ = tUs;
      contactSinceUs_ = tUs;
      out.flightUs = flight;
      out.heightCm = heightFromFlightCm(flight);
      return true;
    }

    case JumpState::Landed:
      // Prellen bei der Landung ignorieren; Sperrzeit endet in update()
      if (contact) contactSinceUs_ = tUs;
      return false;
  }
  return false;
}

void JumpDetector::update(uint32_t nowUs) {
  switch (state_) {
    case JumpState::Settling:
      if (contact_ && nowUs - contactSinceUs_ >= cfg_.readyStableUs) state_ = JumpState::Ready;
      break;

    case JumpState::Airborne:
      // zu lange in der Luft: abgestiegen, kein Sprung
      if (nowUs - takeoffUs_ > cfg_.maxFlightUs) state_ = JumpState::Empty;
      break;

    case JumpState::Landed:
      if (nowUs - landedUs_ >= cfg_.landingLockUs) {
        if (!contact_) {
          state_ = JumpState::Empty;  // nach dem Sprung von der Matte gegangen
        } else {
          state_ = JumpState::Settling;  // wieder ruhig stehen, dann bereit
        }
      }
      break;

    default:
      break;
  }
}
