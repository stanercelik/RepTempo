# RepTempo — wearable XIAO add-on PCB

Salim Taner Çelik  ·  2760513  ·  KIT / TECO Ubiquitous Computing WS26/27  
Revision 1.0, 20 December 2026

## Submission and fabrication

Open `KiCad/RepTempo_2760513.kicad_pro` in KiCad 10.0.9 or a compatible later version. The schematic, board, local connector symbol library, project settings and course JLCPCB custom rule file are included. The final board was checked in KiCad 10.0.9 with 0 ERC violations, 0 DRC violations, 0 unconnected pads and 0 schematic/PCB parity issues. All ERC/DRC checks are enabled and there are no excluded violations. The design is a pre-fabrication prototype; actual soldered hardware has not been tested yet.

| Parameter | Design |
|---|---|
| Outline | 24.00 × 30.00 mm, four 1 mm corner chamfers |
| Layers | 2, copper on front and back with GND pours |
| Standard fabrication | FR4, 1.6 mm, 1 oz copper, green solder mask, white silkscreen, standard HASL |
| Tracks | 0.25 mm signals, 0.50 mm battery, power and motor return traces |
| Copper clearance | ≥0.20 mm, board-edge clearance ≥0.30 mm |
| Vias | 0.60 mm diameter / 0.30 mm drill |
| Socket spacing | 15.24 mm between rows, 2.54 mm pitch, 7 contacts per row |
| RF keep-out | 7.1 mm strip at the antenna end across both copper layers. No tracks, vias or copper pours; only required unconnected socket contacts remain. |
| Quantity | 5 bare boards (course order) |

Gerber X2 files and plated/non-plated Excellon drill files are at the ZIP root, all with the same absolute origin. `KiCad/` contains the editable design. `Documentation/` has the 3D assembly STEP, schematic PDF and previews. `Reports/` contains the KiCad verification reports.

## Circuit and pin assignment

The existing XIAO MG24 Sense supplies the IMU, BLE and regulated 3.3 V. The phone app starts/stops a set. No extra tactile pushbutton is fitted. The haptic motor and status light are controlled independently.

| XIAO contact | Function |
|---|---|
| D0 / A0 (PC00) | Active-high vibration control/PWM through R1 and Q1. Set LOW during setup and whenever idle. |
| D1 / A1 (PC01) | Active-high green recording/status LED through R3. |
| 3V3 | Regulated motor supply, with C1 local bypass. |
| GND | Common ground. |
| D2–D10 including D4/SDA and D5/SCL | Unconnected socket contacts. |
| 5V/VBUS | Unconnected socket contact. USB-C charging remains on the XIAO. |

Q1 is the DMN3042L-7 logic-level N-MOSFET. R1 is 1 kΩ and R2 is 100 kΩ to keep the motor off during reset. D1 (SS14) is across the motor, cathode at 3V3 and anode at MOTOR_LOW. The VCLP1020B002L motor is rated 3 V, permits 2.5–3.5 V operation and draws about 27 mA typically. Its manufacturer lists 80 mA maximum starting current under its specified startup test. R3 = 470 Ω sets the green LED current to roughly 3 mA at nominal supply. C1 = 10 µF/16 V (X7R).

## Battery limiter and wiring

The circuit follows the course Battery Limiter v1.0 (10 Ω / ≥0.25 W in parallel with a Schottky bypass diode), with an inline battery switch. It uses the XIAO's onboard 4.2 V charger via the bottom BAT connection instead of adding a second charger. Populate R4 and D3 for either battery variant.

| Battery option (fit one only) | Protected 1S, 4.2 V charge | Maximum body size incl. cycling allowance |
|---|---|---|
| Jauch LP402025JU, no. 246483 | 140 mAh minimum, 150 mA max charge; 150 mA max discharge | 27 × 20.5 × 4.5 mm |
| Jauch LP402535JU, no. 246497 | 380 mAh typical, 380 mA max charge; 380 mA max discharge | 37 × 25.5 × 4.5 mm |

The XIAO charger is nominally 200 mA. In the official Seeed schematic the SGM40567-4.2 F pin is grounded, selecting nominal 4.2 V charging. The chip specifies 4.234 V maximum for this mode under its stated test conditions. The 10 Ω resistor limits the charge current to about 120 mA at a 3.0 V battery and 60 mA at 3.6 V, assuming 4.2 V charger output. With the 1% resistor at 9.9 Ω, a 4.234 V output and a 2.95 V pack, the calculation gives about 130 mA and 0.167 W in R4. These values apply to the normal battery voltage range. The bypass diode conducts from the switched battery positive toward XIAO BAT+ on discharge, reducing voltage drop across R4. Charging is slower, and the final usable capacity can be lower than with an unrestricted charger. No temperature sensing is added; charge a protected pack at room temperature within 15–45 °C, off the body. The 140 mAh option requires a low-power firmware configuration and a measured peak discharge current below 150 mA during bring-up. At maximum radio transmit power the EFR32MG24 alone can draw about 157 mA under the specified test conditions. Use a low BLE TX power for the wrist-to-phone link (0 dBm is a suitable starting point), and avoid overlapping peak radio and motor activity if needed. The protected 380 mAh option gives additional current margin. Use healthy, protected packs within their specified voltage and temperature range.

| Connection | Pin 1 (square) | Pin 2 (round/oval) |
|---|---|---|
| J3 JST-PH, battery pack | VBAT / red (+) | GND / black (−) |
| J4 XIAO BAT wire pads | BAT_XIAO to XIAO BAT+ | GND to XIAO BAT− |
| J5 motor wire pads | motor positive to 3V3 | motor negative to MOSFET drain |

J3 is a keyed 2.0 mm JST-PH connector. Verify pigtail polarity with a multimeter before connecting any cell. Use two short flexible insulated wires from J4 to the XIAO bottom battery pads. The official XIAO MG24 CAD identifies bottom test point TP15 as VBAT (BAT+) and TP16 as GND (BAT−). The two pads lie side by side in that CAD revision. Identify the actual module BAT+ and BAT− markings, then verify the BAT− pad by continuity to the XIAO GND header with power disconnected. Use the marked BAT+ pad for J4 pin 1. Avoid exposed wire ends and add strain relief. Never wire the cell directly to XIAO BAT+.

SW2 ON connects contacts 1–2 and connects the cell to the limiter. USB-C charges the cell with SW2 ON. SW2 OFF connects contacts 2–3, leaving the battery disconnected. With USB connected, the XIAO can still operate while the switch is OFF.

## Assembly and enclosure

1. Solder R1–R4, C1, Q1, D1, D2, D3 and SW2. D1 and D3 have their cathode bars marked on the PCB. D2 has its cathode at the lower end (toward the antenna edge). The LED manufacturer permits hand soldering with a 300 °C maximum tip temperature for up to 3 s, once per terminal.
2. Solder J3 on the back with its plug opening facing the USB-C edge. Mount Samtec J1/J2 socket strips on the front and XIAO male pin strips below the module. Align the XIAO USB-C connector with the board end marked USB-C. Solder the J4 wires to the bottom BAT pads before seating the module. The official Seeed CAD model verifies the two header rows and module orientation in the STEP assembly.
3. Attach motor leads to J5 with strain relief. Place the 10 mm coin motor in the housing using its adhesive backing. Keep it and the battery pouch clear of the XIAO RF antenna area. The front-facing LED is outside the module outline, suitable for a small window or light guide in the case.
4. Allow room for the larger battery option, wire bends, JST plug and external USB-C plug. The add-on itself is 24 × 30 mm; the selected battery, socket-stack height, switch actuation and cable openings determine the finished enclosure. The assembly STEP includes the XIAO and headers, but the externally wired battery, motor and cable are sized separately. Secure the battery without compressing or bending the pouch.
5. Before connecting a battery: inspect solder joints, verify the resistance and polarity of the limiter, verify neither battery rail nor 3V3 is shorted, and check switch continuity. First power the XIAO by USB without the cell. Confirm LED control on D1, motor PWM on D0, motor supply and the switched BAT pad voltage. With the protected battery, monitor charge current, peak discharge current, and temperature at room temperature. Confirm the firmware resets the motor output LOW and test short and sustained vibrations before wearing the prototype.

## Sources and CAD model attribution

- Course Exercise 5b PCB Design PDF, posted Battery Limiter v1.0 description/preview and the supplied `JLCPCB_DRC_rules_KiCad.zip`. The course rule file is preserved and extended to cover the additional 3V3, BAT_XIAO and MOTOR_LOW power nets.
- Seeed Studio XIAO MG24(Sense) wiki and hardware files: https://wiki.seeedstudio.com/xiao_mg24_getting_started/
- Seeed official XIAO MG24 hardware schematic, page 4 (200 mA charge) and page 5/7 (XIAO pin mapping): https://files.seeedstudio.com/wiki/XIAO_MG24/Getting_Start/XIAO_MGM240S_KICAD_Prj.pdf
- The unmodified 3D model `KiCad/3d/XIAO_MG24_Seeed.step` is from Seeed Studio's official XIAO MG24 v1.0 KiCad project. The project identifies its design license as CC BY-SA 4.0: https://files.seeedstudio.com/wiki/XIAO_MG24/Getting_Start/XIAO_MG24_v1.0_KiCad_260114.zip
- Jauch LP402025JU: https://www.jauch.com/downloadfile/5bf52a2c9e0a56365230449b91ace5d17/140mah_-_lp402025ju_1s1p_2_wire_50mm.pdf
- Jauch LP402535JU: https://www.jauch.com/downloadfile/5bf529b2ebd307d30f2b05b31218ec2f5/370mah_-_lp402535ju_1s1p_2_wire_50mm.pdf
- Vybronics VCLP1020B002L: https://www.vybronics.com/wp-content/uploads/datasheet-files/Vybronics-VCLP1020B002L-datasheet.pdf
- Diodes Incorporated DMN3042L: https://www.diodes.com/datasheet/download/DMN3042L.pdf
- C&K PCM12SMTR: https://www.littelfuse.com/assetdocs/littelfuse-ck-slide-pcm-series-datasheet?assetguid=d2f6a96c-7a9a-4c4e-a5aa-4fe3075dffe5
- Lite-On LTST-C170KGKT: https://optoelectronics.liteon.com/upload/download/DS22-2000-073/LTST-C170KGKT.pdf
- TI TPS62843 regulator family: https://www.ti.com/product/TPS62843
- SGMICRO SGM40567 charger datasheet (4.2 V option, F grounded, 4.166–4.234 V): https://sg-micro.com/product/SGM40567
- Silicon Labs EFR32MG24 radio current specifications: https://www.silabs.com/documents/public/data-sheets/efr32mg24-datasheet.pdf
