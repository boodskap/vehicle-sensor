"""Vehicle sensor board for the shared solar case. x and y are the case's own (middle of the base = 0, 0)."""
from boardkit import Board, run
b = Board("vehicle_sensor", "Vehicle sensor board", version="0.2",
          outline=[(7.9, -20), (34, -20, 4.5), (34, 20, 4.5), (-17.9, 20), (-17.9, -1.5), (7.9, -1.5, 0)],
          notes=["Pins as in vehicle_sensor.ino: D6 SCL, D7 SDA of the magnetic sensor. D0 is free.",
                 "The magnetic sensor is not on this board: it sits in its own pod, at least 30 cm away."])
# 1.5 mm further in than on the shared example: its outer pins would touch the tray's screw heads at (31, 15.5) and (31, -15.5)
b.core(xiao=(20.1, 9.6), wio=(20.1, -9.0), rot=-90, d0=None, d6="SCL", d7="SDA")
b.battery(plug=(-15.3, 14.0), fet=(13.7, 10.4), res=(13.9, 6.8))
b.solar(panel=(-7.8, 13.9), switch=(0.6, 13.9), zener=(16.1, -6.4), schottky=(19.7, -6.4), zener_rot=90, schottky_rot=90)
B = "Magnetic sensor in its pod"
# Four pins, so that neither the panel (2) nor the heat switch (3) fits here
b.jst("J4", "XH", 4, "SENSOR", {1: "OUT_3V3", 2: "GND", 3: "OUT_SCL", 4: "OUT_SDA"}, (-13.6, 3.0), 0, {1: "3V", 2: "G", 3: "CL", 4: "DA"}, B)
# In case the bought sensor board has no pull-up resistors, or weak ones. They take no current while the sensor sleeps.
b.res("R2", "10k", {1: "+3V3", 2: "SCL"}, (0.4, 5.1), 0, block=B)
b.res("R3", "10k", {1: "+3V3", 2: "SDA"}, (0.4, 2.6), 0, block=B)
b.cap("C3", "10uF", {1: "OUT_3V3", 2: "GND"}, (5.6, 4.0), 90, "0805", "X5R 10 V", B)
# Right at the plug, before any resistor: takes static and the spikes that lightning nearby puts on the cable
b.add("U3", "Power_Protection:USBLC6-2SC6", "Package_TO_SOT_SMD:SOT-23-6", "USBLC6-2SC6", {1: "OUT_SCL", 2: "GND", 3: "OUT_SDA", 4: "OUT_SDA", 5: "OUT_3V3", 6: "OUT_SCL"}, (-1.3, 8.1), 0, "USBLC6-2SC6", "Protection against static and surges for two wires, SOT-23-6", B)
b.res("R4", "100", {1: "SCL", 2: "OUT_SCL"}, (2.2, 8.15), 90, block=B)
b.res("R5", "100", {1: "SDA", 2: "OUT_SDA"}, (0.4, -0.2), 0, block=B)
b.res("R6", "47", {1: "+3V3", 2: "OUT_3V3"}, (5.8, 7.9), 0, "1206", B)
b.radio_caps(c10u=(27.9, -5.0), c100n=(24.0, -9.2), rot10=90)
run(b)
