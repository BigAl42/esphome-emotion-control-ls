# Proposed parts list — enclosure WIP

This is a planning BOM, not a final audited parts list. Verify ratings, dimensions, certifications, supplier datasheets, and local requirements before buying or building.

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
| 2 | F1/F2 fuses | TE5 radial, 1 A / 250 VAC, time-lag/slow-blow; body max. approx. 8.5 × 4.0 × 8.0 mm; 5.08 mm lead pitch along the 8.5 mm body width | One in each incoming conductor because Euro/Schuko plugs are not polarized. Mount horizontally in the separated upper/lower conductor paths shown in [the v0.7 carrier layout](diagrams/schutztraeger-layout-v0.7.png). Example series: Littelfuse 392, e.g. `39211000000` or a short-lead/bulk variant. |
| 1 | MOV1 | Bourns `MOV-10D561K` or equivalent; 350 VAC continuous, max. body diameter 12.5 mm, max. height 15.5 mm, max. thickness 5.9 mm, 7.5 ± 0.8 mm lead spacing | After the two fuses across both incoming conductors. The v0.7 model reserves vertical mounting height; do not bend it flat unless the lead insulation and creepage are reviewed. |
| 1 | Small carrier/perfboard | **36 × 18 mm**, nominal 1.6 mm thick | Matches the v0.7 carrier pocket. Prefer pad-per-hole perfboard rather than continuous stripboard; if stripboard is used, every track break must be measured and verified. Keep copper pads and solder filaments at least about 2–3 mm away from the board edges; the model validates component body envelopes, not final copper creepage distances. |

## Improved input protection

| Qty | Part | Example specification | Notes |
|---:|---|---|---|
| 1 | C1 X2 capacitor | 0.1 µF / 275 VAC, X2 rated | Across the incoming conductors; requires more carrier-board space than the current minimum layout |
| 1 | L1 common-mode choke | approx. 10–30 mH, suitable current rating | From the HLK-PM01 application circuit; requires significantly more space |
| 1 | Output capacitor | 100–220 µF, approx. 10–16 V | At the 5 V output if needed for ripple/transients |

## Mains input hardware — choose one concept

### Option A: fixed cable — current enclosure concept

| Qty | Part | Notes |
|---:|---|---|
| 1 | 2-core mains cable | Target **H05VV-F 2 × 0.75 mm²** or equivalent 300/500 V flexible cable. Typical nominal outer diameter is about 6.4 mm, but manufacturer-dependent ranges can be approximately 5.7–7.2 mm. |
| 1 | Certified M12 cable gland/strain relief | **M12 × 1.5, IP68, clamping range 3–6.5 mm**; example type: ITC `180.112` or equivalent. Only suitable if the purchased cable measures ≤ 6.5 mm. |
| 1 | Mains plug | Appropriate for the installation location; preferably buy a correctly molded/factory-assembled cable and plug. |

Do not force a cable larger than 6.5 mm into the M12 gland. If the real cable is larger, choose a thinner suitable cable or redesign the rear wall for a larger gland before printing/assembly.

### Option B: panel inlet

| Qty | Part | Notes |
|---:|---|---|
| 1 | Panel-mount IEC inlet | Prefer a fused inlet type if dimensions allow; requires redesigning the rear wall |
| 1 | Matching appliance cable | Connector type must match the inlet |

Option B is mechanically cleaner but needs more rear-panel space. Option A is smaller but depends heavily on correct cable and gland selection.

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
| not used | M2.5 heat-set inserts + machine screws | Not part of the current design; self-tapping screws were explicitly chosen as sufficient for this prototype |
| 1 set | M2/M2.5 board screws, standoffs, or retention straps | Still needed because the rails/pads/end stops do not positively lock every board vertically |
| 1 | Internal HV insulating cover | Modeled as a separate printed part in v0.7; preferably print in red or another warning color |
| 4 | M2 screws for HV cover | Current concept uses four internal posts and recessed heads; start with M2 × 8 mm self-tapping, verify screw engagement after print |
| 1 | Electricity hazard label | Standard symbol, for example ISO 7010 W012 |
| optional | Red paint/marker or red filament | Highlight the raised electricity-hazard pictogram and internal HV cover |

## Material recommendation

Best option: use a certified flame-retardant commercial enclosure and use the printed part only as an internal adapter/mounting frame.

If the enclosure itself is printed anyway, consider a filament advertised as flame-retardant or UL94 V-0. This still does not make the printed device certified, because print orientation, layer adhesion, wall thickness, heat, wiring, and assembly quality all affect the final safety.

## Reference datasheets used for v0.7 dimensions

- [Littelfuse 392 series TE5 fuse datasheet](https://www.littelfuse.com/assetdocs/fuse-392-datasheet?assetguid=3d41d6b7-af0b-41bc-bce0-d5b1432b6058)
- [Bourns MOV-10D series datasheet](https://www.bourns.com/docs/product-datasheets/MOV10D.pdf)
- [Example M12 gland, 3–6.5 mm clamping range](https://itcproducts.com/product/m12-plastic-cable-gland-black-range-3-6-5mm/)

Supplier equivalents are acceptable only when the electrical ratings, approvals, body dimensions, lead spacing, and clamping range are actually equivalent.
