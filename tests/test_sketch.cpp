// Runs the sketch itself against a pretend radar. Runs on a computer: tests/run.sh
#include <cstdio>

#include "presence_sensor.ino"

uint32_t fakeMs = 0, fakeResetReason = 0;
bool fakePulledDown = false, fakeLineQuiet = false;
uint16_t fakeBatteryMv = 4000;
int32_t fakeHoldMin = -1, fakeSensitivity = -1;
FakeRadar fakeRadar;
FakeSerial Serial1;

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

static bool receiverThere = true, radioSetsItOff = false;
static int early = 0;
static uint32_t lastRoundAt = 0, falseUntil = 0;
static sensorlink::Report last;
static void round() {
  last = sensorlink::Report();
  measure(last, 25);
  delay(400);  // the radio
  if (radioSetsItOff) {
    fakeRadar.someone = true;
    falseUntil = millis() + 12000;
  }
  reported(receiverThere);
  lastRoundAt = millis();
}
// Sleeps as sensor_node.h does, and sends an early report no sooner than 5 s after the last one.
static void sleepMs(uint32_t ms) {
  const uint32_t start = millis();
  while (millis() - start < ms) {
    if (falseUntil && millis() > falseUntil) {
      fakeRadar.someone = false;
      falseUntil = 0;
    }
    if (reportNow() && millis() - lastRoundAt >= 5000) {
      early++;
      round();
    }
    delay(SLEEP_STEP_MS);
  }
}
static const uint32_t MIN = 60000;
static bool says(bool someone, bool fault, int count) {
  return last.values.count == 3 && last.values.list[0].code == sensorlink::kPresence &&
         last.values.get(sensorlink::kPresence, -1) == someone && last.values.get(sensorlink::kSensorFault, -1) == fault &&
         last.values.get(sensorlink::kCount, -1) == count;
}
static void powerUp(uint32_t resetReason) {
  fakeResetReason = resetReason;
  watch = PresenceWatch();
  radarWorks = teachingFailed = false;
  stepsSet = 0;
  checkedAt = millis();
  early = 0;
  setup();
  round();
}

int main() {
  // Power-up: nothing is said about the room while the radar settles. Then it is set up once.
  fakeRadar.someone = true;
  powerUp(0);
  CHECK(last.values.count == 1 && last.values.get(sensorlink::kCount, -1) == 0);
  sleepMs(25000);
  CHECK(early == 0 && fakeRadar.opened == 0);
  sleepMs(10000);
  CHECK(early == 1 && says(true, false, 1));
  const uint32_t wanted[6] = {7, 0, 10, 5, 5, 5};
  CHECK(fakeRadar.writes == 1 && memcmp(fakeRadar.settings, wanted, sizeof(wanted)) == 0);
  CHECK(!fakeRadar.configuring && !Serial1.isOpen && fakeLineQuiet && fakeRadar.ignoredCommands == 0);

  // Somebody who sits still for hours is one event. The radar is not disturbed meanwhile.
  sleepMs(5 * 60 * MIN);
  CHECK(early == 1 && fakeRadar.opened == 1);
  // The radar loses them now and then, for less than the hold time
  for (int i = 0; i < 10; i++) {
    fakeRadar.someone = false;
    sleepMs(4 * MIN);
    fakeRadar.someone = true;
    sleepMs(MIN);
  }
  CHECK(early == 1);
  // They leave: told after five minutes
  fakeRadar.someone = false;
  sleepMs(4 * MIN + 50000);
  CHECK(early == 1);
  sleepMs(20000);
  CHECK(early == 2 && says(false, false, 1));

  // An empty room: the radar is asked once an hour whether it works, but nothing is written again
  early = 0;
  const int opened = fakeRadar.opened;
  const uint32_t openMs = Serial1.openMs;
  sleepMs(10 * 60 * MIN);
  CHECK(early == 0 && fakeRadar.opened - opened >= 9 && fakeRadar.opened - opened <= 10 && fakeRadar.writes == 1);
  CHECK(Serial1.openMs - openMs < 2000);

  // Somebody comes in: told within two seconds
  fakeRadar.someone = true;
  sleepMs(2000);
  CHECK(early == 1 && says(true, false, 2));
  fakeRadar.someone = false;
  sleepMs(6 * MIN);
  CHECK(early == 2 && says(false, false, 2));

  // A signal that the LoRa radio itself causes is not a person, and does not keep one there
  radioSetsItOff = true;
  early = 0;
  round();
  sleepMs(60 * MIN);
  CHECK(early == 0 && says(false, false, 2));
  fakeRadar.someone = true;
  sleepMs(3000);
  radioSetsItOff = false;
  sleepMs(10 * MIN);
  CHECK(early == 2 && says(false, false, 3));

  // Somebody who comes in during those seconds and stays is still seen
  early = 0;
  round();
  fakeRadar.someone = true;
  sleepMs(20000);
  CHECK(early == 1 && says(true, false, 4));

  // Changed settings: how far it looks, and how long the room stays occupied
  fakeSensitivity = 10;
  sleepMs(2000);
  CHECK(fakeRadar.settings[0] == 11 && fakeRadar.writes == 2 && early == 1);
  fakeSensitivity = 1;
  sleepMs(2000);
  CHECK(fakeRadar.settings[0] == 2 && fakeRadar.writes == 3 && early == 1);
  fakeSensitivity = -1;
  sleepMs(2000);
  CHECK(fakeRadar.settings[0] == 7);
  fakeHoldMin = 60;
  fakeRadar.someone = false;
  sleepMs(50 * MIN);
  CHECK(early == 1);
  fakeHoldMin = 1;
  sleepMs(2000);
  CHECK(early == 2 && says(false, false, 4));
  fakeHoldMin = -1;

  // The radar's wire comes off: a fault instead of an "empty" room, and it recovers by itself
  early = 0;
  fakeRadar.connected = false;
  sleepMs(70 * MIN);
  CHECK(early == 1 && last.values.count == 2 && last.values.get(sensorlink::kSensorFault, -1) == 1);
  CHECK(!Serial1.isOpen);
  fakeRadar.connected = true;
  sleepMs(11 * MIN);
  CHECK(early == 2 && says(false, false, 4));

  // Visits while the receiver was off: the count tells them afterwards
  receiverThere = false;
  fakeRadar.someone = true;
  sleepMs(MIN);
  fakeRadar.someone = false;
  sleepMs(10 * MIN);
  receiverThere = true;
  sleepMs(10000);
  CHECK(says(false, false, 5));

  // An empty battery sends nothing
  early = 0;
  fakeBatteryMv = 3200;
  fakeRadar.someone = true;
  sleepMs(20000);
  CHECK(early == 0);
  fakeBatteryMv = 4000;
  sleepMs(2000);
  CHECK(early == 1 && says(true, false, 6));

  // The board's clock goes back to 0 at 4194303999 ms. The room does not become empty because of it.
  early = 0;
  fakeMs = 4194300000u;
  lastRoundAt = millis() - 60000;
  look();
  fakeRadar.someone = false;
  sleepMs(3000);
  fakeMs = 0;
  lastRoundAt = 0;
  sleepMs(3 * MIN);
  CHECK(early == 0);
  sleepMs(3 * MIN);
  CHECK(early == 1 && says(false, false, 6));

  // A restart by the program itself teaches nothing, also not after the button started the bootloader
  CHECK(fakeRadar.taught == 0);
  powerUp(POWER_RESETREAS_SREQ_Msk);
  sleepMs(10 * MIN);
  powerUp(POWER_RESETREAS_SREQ_Msk | POWER_RESETREAS_RESETPIN_Msk);
  sleepMs(10 * MIN);
  CHECK(fakeRadar.taught == 0 && says(false, false, 0));

  // The reset button: five minutes to leave, two to learn, and then it works as before
  powerUp(POWER_RESETREAS_RESETPIN_Msk);
  fakeRadar.someone = true;  // whoever hangs it up
  sleepMs(4 * MIN + 50000);
  CHECK(fakeRadar.taught == 0 && early == 0);
  fakeRadar.someone = false;
  sleepMs(MIN);
  CHECK(fakeRadar.taught == 1 && early == 0 && !fakeRadar.configuring);
  sleepMs(2 * MIN);
  CHECK(early == 1 && says(false, false, 0) && !Serial1.isOpen);

  // Learning that never ends, and a radar that does not answer: both are told as a fault
  fakeRadar.teachable = false;
  powerUp(POWER_RESETREAS_RESETPIN_Msk);
  sleepMs(10 * MIN);
  CHECK(fakeRadar.taught == 2 && early == 1 && says(false, true, 0) && !Serial1.isOpen);
  fakeRadar.teachFrom = 0;
  fakeRadar.connected = false;
  powerUp(POWER_RESETREAS_RESETPIN_Msk);
  sleepMs(6 * MIN);
  CHECK(early == 1 && last.values.count == 2 && last.values.get(sensorlink::kSensorFault, -1) == 1);

  std::printf(failures ? "%d checks failed\n" : "All presence sensor checks passed\n", failures);
  return failures != 0;
}
