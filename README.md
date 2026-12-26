# Vehicle Sensor

A small solar sensor that you can print and build yourself. It stands beside the drive and tells you when a car comes in or leaves. It feels the steel of the car with a magnetic sensor, so it takes no pictures and needs no wires in the ground.

![Seen from above: a car on the drive, and the post with the sensor pod half a metre from its side. The pod belongs away from gates, the street, power cables and posts that sway](docs/images/where_it_goes.png)

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes.

> [!CAUTION]
> **Not for controlling a gate, a garage door or a barrier.** It can miss a car, and it does not notice people, children or animals at all. A gate that trusts it could close on somebody. It is no burglar alarm either.

## What it does

- **Tells you when a car comes and when it has gone,** normally within some seconds.
- **Counts the cars,** so a visit is not lost if the receiver was off for a while.
- **Knows a parked car from an empty drive.** It says yes for as long as the car stands there, up to three days.
- **Works in the dark, in rain and in fog.** It sees nothing and hears nothing.
- **Runs on sunlight.** By our calculation the battery alone lasts about [three months](#battery).
- **Checks itself** every minute, and says so when its magnetic sensor fails.
- **Uses the home receiver or LoRaWAN.** It reports to the [LoRa Receiver](https://github.com/boodskap/lora-receiver), which can pass the readings on to [Boodskap](https://boodskap.io), an IoT platform, or to a LoRaWAN gateway. You can switch later without opening it.

```mermaid
flowchart LR
  C[Car on the drive] -. bends the Earth's magnetic field .-> M[Sensor pod, low on the post]
  M -- cable --> S[Solar case, up in the sun]
  S -- LoRa --> R[Home receiver]
  S -- LoRaWAN --> G[Gateway and network server]
  R -- home Wi-Fi --> B[Boodskap]
  G --> B
```

## Contents

[How it fits together](#how-it-fits-together) · [How it notices a car](#how-it-notices-a-car) · [Parts and cost](#parts-and-cost) · [Printing](#printing) · [Wiring](#wiring) · [Circuit board](#circuit-board) · [Loading the firmware](#loading-the-firmware) · [Putting it together](#putting-it-together) · [Finding the place](#finding-the-place) · [Setting it up](#setting-it-up) · [LoRaWAN](#using-a-lorawan-gateway) · [Battery](#battery) · [Limits](#limits) · [Packaging](#packaging) · [To make this a product](#to-make-this-a-product)

## How it fits together

![Cutaway of the vehicle sensor on a wooden post: the open solar case on its bracket, and the pod with the magnetic sensor lower down, joined by a cable that hangs in a loop](docs/images/cutaway.png)

![Exploded view of the vehicle sensor with every part named](docs/images/exploded.png)

The pictures are drawn from the 3D model. Small details on the bought boards are simplified, and your sensor board may look different. The pod is drawn close to the case to fit the picture, and may go lower.

**Why two housings?** The current from the solar panel, the battery and the steel screws of the case all disturb a magnetic sensor. In its own pod, at least 30 cm away, it is left in peace. The pod can also be low, near the car, while the panel is up in the sun. The pod has no screws of its own near the sensor: its lid is held by silicone, and the two screws that fix it to the post are 45 mm from the middle.

## How it notices a car

A car is more than a tonne of steel, which bends the Earth's magnetic field around it. The sensor learns the field of the empty drive, looks at it twice a second, and tells you when it has changed by more than a limit. Slow changes over the day are followed.

A study from 1978 ([J. H. Marshall, IEEE](https://scholarsmine.mst.edu/ele_comeng_facwork/4942/)) found that a typical American car acts like a magnet of about 200 A·m². With that number, our computer test gives these distances from the pod to the **middle** of a car that drives past at walking speed:

| `sensitivity` | Change it needs | Noticed up to about |
|---|---|---|
| 4 | 42 mG | 1.7 m |
| 6 | 20 mG | 2.2 m |
| 7, the first setting | 14 mG | 2.5 m |
| 8 | 10 mG | 2.8 m |
| 10 | 5 mG | 3.5 m |

The Earth's field is about 250 to 650 mG (milligauss). **These are calculated distances. No real car has been measured.** A small car, one with an aluminium body, or a scooter has less steel and is noticed less far, or not at all.

At 1.9 m from the middle, the test at sensitivity 7 noticed all of 20 cars at 20 km/h. A faster car can slip through between two looks.

## Parts and cost

About **₹3,130** for one hand-wired sensor, before delivery. Prices were seen on Indian shops' pages or in search results in December 2026, and those marked "est." are our estimates. The home receiver is separate and costs about ₹3,100. One receiver serves all your sensors.

| Part | About ₹ |
|---|---|
| Seeed XIAO nRF52840 with Wio-SX1262 radio and antenna, sold as a kit ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1,519 |
| MMC5983MA magnetic sensor board with I2C, up to 26 × 26 mm ([Robocraze](https://robocraze.com/products/7semi-mmc5983ma-3-axis-mini-magnetometer-sensor-breakout-module)) | 459 |
| LiPo cell 503035, 3.7 V 500 mAh, with protection board (price of a similar cell) | 299 |
| JST plug and socket with wires, 2-pin ([Probots](https://probots.co.in/jst-sm-2-pin-connector-pair-15cm-wire.html)) | 39 |
| Solar panel, 5 V 60 mA, 68 × 37 mm ([iFuture](https://ifuturetech.org/product/0-3w-5v-60ma-solar-panel-with-wire/)) | 75 |
| KSD9700 heat switch, 40 °C, normally closed ([iFuture](https://ifuturetech.org/product/ksd9700-250v-5a-plastic-thermostatic-temperature-switch-nc-40-c/)) | 25 |
| 1N5819 Schottky diode ([Quartz Components](https://quartzcomponents.com/products/1n5819-shottky-barrier-diode)) | 3 |
| 1N4733A zener diode, 5.1 V 1 W ([pack of 5](https://www.electroncomponents.com/5V1-Zener-Diode-1W-IN4733)) | 15 |
| About 410 g of ASA filament | 410 (est.) |
| Stainless screws: M2.5 × 10 mm pan head (4, for the hood); M2.5 × 14 mm, 4 countersunk (bracket) and 3 pan head (tray); M2.5 × 12 mm countersunk with plain nuts (4, for the sunshade); four 5 mm screws for the bracket; two 4 mm pan head screws for the pod, brass if you can get them | 130 (est.) |
| Four-core outdoor cable of up to 1 m and at most 5 mm thick, cable ties, neutral-cure silicone, foam tape, a soft foam pad for the circuit board, thin wire, heat-shrink tube | 150 (est.) |

The sensor chip has to be an **MMC5983MA**. Boards with an HMC5883L, QMC5883L or MMC5603 look alike but need another program. We could not open the shop's page to check the board's size and pins, so look at them before you order.

## Printing

> [!TIP]
> Measure the sensor board, the solar panel and the battery cell before you print, because sellers do not state every size. The pod has room for a board of 26 × 26 mm. For a larger one, change `room_x` and `room_y` in [`pod_body.part.txt`](hardware/source/pod_body.part.txt).

Print in ASA, which stands the sun, with a 0.4 mm nozzle and 0.2 mm layers. By our check nothing needs supports, and the files already lie the right way up. PLA softens in the sun. Do not use filament with metal or carbon in it.

| File in [`hardware/stl`](hardware/stl) | Copies | Walls, infill |
|---|---|---|
| `case_base`, `hood`, `sunshade`, `wire_sleeve` | 1 each | 4, 30% |
| `tray` | 1 | 3, 40% |
| `spacer_print_4` | 4 | 4, 100% |
| `post_bracket` | 1 | 8, 100% (solid) |
| `sensor_pod` | 1 | 6, 50% |
| `pod_lid` | 1 | 4, 40% |

**Do not mix in parts from before 25 December 2026, 23:00 India time.** The hood was made 3 mm taller for the circuit board, and the post bracket was made stronger for it.

The two [`all_printed_parts`](hardware) 3MF files are ready-arranged plates with a complete set. [`vehicle_sensor.step`](hardware/vehicle_sensor.step) is for changing the parts in a CAD program.

## Wiring

The diagram is also in [a PDF](docs/wiring_diagram.pdf) for printing.

![Wiring diagram with every part named](docs/images/wiring.png)

**First cut pin D0.** Before the XIAO and the radio board are joined, cut the XIAO's D0 pin flush with its black strip. It is the first pin on the left with the USB socket at the top. The radio board has a resistor and a button on that pin. This sensor does not use D0, but with the cut it stays free, and all our sensors are built the same way. Then check with a meter, with no battery and no USB: there must not be about 10 kΩ between D0 and 3V3.

| From | To |
|---|---|
| Panel + | Heat switch, first leg |
| Heat switch, second leg | 1N5819, plain end |
| Heat switch, second leg | 1N4733A zener, striped end |
| 1N5819, striped end | XIAO 5V |
| 1N4733A zener, plain end | GND |
| Panel − | GND |
| Battery +, through the plug | XIAO BAT+ pad |
| Battery −, through the plug | XIAO BAT− pad |
| Sensor board VCC (or 3V3, VDD) | XIAO 3V3, **not 5V** |
| Sensor board GND | GND |
| Sensor board SCL | D6 |
| Sensor board SDA | D7 |

The radio board uses D1 to D5 and D8 to D10, so leave those free. The BAT pads are under the XIAO: solder that lead before the radio board covers them.

- **Take off the sensor board's light.** Many boards have a power LED, which takes 1 mA or more day and night and would empty the battery in about two weeks without sun. Remove it or its resistor, or cut the jumper that is made for it.
- **The board needs its own pull-up resistors** on SCL and SDA. Most have them. Our circuit board below brings its own.
- **Before you connect the battery,** check with a meter that no wire of the cable touches another.

## Circuit board

The pictures of the board are [at the top of this page](#vehicle-sensor).

The board replaces the wiring in the solar case. The radio boards are the same bought ones, and the program does not change. The magnetic sensor stays on its own bought board in the pod. The radio boards are simplified in the pictures.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/vehicle_sensor_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

**What is different from the hand wiring:** a transistor keeps a reversed battery away from the XIAO, two 10 kΩ resistors hold up SCL and SDA in case the sensor board has none, and three capacitors steady the supply. A surge protection chip (U3, USBLC6-2SC6) sits right at the pod cable's plug, with 47 Ω in the cable's supply (R6) and 100 Ω in SCL and SDA (R4 and R5) behind it. It is meant to take static and the spikes that distant lightning puts on the cable, and does not help against a direct or near strike. D0 is not joined to the radio board, so no pin has to be cut.

**Files,** in [`hardware/pcb`](hardware/pcb):

| File | For |
|---|---|
| `vehicle_sensor.kicad_pro`, `.kicad_sch`, `.kicad_pcb`, `lib` | Editing in KiCad 9 |
| [`fabrication/vehicle_sensor_gerbers.zip`](hardware/pcb/fabrication/vehicle_sensor_gerbers.zip) | The board maker: 2 layers, 1.6 mm, lead-free finish |
| [`vehicle_sensor_parts_list.csv`](hardware/pcb/fabrication/vehicle_sensor_parts_list.csv), `vehicle_sensor_placement.csv` | Assembly. Shop part numbers are left empty, so fill them in and look at each part's direction in the maker's preview |
| [`vehicle_sensor_schematic.pdf`](hardware/pcb/fabrication/vehicle_sensor_schematic.pdf), [`vehicle_sensor_assembly_drawing.pdf`](hardware/pcb/fabrication/vehicle_sensor_assembly_drawing.pdf) | Building and reviewing |
| `board.py`, `fit.json` | The short description that the board was made from, and the check that it fits the case |

**The plugs:**

| Socket | What goes in |
|---|---|
| BATTERY, JST PH, 2 pins | The battery |
| SOLAR, JST XH, 2 pins | The panel |
| HEAT SW, JST XH, 3 pins | The heat switch, on the two outer pins |
| SENSOR, JST XH, 4 pins | The cable to the pod: 3V to VCC, G to GND, CL to SCL, DA to SDA |

**Build it in this order:**

1. Solder the small parts, or have the board maker do it, and then the sockets.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Plus and minus are marked on the XIAO and on the board. Put the XIAO on with the wires through the two inner holes. Check that they touch neither each other nor another pad, then solder the 14 pins and the two wires.
3. Solder two rows of seven pins for the radio board, and plug it on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Fit the antenna.
4. Cut everything on the underside to 2 mm or less. With a meter, check that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
5. Bring the pod's cable up through the case and the tray's opening before you crimp its plug. Check each of its four wires with the meter.
6. Give it power from USB only at first, without the battery, and load the program.

Then follow [Putting it together](#putting-it-together), but **screw the tray down first**. Then:

1. **Put insulating tape over the heads of the tray's screws.** They are steel and lie just below the board. Check that every pin is cut to 2 mm or less: no pin may touch a head.
2. Lay the board on 2.5 mm thick foam tape that does not conduct. Use no screws, because the battery is right below, and no cable ties, because the tray's slots cannot hold this board.
3. Stick a pad of soft foam, about 10 × 12 mm and 7 mm thick, on the flat top of the radio board, between its two rows of pin tips and at the end away from its button. The closed hood presses on it lightly and keeps the board down. The gap to the hood's roof is 5.7 mm in the 3D model. Measure yours, and take foam that is 1 to 1.5 mm thicker than the gap.
4. Check the battery's polarity with a meter, and plug it in without USB. Keep the antenna away from the board and the battery.

The height of the radio kit's sockets is our estimate, so measure a kit before you order boards. The board needs the 3 mm taller hood of these files.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**.
3. Open `firmware/vehicle_sensor`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly. Do that too when the solar panel is plugged in: to save power the sensor turns its USB part off in the sun, and looks for a computer only every ten minutes. Or unplug the panel first.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

The light on the XIAO blinks green once when the radio works, and red five times when it does not.

To try the magnetic sensor by itself, load [`firmware/field_meter`](firmware/field_meter) first and open the Serial Monitor. It shows how far the field is from the empty one, in milligauss. On the table, a steel spanner that you bring near should move the bar.

## Putting it together

First load the firmware and try everything on the table. **Finish all the soldering before the battery goes into the case.** If you have to change the plug on the battery, cut and join one wire at a time, so that the two never touch.

1. Bring the cable up through the bracket and the case base before you solder it. It is at most 1 m long.
2. Screw the base to the bracket from below, with four countersunk M2.5 × 14 mm screws. Their heads sit 8 mm deep, and a long side of the case faces the post.
3. Lead the cable up through the tray's opening, strap the two joined radio boards to the tray with a cable tie through the two slots beside them, and finish all the wiring with the battery out of the case and unplugged. Put a cable tie round the cable inside, so that it cannot be pulled out.
4. At the other end, push the cable into the pod from below and solder it to the sensor board. Stick the board flat to the pod's floor with foam tape. It must not be able to move. Tie the cable to the tongue under the pod with a **plastic** cable tie.
5. Try the sensor again. Then coat the solder joints with neutral-cure silicone, close the cable's hole with it, and glue on the lid with a bead all round. Use no screws and no metal clips here.
6. Tape the battery to the base with the heat switch touching it, then screw the tray over them with three **M2.5 × 14 mm** screws. Shorter ones barely grip, and the boards could then shift onto the battery.
7. Stick the antenna flat inside the hood, on the long wall that will be away from the post.
8. Screw the sunshade to the hood through the spacers, with four countersunk M2.5 × 12 mm screws and nuts, and lead the panel's wires down through the sleeve. Bond in the panel, and seal its edge, the sleeve and the screws with silicone.
9. **Check the battery's plus and minus with a meter before you plug it in.** They must match the plus and minus of the XIAO's battery wires, because JST plugs are sold with either wire order, and the wrong one can destroy the board or start a fire. Then plug in the battery and close the hood with four M2.5 × 10 mm screws. A thin screwdriver reaches the two back screws through the two holes in the bracket's plate, before the bracket goes on the post. Seal the cable's hole from below.

## Finding the place

1. **Choose a post beside the drive** that every car has to pass, with the car's side 0.5 to 1 m away. It must stand firm: if the pod turns by only 2 degrees, that looks like a car. Wood, concrete, masonry and plastic are good. Reinforced concrete is fine, as its steel does not move.
2. **Keep away from** gates, garage doors and bins (2 m or more), from the street, and from buried power cables, pumps and car chargers (1 m or more). A car on the street behind the post is noticed as well as one on the drive.
3. **Try it first.** With `field_meter` loaded and a laptop on a long USB cable, hold the pod where it should go and learn the field. Then let somebody drive past slowly. You want at least 30 mG with the car, and under 5 mG while the gate moves or a car passes on the street. Keep the laptop and yourself still, and 1 m from the pod.
4. **Fix the bracket** where the panel gets sun for some hours a day. Before you drill, make sure that no cable or pipe runs there. Use four 5 mm screws, or two steel bands up to 13 mm wide round a post, one through the upper slots and one through the lower. Never use one band alone. Bands need a round post from 48 mm.
5. **Fix the pod** at least 30 cm below the case and 40 to 60 cm above the ground, facing the drive, with two 4 mm pan head screws, tight but not crushing. It needs a flat surface 106 mm wide. On a narrower post, turn it so that its ears point up and down.
6. Tie the cable to the post so that it **hangs in a loop below the pod**, and also below the case. Rain then drips off the loops.
7. Stand the post where no wheel, foot or child meets it, and make it easy to see at night.

## Setting it up

Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The sensor has its own card there. Open the card's settings to give it a name.

**After every start it learns the empty drive for five minutes.** Leave the drive empty and take tools and ladders away. `vehicle` appears on the page when it is ready. Then drive a car in and out a few times, and change `sensitivity` until it notices every car and nothing else.

It reports when a car comes or goes, and otherwise every hour to show that it still works:

| Name | Meaning |
|---|---|
| `vehicle` | whether a vehicle is there. Missing while it learns or when the sensor is faulty |
| `count` | how many came since the sensor was started |
| `sensor_fault` | whether the magnetic sensor needs checking. The receiver warns when this says yes: look at the cable, and for a magnet on the pod |
| `battery_mv`, `charging`, `battery_low` | its battery |

On a very busy drive, twelve reports go out in quick succession and after that one every five minutes. The next report always has the latest state and the full count. These numbers are in [`report_pace.h`](firmware/vehicle_sensor/report_pace.h).

### Settings

| Name | First value | Meaning |
|---|---|---|
| `period_s` | 3600 | Time between reports when nothing happens |
| `sensitivity` | 7 | 1 to 10. Higher notices more, also a bicycle, a spade or a car on the street |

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
3. To change a setting, send a downlink on port 1, such as `{"sensitivity": 8}`. `{"link": "receiver"}` goes back to the home receiver.

LoRaWAN allows only a little sending each hour. On a busy drive some reports are therefore late, and several cars can come in one report. `count` still has them all. For quick notices, the home receiver is the better choice.

## Battery

**Expected life without any sun: about three months with ten cars a day.** This is a calculation and not a measurement, from about 400 usable mAh:

| Use | mAh a day |
|---|---|
| The cell's own loss | 0.5 |
| Sleeping | 0.3 |
| The magnetic sensor, four measurements a second (from its [data sheet](https://github.com/sparkfun/SparkFun_MMC5983MA_Magnetometer_Arduino_Library/tree/main/documents)) | 1.6 |
| The XIAO, awake to read it | 0.9 (est.) |
| 24 hourly reports | 0.25 |
| Ten cars, which make 20 reports | 0.2 |
| **Together** | **about 3.8** |

Sums like these tend to be hopeful, and heat and a weak radio link shorten the life. The panel gives up to 60 mA, so an hour of good sun should be far more than a day's use. Below 3.55 V the receiver says that the battery is low. Below 3.3 V the sensor stops watching until it is charged.

Solar charging stops while the battery is above 40 °C, which on a hot day can mean that it charges only in the morning and evening. To charge by hand, take the hood off and use the XIAO's USB-C socket, indoors. The heat switch does not act on USB charging.

> [!WARNING]
> - Do not use a swollen, dented, wet or unprotected cell.
> - In full summer sun, measure the temperature inside the case before you leave it there for good. Lithium cells usually must not get hotter than 60 °C.

## Limits

- **It notices steel, not cars.** A cement mixer, a steel bin or a tractor counts too. A person with a spade or a bicycle right beside the pod may count. A strong magnet can fool it.
- **One at a time.** While one car stands there, a second one is not counted.
- **After three days** without any change, a parked car is taken for part of the drive and `vehicle` says no. When it leaves, that counts as one more vehicle that comes and goes.
- **A car that is there while it learns** also becomes part of the drive. Restart the sensor with the drive empty.
- **It looks away while it sends,** for about a second, and for up to about ten when the receiver does not answer. A car that only passes in that time is missed.
- **No receiver, no message.** Messages need the receiver, its power and your internet. If the receiver was off, the sensor keeps trying, but it does not tell when each car came.
- **Rain.** The case sheds rain but is not sealed against standing water or a pressure washer. Neither is the pod for places that flood.
- **Strength is only a calculation.** Both mounts were tested on a computer as ASA prints at 60 °C with a push of 100 N (about 10 kg). The goal was twice the strength they need:

  | Mount | Pushed down | Pulled off the post | Pushed sideways |
  |---|---|---|---|
  | Post bracket on four screws | 9.6 | 2.5 | 3.3 |
  | Post bracket on two bands round a pipe | 7.9 | 2.4 | 3.4 |
  | Sensor pod on two screws | 3.5 | 2.7 | 3.0 |

  A poor print of the bracket could break at about 70% of that pull. The bracket's load for 10 years came out far above the goal. Screws, bands and the post were not checked, and a car that hits it will break it. Do not put it where it could fall on somebody.
- **Lightning** near the post can destroy the electronics. The circuit board's surge chip is only for static and distant storms, and does not change this.
- **Privacy.** It says when people are at home. Readings to the home receiver are signed, so they cannot be forged without your key, but they are not encrypted. LoRaWAN encrypts them. Tell the people who live with it, and do not watch a neighbour's drive or a public road.
- **Radio rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

## Packaging

![The open box from above, with the vehicle sensor and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 320 x 300 x 140 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

**Untested so far:** everything with a real car: distances, small cars, scooters and electric cars. Also the print, the wiring, the sensor on a long cable, the radio range, the battery life, rain, summer heat, and drift of the sensor over the seasons.

**What to improve**

- Record the field of many cars, scooters, trucks, gates and people at several distances, and set the limits from that. The recordings can also tell the direction, a car from a truck, or a second car.
- Two sensors some way apart, which cancel far-off changes and show the direction and speed.
- A second kind of sensor, such as radar or ultrasound, to confirm a car.
- An acceleration sensor in the pod, to tell a pod that was knocked or tilts from a car.
- A sensor that wakes the processor by itself, in place of looking twice a second.
- One circuit board with its own certified radio module in place of the two bought boards, with tested protection against surges on the cable. A small one for the magnetic sensor in a sealed, potted pod, which could also go into the ground.
- A cell for high temperatures, or lithium iron phosphate, and a charger with a temperature sensor.
- A different key in each unit, set at the factory, and encryption on the home link too.
- A watchdog, software updates by radio or Bluetooth, and a test jig with a coil for the production line.

**What to look at for approval** (a starting point, not legal advice, so ask a test laboratory)

| For | Look at |
|---|---|
| Radio in India | Equipment Type Approval (ETA) from the WPC wing |
| Battery in India | BIS registration, IS 16046, which follows IEC 62133 |
| Sending batteries | UN 38.3 |
| Rain and dust | IEC 60529 for the IP rating |
| Europe | CE marking under the Radio Equipment Directive, with EN 300 220 for this kind of radio |
| Use with a gate or barrier | EN 12453 for the safety of powered gates. This sensor is no part of such a safety system |

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/vehicle_sensor`](firmware/vehicle_sensor) | The program. `vehicle_watch.h` decides what is a vehicle, `mmc5983.h` reads the magnetic sensor, and `report_pace.h` holds back a busy drive. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`firmware/field_meter`](firmware/field_meter) | A small tool that shows the magnetic change over USB |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, the source of the 3D model in `source`, and the circuit board in `pcb` |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` drives pretend cars past a pretend sensor chip |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has the MIT license too.
