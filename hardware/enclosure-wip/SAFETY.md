# 230 VAC safety notes and disclaimer

## Warning / Warnung

**English:** The HLK-PM01 input side is connected directly to mains voltage. 230 VAC can kill, cause severe burns, or start a fire. This repository section is an experimental mechanical design study only. It is not certified, not type-tested, not a complete electrical design, and not instructions for safe mains construction.

**Deutsch:** Die Eingangsseite des HLK-PM01 ist direkt mit Netzspannung verbunden. 230 VAC kann tödlich sein, schwere Verbrennungen verursachen oder Brände auslösen. Dieser Bereich des Repositories ist nur eine experimentelle mechanische Konstruktionsstudie. Er ist nicht zertifiziert, nicht baumustergeprüft, kein vollständiges Elektrodesign und keine Anleitung für einen sicheren Netzspannungsaufbau.

## Disclaimer

This design was generated with AI assistance and has not been independently reviewed or approved by a qualified electrician, test laboratory, or certification body. No representation is made that it complies with VDE, DIN, IEC, CE, UL, or any other safety standard. Use of this information is entirely at your own risk.

Before connecting anything to mains voltage, have the complete electrical and mechanical construction reviewed by a qualified electrician or another person qualified to work on mains-voltage equipment in your jurisdiction.

## Why the current printed prototype is not sufficient

The current enclosure is useful for fit and layout tests, but the following properties are not yet established:

- flammability rating of the printed enclosure and internal supports
- resistance to tracking/CTI of printed plastic surfaces
- real creepage and clearance distances after wiring
- mechanical retention of all mains-carrying parts
- effectiveness of the internal insulating cover and protection against accidental contact when the lid is opened
- strain relief for the exact cable and plug/inlet combination
- heat behavior of the HLK-PM01 and input-protection parts inside the closed box

## Safer construction strategies

### Preferred strategy

Use a commercially manufactured, certified flame-retardant enclosure with suitable approvals and print only an internal mounting frame/adapter. This gives you a known enclosure material, wall thickness, closing system, and often better creepage/clearance geometry.

### If the printed enclosure is still used

Treat it as a prototype only and improve it in at least these ways:

1. Add a separate internal insulating cover over the complete HV bay so opening the outer lid does not directly expose mains parts.
2. Use a proper panel-mount mains inlet or a certified cable gland/strain relief matched to the exact cable diameter; do not pass a loose cable through a bare printed hole.
3. Install the input protection close to the entry. Because Euro/Schuko plugs are not polarized, protect both incoming conductors with F1/F2 and place the MOV after the fuses across the two conductors; never assume which conductor is phase or neutral.
4. Prefer soldered/PCB-mounted mains connections with heat-shrink insulation or properly rated enclosed terminals; avoid loose twisted joints.
   For a perfboard prototype, prefer pad-per-hole construction with insulated solder-side jumpers; continuous stripboard requires verified track breaks and additional inspection.
5. Mechanically fix every board and cable so no part can move onto the HLK-PM01 input pins.
6. Keep the low-voltage and mains wiring separated; cross only through the planned divider passage with short, controlled routing.
7. Keep the CC2500 antenna area free of wires, screws, and the mains supply.
8. Use a warning label with the standard electricity hazard symbol (for example ISO 7010 W012) in addition to the raised pictogram in the outer lid.
9. If printing anyway, consider filament advertised as flame-retardant/UL94 V-0, but remember that printed parts are not automatically certified merely because the raw filament carries a rating.
10. Do not leave the device unattended during initial powered testing and do not perform mains tests without qualified review.

## Electrical minimum versus improved input protection

Minimum currently reserved in the model:

- **F1/F2:** 1 A / 250 VAC slow-blow TE5 fuse in each incoming conductor
- **MOV1:** 10D561K after the fuses across the two incoming conductors

Improved input filtering recommended by the HLK-PM01 application circuit:

- **C1:** 0.1 µF / 275 VAC X2 capacitor across the two incoming conductors
- **L1:** common-mode choke, approximately 10–30 mH, current rating appropriate for the input current

The improved version requires more space and should be planned before finalizing the HV carrier board.

## Marking recommendations

The current lid includes a raised electricity-hazard pictogram. For better visibility:

- paint the raised pictogram red/yellow or use a filament color-change at the pictogram layers
- add a red/yellow adhesive electricity-hazard label on the outer lid
- add a second warning label or red marking on the internal HV cover
- mark the HV side of the internal divider permanently as `230V`
