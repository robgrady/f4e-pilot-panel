# P04 • 09 Value 2925 · wiring and checkout

Use a **5 V Arduino Mega 2560** with four TPIC6B595N drivers. This prototype is for the DCS F-4E pilot seat. Software checks passed with simulated peripherals. Physical fit, lamp current, light isolation, switch travel, USB communication and the installed DCS build still need bench checks.

**Wiring steps are for the assembly shop.** Disconnect USB and lamp power before wiring. Fit and meter one station switch, verify the two LED segments independently, then repeat the circuit for the remaining five.

## 1 · Wiring

[Mega pins.csv](Mega%20pins.csv) gives all Mega assignments. [Driver nets.csv](Driver%20nets.csv) covers every pin on U1 through U4. All left/right references use the pilot's view. Numbers on the rotary schedule denote closed contacts in shaft order. Identify each lug with a continuity meter.

| Net | Connect |
|---|---|
| LOGIC5 | USB-powered Mega 5 V, driver pins 2 and 8, pull-ups and the three pot high ends |
| LAMP5 | Separate regulated 5 V DC for station LED resistor feeds, blue LED branches and optional backlight |
| GND | Join supply negative, Mega GND, each driver's pins 10, 11, 19, all input commons, pot low ends and optional MOSFET GND |

Keep **LOGIC5 and LAMP5 positives separate**. Route lamp current directly back to its own supply. Verify polarity, branch resistors, wire and supply current capacity before applying lamp power. Switch USB logic on first and lamp power off first. Put a 100 nF ceramic across each driver's VCC and GND close to the pins. Each enable line needs its own 10 kΩ pull-up to LOGIC5 to hold its two drivers dark during startup.

```text
Mega D4 ──► 3 U1 18 ──► 3 U2 18 ──► 3 U3 18 ──► 3 U4 18  open
     D5 ──► all pin 13  SRCK                D6 ──► all pin 12  RCK
     D2 ──► U1, U2 pin 9  /G                D3 ──► U3, U4 pin 9  /G
              │                                      │
              └── 10 kΩ ── LOGIC5                    └── 10 kΩ ── LOGIC5

LOGIC5 ── 3.3 kΩ ──┬── normally open tact ── GND
                   └── Mega D7…D12, one circuit per station

LAMP5 ── 560 Ω ── green LED (+ to −) ── U1 drain
LAMP5 ── 560 Ω ── yellow LED (+ to −) ── U2 drain
LAMP5 ── series resistor ── blue LED anode (+) ▷| cathode (−) ── U3 or U4 drain
```

**Clock pin check.** TI's [TPIC6B595 Rev D](https://www.ti.com/lit/ds/symlink/tpic6b595.pdf#page=3) Table 4-1 duplicates pin 15. Use **pin 13 for SRCK** and **pin 15 for DRAIN5** per the package drawing, logic diagram and [test circuit](https://www.ti.com/lit/ds/symlink/tpic6b595.pdf#page=9). Read the 20-pin DIP from above with the notch up.

- **D7–D12** take GUN, LO, LI, CTR, RI, RO in order. Use a separate 3.3 kΩ pull-up per input, giving about 1.5 mA at 5 V on closure. Ground the other side of each normally open tact. The six keys use 12 individually limited LEDs. Fit one 560 Ω resistor per LED including the nine blue indicators.
- **D14 and D15** read the red JETT and black local test centers. Wire the two [Omron B3F-1000](https://omronfs.omron.com/en_US/ecb/products/pdf/en-b3f.pdf#page=4) switches under each cap in parallel. On the kit's [hole chart](../Print/Hole%20chart.csv), use diagonal holes 1 and 4 on each switch. Leave 2 and 3 insulated. Verify open at rest and continuity when either plunger is pressed.
- **D16–D18** each use one SPDT throw that closes in the up position. Leave the opposite lug insulated. **D19 and D20** read the down and up throws of the center-off RDR MSL switch. All commons go to GND. Use no I²C peripherals on this harness.
- **D22–D25, D39–D53 and A3–A15** read individual contacts. Ground each common. Meter each switch clockwise. On the NKK FR01AR16PB-S ground C and route 1, 2, 4, 8 in order to D26–29. Leave D30–38 open. Verify all 16 codes before fitting the stop. Normal codes rise 1 through 13. If they fall clockwise, set deliveryDescending true in Settings.h and align 13 at the first mark. DIRECT is always 7. The sketch rejects 0, 14 and 15. Test slow and fast transitions through 7 and 8. A transient code persisting for 60 ms may register.
- **A0, A1 and A2** take FLT INST, DIM and INTERVAL wipers. Wire outer lugs between LOGIC5 and GND. Fit all three pots or hold every unused analog input at GND. Floating inputs can send unwanted changes.
- **U1 and U2** use drains 0–5 in station order, respectively green and amber. **U3** uses drains 0–7 for the left HEAT halves, left RDR halves, right RDR halves and right HEAT halves, reading each pair left to right or top to bottom. **U4** uses drain 0 for both lines of CL TK. Fit one series resistor per bare LED per the kit parts list. Isolate the halves optically.
- **Optional D13** drives [Adafruit 5648](https://learn.adafruit.com/adafruit-mosfet-driver/pinouts) In. Connect V+ to LAMP5, GND to common, and the rated 5 V backlight between V+ and Out. Use the correct current limiting for the light source. D13 is active-high PWM and shares the Mega's onboard LED. It can blink at reset. Leave D13 open if omitted.

## 2 · Bench mode

1. With power off, jumper D21 to GND. In Arduino IDE, open [F4E_P03_Detent.ino](F4E_P03_Detent/F4E_P03_Detent.ino) with both headers in the same folder. Select Mega 2560, ATmega2560 and the board's COM port. The sketch uses the Arduino AVR Boards core alone. Compile and upload to the intended board.
2. Open Serial Monitor at **115200 baud**. The boot banner says P03 BENCH Detent. This copy sets selectorBench = false for the complete harness. Fit all three trims and six external station pull-ups before using this profile. Send **?** to list contact indices and the NKK decimal code. Move each part once. Check its index against the pin table. A stationary rotary reading of 255 indicates no unique throw. Record ADC endpoints at both stops and enter them in [Settings.h](F4E_P03_Detent/Settings.h). Reverse an analog direction by exchanging its two calibration readings.
3. With the lamp supply verified, send **w** to step through the 21 lamp outputs every 600 ms. Use the walk step in the driver table to check order. Send **b** for the independent backlight fade or **x** to stop. The black center lights all 21 channels while held. It has no DCS binding. Check voltage and current under load.
4. Close Serial Monitor, disconnect both supplies, remove the D21 jumper and reboot for normal use. D21 is sampled only at reset.

## 3 · Software and calibration

Install the [DCS-BIOS v0.11.9 release](https://github.com/DCS-Skunkworks/dcs-bios/releases/tag/v0.11.9) in the active Saved Games DCS Scripts folder using the [upstream instructions](https://github.com/DCS-Skunkworks/dcs-bios/tree/v0.11.9#installation). Preserve existing Export.lua hooks and include the DCS-BIOS loader once. Extract Arduino_Tools.zip from that release. Run connect-serial-port.cmd from its extracted folder, enter the Mega COM number and leave the window open. The helper extracts the 64-bit socat archive automatically on Windows. If needed, unpack the matching nested ZIP at the tools root so the executable ends up at socat/socat.exe. The normal port runs at **250000 baud, 8N1**. Only the bridge should own this COM port.

**Check the indices before relying on the legends.** The release defines control ranges and leaves these selector positions unnamed. The values in Settings.h are provisional. Calibrate with the bridge closed and an unpaused, parked F-4E pilot mission.

1. From this folder run `py -3 read_panel.py` on the DCS PC using Python 3. The read-only utility listens to the default DCS-BIOS multicast and prints changes. For multiple adapters, add `--interface` and the local IPv4 address. It does not send commands. Allow time for unchanged words to refresh.
2. Move the virtual controls with the mouse and fill in [Position check.csv](Position%20check.csv). Check each label twice, approaching from opposite directions. Copy the confirmed values into the zero-based table cells shown. Enter 255 to suppress an unresolved selector throw. The 14 interval markings share a 16-bit position input. Check the intermediate marks separately as the printed scale is approximate.
3. **QTY** uses a moving scale. The array reads P, 1, 2, 3, 4, 5, 6, 9, 12, 18, C, S clockwise around the disc. When the shaft turns clockwise from P, S arrives under the pointer first. Wire A4 to P and A5 to S with `qtyReverse = true`. For a harness already wired A4 to P and A5 to 1 in printed order, set it false.
4. Rebuild and upload any changes. Start the bridge and compare one control at a time. Use `enableInputs = false` for display-only operation. Keep the simulator in the pilot seat. Aircraft metadata does not identify the occupied seat.

## 4 · Expected behavior

The panel accepts complete F-4E-45MC frames. Startup and reconnect sample switch and pot positions silently. Match the hardware manually before moving it. Station and red center buttons send a press and release. A button held during startup must be released before it can send a press. After a connection failure during a press, check that the virtual control returned to rest.

The panel clears outputs and pending events on an aircraft change or 1.8 seconds without a complete frame. A long pause can trigger this. The local test still works. An inactive input never reasserts its state over the mouse.

Selected and armed lamps follow independent simulator bits. Station intensity follows DIM with a full-bright override at FLT INST zero. Blue intensity follows the indicator export. A lit channel has a default floor of 32/255. Set `followBrightness` false to isolate dimming issues. D13 separately tracks the weapon selector lighting export over its full range. Confirm the brightness response in your installed build.
