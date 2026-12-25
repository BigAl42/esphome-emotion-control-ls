# Proposed parts list — enclosure WIP

This is a planning BOM, not a final audited parts list. Verify ratings, dimensions, certifications, and local requirements before buying or building.

## Core electronics already assumed

| Qty | Part | Notes |
|---:|---|---|
| 1 | D1 mini ESP8266 | Exact USB connector variant and pin-header height still need confirmation |
| 1 | CC2500 module | Without external antenna; keep antenna area clear |
| 1 | HLK-PM01 | 100–240 VAC input, 5 VDC output, 3 W |
| 1 set | Low-voltage hookup wire | Suitable for 5 V logic/power connections |

## Minimum input protection currently reserved

| Qty | Part | Example specification | Notes |
|---:|---|---|---|
| 2 | F1/F2 fuses | 1 A / 250 VAC, slow-blow, TE5 radial | One in each incoming conductor because Euro/Schuko plugs are not polarized; example: Littelfuse 39211000000 or equivalent |
| 1 | MOV1 | 10D561K, 10 mm disc | After the two fuses across both incoming conductors; example: Bourns MOV-10D561K or equivalent |
| 1 | Small carrier/perfboard | approx. 32 × 14 mm in current layout | Very tight with two TE5 fuses plus MOV; verify final footprint and lead spacing before assembly |

## Improved input protection

| Qty | Part | Example specification | Notes |
|---:|---|---|---|
| 1 | C1 X2 capacitor | 0.1 µF / 275 VAC, X2 rated | Across L/N; requires more carrier-board space |
| 1 | L1 common-mode choke | approx. 10–30 mH, suitable current rating | From the HLK-PM01 application circuit; requires significantly more space |
| 1 | Output capacitor | 100–220 µF, approx. 10–16 V | At the 5 V output if needed for ripple/transients |

## Mains input hardware — choose one concept

### Option A: fixed cable

| Qty | Part | Notes |
|---:|---|---|
| 1 | 2-core mains cable | Commonly 2 × 0.75 mm²; exact type depends on local requirements |
| 1 | Certified M12 cable gland/strain relief | Must match the actual cable outer diameter; the current model has a reinforced Ø 12.2 mm bore |
| 1 | Mains plug | Appropriate for the installation location |

### Option B: panel inlet

| Qty | Part | Notes |
|---:|---|---|
| 1 | Panel-mount IEC inlet | Prefer a fused inlet type if dimensions allow; requires redesigning the rear wall |
| 1 | Matching appliance cable | Connector type must match the inlet |

Option B is mechanically cleaner but needs more rear-panel space. Option A is smaller but depends heavily on correct gland selection.

## Wiring and insulation

| Qty | Part | Notes |
|---:|---|---|
| 1 set | Wire ferrules | Sized to the actual conductors; useful for screw/spring terminals |
| 1 set | Heat-shrink tubing | Rated insulation, multiple diameters; cover every exposed mains solder joint |
| optional | Rated enclosed terminals | For example suitable 450 V-rated compact terminals, if space allows |
| 1 set | Cable ties | Small nylon ties for the internal cable-tie anchor |
| optional | insulating tape/self-fusing tape | Supplement only; not a substitute for proper joints and heat shrink |

## Mechanical fasteners and safety hardware

| Qty | Part | Notes |
|---:|---|---|
| 4 | Lid screws | Current model assumes M2.5 × 10 mm self-tapping screws; shallow recesses are sized for typical pan/socket heads |
| optional | M2.5 heat-set inserts + machine screws | Better for repeated opening/closing than self-tapping directly in plastic |
| 1 set | M2/M2.5 board screws, standoffs, or retention straps | Still needed because the rails/pads/end stops do not positively lock every board |
| 1 | Internal HV insulating cover | Modeled as a separate printed part in v0.5; preferably print in red or another warning color |
| 4 | M2 screws for HV cover | Current concept uses four internal posts and recessed heads; start with M2 × 8 mm self-tapping, verify after print |
| 1 | Electricity hazard label | Standard symbol, for example ISO 7010 W012 |
| optional | Red paint/marker or red filament | Highlight the raised electricity-hazard pictogram and internal HV cover |

## Material recommendation

Best option: use a certified flame-retardant commercial enclosure and use the printed part only as an internal adapter/mounting frame.

If the enclosure itself is printed anyway, consider a filament advertised as flame-retardant or UL94 V-0. This still does not make the printed device certified, because print orientation, layer adhesion, wall thickness, heat, wiring, and assembly quality all affect the final safety.
