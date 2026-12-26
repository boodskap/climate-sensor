# Room Climate Sensor

A small battery sensor that you can print and build yourself. It tells you the temperature and humidity of a room, and warns when it has been damp for so long that mould may grow.

| Closed | Battery pack tipped out to charge |
|---|---|
| ![The closed sensor, with vents in the lid and two sides](docs/images/closed.png) | ![The battery pack tipped out of the case](docs/images/pack_out.png) |

The case is 83 × 75 × 24 mm.

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes. Companies are welcome to take it further: see [To make this a product](#to-make-this-a-product).

## What it does

- **Temperature and humidity** of the room, every 15 minutes.
- **Warns about damp that lasts.** Cooking or a shower does not set it off, but half a day above 75% does.
- **Runs for a long time on one charge.** The battery pack snaps out and charges from a standard USB charger and cable. [More below](#battery).
- **Uses the home receiver or LoRaWAN.** It reports to the [LoRa Receiver](https://github.com/boodskap/lora-receiver), which can pass the readings on to [Boodskap](https://boodskap.io), an IoT platform, or to a LoRaWAN gateway. You can switch later without opening it.
- **Easy to build.** One sensor board with four wires, and no other electronics besides the radio and the battery.

```mermaid
flowchart LR
  A[Air in the room] --> C[Room climate sensor]
  C -- LoRa --> R[Home receiver]
  C -- LoRaWAN --> G[Gateway and network server]
  R -- home Wi-Fi --> S[Boodskap]
  G --> S
```

## When it warns

It reads the air every five minutes. Time above 75% humidity counts up, and time below it counts down at the same pace. At 12 hours the sensor reports `mould_risk` at once. The warning ends after about 6 dry hours.

A wall that is colder than the room is damper than the air in front of it, so mould can start there while the room reads less than 75%. The US Environmental Protection Agency advises keeping indoor humidity [below 60%](https://www.epa.gov/mold/mold-course-chapter-2). In a humid coastal town that is often not possible, and a lower limit would warn all through the monsoon. Choose the limit that suits your home in the [settings](#settings). Our 75% and 12 hours are a starting point, not a tested rule.

The sensor only hints at a risk. It cannot see or smell mould, and it is not a health device.

## How it fits together

![Cutaway of the room climate sensor on a wall, with the sensor board between the vents, the radio and the battery pack](docs/images/cutaway.png)

![Exploded view of the room climate sensor with every part named](docs/images/exploded.png)

The pictures are drawn from the 3D model. Small details on the bought boards are simplified, and the wires, screws, antenna and battery contacts are not drawn.

## Parts and cost

About **₹2,700** before delivery. Prices were on Indian shops' pages in December 2026, and those marked "est." are our estimates. The home receiver is separate and costs about ₹3,100. One receiver serves all your sensors.

| Part | About ₹ |
|---|---|
| Seeed XIAO nRF52840 with Wio-SX1262 radio and antenna, sold as a kit ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1,519 |
| GY-SHT31-D temperature and humidity board ([Probots](https://probots.co.in/gy-sht31-d-digital-temperature-humidity-sensor-module-i2c.html)) | 399 |
| LiPo cell 103450, 3.7 V 1800 mAh, with protection board, at most 50.5 mm long over everything ([Probots](https://probots.co.in/3-7v-1800mah-lipo-battery-103450-open-ended.html)) | 339 |
| TP4056 charger board, USB-C, with protection: B+, B−, OUT+ and OUT− pads ([Robocraze](https://robocraze.com/products/tp4056-battery-charger-c-type-module-with-protection-1)). Or our own [board with a temperature sensor](https://github.com/boodskap/lora-receiver/tree/main/hardware/battery-pack-pcb), which stops charging when the cell is too hot or cold. Nobody has made or tested that one yet | 18 |
| Magnetic spring contact pair, 2-pin ([Probots](https://probots.co.in/2p-magnetic-spring-loaded-pogo-pin-male-female-connector-socket-2-54-mm-pitch-dip.html)) | 149 |
| M2.5 × 8 mm screws: 3 pan head for the pack, 4 countersunk for the lid | 30 (est.) |
| Wall screws with plugs: two 4 mm pan head, two 3.5 mm countersunk | 20 (est.) |
| About 65 g of PETG or ASA filament | 75 (est.) |
| Wire, heat-shrink tube, foam and mounting tape, epoxy | 150 (est.) |

> **The battery cell's length:** ask the shop for it or measure it before you buy several: many are 51 to 54 mm and do not fit. Never press, bend or fold a cell to make it fit. If yours is longer, take type 103048 (48 x 30 x 10 mm, about 1500 mAh) or 103040 (40 x 30 x 10 mm, 1200 mAh), also with a protection board. The battery then lasts about a sixth or a third less.

Boards with an SHT30, SHT35, SHT40, SHT41 or SHT45 work too. The program finds out by itself which one it has. The board needs its own pull-up resistors on SDA and SCL, which boards of this kind normally have. A DHT11, DHT22 or AHT20 does not work with this program.

## Printing

> [!TIP]
> Measure the spring contacts, the charger board and the battery cell before you print. Their sellers do not state every size. If yours differ, change `contact_l` and `contact_w` in [`case.part.txt`](hardware/source/case.part.txt) and `board_l` in [`pack.part.txt`](hardware/source/pack.part.txt). The pack is made for a cell of 50 × 34 × 10 mm and leaves about 2 mm above it, because these cells vary and swell a little with age. Do not press in a larger one. The sensor board's size does not matter much: there is room for one of up to about 20 × 16 mm.

Use PETG or ASA with 4 walls and 0.2 mm layers. Nothing needs supports, and the files already lie the right way up. PLA is not a good choice, because the charger gets warm and the latch bends often.

| File in [`hardware/stl`](hardware/stl) | Copies |
|---|---|
| `case.stl`, `lid.stl` | 1 each |
| `pack_shell.stl`, `pack_cover.stl` | 1 each, and 1 more of each for a spare pack |

[`climate_sensor_plate.3mf`](hardware/climate_sensor_plate.3mf) holds all four parts together, and [`climate_sensor.step`](hardware/climate_sensor.step) is for changing them in a CAD program.

## Wiring

![Wiring diagram with every part named](docs/images/wiring.png)

There is also a [PDF to print](docs/wiring_diagram.pdf).

### First, cut one pin

**Do this before you join the XIAO and the radio board.** The radio board has a 10 kΩ resistor from D0 to 3V3. This sensor keeps D0 at 0 V while it sleeps, so with that pin connected the resistor would drain about 8 mAh a day.

1. Find D0 on the XIAO. It is the first pin on the left, with the USB socket at the top.
2. Cut that pin flush with its black strip, so that it cannot enter the radio board. If the pin strip is not soldered yet, pull that one pin out of it instead.
3. Solder the wire for the sensor board's VIN to D0 on the XIAO itself. Leave its other end free for now.
4. Solder the battery lead to the BAT pads under the XIAO, because the radio board covers them. Then join the two boards.
5. Check with a meter, with no battery and no USB cable connected: measure the resistance between D0 and 3V3 on the XIAO. If it shows about 10 kΩ, D0 still touches the radio board. Take the boards apart and cut the pin shorter.

The sensor also works with the pin left in, so nothing but this check tells you about it, until the battery is empty months too early.

### Then, the wires

| From | To |
|---|---|
| Battery pack +, − | XIAO BAT+, BAT− pads |
| Sensor board VIN (or VCC) | D0, on the XIAO itself |
| Sensor board GND | GND |
| Sensor board SCL | D6 |
| Sensor board SDA | D7 |

VIN goes to D0 and not to 3V3, because the program switches the sensor off between readings. Leave the board's other pins open. The radio board uses D1 to D5 and D8 to D10, so leave those free too.

## Circuit board

The pictures of the board are [at the top of this page](#room-climate-sensor).

The board replaces the wiring above, and the D0 pin is not cut for it. The radio boards are the same bought ones, and the program does not change. You can still wire by hand instead: the case takes both.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/room_climate_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

It is 38.4 × 29 mm and fills only the radio's half of the case, so that the sensor keeps its own air. A transistor on it is meant to protect the XIAO from a reversed battery. The sensor stays on its bought board, because it is calibrated and has to sit between the vents.

| In [`hardware/pcb`](hardware/pcb) | For |
|---|---|
| `room_climate.kicad_pro`, `.kicad_sch`, `.kicad_pcb`, `lib` | Editing in KiCad 9 |
| [`fabrication/room_climate_gerbers.zip`](hardware/pcb/fabrication/room_climate_gerbers.zip) | The board maker: 2 layers, 1.6 mm thick, lead-free finish |
| [Parts list](hardware/pcb/fabrication/room_climate_parts_list.csv) and [placement](hardware/pcb/fabrication/room_climate_placement.csv) | Fitting the small parts. The shop numbers are left empty: choose the parts, and check each one's direction |
| [Schematic](hardware/pcb/fabrication/room_climate_schematic.pdf) and [assembly drawing](hardware/pcb/fabrication/room_climate_assembly_drawing.pdf) | Building and reviewing |

You also need two 1×7 pin rows (2.54 mm), a 2-pin JST PH lead for the battery, and two M2 × 5 mm screws. A longer screw can come through the case's floor.

1. Solder the small parts, or have the board maker do it: Q1, R1, C1 and C2. They lie under the LoRa board. Then solder the battery socket J1.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Put the XIAO on, with these wires through the two inner holes marked + and −. Check that they touch nothing else. Solder its 14 pins and the two wires.
3. Solder the two pin rows for the LoRa board. Plug it on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. **Never plug it onto the XIAO directly here.** Fit the antenna.
4. Solder the sensor board's four wires to J2: VIN, GND, SCL and SDA. Cut every pin under the board to 2 mm or less.
5. Check with a meter that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
6. Power it from USB first, without the battery, and load the program. The USB socket faces the wall of the case, so do this before the board goes in.
7. Check the battery lead's plus and minus with a meter against the marks beside J1. Take USB off, and then plug the battery in.
8. In the case, two M2 screws hold the board at its front, and its back edge rests on the ledge. The antenna goes along the outer wall, away from the board.

We could not confirm the height of the LoRa board's sockets (8.5 mm assumed), the thickness of the two radio boards or the length of their pins. Measure a kit before you order.

The 3D models of the standard parts in the pictures and the STEP file come from KiCad's library (CC BY-SA 4.0, with an exception for designs).

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**. The temperature sensor needs no library.
3. Open `firmware/room_climate`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

A green light on the XIAO blinks once when it starts. Five red blinks mean that the radio was not found.

## Putting it together

These steps are for wiring by hand. With the [circuit board](#circuit-board), leave out the cut, and put the board in where step 4 has the radio.

First [cut the D0 pin and check it](#first-cut-one-pin). Then load the firmware and try everything on the table.

![Inside of the case: the sensor on its pillar between the vents, and the radio behind the inner wall](docs/images/inside.png)

1. Glue the spring half of the contacts into the case's tower, with its wires led out through the opening.
2. Stick the sensor board onto its pillar with a small piece of foam tape. The tiny chip faces up. Keep tape, glue and fingers off it, because the air reaches it through a small hole.
3. Solder everything as in the wiring diagram, and insulate every joint. The battery's and the sensor's wires go through the notch at the top of the inner wall.
4. Stick in the radio on the other side of that wall, between the two round posts, with the antenna flat along the outer wall. The wall keeps warm air from the radio away from the sensor. Screw on the lid.
5. Wire the pack: cell red to B+, black to B−, OUT+ and OUT− to the flat half of the contacts. Keep the cell's bare wires apart all the time, and do not solder onto the cell itself. No screw or wire end may touch the cell.
6. **Before you glue the pack's contacts, check with a meter that plus meets plus, and that the magnets attract.** Let this half find its place on the other one, and then glue it. Screw on the pack's cover.
7. Put the pack's two tabs into the slots, and press the other end down until it clicks.

## Where to put it

- For the climate of the room: on a wall in shade, about 1.5 m up, away from the stove, the AC, windows and fans.
- To watch for mould: in the dampest corner, on an outside wall, behind a cupboard or in the bathroom's anteroom. Not where water splashes.
- Fix it with four screws. Take off the pack and the lid. Two 4 mm pan head screws, with heads under 5 mm high, go behind the pack, 32 mm apart. Two 3.5 mm countersunk screws go into the ends of the other half, 71.6 mm apart. With the first two alone, a pull at the lid could crack the floor. Strong mounting tape is the other way.
- Leave a hand's width free around the vents.

## Check it

1. Put it next to a thermometer you trust for an hour. If it differs, set `offset`: 10 adds 1.0 °C, and −5 takes off 0.5 °C.
2. For the humidity, make a paste of table salt and a little water in a bottle cap. Close it in an airtight box together with the sensor, without letting them touch, and keep the box at room temperature overnight. The air in it settles at about 75%.
3. Leave it in the box, and the mould warning should come after about 12 more hours, or sooner with a smaller `alarm_delay_min`. The air has to be above the limit, so set `threshold` to 65 for this.

## Setting it up

1. Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The sensor has its own card there.
2. Open the card's settings to give it a name and to change how it works. The receiver can also warn when the temperature passes limits that you choose there.

| Name | Meaning |
|---|---|
| `temperature_c` | temperature |
| `humidity_percent` | relative humidity |
| `mould_risk` | whether it has been damp for long |
| `sensor_fault` | the sensor board did not answer three times in a row, so look at its wires. Temperature and humidity are then left out |
| `battery_mv`, `battery_low` | its battery |

### Settings

| Name | First value | Meaning |
|---|---|---|
| `period_s` | 900 | Time between reports. A warning is told at once |
| `threshold` | 75 | Damp above this humidity in %, from 30 to 100 |
| `alarm_delay_min` | 720 | How long it has to be damp before it warns |
| `offset` | 0 | Added to the temperature, in tenths of a degree |

Change them on the receiver's web page, over LoRaWAN, or by USB: connect the XIAO, open the Arduino IDE's Serial Monitor with line ending "New Line", and type `help`. Closing the Serial Monitor starts the sensor again.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The firmware is set to India's IN865 band.

1. Over USB, type `show` to see the DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks.
3. To change a setting, send a downlink on port 1, such as `{"threshold": 70}`. `{"link": "receiver"}` goes back to the home receiver.

## Battery

**Expected life: a little over a year on one charge.** This is a calculation and not a measurement. It takes about 3 mAh a day, half of it the cell's own loss, from about 1500 usable mAh. The sensor board adds almost nothing, because it has power for only a fraction of a second every five minutes. A weak radio link and a hot room shorten the life.

> [!IMPORTANT]
> This life needs [the cut at pin D0](#first-cut-one-pin). Without it the sensor takes about 11 mAh a day instead of 3, and one charge lasts only about four and a half months.

There is no solar panel, because rooms are too dark for one. To charge:

1. Press the button at the pack's end toward the pack, and lift that end out. The sensor stays on the wall.
2. Plug a standard USB cable and charger into the pack's USB-C socket. It takes two to three hours.
3. Tabs in first, then press the other end down until it clicks.

A second pack avoids the gap. You can also charge the pack in place, but the charger's warmth makes the temperature read too high and the humidity too low meanwhile. The receiver says when the battery is low. It cannot show that the pack is charging: the light on the charger board does that.

> [!WARNING]
> - Charge where you can see it, on a hard surface, at room temperature. The charger gets warm, so keep its slots open.
> - Do not carry a loose pack with keys or coins. Its contacts are live.
> - Do not use a swollen, dented or unprotected cell.
> - Keep the pack and loose contacts away from small children. The magnets are dangerous if swallowed.
> - Some of these charger boards do not charge from a USB-C to USB-C cable. A USB-A to USB-C cable works.

## Limits and cautions

- **Accuracy.** The board's sellers state about ±2% humidity. We have not measured how well this sensor reads in its case. It follows a sudden change with a delay, because the air has to come in through the vents.
- **A restart forgets.** The damp time starts again at zero after the battery pack was out or the USB port was used.
- **One spot only.** It knows the air where it hangs, not behind the wardrobe.
- **Not for wet places or outdoors.** The vents let water in.
- **Not a safety or health device,** and not for medicine, food or museum storage without a calibrated instrument beside it.
- **Privacy.** Readings to the home receiver are signed, so they cannot be forged without your key, but they are not encrypted. LoRaWAN encrypts them.
- **Radio rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

## Packaging

![The open box from above, with the room climate sensor and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 160 x 135 x 75 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

What is **untested**: everything on real hardware. That is the fit of the printed parts, the latch and the contacts, the radio's range, the battery life, the accuracy in the case, how fast it follows the room, and whether the mould warning matches real homes.

The case was only **simulated** on the computer: PETG at 40 °C and a pull of 20 N (about 2 kg). The estimated safety factor is 2.9 for the case at the battery latch, 2.3 for the latch's catch, 2.6 for the pack's cover, 2.4 for its two tabs, and 7 for a pull at the lid with all four wall screws. A poor print can break at that pull. Drops, hotter places, wear, wall plugs and mounting tape were not simulated. Print one pack first and try the latch, because its release was calculated and not tried.

What to **improve**:

- One circuit board with its own certified radio module, the sensor chip and the charger, in place of the bought boards on [today's board](#circuit-board). Put the sensor chip on a narrow tongue with slots around it, so that no heat reaches it.
- An injection-moulded case, with a dust filter over the sensor and a test of its delay.
- A battery pack with keyed contacts that cannot be shorted by a coin, a charger with a temperature sensor and a slower current, and a real fuel gauge.
- Calibration of each unit against a reference, with the result kept in the sensor.
- A mould estimate that knows the temperature of the coldest wall, checked in real homes through a monsoon.
- A key for each sensor instead of one for all, encryption on the home link, signed updates, and a damp clock that survives a change of battery.

**Standards and approvals** to look at with a test laboratory. This list is a starting point and not legal advice:

| Subject | Where to look |
|---|---|
| Radio in India | Equipment type approval from the WPC wing, for the 865 to 868 MHz band |
| Radio elsewhere | RED with EN 300 220 in Europe, FCC Part 15 in the USA, which uses another band |
| Battery | IS 16046 / IEC 62133-2 and India's BIS registration, UN 38.3 for transport |
| Electrical safety and EMC | IEC 62368-1, EN 301 489 |
| Materials and waste | RoHS, and India's e-waste and battery waste rules |
| Connected products | ETSI EN 303 645 for security, LoRaWAN certification by the LoRa Alliance |
| Accuracy claims | Calibration by an accredited laboratory, NABL in India |

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/room_climate`](firmware/room_climate) | The program. `room_climate.ino`, `climate_logic.h` and `sht_sensor.h` are about the climate. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, and the source of the 3D model in `source` |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has an MIT license too.
