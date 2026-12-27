# RepTempo

RepTempo is a wearable prototype for tracking the lifting and lowering phases of single-arm dumbbell preacher curls. The device is worn on the forearm, just above the wrist. It is being developed for the Ubiquitous Computing course at Karlsruhe Institute of Technology (WS 2026/27).

![PCB preview](hardware/RepTempo_preview.png)

## Project goal

The goal is to use the built-in motion sensor of the Seeed Studio XIAO MG24 Sense to measure arm movement, count repetitions and estimate the time spent lifting and lowering a weight. The planned phone app starts and stops a set over Bluetooth Low Energy and displays the results. An external green LED and vibration motor provide recording feedback.

## Current progress

- Basic XIAO IMU readings: tested using the Serial Monitor.
- Standalone IMU test sketch: compiled successfully; the new sketch still needs a hardware test.
- Add-on PCB: designed and verified in KiCad (0 ERC errors, 0 DRC errors, 0 unconnected pads). Fabrication, assembly and physical testing are still pending.
- Rep counting, phase detection, BLE app integration and enclosure: planned, not complete.

## Firmware

The [IMU test sketch](firmware/RepTempo_IMU_test/RepTempo_IMU_test.ino) is a starting point for the firmware. It reads the three gyroscope and accelerometer axes and prints timestamped CSV data through the USB serial connection at a target rate of 50 Hz. It is not the final rep detection firmware.

To run the test, open the sketch in Arduino IDE, select the XIAO MG24 Sense board, install the Seeed Arduino LSM6DS3 library, upload the sketch and open the Serial Monitor at 115200 baud. The test only needs the bare XIAO over USB.

## Hardware

- Seeed Studio XIAO MG24 Sense with onboard 6-axis IMU and BLE.
- Custom 24 × 30 mm two-layer add-on PCB.
- Green recording LED (D1 GPIO) and coin vibration motor (D0 GPIO through a motor driver).
- Protected LiPo battery, switch and course battery limiter design.

[Hardware details and sources](hardware/README.md) · [KiCad project](hardware/KiCad/RepTempo_2760513.kicad_pro) · [Gerber ZIP](hardware/2760513_gerber.zip) · [Parts list](hardware/2760513_parts.xlsx)

The hardware files are design files, not a fully tested wearable. Confirm physical assembly, electrical operation and actual battery selection before wearing the prototype. The original component and CAD model sources are credited in the hardware documentation. AI tools assisted with design, code and documentation; project decisions and verification status are documented in the course workbook.
