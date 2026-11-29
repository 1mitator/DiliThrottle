# DiliThrottle

**DiliThrottle** is a DIY flight simulator throttle quadrant with 2 levers and 32 configurable buttons.

## Features

* **Dual Throttle Levers:** Two levers featuring adjustable tension and detents.
* **Three Mini-Joystick Modules:** Each combines a mini-joystick, a rotary encoder with push button.
* **Switch Array:** Four `ON-OFF` switches and two `ON-OFF-ON` toggle switches.

## Assembly & Build Guide

1. **Bill of Materials (BOM):** Refer to the BOM list located in the `Assembly` directory for required components and hardware.
2. **3D-Printed Parts:** Print all structural and enclosure parts in PETG (color of your choice). Check the `BOM.csv` for printables.
3. **Mini-Joystick PCB Manufacturing:** Because the DiliThrottle mini-joystick assemblies are compact, ordering them as fabricated PCBs is recommended. Without connectors installed, production costs are under $50 at JLCPCB.
4. **Mini-Joystick Addressing:** Each mini-joystick module requires a unique address. Configure individual addresses by bridging one or more solder jumpers (`J1`, `J2`, `J3`) on each PCB. Refer to the address lookup table in `config.h` to match each jumper configuration to its corresponding address.
5. **Wiring:** Wire all switches, mini-joystick modules, and sensors according to the wiring diagram/guide.
6. **Firmware Upload:** Open the project firmware in the Arduino IDE and upload it to your controller board.

## Magnetic Encoder Calibration

To calibrate the lever magnetic encoders:

1. In `config.h`, set `debugMode` to `true`.
2. Flash the firmware and open the **Serial Monitor** in the Arduino IDE.
3. Move each lever through its full travel range and record the observed minimum and maximum raw values.
4. Update the corresponding minimum and maximum lever threshold values in `config.h`.
5. Set `debugMode` back to `false` and re-upload the firmware for normal operation.