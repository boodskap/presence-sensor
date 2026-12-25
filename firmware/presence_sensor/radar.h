// Talks to a Hi-Link HLK-LD2410S, a 24 GHz radar that notices people, also when they sit still.
// Whether somebody is there comes from its OT2 pin. The serial port is only opened for a moment to
// set the radar up, because an open port costs more battery than the radar itself. It follows
// Hi-Link's "HLK-LD2410S serial communication protocol V1.00". It knows nothing about the radio.
#pragma once
#include <Arduino.h>
#include <stdint.h>
#include <string.h>

class Radar {
 public:
  // someonePin goes to the radar's OT2, rxPin to its OT1, and txPin to its RX.
  Radar(decltype(Serial1)& port, uint8_t someonePin, uint8_t rxPin, uint8_t txPin)
      : port_(port), someonePin_(someonePin), rxPin_(rxPin), txPin_(txPin) {}

  void begin() {
    // Pulled down, so that a broken wire does not look like a person.
    pinMode(someonePin_, INPUT_PULLDOWN);
    port_.setPins(rxPin_, txPin_);
    rest();
  }

  bool someone() const { return digitalRead(someonePin_) == HIGH; }

  // Makes the radar look as far as this many steps of 0.7 m, with the settings that draw the least.
  // It keeps them without power, so they are only written when they differ. Returns false if the
  // radar does not answer. Takes about half a second, or up to 6 s without an answer.
  bool setUp(uint8_t steps) {
    // Farthest step, nearest step, seconds until "nobody", two report rates in tenths of a hertz,
    // and the response speed (5 is normal, 10 is fast and draws more).
    const uint8_t wanted[kSettings] = {steps, 0, 10, 5, 5, 5};
    open();
    bool good = command(kOpenSettings, kOne, sizeof(kOne));
    if (good) {
      uint8_t ask[kSettings * 2];
      for (uint8_t i = 0; i < kSettings; i++) put16(ask + i * 2, kKeys[i]);
      good = command(kReadSettings, ask, sizeof(ask)) && answerSize_ >= kSettings * 4;
      bool same = good;
      for (uint8_t i = 0; same && i < kSettings; i++) same = get32(answer_ + i * 4) == wanted[i];
      if (good && !same) {
        uint8_t set[kSettings * 6];
        for (uint8_t i = 0; i < kSettings; i++) {
          put16(set + i * 6, kKeys[i]);
          put16(set + i * 6 + 2, wanted[i]);
          put16(set + i * 6 + 4, 0);
        }
        good = command(kWriteSettings, set, sizeof(set));
      }
    }
    // Always leave the settings again: the radar does not look for people while they are open.
    if (!command(kCloseSettings, nullptr, 0)) good = false;
    rest();
    return good;
  }

  // Lets the radar learn what the empty room looks like, with its fans and curtains. That takes it
  // two minutes. Call taught() every second or so meanwhile.
  bool startTeaching() {
    open();
    const bool good = command(kOpenSettings, kOne, sizeof(kOne));
    if (good) {
      // The maker's own values: factors 2 for noticing and 1 for keeping, and 120 s
      const uint8_t how[] = {2, 0, 1, 0, 120, 0};
      send(kTeach, how, sizeof(how));
      delay(100);
    }
    send(kCloseSettings, nullptr, 0);
    if (!good) rest();
    percent_ = 0;
    return good;
  }
  // How far it is, in percent. At 100, or when it takes too long, call stopTeaching().
  uint8_t taught() {
    while (port_.available()) {
      if (!take(port_.read())) continue;
      if (kind_ == kReport && size_ >= 3 && frame_[0] == 0x03) {
        const uint16_t percent = frame_[1] | frame_[2] << 8;
        percent_ = percent > 100 ? 100 : percent;
      }
    }
    return percent_;
  }
  void stopTeaching() { rest(); }

 private:
  enum : uint16_t {
    kTeach = 0x0009, kWriteSettings = 0x0070, kReadSettings = 0x0071, kCloseSettings = 0x00FE, kOpenSettings = 0x00FF,
    kAnswered = 0x0100,  // added to a command's number in the answer to it
  };
  static constexpr uint8_t kSettings = 6;
  static constexpr uint32_t kAnswerMs = 1000;
  static constexpr uint8_t kTries = 3;
  const uint16_t kKeys[kSettings] = {0x05, 0x0A, 0x06, 0x02, 0x0C, 0x0B};  // in the order of `wanted`
  const uint8_t kOne[2] = {1, 0};

  void open() {
    port_.begin(115200);
    kind_ = kNothing;
    matched_ = 0;
  }
  // Closes the port, and keeps the radar's input at the level of a quiet line.
  void rest() {
    if (port_) port_.end();
    pinMode(txPin_, OUTPUT);
    digitalWrite(txPin_, HIGH);
  }

  static void put16(uint8_t* to, uint16_t value) {
    to[0] = value & 0xFF;
    to[1] = value >> 8;
  }
  static uint32_t get32(const uint8_t* from) {
    return from[0] | static_cast<uint32_t>(from[1]) << 8 | static_cast<uint32_t>(from[2]) << 16 | static_cast<uint32_t>(from[3]) << 24;
  }

  void send(uint16_t number, const uint8_t* data, uint8_t size) {
    const uint8_t start[] = {0xFD, 0xFC, 0xFB, 0xFA}, end[] = {0x04, 0x03, 0x02, 0x01};
    uint8_t head[4];
    put16(head, size + 2);
    put16(head + 2, number);
    port_.write(start, sizeof(start));
    port_.write(head, sizeof(head));
    if (size) port_.write(data, size);
    port_.write(end, sizeof(end));
    port_.flush();
  }

  // Sends a command until the radar says that it was done. What it answers is then in answer_.
  bool command(uint16_t number, const uint8_t* data, uint8_t size) {
    for (uint8_t i = 0; i < kTries; i++) {
      send(number, data, size);
      const uint32_t from = millis();
      while (millis() - from < kAnswerMs) {
        if (!port_.available()) {
          delay(2);
          continue;
        }
        if (!take(port_.read()) || kind_ != kAnswer || size_ < 4) continue;
        if ((frame_[0] | frame_[1] << 8) != (number | kAnswered)) continue;
        if (frame_[2] | frame_[3]) return false;  // it refuses
        answer_ = frame_ + 4;
        answerSize_ = size_ - 4;
        return true;
      }
    }
    return false;
  }

  // Takes one byte from the radar. True when it completes a message, which is then in frame_,
  // without its start, its length and its end. The short "someone is there" messages in between
  // are passed over.
  bool take(uint8_t b) {
    static const uint8_t starts[2][4] = {{0xFD, 0xFC, 0xFB, 0xFA}, {0xF4, 0xF3, 0xF2, 0xF1}};
    static const uint8_t ends[2][4] = {{0x04, 0x03, 0x02, 0x01}, {0xF8, 0xF7, 0xF6, 0xF5}};
    if (matched_ < 4) {  // looking for a start
      if (matched_ > 0 && b == starts[kind_ - 1][matched_]) {
        matched_++;
      } else {
        kind_ = b == starts[0][0] ? kAnswer : b == starts[1][0] ? kReport : kNothing;
        matched_ = kind_ == kNothing ? 0 : 1;
      }
      return false;
    }
    if (matched_ == 4) {
      size_ = b;
      matched_++;
      return false;
    }
    if (matched_ == 5) {
      matched_++;
      got_ = 0;
      if (b != 0 || size_ == 0 || size_ > sizeof(frame_)) matched_ = 0;  // none that we ask for is this long
      return false;
    }
    if (got_ < size_) {
      frame_[got_++] = b;
      return false;
    }
    const uint8_t at = got_++ - size_;
    if (b != ends[kind_ - 1][at]) {
      matched_ = 0;
      return false;
    }
    if (at < 3) return false;
    matched_ = 0;
    return true;
  }

  enum Kind : uint8_t { kNothing, kAnswer, kReport };

  decltype(Serial1)& port_;
  const uint8_t someonePin_, rxPin_, txPin_;
  uint8_t kind_ = kNothing, matched_ = 0, size_ = 0, got_ = 0;
  uint8_t frame_[80] = {};
  const uint8_t* answer_ = frame_;
  uint8_t answerSize_ = 0;
  uint8_t percent_ = 0;
};
