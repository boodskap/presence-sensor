// Decides from the radar whether somebody is in the room: at once when a person is seen, and not any
// more when nobody was seen for a while. Counts how often the room became occupied, and says when
// there is something new to report. It knows nothing about the radio or about the radar's messages.
#pragma once
#include <Arduino.h>
#include <stdint.h>

class PresenceWatch {
 public:
  // Call it every second or so. someone: the radar sees a person. holdMs: the room counts as empty
  // when nobody was seen for this long.
  void look(bool someone, uint32_t holdMs) {
    const uint32_t step = sinceLast();
    away_ = away_ > kLongest ? away_ : away_ + step;
    if (ignoreMs_ == 0) {
      now_.ready = true;
      now_.fault = false;
      if (someone) {
        away_ = 0;
        if (!now_.present) {
          now_.present = true;
          now_.times++;
        }
      }
    }
    if (now_.present && away_ >= holdMs) now_.present = false;
  }
  // Call it instead when the radar cannot be asked. fault: it should work, but does not.
  void cannotLook(bool fault) {
    sinceLast();
    now_.ready = now_.present = false;
    now_.fault = fault;
  }

  bool ready() const { return now_.ready; }  // false while the radar settles, learns or does not answer
  bool fault() const { return now_.fault; }
  bool present() const { return now_.present; }
  uint32_t times() const { return now_.times; }  // how often the room became occupied since power-up

  // True while the receiver has not heard the latest.
  bool news() const { return !everTold_ || !(now_ == told_); }

  // Call sending() when a report is made up, and sent() when it is known whether it arrived.
  void sending() { onItsWay_ = now_; }
  void sent(bool arrived) {
    // The LoRa radio might disturb the radar, which then stays on for 10 s. Do not let that start or
    // prolong anything. A person who is really there is still seen afterwards.
    ignoreMs_ = kAfterRadioMs;
    lookedAt_ = millis();
    if (!arrived) return;
    told_ = onItsWay_;
    everTold_ = true;
  }

 private:
  static constexpr uint32_t kAfterRadioMs = 15000;
  static constexpr uint32_t kLongest = 0x7FFFFFFF, kLongestStep = 60000;

  struct State {
    bool ready = false, fault = false, present = false;
    uint32_t times = 0;
    bool operator==(const State& o) const {
      return ready == o.ready && fault == o.fault && present == o.present && times == o.times;
    }
  };

  // The limit is for the jump that the board's clock makes every seven weeks.
  uint32_t sinceLast() {
    const uint32_t now = millis();
    uint32_t step = now - lookedAt_;
    if (step > kLongestStep) step = kLongestStep;
    lookedAt_ = now;
    ignoreMs_ = ignoreMs_ > step ? ignoreMs_ - step : 0;
    return step;
  }

  bool everTold_ = false;
  State now_, onItsWay_, told_;
  uint32_t ignoreMs_ = 0, away_ = 0, lookedAt_ = 0;
};
