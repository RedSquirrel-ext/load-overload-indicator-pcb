# Vehicle Overload Indicator (Load-Cell PCB + PSoC Firmware)

A battery-powered device that reads a load cell through an HX711 amplifier, takes a maximum-load setting as an input, and warns the driver when a vehicle is near or over its load limit. This was a three-person team project for ASU EGR 304, Spring 2025.

> **My part:** [Mike to confirm: e.g. PCB schematic and layout, firmware]. Teammates' names are left out until they say it's OK.

<!-- TODO: add docs/img/board.jpg and a photo of the prototype -->

## Why

An overloaded vehicle steers worse, takes longer to brake, and wears out its tires and suspension faster. The goal was an easy-to-install indicator that shows the load and flags when the vehicle is overloaded.

## Requirements

- Runs on a battery
- Reads pressure/load values
- Takes the maximum load value as an input
- Indicates when the maximum load is near or reached

## Repository layout

```
kicad/      KiCad project (Final_project.kicad_pro), schematic, PCB, project symbol/footprint libraries
gerbers/    Fabrication files
docs/       schematic.pdf, pcb.pdf
firmware/   PSoC 4 (CY8C4247) PSoC Creator project: HX711 24-bit read and load threshold logic (main.c)
```

## Viewing / building

- **PCB:** open `kicad/Final_project.kicad_pro` in KiCad 8 or later, or view `docs/schematic.pdf` and `docs/pcb.pdf`.
- **Firmware:** open `firmware/Final_Project.cyprj` in PSoC Creator 4.4 and build it.

## Results

- The prototype proved successful, being able to measure weights within half a pound and appropriately notify the user when an overweight condition is triggered.

## License

MIT. See [LICENSE](LICENSE).
