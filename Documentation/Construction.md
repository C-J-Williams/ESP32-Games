# ESP32 Games Machine: Build Guide

This guide covers assembling the **ESP32 Games Machine** PCB (v0.10.26.3), going from a bare board to a working handheld. Each step has a phone photo or a close-up microscope photo.

![Bare PCB, front](../Images/Construction/01-bare-pcb-front.jpg)

---

## Before you start

**Board sides.** This guide names the two sides of the PCB like this:

| Side | What goes on it |
|---|---|
| **Front** (button side) | LCD, buttons, power switch, joystick and speaker wires, 6 SMD resistors |
| **Back** (component side) | ESP32, amplifier, BMS, 2 capacitors, voltage regulator, relay |

**Tools you'll need**

- Soldering iron, solder and flux
- Hot air station (optional, but it makes the regulator much easier)
- Fine tweezers
- **Strong** flush/side cutters for trimming header pins. Normal electronics cutters will be damaged.
- Kapton tape
- Double-sided foam tape
- Blu-tack or masking tape to hold modules in place while you turn the board over

---

## Parts list

![Modules](../Images/Construction/06-modules.jpg)

The PCB components below match the [BOM](../PCB/BOM_Games_Machine_2026-11-23.csv), which includes LCSC part numbers. Supplier links for the modules are in [Hardware.md](Hardware.md).

**PCB components (from the BOM)**

| Qty | Part | Designator | Manufacturer part | LCSC |
|---|---|---|---|---|
| 6 | 10 kΩ resistor, 0805 SMD (marked `103`) | R16, R18–R22 | UNI-ROYAL 0805W8J0103T5E | C25612 |
| 2 | 10 µF 25 V electrolytic capacitor, SMD, **polarised** | C1, C2 | Nichicon UCD1E100MCL1GS | C445472 |
| 1 | LD1085 3.3 V regulator, TO-263 (D²PAK) | LD1085-33R | ST LD1085D2T33R | C7913 |
| 1 | Omron G6K-2F-Y 5 V relay, SMD 8-pin | RELAY3 | G6K-2F-Y-5V | C2982926 |
| 6 | 6 × 6 mm tactile push button | X, Y, A, B, START, SELECT | K2-6639DP-E4SW-04 | C223748 |
| 1 | 6-pin self-locking push switch | PWR | SHOU HAN 5.8 ZSGT | C2681587 |
| 2 | 3-pin male header, 2.54 mm | D9, D10 (BMS) | — | — |

**Modules and other parts**

| Qty | Part | Notes |
|---|---|---|
| 1 | ESP32 Games Machine PCB v0.10.26.3 | Gerbers are in the [PCB folder](../PCB) |
| 1 | ESP32-WROOM-32 development board (USB-C) | Comes with headers already fitted |
| 1 | 2.0" IPS LCD, 240×320, ST7789 driver, 4-wire SPI | |
| 1 | MAX98357A I2S amplifier breakout | The green screw terminal it comes with isn't needed |
| 1 | 2-cell BMS / USB-C charger module | |
| 1 | PSP-1000 joystick | |
| 1 | 23mm speaker with leads | |
| 6 | Single male pin headers | For the BMS corners. The amplifier's two speaker pins are also single headers. |
| 1 | 2S (7.4 V) LiPo, 1000 mAh | With power lead and balance lead |
| 1 | Panel-mount USB-C socket with leads | For charging |
| — | JST connectors and hook-up wire | Red/blue/black/yellow wire for the joystick |
| 1 | ESP32-WROOM-32E N16R2 module *(optional)* | For the 16 MB version. See step 10. |

<p>
<img src="../Images/Construction/04-small-components.jpg" width="32%">
<img src="../Images/Construction/05-pin-headers.jpg" width="32%">
<img src="../Images/Construction/02-battery-2s-lipo.jpg" width="32%">
</p>

![USB-C panel mount and JST leads](../Images/Construction/03-usb-c-panel-mount-and-jst-leads.jpg)

---

## Pin map

This pin map is printed on the back of the PCB.

| Function | ESP32 GPIO |
|---|---|
| **ST7789 display** SCL / SDA (MOSI) / RST / DC / CS / BL | 18 / 23 / 4 / 2 / 5 / 21 |
| **MAX98357A** LRC / BCLK / DIN (ESP32 DOUT) | 25 / 26 / 22 |
| **Joystick** X / Y | 34 / 35 |
| **Buttons** X / Y / A / B | 27 / 32 / 33 / 19 |
| **Buttons** START / SELECT | 13 / 15 |

---

## Assembly

### 1. Gather the parts

Collect all the components, modules, hook-up wire and the PCB. Check the list above before you start.

### 2. SMD resistors (front)

Six 10 kΩ (0805) resistors go next to the push buttons: four around X/Y/A/B and one each beside START and SELECT. Resistors are not polarised, so they can go either way around.

1. Tin **one** pad of each resistor footprint.
2. Reheat that solder blob and slide the resistor into it with tweezers.
3. Solder the other end.
4. Repeat until all 6 are done.

<p>
<img src="../Images/Construction/07-resistor-pads-bare.jpg" width="49%">
<img src="../Images/Construction/08-resistors-soldered.jpg" width="49%">
</p>

![START / SELECT resistor pads](../Images/Construction/09-start-select-resistor-pads.jpg)

### 3. Capacitors (back)

Turn the board over. Install the two 10 µF capacitors (C1 and C2) the same way as the resistors.

> ⚠️ **The capacitors are polarised. They must go the right way around.** The PCB outline matches the shape of the capacitor and is marked **+** and **−**. The black-marked side of the capacitor is **−**.

<p>
<img src="../Images/Construction/10-capacitor-and-regulator-pads.jpg" width="49%">
<img src="../Images/Construction/11-capacitors-installed.jpg" width="49%">
</p>

### 4. Voltage regulator (back)

1. Cover the large tab pad with solder.
2. While the solder is still liquid, slide the LD1085 3.3 V regulator onto it.
3. Solder the remaining legs.

A hot air station makes this much easier. You can still do it with a soldering iron: heat the regulator tab and the solder blob together.

![Regulator installed](../Images/Construction/12-regulator-installed.jpg)

### 5. Relay (back)

1. Tin one pad, melt it, and slide the G6K-2F-Y relay into the blob. Check that the pins line up with the other pads.
2. The relay's eight legs are offset. Make sure **every leg sits on a pad**.
3. Solder the remaining legs.

![Relay installed](../Images/Construction/13-relay-installed.jpg)

### 6. Push buttons

Push the six buttons through from the **front** (the resistor side), then solder them from the **back** (the capacitor side). They can go either way around.

<p>
<img src="../Images/Construction/14-buttons-installed.jpg" width="49%">
<img src="../Images/Construction/15-buttons-soldered-back.jpg" width="49%">
</p>

### 7. Power switch

Push the power switch in from the **front** (button side). The underside of the switch has a small square hole. Line it up with the small filled square printed on the PCB.

If the switch goes in the other way it will still work, but it will be reversed: button out = **on**, button in = **off**.

![Power switch orientation](../Images/Construction/16-power-switch-orientation.jpg)

### 8. Amplifier (MAX98357A, back)

1. Insert the yellow pin header into the board **short side down**. Insert two single pin headers, also **short side down**, into the two speaker holes. You don't need the green screw terminal.
2. Place the amplifier over the pins. Check that its pin labels match the labels printed on the PCB (LRC, BCLK, DIN, GAIN, SD, GND, VCC).
3. Solder all the pins on top of the amplifier.
4. Turn the board over and solder all the pins from the front. Hold the module in place with tack or tape so it doesn't fall out while you turn the board.

<p>
<img src="../Images/Construction/17-amp-headers.jpg" width="49%">
<img src="../Images/Construction/18-amp-placed.jpg" width="49%">
</p>

![Amp pins soldered from the front](../Images/Construction/19-amp-pins-soldered-front.jpg)

### 9. BMS module (back)

1. Insert the two 3-pin headers into the places marked on the PCB. Insert the four single pins into the corners. All of them go **short side down**.
2. Place the BMS over the pins and solder them in place.
3. Turn the board over and solder the pins from the other side. Tape or tack helps hold the BMS while you turn it.

<p>
<img src="../Images/Construction/20-bms-headers.jpg" width="49%">
<img src="../Images/Construction/21-bms-placed.jpg" width="49%">
</p>

![BMS pins soldered from the front](../Images/Construction/22-bms-pins-soldered-front.jpg)

At this point the back of the board should look like this:

![Back with modules](../Images/Construction/23-back-with-modules.jpg)

### 10. ESP32 (back)

The ESP32 goes on the same side as the amplifier and the BMS. **Check that every pin number on the dev board lines up with the numbers printed on the PCB.** The dev board comes with its headers already fitted.

> 💡 **Building the 16 MB version?** Now is the time to remove the module from the dev board and replace it with the ESP32-WROOM-32E N16R2. See the main [README](../README.md) for the partition notes.

![ESP32 installed](../Images/Construction/25-esp32-installed.jpg)

1. On the front, solder the four pins that sit **outside** the LCD outline. Then solder the bottom two pins **inside** the LCD outline. This holds the ESP32 in place.
2. With **strong** flush cutters, trim the ESP32 pins on the front as low as you can. Leave enough pin to solder to, but keep it short enough that the screen won't sit on the pins. Solder the rest of the pins. The photos miss this step but don't forget to solder them all once trimmed.
3. Trim the long pins sticking up from the BMS and the amplifier too.

> ⚠️ Don't use your normal electronics cutters. These pins are strong enough to wreck them.

<p>
<img src="../Images/Construction/26-esp32-pins-through-front.jpg" width="49%">
<img src="../Images/Construction/27-esp32-pins-before-trimming.jpg" width="49%">
</p>
<p>
<img src="../Images/Construction/28-amp-pins-before-trimming.jpg" width="49%">
<img src="../Images/Construction/29-amp-pins-trimmed.jpg" width="49%">
</p>

![ESP32 pins trimmed](../Images/Construction/30-esp32-pins-trimmed.jpg)

### 11. Insulate the ESP32 pins

Cover the trimmed ESP32 pins on the front with Kapton tape so they can't short against the back of the LCD.

![Kapton tape](../Images/Construction/31-kapton-tape.jpg)

### 12. LCD support

Stick double-sided foam tape on the far end of the LCD (the end away from the pin header). The foam should be about the same height as the plastic on the pin header, so the screen sits level.

<p>
<img src="../Images/Construction/32-lcd-foam-tape.jpg" width="49%">
<img src="../Images/Construction/33-lcd-foam-tape-side.jpg" width="49%">
</p>

### 13. LCD

Insert the LCD's pins into the board from the front. Make sure they line up with the labels (GND, VCC, SCL, SDA, RST, DC, CS, BLK). Solder them from the back of the board.

### 14. Joystick wires

Solder four wires to the pads on the back of the joystick. **Follow this pinout** so the joystick is the right way around in the games machine:

| Joystick pad (top to bottom) | Signal | Wire colour used | PCB pad |
|---|---|---|---|
| 1 | 3.3 V | Red | **3** |
| 2 | X | Blue | **X** |
| 3 | GND | Black | **G** |
| 4 | Y | Yellow | **Y** |

<p>
<img src="../Images/Construction/34-joystick-pads.jpg" width="49%">
<img src="../Images/Construction/35-joystick-wiring.jpg" width="49%">
</p>

### 15. Joystick to PCB

Push the joystick wires into the holes from the **LCD side** and solder them on the **ESP32 side**. Check that each wire goes into the correct hole. They are all labelled (X, Y, G, 3).

![Joystick wires on board](../Images/Construction/36-joystick-wires-on-board.jpg)

### 16. Speaker

Push the speaker wires into the **Speaker** holes from the LCD side and solder them from the ESP32 side. The **red** wire goes in the hole marked **+**, and the **black** wire goes in the other hole.

![Speaker pads](../Images/Construction/37-speaker-pads.jpg)

### 17. First test ✅

At this point everything should work **except charging and battery power**. Power the board through the ESP32's USB port, flash the firmware, and check the screen, buttons, joystick and sound. The included firmware has a hardware test mode that checks the buttons and joystick, an audio test mode that tests the sound and a sprite test mode that simply displays the included sprites. These test modes can all be found in the System menu on main menu. If nothing works try flashing the firmware again and press the BOOT button on the ESP32 immediately after the Arduino IDE has finished compiling.

### 18. Battery and charging

Connect a **2-cell (2S, 7.4 V) LiPo** and a **panel-mount USB-C** socket to the games machine for charging:

- **USB − / +** pads: the panel-mount USB-C socket (charging input)
- **− BM +** pads: the battery

I used JST connectors on both the battery and the USB leads. That way the board can be unplugged from the battery and taken out of the case without the USB getting in the way.

> ⚠️ **When programming the board for the first time, or whenever you power it over USB, always plug into the ESP32's own USB port, not the BMS's USB port.**

![Use the ESP32 USB port, not the BMS](../Images/Construction/38-use-esp32-usb-port.jpg)

---

## Finished board

<p>
<img src="../Images/Construction/40-finished-board-front.jpg" width="49%">
<img src="../Images/Construction/39-finished-board-wired.jpg" width="49%">
</p>

*Designed and built by Cameron Williams. github.com/C-J-Williams/ESP32-Games*
