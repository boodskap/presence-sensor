// Room presence sensor: Seeed XIAO nRF52840 + Wio-SX1262 + an HLK-LD2410S radar. It tells the home
// receiver or a LoRaWAN gateway at once when somebody comes into a room, and when the room is empty
// again. A person who only breathes is meant to count too. The radar's messages are in radar.h, and
// when a room counts as occupied is in presence_watch.h. Sleeping, radio, LoRaWAN and settings are
// in sensor_node.h, which every sensor product shares.
#include "sensor_node.h"

#include "presence_watch.h"
#include "radar.h"

// The Wio-SX1262 board pulls D0 up to 3V3 with 10 kOhm. So the radar's yes-or-no output must not go
// there: a missing radar would look like a person, and an empty room would cost 0.33 mA. The
// radar's serial line rests high, so it may.
Radar radar(Serial1, /*someonePin=*/D7, /*rxPin=*/D0, /*txPin=*/D6);
PresenceWatch watch;

// What the radar is busy with
enum Phase : uint8_t { kSettling, kLeaving, kTeaching, kWatching };
Phase phase = kSettling;
uint32_t phaseFrom = 0;

constexpr uint32_t SETTLE_MS = 30000;        // after power-up
constexpr uint32_t LEAVE_MS = 5 * 60000UL;   // to close the case, hang it up and leave the room
constexpr uint32_t TEACH_MS = 200000;        // it should take 120 s
constexpr uint32_t CHECK_MS = 3600000;       // how often the radar is asked whether it still works
constexpr uint32_t RETRY_MS = 10 * 60000UL;  // and when it did not answer

bool radarWorks = false;
bool teachingFailed = false;
uint8_t stepsSet = 0;     // how far the radar was told to look, 0 before the first time
uint32_t checkedAt = 0;

void enter(Phase next) {
  phase = next;
  phaseFrom = millis();
}

void prepareSensor() {
  radar.begin();
  // The XIAO's reset button, and only that, starts the teaching. Putting in the pack, a new program
  // or a changed setting does not, so what was learned stays.
  const uint32_t why = readResetReason();
  const bool button = (why & POWER_RESETREAS_RESETPIN_Msk) && !(why & POWER_RESETREAS_SREQ_Msk);
  enter(button ? kLeaving : kSettling);
}

void checkRadar(uint8_t steps) {
  radarWorks = radar.setUp(steps);
  stepsSet = steps;
  checkedAt = millis();
  LOG("Radar: %s\n", radarWorks ? "works" : "no answer");
}

void look() {
  const uint32_t inPhase = millis() - phaseFrom;
  switch (phase) {
    case kSettling:
      if (inPhase >= SETTLE_MS) enter(kWatching);
      break;
    case kLeaving:
      if (inPhase < LEAVE_MS) break;
      teachingFailed = !radar.startTeaching();
      enter(teachingFailed ? kWatching : kTeaching);
      break;
    case kTeaching: {
      const bool done = radar.taught() >= 100;
      if (!done && inPhase < TEACH_MS) break;
      radar.stopTeaching();
      teachingFailed = !done;
      enter(kSettling);
      break;
    }
    case kWatching:
      break;
  }
  if (phase != kWatching) {
    watch.cannotLook(false);
    return;
  }

  const uint8_t steps = setting(sensorlink::kSensitivity) + 1;
  // While it sees somebody it obviously works. Asking makes it look away for a moment.
  const uint32_t since = millis() - checkedAt;
  const bool due = radarWorks ? since >= CHECK_MS && !radar.someone() : since >= RETRY_MS;
  if (steps != stepsSet || due) checkRadar(steps);
  if (radarWorks) watch.look(radar.someone(), setting(sensorlink::kHoldMin) * 60000UL);
  else watch.cannotLook(true);
}

// sensor_node.h asks this every SLEEP_STEP_MS while the sensor sleeps.
bool reportNow() {
  look();
  return phase == kWatching && watch.news() && readBatteryMv() >= BATTERY_STOP_MV;
}

void measure(sensorlink::Report& report, float) {
  look();
  watch.sending();
  if (watch.ready()) report.values.add(sensorlink::kPresence, watch.present());
  if (watch.ready() || watch.fault()) report.values.add(sensorlink::kSensorFault, watch.fault() || teachingFailed);
  report.values.add(sensorlink::kCount, watch.times());
}

void reported(bool delivered) { watch.sent(delivered); }

void setup() { beginNode(); }
void loop() { runNode(); }
