# Room Presence Sensor

A battery sensor that tells you whether somebody is in a room, meant to notice a person who sits still and reads, works or sleeps. You can print and build it yourself.

| Ready to hang | Battery pack tipped out to charge |
|---|---|
| ![The sensor, with a fine line around the radar's window beside the battery pack](docs/images/presence_sensor.png) | ![The battery pack tipped out of the case](docs/images/pack_out.png) |

The case is 83 × 75 × 24 mm, and 1.4 mm longer where the latch holds on. The radar sits behind the square on the lid, so there is no hole and no lens.

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!IMPORTANT]
> This is a proof of concept, meant for a company to take and develop into a finished product. The program compiles and its logic is tested on a computer against a pretend radar, but nothing has been printed, wired or run on real boards yet. Have someone qualified check the design and the wiring before you use it.

## What it does

- **Notices people who sit still.** An infrared motion sensor needs a movement. This one has a small 24 GHz radar that also picks up tiny movements, such as breathing. Its maker states up to 4 m for a person at rest.
- **Tells you when somebody comes in,** normally within a few seconds.
- **Tells you when the room is empty,** five minutes after it last saw somebody. You can choose from 1 minute to 4 hours.
- **Learns your room,** so that a ceiling fan or a curtain is less likely to look like a person.
- **Takes no pictures and hears nothing.**
- **Should run for about 9 months on one charge,** or 3 months if the radar always draws the most that its maker states. The battery pack snaps out and charges from a USB charger. [More below](#battery).
- **Uses the home receiver or LoRaWAN.** It reports to the [LoRa Receiver](https://github.com/boodskap/lora-receiver), which can pass the readings on to [Boodskap](https://boodskap.io), an IoT platform, or to a LoRaWAN gateway. You can switch later without opening it.

```mermaid
flowchart LR
  D[Somebody is in the room] --> S[Presence sensor]
  S -- LoRa --> R[Home receiver]
  S -- LoRaWAN --> G[Gateway and network server]
  R -- home Wi-Fi --> B[Boodskap]
  G --> B
```

> [!CAUTION]
> This is a convenience for lights, fans and air conditioning. It is not a burglar alarm, and it must not be relied on to notice a person in need of help, to look after a child or a patient, or to tell that a room is empty before something dangerous starts. It can miss somebody, and a message can be late or lost.

### Presence or motion?

| | This sensor | [Motion sensor](https://github.com/boodskap/motion-sensor) |
|---|---|---|
| Person sitting still | meant to notice | not noticed |
| Hot room, near 35 °C | should make no difference | sees people badly |
| Ceiling fan, moving curtain | can look like a person | hardly matters, unless warm air moves |
| Sees through thin walls and doors | yes, so it needs care | no |
| Calculated battery life | about 9 months (3 to 13) | 9 to 15 months |

## How it fits together

![Cutaway of the presence sensor on a wall, with the lid and the battery pack cut open to show the radar, the radio, the battery and the charger board](docs/images/cutaway.png)

![Exploded view of the presence sensor with every main part named](docs/images/exploded.png)

The pictures are drawn from the 3D model. Small details on the bought boards are simplified, and wires, screws, contacts and the antenna are left out.

## Parts and cost

About **₹2,680** for one sensor wired by hand, before delivery. The optional [circuit board](#circuit-board) and its parts are extra. Prices come from Indian shops' pages and listings in December 2026, and those marked "est." are our estimates. The home receiver is separate and costs about ₹3,100. One receiver serves all your sensors.

| Part | About ₹ |
|---|---|
| Seeed XIAO nRF52840 with Wio-SX1262 radio and antenna, sold as a kit ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1,519 |
| Hi-Link **HLK-LD2410S** radar module, with pins ([IndiaMART listing](https://www.indiamart.com/proddetail/hlk-ld2410s-module-2854342978833.html), ₹354 and tax) | 420 |
| LiPo cell 103450, 3.7 V 1800 mAh, with protection board, at most 50.5 mm long over everything ([Probots](https://probots.co.in/3-7v-1800mah-lipo-battery-103450-open-ended.html)) | 339 |
| TP4056 charger board, USB-C, with protection: B+, B−, OUT+ and OUT− pads ([Robocraze](https://robocraze.com/products/tp4056-battery-charger-c-type-module-with-protection-1)). Or our own [board with a temperature sensor](https://github.com/boodskap/lora-receiver/tree/main/hardware/battery-pack-pcb), which stops charging when the cell is too hot or cold. Nobody has made or tested that one yet | 18 |
| Magnetic spring contact pair, 2-pin ([Probots](https://probots.co.in/2p-magnetic-spring-loaded-pogo-pin-male-female-connector-socket-2-54-mm-pitch-dip.html)) | 149 |
| Electrolytic capacitor 100 µF, 10 V or more, about 5 × 11 mm | 5 (est.) |
| Ceramic capacitor 100 nF | 2 (est.) |
| M2.5 × 8 mm screws: 3 pan head, 4 countersunk | 30 (est.) |
| Four wall screws with plugs: two 4 mm pan head, two 3.5 mm countersunk | 20 (est.) |
| About 65 g of PETG or ASA filament | 80 (est.) |
| Wire, heat-shrink tube, foam tape, hot glue, epoxy | 100 (est.) |

> **The battery cell's length:** ask the shop for it or measure it before you buy several: many are 51 to 54 mm and do not fit. Never press, bend or fold a cell to make it fit. If yours is longer, take type 103048 (48 x 30 x 10 mm, about 1500 mAh) or 103040 (40 x 30 x 10 mm, 1200 mAh), also with a protection board. The battery then lasts about a sixth or a third less.

> [!WARNING]
> **The letter S matters.** The LD2410, LD2410B and LD2410C look alike, and shops mix them up. They need 5 V and draw about 80 mA, which would empty this battery in less than a day. The LD2410S is a square board of 20 × 20 mm for 3.3 V. We found only one Indian seller that names it, so ask for the exact model before you pay.

## Printing

> [!TIP]
> Measure the spring contacts, the charger board and the battery cell first. If yours differ, change `contact_l` and `contact_w` in [`case.part.txt`](hardware/source/case.part.txt) and `board_l` in [`pack.part.txt`](hardware/source/pack.part.txt). The pack is made for a cell of 50 × 34 × 10 mm and leaves about 2 mm above it, because these cells vary and swell a little with age. Do not press in a larger one.

Use PETG or ASA with 4 walls and 0.2 mm layers. Nothing needs supports, and the files already lie the right way up. The lid lies on its outer face, so its first four layers are the radar's window. PLA is not a good choice, because the charger gets warm and the latch bends often.

| File in [`hardware/stl`](hardware/stl) | Copies |
|---|---|
| `case.stl`, `lid.stl` | 1 each |
| `pack_shell.stl`, `pack_cover.stl` | 1 each, and 1 more of each for a spare pack |

[`presence_sensor_plate.3mf`](hardware/presence_sensor_plate.3mf) holds all of them together, and [`presence_sensor.step`](hardware/presence_sensor.step) is for changing them in a CAD program.

**Do not use parts printed from files before 25 December 2026, 11:30 PM India time.** Print all four again: the case is held by four wall screws and is thicker at the latch, the pack has a new latch and deeper screw holes, and the lid leaves room for the circuit board's plug.

**Print one pack shell first and try its latch.** How it lets go was calculated and not tried.

**The window** is 0.8 mm thick, and the radar sits 6.2 mm behind it, half a wavelength of its signal. A lid of 2 mm would be close to the worst thickness: by calculation it throws back about a fifth of the signal each way, against a tenth for 0.8 mm. Use plain filament for the lid. Metallic, carbon-filled or conductive filament, metallic paint and foil stickers would block the radar.

## Wiring

![Wiring diagram with every part named](docs/images/wiring.png)

| From | To |
|---|---|
| Battery pack +, − | XIAO BAT+, BAT− pads |
| Radar 3V3 | 3V3 |
| Radar GND | GND |
| Radar OT1 (it sends) | D0, on the XIAO itself, after the cut below |
| Radar RX (it listens) | D6 |
| Radar OT2 (somebody is there) | D7 |
| 100 µF and 100 nF capacitors | both between the radar's 3V3 and GND, the 100 µF with its + to 3V3 |

The radar sleeps most of the time, but takes short gulps of up to about 120 mA. The capacitors supply part of that, so put them close to the radar.

**Use 3V3 only.** The radar takes 3.0 to 3.6 V.

The radio board uses D1 to D5 and D8 to D10, so leave those free.

### Before you join the two boards

The radio board has a 10 kΩ resistor from D0 to 3V3 and a small button from D0 to GND. They would act on the radar's line, so D0 must not reach the radio board.

1. Solder the battery lead to the BAT pads under the XIAO, because the radio board covers them.
2. **Cut the XIAO's D0 pin** flush with its black plastic strip. D0 is the first pin on the left, seen from above with the USB socket at the top. If the strip is not soldered yet, pull that one pin out of it instead.
3. Solder the wire for the radar's OT1 to D0 on the XIAO itself.
4. Fit the radio board onto the XIAO. Then measure between D0 and 3V3, **with no battery, no USB and no radar connected.** The meter must not show about 10 kΩ. If it does, D0 still touches the radio board.

> [!IMPORTANT]
> An earlier version of this page had the radar's OT1 on D7 and OT2 on D0. Do not use that wiring, or a program from before this change: a missing radar could look like a person, and the resistor would take 0.33 mA whenever nobody is there. By calculation, that shortens the battery life from about 9 months to about 4. If you wired one that way, swap the two wires, cut the pin and load the new program.

## Circuit board

The pictures of the board are [at the top of this page](#room-presence-sensor).

The board replaces the wiring above. The radio boards are the same bought ones, and the program does not change. You can still wire the sensor by hand instead.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/presence_sensor_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

**What is different from the hand wiring**

- The radar has its own 3.3 V regulator (U3, MCP1700), fed from the battery, because it takes short gulps of up to about 120 mA. The regulator needs about 2 µA for itself, which hardly changes the battery life.
- The XIAO's D0 pin stays whole. The board does not join it to the radio board, so there is nothing to cut.
- A transistor (Q1) is meant to keep a reversed battery away from the XIAO. Check the polarity with a meter all the same.

**Ordering.** Send [`presence_sensor_gerbers.zip`](hardware/pcb/fabrication/presence_sensor_gerbers.zip) to a board maker: 2 layers, 1.6 mm thick, lead-free finish. The [parts list](hardware/pcb/fabrication/presence_sensor_parts_list.csv) and the placement file are for having the small parts fitted. Choose the shop's part numbers yourself, and check each part's direction in the maker's preview. To review it, start with the [schematic](hardware/pcb/fabrication/presence_sensor_schematic.pdf).

**Check before you order:** the regulator's pins (1 GND, 2 OUT, 3 IN) and its allowed capacitors in Microchip's data sheet, and the height of your kit. We assumed sockets of 8.5 mm on the radio board and 1.2 mm for the thickness of both radio boards.

| Plug | Goes to |
|---|---|
| J1 BATTERY, JST PH, 2 pins | the contacts in the case's tower, + and − as marked |
| J2 RADAR, JST XH, 5 pins, about 8 cm of cable | radar: 3V to 3V3, G to GND, OT1 to OT1, RX to RX, OT2 to OT2 |

**Putting the board together**

1. Solder the small parts, or have the board maker do it. Then solder the two plugs.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Put the XIAO on with the wires through the two inner holes, plus to plus. Check that they touch nothing else, solder the 14 pins and then the two wires.
3. Solder two rows of 7 pins for the radio board. Plug it on **face down, with its button at the end marked BUTTON.** The wrong way round puts the supply on the wrong pins. Fit the antenna.
4. Cut everything under the board to 2 mm or less.
5. Shorten the radar's pins and solder the cable to them. Compare each wire with the names on both boards, because the order is not the same as on every radar cable you can buy.
6. Before any power, check with a meter that BAT+ and GND, 3V3 and GND, 5V and GND, and the radar plug's 3V and G are not joined.
7. Power it from USB first, without battery and radar, and load the program. Unplug USB, check the battery's polarity with a meter, and plug the battery in. Then measure 3.3 V between 3V and G. Take the battery out, plug in the radar, and put the battery back.

Try the radar with the battery in. USB alone may not supply its gulps.

**In the case,** the board lies on three posts and takes three **M2 × 5 mm** screws. A longer one can come through the floor. Put the two wall screws at the ends of the bay in before the board, because it covers them. Keep the radio's antenna flat along the end wall, away from the radar and the battery.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**.
3. Open `firmware/presence_sensor`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

The light on the XIAO blinks green once when the radio works, and red five times when it does not.

## Putting it together

First load the firmware and try everything on the table.

![Left: radar and radio in the open case. Right: the radar in its holder behind the lid](docs/images/inside.png)

These steps are for hand wiring. With the [circuit board](#circuit-board), its own steps replace steps 2 and 4.

1. Glue the spring half of the contacts into the case's tower, with its wires led out through the opening.
2. Cut the XIAO's D0 pin and check it, as described under [Before you join the two boards](#before-you-join-the-two-boards). Solder everything else as in the wiring diagram, with about 8 cm of wire to the radar, so that the lid can come off. Insulate every joint. Shorten the radar's pins if they touch the floor.
3. Lay the radar into the holder behind the lid, **with its two golden antennas and the black chip toward the lid.** Its five pins point into the case. The board rests on three small steps. Fix it with a little hot glue at the guides, and keep glue, wires and tape out of the space between the board and the window.
4. **Screw the case to the wall first** ([Hanging it up](#hanging-it-up)), because the electronics cover two of its four screws. Try everything on the table before that. Then stick in the radio at the other end, with the reset button and the USB socket up. Keep its antenna flat along the end wall beside it, as far from the radar as it goes, and away from the battery. Keep all wires behind the radar, not in front of it. Screw on the lid.
5. Wire the pack: cell red to B+, black to B−, OUT+ and OUT− to the flat half of the contacts. Keep the cell's bare wires apart all the time, and do not solder onto the cell itself.
6. **Before you glue the pack's contacts, check with a meter that plus meets plus, and that the magnets attract.** Let this half find its place on the other one, and then glue it. Screw on the pack's cover with the three pan head screws.
7. Put the pack's two tabs into the slots, and press the other end down until it clicks.

**Test it.** Wait a minute, walk in front of it, and check that the receiver shows `presence` as yes. Then leave the room for ten minutes: it must change to no. `sensor_fault` must stay no.

### Hanging it up

The radar looks straight out of the lid, up to about 60° to each side. The maker recommends a wall, 1.5 to 2 m high, and states up to 4 m for a person at rest and 8 m or more for one who walks. Nobody has measured that with this case yet.

1. Choose a wall that faces the sofa, desk or bed, at most 3 to 4 m away.
2. Keep ceiling fans, table fans, AC outlets, curtains and large plants out of its view as well as you can. Point it away from mirrors and large metal surfaces.
3. **It sees through thin walls, wooden doors and glass,** and weakly to the back. Do not hang it on a thin wall with a corridor or a neighbour behind it, and set how far it looks (below).
4. Fix the case with **all four screws**: two 4 mm pan head screws behind the pack (32 mm apart), and two 3.5 mm countersunk screws at the ends of the electronics bay (71.6 mm apart). Put the end screws in before the electronics. With only the two behind the pack, a pull at the lid can crack the floor. Mounting tape is not enough.
5. Put the pack in. The sensor starts to look after half a minute.

### Teaching it the empty room

It works without this. Do it when the sensor reports people who are not there, for example because of a fan.

1. Take off the lid's four screws, with the pack in place. Press the XIAO's reset button **once**.
2. You have five minutes. Close the lid, switch on the fans and the AC as usual, leave the room, take pets with you, and close the door.
3. Stay out for eight minutes from the press. The radar then watches the empty room for two minutes and sets its own thresholds.

The radar remembers this without power, so a change of battery does not undo it. **If somebody is in view during those minutes, it learns that this is normal and later misses people.** Then teach it again. The same happens if you press the button on the workbench, so take the pack out again if you did. If the teaching fails, `sensor_fault` says so.

## Setting it up

Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The sensor has its own card there. Open the card's settings to give it a name.

It reports at once when somebody comes and when the room is empty again, and otherwise every hour to show that it still works:

| Name | Meaning |
|---|---|
| `presence` | whether somebody is there. It is left out for the first half minute after the pack goes in, while it learns the room, and when the radar does not answer |
| `sensor_fault` | the radar does not answer, or the teaching did not finish. The receiver warns about it |
| `count` | how often the room became occupied since the battery pack was put in |
| `battery_mv`, `battery_low` | its battery |

The receiver shows presence, but it does not raise a warning for it. To get a message on your phone, or to switch something, make a rule for `presence` in Boodskap or in your LoRaWAN application.

### Settings

| Name | First value | Meaning |
|---|---|---|
| `period_s` | 3600 | Time between reports when nothing happens |
| `hold_min` | 5 | Minutes without seeing anybody until the room counts as empty, 1 to 240. Choose more if it says "empty" while somebody sleeps or reads |
| `sensitivity` | 6 | How far it looks, 1 to 10 |

| `sensitivity` | 1 | 2 | 3 | 4 | 5 | **6** | 7 | 8 | 9 | 10 |
|---|---|---|---|---|---|---|---|---|---|---|
| Looks as far as, about | 1.4 m | 2.1 m | 2.8 m | 3.5 m | 4.2 m | **4.9 m** | 5.6 m | 6.3 m | 7 m | 7.7 m |

Set it to just short of the wall opposite. That is the best way to leave out what moves behind it. The radar's distances are only good to about 0.35 m.

Change them on the receiver's web page, over LoRaWAN, or by USB: connect the XIAO, open the Arduino IDE's Serial Monitor with line ending "New Line", and type `help`. Closing the Serial Monitor starts the sensor again. A setting sent by radio arrives with the sensor's next report.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The firmware is set to India's IN865 band.

1. Over USB, type `show` to see the DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks.
3. To change a setting, send a downlink on port 1, such as `{"hold_min": 10}`. `{"link": "receiver"}` goes back to the home receiver.

LoRaWAN allows only a little sending each hour. In a busy room some reports are therefore late, and people who came and went can be told in one report. `count` still has them all. A longer `hold_min`, such as 30, makes fewer reports.

## Battery

**Expected life: about 9 months, and only about 3 months in the worst case.** This is a calculation and not a measurement, from about 1500 usable mAh. The radar decides it, and its maker's figures lie far apart:

| Radar draws, on average | Where that comes from | Battery life |
|---|---|---|
| 0.045 mA | the maker's test at the slowest rate, which this program uses, but looking only 0.7 m far | about 13 months |
| **0.12 mA** | **the maker's typical value for an office** | **about 9 months** |
| 0.6 mA | the maker's highest value | about 3 months |

| Use, in the typical case | mAh a day |
|---|---|
| Radar, 0.12 mA all day (0.045 to 0.6 mA) | 2.9 (1.1 to 14.4) |
| The cell's own loss | 1.5 |
| Sleeping, and looking at the radar's output once a second | 0.7 |
| 24 hourly reports | 0.25 |
| The room is used 10 times, which makes 20 reports | 0.2 |
| **Together** | **about 5.6 (3.8 to 17)** |

We found no independent measurement of the radar's current. A larger view, a busy room or a weak radio link may shorten the life, so expect less until you have measured it. Most presence radars are not made for batteries at all: they draw 80 mA and more.

There is no solar panel, because it is too dark in most rooms. To charge:

1. Press the button at the pack's end toward the pack, and lift that end out. Let the pack slide a little toward the button end as it tips, so that its tabs come free. The sensor stays on the wall.
2. Plug a standard USB cable and charger into the pack. It takes two to three hours.
3. Tabs in first, then press the other end down until it clicks.

The sensor sees nothing while the pack is out, and `count` starts again at 0. A second pack makes this short, or you can charge the pack in place. The receiver says when the battery is low. It cannot show that the pack is charging: the light on the charger board does that.

> [!WARNING]
> - Charge where you can see it, on a hard surface, at room temperature. The charger gets warm, so keep its slots open.
> - Do not carry a loose pack with keys or coins. Its contacts are live.
> - Some of these charger boards do not charge from a USB-C to USB-C cable. A USB-A to USB-C cable works.
> - Do not use a swollen, dented or unprotected cell.

## Limits

- **Dry indoor places only.** Rain, or sun through an outside door, is not for this case.
- **A person at rest is hard to see.** Under a thick blanket, behind furniture, turned sideways or more than 4 m away, somebody can be missed. A longer `hold_min` helps.
- **Moving things look like people.** Fans, curtains, plants in a draught, robot vacuums and pets can keep the room "occupied". Teach it the empty room, or make it look less far.
- **The latch is printed plastic.** By simulation, with PETG at 40 °C, the pack should hold against a pull of 20 N (about 2 kg) with a factor of about 2.3 at its catch, the weakest place. The case on its four wall screws reaches about 8. These figures come from the shared indoor case, which this sensor uses unchanged. No printed part was tested, and a poor print can break sooner. Hang the sensor on a wall, not on a ceiling, and out of the reach of small children.
- **It does not count people or tell them apart,** and does not say where they are.
- **For 15 seconds after each report it does not believe the radar,** in case its own radio disturbed it. Somebody who only passes in those seconds is missed.
- **Two of these radars facing each other** can disturb each other.
- **No receiver, no message.** Messages need the receiver, its power and your internet. If the receiver was off, the sensor keeps trying, but it does not tell when somebody came.
- **Privacy.** It tells when people are at home, also when they sleep, and it can see into the next room. Readings to the home receiver are signed, so they cannot be forged without your key, but they are not encrypted. LoRaWAN encrypts them. Tell the people who live or work there, and do not use it to watch somebody in secret.
- **Radio rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. The radar sends at 24 to 24.25 GHz with about 10 mW. Check the rules for both in your country.

## Packaging

![The open box from above, with the room presence sensor and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 160 x 135 x 75 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

**Untested so far:** the print and its snap fit, the wiring, the circuit board, the radio range, the battery life, how well the radar sees through the window, how far it notices a person at rest, how it copes with Indian ceiling fans, whether the LoRa radio disturbs it, whether the 3.3 V supply holds when both draw their peaks together, and years of use.

**What to improve**

- Measure the radar's current first, in real rooms and at different distances, since it decides the battery life.
- Try it with people who sit, read and sleep, with different fans, and count both kinds of mistake over weeks.
- Add an infrared motion part that wakes the radar. That could save much of its current in rooms that are often empty.
- The next board: one with its own certified radio module, the charger and the radar chip, in place of the bought boards on today's [circuit board](#circuit-board).
- A teaching button on the outside, or teaching from the web page. A window shaped and tested for 24 GHz.
- Reading the distance as well, to tell a person from a fan at a known place.
- A battery and charger with a temperature sensor, and a USB-C socket that works with every cable.
- A different key in each unit, set at the factory, and encryption on the home link too.
- Software updates by radio or Bluetooth, and a test jig for the production line.

**What to look at for approval** (a starting point, not legal advice, so ask a test laboratory)

| For | Look at |
|---|---|
| Both radios in India | Equipment Type Approval (ETA) from the WPC wing, for the 865 MHz radio and for the 24 GHz radar |
| Battery in India | BIS registration, IS 16046, which follows IEC 62133 |
| Sending batteries | UN 38.3 |
| Europe | CE marking under the Radio Equipment Directive, with EN 300 220 for the LoRa radio and EN 300 440 for the radar |
| Exposure to radio waves | EN IEC 62311 or EN 62479, for both transmitters together |
| Personal data | Presence in a home or workplace can be personal data. In India, look at the Digital Personal Data Protection Act, 2023 |

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/presence_sensor`](firmware/presence_sensor) | The program. `radar.h` sets up the HLK-LD2410S and teaches it, and `presence_watch.h` decides when a room counts as occupied. Both can be used in other products. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, and the source of the 3D model in `source` |
| [`hardware/pcb`](hardware/pcb) | The circuit board: a KiCad 9 project, a STEP file, and the files for the board maker in `fabrication` |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

The radar's figures and messages come from Hi-Link's *HLK-LD2410S User Manual V1.2* and *Serial Communication Protocol V1.00*. The order of the teaching commands follows open projects that use the module.

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has the MIT license too.
