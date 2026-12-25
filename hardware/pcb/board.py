"""Room climate sensor board. It fills only the radio's half of the case. x and y are the case's own (as in case.part.txt)."""
from boardkit import Board, run
b = Board("room_climate", "Room climate sensor board",
          outline=[(-6.6, 41.7), (31.8, 41.7), (31.8, 70.7), (-6.6, 70.7)],
          radius=0.6, holes=[(-4.2, 43.9, 2.2), (29.2, 43.9, 2.2)],
          texts=[(t, 12.6 + 2.54 * i, 45.1, {"size": 0.8}) for i, t in enumerate(("VIN", "GND", "SCL", "SDA"))] +
                [("+", -2.0, 46.3), ("-", 6.0, 44.9), ("BATTERY", 8.3, 46.6, {"size": 0.8}), ("SENSOR", 24.0, 43.2, {"size": 0.8})],  # clear of the XIAO, which hides the automatic names
          notes=["Pins as in room_climate.ino: D0 powers the sensor board (HIGH = on), D6 SCL, D7 SDA.",
                 "The sensor board brings its own pull-up resistors on SCL and SDA."])
b.core(xiao=(3.4, 58.2), wio=(22.0, 58.2), rot=0, d0="SENSOR_VIN", d6="SCL", d7="SDA")
b.battery(plug=(1.4, 44.9), fet=(18.5, 65.4), res=(23.3, 65.4))
b.radio_caps(c10u=(18.5, 61.6), c100n=(23.3, 61.6))
b.wires("J2", 4, "SENSOR", {1: "SENSOR_VIN", 2: "GND", 3: "SCL", 4: "SDA"}, (12.6, 43.2), 90, None, "Temperature and humidity sensor board")
run(b)
