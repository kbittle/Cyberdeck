# Cyberdeck

A custom PCB used for power control in my cyberdeck. There is a STM32 that reads switches and actuates LED's and power switches.

<img src="docs/3d-rendering.PNG" alt="PCB" width="800">

## 📁 Repository Structure

```text
cyberdeck/
├── docs/                    # Datasheets, schematics, and reference manuals
├── cyberdeck/               # Stm32CubeIDE Project
└── gerbers/                 # PCB Fab files
```

## Hardware

The PCB was designed in EasyEDA Pro. Boards were created and assembled by JLCPCB. Comes out to ~10$ a board for 5 boards.

This board takes power input via 2 USB-C connectors. Power output is switched for 2 USB-A connectors(SDR and IRD) and 1 5V output(external LNA).

## Software

A baremetal app was build for the stm32l051 using Stm32CubeIDE. The app is loaded with a st-linkv2 via the JTAG connector.
