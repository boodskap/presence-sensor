// Just enough of Arduino to run the sketch on a computer, with a pretend HLK-LD2410S radar on its
// serial port. Time passes only in delay().
#pragma once
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include <deque>
#include <vector>

enum { LOW, HIGH, INPUT, OUTPUT, INPUT_PULLUP, INPUT_PULLDOWN, D0 = 0, D6 = 6, D7 = 7 };
enum { POWER_RESETREAS_RESETPIN_Msk = 1, POWER_RESETREAS_SREQ_Msk = 4 };
extern uint32_t fakeMs, fakeResetReason;
inline uint32_t readResetReason() { return fakeResetReason; }
inline uint32_t millis() { return fakeMs; }

// The radar as Hi-Link's protocol V1.00 describes it
struct FakeRadar {
  bool connected = true, someone = false, configuring = false, teachable = true, noisy = true;
  uint32_t settings[6] = {12, 0, 40, 5, 5, 5};  // as in the maker's example
  int writes = 0, opened = 0, taught = 0, ignoredCommands = 0;
  uint32_t teachFrom = 0;
  int teachTold = -1;
  std::vector<uint8_t> in;
  std::deque<uint8_t> out;

  void say(std::vector<uint8_t> bytes) { out.insert(out.end(), bytes.begin(), bytes.end()); }
  void answer(uint16_t command, std::vector<uint8_t> data) {
    std::vector<uint8_t> m = {0xFD, 0xFC, 0xFB, 0xFA, uint8_t(data.size() + 2), 0, uint8_t(command), uint8_t(command >> 8 | 1)};
    m.insert(m.end(), data.begin(), data.end());
    m.insert(m.end(), {4, 3, 2, 1});
    if (noisy) say({0x6E, 2, 0xFD, 0xFC, 0x62, 0xFD, 0xFD});  // other traffic, with bytes that look like a start
    say(m);
  }
  void take(uint8_t b) {
    if (!connected) return;
    in.push_back(b);
    const size_t n = in.size();
    if (n < 12 || in[n - 4] != 4 || in[n - 3] != 3 || in[n - 2] != 2 || in[n - 1] != 1) return;
    std::vector<uint8_t> m;
    m.swap(in);
    if (m[0] != 0xFD || m[1] != 0xFC || m[2] != 0xFB || m[3] != 0xFA || size_t(m[4] | m[5] << 8) != n - 10) return;
    const uint16_t command = m[6] | m[7] << 8;
    if (command == 0xFF) {
      if (m[8] != 1 || m[9] != 0) return;
      configuring = true;
      opened++;
      return answer(command, {0, 0, 3, 0, 0, 0x80});
    }
    if (!configuring) { ignoredCommands++; return; }
    static const uint16_t keys[6] = {5, 0x0A, 6, 2, 0x0C, 0x0B};
    if (command == 0xFE) {
      configuring = false;
      return answer(command, {0, 0});
    }
    if (command == 0x71) {
      std::vector<uint8_t> values = {0, 0};
      for (size_t at = 8; at + 1 < n - 4; at += 2)
        for (int k = 0; k < 6; k++)
          if (keys[k] == (m[at] | m[at + 1] << 8)) for (int s = 0; s < 32; s += 8) values.push_back(settings[k] >> s);
      return answer(command, values);
    }
    if (command == 0x70) {
      for (size_t at = 8; at + 5 < n - 4; at += 6)
        for (int k = 0; k < 6; k++)
          if (keys[k] == (m[at] | m[at + 1] << 8)) settings[k] = m[at + 2] | m[at + 3] << 8 | m[at + 4] << 16 | uint32_t(m[at + 5]) << 24;
      writes++;
      return answer(command, {0, 0});
    }
    if (command == 0x09) {
      if (m[8] != 2 || m[10] != 1 || m[12] != 120) return;
      taught++;
      teachFrom = millis() | 1;
      teachTold = -1;
    }
  }
  void tick() {
    if (!teachFrom || !teachable || !connected) return;
    int percent = (millis() - teachFrom) / 1200;
    if (percent > 100) percent = 100;
    if (percent == teachTold) return;
    teachTold = percent;
    say({0xF4, 0xF3, 0xF2, 0xF1, 3, 0, 3, uint8_t(percent), 0, 0xF8, 0xF7, 0xF6, 0xF5});
    if (percent == 100) teachFrom = 0;
  }
};
extern FakeRadar fakeRadar;

struct FakeSerial {
  bool isOpen = false;
  uint32_t openMs = 0;
  int rx = D7, tx = D6;  // as on the XIAO unless setPins() changes them
  void setPins(uint8_t rxPin, uint8_t txPin) { rx = rxPin; tx = txPin; }
  void begin(uint32_t baud) { isOpen = baud == 115200; fakeRadar.out.clear(); }
  void end() { isOpen = false; }
  explicit operator bool() const { return isOpen; }
  int available() { return isOpen && rx == D0 ? int(fakeRadar.out.size()) : 0; }
  int read() { const int b = fakeRadar.out.front(); fakeRadar.out.pop_front(); return b; }
  void write(const uint8_t* data, size_t size) { if (isOpen && tx == D6) for (size_t i = 0; i < size; i++) fakeRadar.take(data[i]); }
  void flush() {}
};
extern FakeSerial Serial1;

inline void delay(uint32_t ms) {
  fakeMs += ms;
  if (Serial1.isOpen) Serial1.openMs += ms;
  fakeRadar.tick();
}
extern bool fakePulledDown, fakeLineQuiet;
inline void pinMode(uint8_t pin, uint8_t mode) { if (pin == D7) fakePulledDown = mode == INPUT_PULLDOWN; }
inline void digitalWrite(uint8_t pin, uint8_t level) { if (pin == D6) fakeLineQuiet = level == HIGH; }
inline int digitalRead(uint8_t pin) {
  if (pin == D0) return HIGH;  // the radio board pulls it up
  return pin == D7 && fakePulledDown && fakeRadar.connected && !fakeRadar.configuring && fakeRadar.someone ? HIGH : LOW;
}
