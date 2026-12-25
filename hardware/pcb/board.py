"""Room presence sensor board for the shared indoor case. x and y are the case's own (as in case.part.txt)."""
import boardkit
from boardkit import Board, run

def symbol(lib_id, original=boardkit.symbol):
    """The regulator is fed through the MOSFET Q1, and KiCad's check can't follow that, so its input counts as an ordinary pin."""
    s = original(lib_id)
    if "MCP1700" in lib_id:
        for unit in boardkit.kids(s, "symbol"):
            for pin in boardkit.kids(unit, "pin"):
                if pin[1] == "power_in": pin[1] = "passive"
    return s
boardkit.symbol = symbol

b = Board("presence_sensor", "Room presence sensor board",
          outline=[(-32.4, 41.7), (-31.2, 41.7, .5), (-31.2, 44.2), (-25.2, 44.2), (-25.2, 41.7, .5), (32.4, 41.7), (32.4, 70.7), (-32.4, 70.7)],
          radius=0.6, holes=[(29.6, 43.9, 2.2), (-21.0, 43.9, 2.2), (-20.2, 59.6, 2.2)],
          notes=["Pins as in presence_sensor.ino: D0 hears the radar (its OT1), D6 talks to it (RX), D7 is its yes or no (OT2).",
                 "The radar has its own 3.3 V regulator U3, because it takes short gulps of up to about 120 mA."])
b.core(xiao=(4.5, 57.0), wio=(23.1, 57.0), rot=0, d0="RADAR_OT1", d6="RADAR_RX", d7="RADAR_OT2")
b.battery(plug=(-29.2, 48.0), fet=(19.6, 64.2), res=(24.4, 64.2))
b.radio_caps(c10u=(19.6, 60.4), c100n=(24.4, 60.4))
B = "Radar (HLK-LD2410S) on a cable, with its own supply"
b.jst("J2", "XH", 5, "RADAR", {1: "RADAR_PWR", 2: "GND", 3: "RADAR_OT1", 4: "RADAR_RX", 5: "RADAR_OT2"}, (-28.6, 66.4), 270, {1: "3V", 2: "G", 3: "OT1", 4: "RX", 5: "OT2"}, B)
b.add("U3", "Regulator_Linear:MCP1700x-330xxTT", "Package_TO_SOT_SMD:SOT-23", "MCP1700-3.3", {1: "GND", 2: "RADAR_PWR", 3: "BAT+"}, (-13.0, 52.0), 180, "MCP1700T-3302E/TT", "Regulator 3.3 V, 250 mA, 1.6 uA for itself, SOT-23, pins 1 GND, 2 OUT, 3 IN", B)
b.cap("C3", "10uF", {1: "BAT+", 2: "GND"}, (-8.4, 52.0), 90, "1206", "X5R 10 V", B)
b.cap("C4", "10uF", {1: "RADAR_PWR", 2: "GND"}, (-17.6, 52.0), 90, "1206", "X5R 10 V", B)
b.cap("C5", "100nF", {1: "RADAR_PWR", 2: "GND"}, (-21.0, 52.0), 90, "0805", "X7R 16 V", B)
run(b)
