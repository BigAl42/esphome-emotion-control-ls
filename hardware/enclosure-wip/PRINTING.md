# Printing and assembly guidance — enclosure WIP

> This is still a mechanical prototype for a device containing 230 VAC parts. Printing these parts does not make the design safe or certified. Read [SAFETY.md](SAFETY.md) before using it.

## Recommended print strategy

Print the parts individually first, especially for the first iteration:

1. `exports/hv-cover.3mf` or `hv-cover.stl` — small validation print
2. `exports/base.3mf` or `base.stl`
3. `exports/lid.3mf` or `lid.stl`

The combined `enclosure-print-plate` export contains all three parts, but is approximately **196 × 136 mm** and may be too wide for smaller printer beds.

## Orientation and slicing

| Part | Orientation | Supports | Notes |
|---|---|---|---|
| Base | upright, open side up | no | All screw bosses and internal ribs print vertically |
| Lid | flat, outer face up | no | Screw-head recesses and hazard pictogram are on top |
| HV cover | flat, marked face up | no | Screw-head recesses, handle, and `230V` marking are on top |

Suggested starting point:

- 0.2 mm layer height
- 4 perimeters/walls
- 5 top and bottom layers
- 30–40 % gyroid or grid infill
- no supports
- print slowly enough for accurate small holes and thin ribs

The lid pictogram rises 0.4 mm above the lid. At 0.2 mm layers, a filament color change at approximately Z=3.0 mm can highlight the raised pictogram.

## Material guidance

For a purely unpowered fit test, ordinary PLA or PETG is acceptable. For anything closer to real use, prefer a filament specifically rated flame-retardant/UL94 V-0 and follow the manufacturer's print instructions. Even then, the printed enclosure is not automatically certified or safe for mains voltage.

Avoid using brittle or heat-sensitive material for the HV cover. Do not use the prototype in mains operation merely because it was printed with a flame-retardant filament; joint quality, print orientation, creepage/clearance, cable entry, and assembly quality still matter.

## Post-processing and fit checks

Before assembling electronics:

1. Check that the lid sits flat on the base and all four screw holes align.
2. Test the four HV-cover screw positions. The model assumes small M2 screws into printed posts; do not overtighten them.
3. Check the HLK-PM01 pin clearance and make sure no printed flash or stringing remains in the pin cavity.
4. Test the protection-carrier opening. The v0.7 carrier space is sized for a **36 × 18 mm** board with small clearance; check both X end stops and the positive-Y end stop.
5. Confirm that the carrier layout keeps copper pads, solder filaments, and bent leads away from the pocket edges. The model validates the component bodies, not final copper creepage distances. Keep in mind that only about 2.2 mm clearance is available below the carrier, so cut component leads flush and avoid tall solder filaments.
6. Measure the actual cable before using the M12 entry. The intended M12 gland clamps only **3–6.5 mm**; do not force a larger cable into it. Drill or adjust the hole only while the enclosure is empty and unpowered.
7. Remove sharp print artifacts that could damage cable insulation.

## Assembly sequence

1. Flash/configure the D1 mini before final assembly.
2. Fit the 36 × 18 mm protection carrier with both TE5 fuses and the upright MOV in the HV bay. Follow [the v0.7 carrier layout](diagrams/schutztraeger-layout-v0.7.png): fuses horizontal along X in separated upper/lower conductor paths, MOV upright at the right, and insulated solder-side connections only — no bare free wires.
3. Fit the HLK-PM01 with its pins downward into the frame recess.
4. Route and mechanically secure the input wiring; install proper strain relief.
5. Install the red HV cover and verify that it fully covers the HV bay.
6. Install D1 mini and CC2500 in the low-voltage bay.
7. Route 5 V/GND through the divider passage and keep the CC2500 antenna area clear.
8. Re-check every insulated joint, wire path, screw, and clearance before closing the lid.
9. Have the complete assembly reviewed by a qualified electrician before any mains-voltage test.

## What is still not solved by printing

- certification or flammability validation of the final assembly
- exact creepage/clearance compliance
- final positive locking of every circuit board
- final cable selection/measured diameter; the current M12 concept is limited to cable up to 6.5 mm
- electrical review of the fuse/MOV installation
