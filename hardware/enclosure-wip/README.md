# WORK IN PROGRESS: D1 mini + CC2500 + HLK-PM01 enclosure

> **ACHTUNG – LEBENSGEFÄHRLICHE NETZSPANNUNG / DANGER – MAINS VOLTAGE**
>
> This design contains a 230 VAC power-supply area. 230 VAC can cause death, fire, and serious injury. This is an experimental mechanical fit study, **not** a certified enclosure and **not** a complete electrical design. Do not connect it to mains power in its current state. See [SAFETY.md](SAFETY.md).

This folder contains the current parametric enclosure concept for the ESPHome Emotion Control L&S gateway hardware:

- Wemos/Lolin-style **D1 mini ESP8266**
- **CC2500** 2.4 GHz radio module without external antenna
- **HLK-PM01** 230 VAC to 5 VDC power supply
- reserved input-protection area for two **1 A / 250 VAC TE5 slow-blow fuses** and one **10D561K MOV**

## Status

**Version v0.7-WIP — mechanical prototype only.** The design is suitable for checking fit, printability, and layout. It is not ready for permanent mains operation.

Implemented:

- separated HV supply bay and low-voltage electronics bay
- HLK-PM01 perimeter frame with space for protruding pins
- 36 × 18 mm carrier pocket for the two-fuse + MOV protection board, with X/Y end stops
- separate red insulating cover over the HV bay, screw-mounted on four internal posts and raised to clear the upright MOV envelope
- reinforced **M12 cable-gland opening** with Ø 12.2 mm bore, raised to clear the internal cable-tie anchor; final gland must match the actual cable
- cable-tie anchor near the AC entry
- D1 mini support rails with front USB opening
- CC2500 support pad with the antenna area kept clear
- reduced divider passage for 5 V/GND wiring plus internal wire-guide ribs
- reinforced corner bosses and triangular divider-support gussets
- recessed screw-head seats in the outer lid and HV cover
- manufacturer-sized envelopes for two horizontally mounted TE5 fuses and the upright MOV, with automated clearance assertions
- screw-down lid with raised electricity-hazard pictogram
- ventilation slots on the low-voltage side

Important open items:

- physical copper/lead implementation on the 36 × 18 mm carrier; v0.7 documents a pad-per-hole concept, but the model still validates component bodies rather than copper creepage
- exact cable type/outer diameter; the current M12 gland concept is limited to cable up to 6.5 mm
- final creepage/clearance review for the real wiring layout
- board retention is improved sideways but still not a final positive vertical locking/screwing concept for every board
- print-material suitability and flammability assessment
- review by a qualified electrician before any mains-voltage test

## Required reading

- [SAFETY.md](SAFETY.md) — hazard warning, disclaimer, and safer construction options
- [BOM.md](BOM.md) — proposed parts list for minimum and improved builds
- [PRINTING.md](PRINTING.md) — print orientation, slicing, fit checks, and assembly sequence
- [230V input schematic](diagrams/230v-input-schematic.svg) — fuse/MOV/HLK wiring concept

## Placement diagram

![Placement diagram](diagrams/einbauplan-v0.7.png)

![Protection-carrier layout](diagrams/schutztraeger-layout-v0.7.png)

![Internal HV cover](renders/enclosure-hv-cover.png)

## 230 V input wiring concept

![230 V input schematic](diagrams/230v-input-schematic.svg)

## Files

- `model/enclosure.sculta` — parametric Sculta source model
- `exports/` — generated STL and 3MF files
- `renders/` — preview renderings
- `drawings/enclosure.svg` — generated drawing/blueprint output
- `diagrams/einbauplan-v0.7.png` — annotated placement and wiring diagram
- `diagrams/schutztraeger-layout-v0.7.png` — annotated protection-carrier layout concept
- `diagrams/make_einbauplan_v07.py` — matplotlib generator for the placement diagram
- `diagrams/make_schutztraeger_layout_v07.py` — matplotlib generator for the carrier-layout diagram

Useful print files:

- `exports/base.3mf` / `exports/base.stl` — enclosure base only
- `exports/lid.3mf` / `exports/lid.stl` — lid only
- `exports/hv-cover.3mf` / `exports/hv-cover.stl` — internal HV cover only
- `exports/enclosure-print-plate.3mf` / `.stl` — base, lid, and HV cover arranged as one print plate

The combined print plate is approximately **196 × 136 mm**. Use the individual exports if that does not fit your printer bed.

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

Individual part exports currently require small temporary script variants that remove the other parts and place the exported part at Z=0. Regenerate the diagrams with `python3 diagrams/make_einbauplan_v07.py` and `python3 diagrams/make_schutztraeger_layout_v07.py` from this folder; they require Python matplotlib.
