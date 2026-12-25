# WORK IN PROGRESS: D1 mini + CC2500 + HLK-PM01 enclosure

> **ACHTUNG – LEBENSGEFÄHRLICHE NETZSPANNUNG / DANGER – MAINS VOLTAGE**
>
> This design contains a 230 VAC power-supply area. 230 VAC can cause death, fire, and serious injury. This is an experimental mechanical fit study, **not** a certified enclosure and **not** a complete electrical design. Do not connect it to mains power in its current state. See [SAFETY.md](SAFETY.md).

This folder contains the current parametric enclosure concept for the ESPHome Emotion Control L&S gateway hardware:

- Wemos/Lolin-style **D1 mini ESP8266**
- **CC2500** 2.4 GHz radio module without external antenna
- **HLK-PM01** 230 VAC to 5 VDC power supply
- reserved input-protection area for a **1 A / 250 VAC slow-blow fuse** and a **10D561K MOV**

## Status

**Version v0.3-WIP — mechanical prototype only.** The design is suitable for checking fit, printability, and layout. It is not ready for permanent mains operation.

Implemented:

- separated HV supply bay and low-voltage electronics bay
- HLK-PM01 perimeter frame with space for protruding pins
- carrier area for fuse + MOV protection board
- cable-tie anchor near the AC entry
- D1 mini support rails with front USB opening
- CC2500 support pad with the antenna area kept clear
- divider passage for 5 V/GND wiring
- screw-down lid with raised `GEFAHR 230V` marking
- ventilation slots on the low-voltage side

Important open items:

- exact fuse holder/carrier-board footprint and mounting method
- exact AC input method: fixed cable + gland versus panel-mount IEC inlet
- final creepage/clearance review for the real wiring layout
- board retention: the current rails/pads position the boards but do not yet clamp or screw them down
- internal insulating cover over the complete HV bay
- print-material suitability and flammability assessment
- review by a qualified electrician before any mains-voltage test

## Required reading

- [SAFETY.md](SAFETY.md) — hazard warning, disclaimer, and safer construction options
- [BOM.md](BOM.md) — proposed parts list for minimum and improved builds

## Placement diagram

![Placement diagram](diagrams/einbauplan-v0.3.png)

## Files

- `model/enclosure.sculta` — parametric Sculta source model
- `exports/` — generated STL and 3MF files
- `renders/` — preview renderings
- `drawings/enclosure.svg` — generated drawing/blueprint output
- `diagrams/einbauplan-v0.3.png` — annotated placement and wiring diagram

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
