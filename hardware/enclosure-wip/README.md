# WORK IN PROGRESS: D1 mini + CC2500 + HLK-PM01 enclosure

> **Status: mechanical fit study / work in progress. Do not treat this as a finished or certified 230 VAC enclosure.**

This folder contains the current parametric enclosure concept for the ESPHome Emotion Control L&S gateway hardware:

- Wemos/Lolin-style **D1 mini ESP8266**
- **CC2500** 2.4 GHz radio module without external antenna
- **HLK-PM01** 230 VAC to 5 VDC power supply
- reserved input-protection area for a **1 A / 250 VAC slow-blow fuse** and a **10D561K MOV**

## Safety warning

The HLK-PM01 is a mains-voltage power supply. This model is only a printable mechanical prototype and is **not** a certified enclosure or complete electrical design. Real 230 VAC use requires at minimum:

- correctly rated fuse and MOV installed according to the HLK-PM01 datasheet
- suitable cable gland and strain relief
- insulated joints and appropriate heat shrink
- adequate creepage and clearance distances
- flame-rated/enclosed construction appropriate for mains equipment
- review by someone qualified to work on mains-voltage equipment

Do not power the assembly from mains voltage in this prototype state.

## Current design state

The current model version is **v0.2**.

Implemented:

- separated HV supply bay and low-voltage electronics bay
- HLK-PM01 perimeter frame with space for protruding pins
- carrier area for fuse + MOV protection board
- cable-tie anchor near the AC entry
- D1 mini support rails with front USB opening
- CC2500 support pad with the antenna area kept clear
- divider passage for 5 V/GND wiring
- screw-down lid with `230V` marking
- ventilation slots on the low-voltage side

Known open items:

- exact fuse holder/carrier-board footprint and mounting method
- exact AC cable diameter and cable-gland selection
- final creepage/clearance review for the real wiring layout
- board retention: the current rails/pads position the boards but do not yet clamp or screw them down
- connector/cable strain relief inside the low-voltage bay
- print-material suitability for real mains use

## Placement diagram

![Placement diagram](diagrams/einbauplan-v0.2.png)

## Files

- `model/enclosure.sculta` — parametric Sculta source model
- `exports/` — generated STL and 3MF files
- `renders/` — preview renderings
- `drawings/enclosure.svg` — generated drawing/blueprint output
- `diagrams/einbauplan-v0.2.png` — annotated placement and wiring diagram

Useful print files:

- `exports/base.3mf` / `exports/base.stl` — enclosure base only
- `exports/lid.3mf` / `exports/lid.stl` — lid only
- `exports/enclosure-print-plate.3mf` / `.stl` — base and lid arranged as one print plate

## Regenerating the model

With the Sculta CLI available:

```bash
sculta eval --strict --critique --profile print --scene \
  --out exports/enclosure-print-plate.3mf \
  --out exports/enclosure-print-plate.stl \
  --render renders/enclosure-print-plate.png \
  --draw drawings/enclosure.svg \
  --view quad --size 900 \
  model/enclosure.sculta
```

Individual base/lid exports currently require small temporary script variants that delete the other part before export.
