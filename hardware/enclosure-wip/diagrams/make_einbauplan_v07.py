# Generates the annotated v0.7 placement diagram. Requires matplotlib.
from pathlib import Path

import matplotlib.pyplot as plt
from matplotlib.patches import Rectangle, Circle
from matplotlib.lines import Line2D

# Model coordinates: x=-66..66, y=-32..32. Image top = +Y / rear AC side.
fig, ax = plt.subplots(figsize=(16, 9.5), dpi=130)
fig.patch.set_facecolor('#eef1f5')
ax.set_facecolor('#eef1f5')
ax.set_xlim(-78, 78)
ax.set_ylim(-52, 48)
ax.set_aspect('equal')
ax.axis('off')

def rect(x, y, w, h, fc, ec='#26313b', lw=1.4, alpha=1.0, z=2, ls='-'):
    r = Rectangle((x-w/2, y-h/2), w, h, facecolor=fc, edgecolor=ec, linewidth=lw, alpha=alpha, zorder=z, linestyle=ls)
    ax.add_patch(r)
    return r

def label(text, xy, xytext, ha='left'):
    ax.annotate(text, xy=xy, xytext=xytext, ha=ha, va='center', fontsize=10,
                bbox=dict(boxstyle='round,pad=0.28', fc='white', ec='#6f7880', lw=0.8),
                arrowprops=dict(arrowstyle='->', color='#26313b', lw=1.1), zorder=10)

# Title and subtitle
ax.text(-76, 45.5, 'Einbauplan v0.7 — Draufsicht bei abgenommenem Deckel', fontsize=19, weight='bold', color='#101820', ha='left')
ax.text(-76, 42.2, 'Oben im Bild = Gehäuserückseite mit AC-Eintritt; alle Platinen werden von oben eingesetzt', fontsize=10.5, color='#333d46', ha='left')

# Outer shell and inner cavity
rect(0, 0, 132, 64, '#f8f9fa', ec='#1c252c', lw=2.6, z=1)
rect(0, 0, 128, 60, 'none', ec='#8b969e', lw=1.0, z=1)

# HV cover footprint and divider
rect(-36.5, 0, 53, 56, 'none', ec='#c51820', lw=1.7, z=3, ls=(0,(5,3)))
rect(-8, 0, 2, 58, '#9aa4aa', ec='#626e76', lw=1.0, z=4)
rect(-8, 12, 4, 6, 'white', ec='#c51820', lw=1.2, z=6)

# Corner and HV-cover posts
for x in (-60, 60):
    for y in (-26, 26):
        ax.add_patch(Circle((x,y), 3.1, facecolor='#7e8991', edgecolor='#26313b', lw=1.0, zorder=4))
for x in (-55.5,-14):
    for y in (-23,23):
        ax.add_patch(Circle((x,y), 2.3, facecolor='#c51820', edgecolor='#7d1115', lw=1.0, zorder=4, alpha=0.88))

# AC entry and tie anchor
ax.add_patch(Circle((-40,32), 6.1, facecolor='none', edgecolor='#c51820', lw=2.1, zorder=5))
rect(-40, 21, 16, 3, '#f2f3f4', ec='#59636a', lw=1.4, z=4)
rect(-40, 21, 10, 3, '#d7dde1', ec='#8b969e', lw=0.8, z=5)

# HLK frame and HLK module, shifted toward rear (+Y)
rect(-40, 5, 38, 24, '#8195a5', ec='#4d6373', lw=1.5, z=3)
rect(-40, 5, 32, 18, '#a9c2d8', ec='#668096', lw=1.0, z=4)
rect(-40, 5, 34, 20, 'none', ec='#e7f0f8', lw=0.8, z=5)

# Protection-carrier pocket, rails and end stops
rect(-35, -20.8, 36, 18, '#f4e5ae', ec='#9a7b22', lw=1.5, z=4)
# support rails
rect(-50, -20.8, 2, 18, '#927f4f', ec='#5e4f2d', lw=0.8, z=5)
rect(-20, -20.8, 2, 18, '#927f4f', ec='#5e4f2d', lw=0.8, z=5)
# positive-Y and X end stops
rect(-35, -10.8, 38, 1.6, '#927f4f', ec='#5e4f2d', lw=0.8, z=5)
rect(-54, -15.3, 1.6, 6, '#927f4f', ec='#5e4f2d', lw=0.8, z=5)
rect(-16, -15.3, 1.6, 6, '#927f4f', ec='#5e4f2d', lw=0.8, z=5)

# F1/F2 and MOV footprints on carrier
rect(-45.38, -17.1, 8.5, 4, '#d94f4f', ec='#8a2222', lw=1.0, z=6)
rect(-45.38, -24.72, 8.5, 4, '#d94f4f', ec='#8a2222', lw=1.0, z=6)
rect(-27.6, -20.91, 5.9, 12.5, '#ec8b32', ec='#9b5415', lw=1.0, z=6)
ax.text(-45.38, -17.1, 'F1', color='white', weight='bold', ha='center', va='center', fontsize=8, zorder=7)
ax.text(-45.38, -24.72, 'F2', color='white', weight='bold', ha='center', va='center', fontsize=8, zorder=7)
ax.text(-27.6, -20.91, 'MOV', color='white', weight='bold', ha='center', va='center', fontsize=8, zorder=7)

# Low-voltage electronics
rect(18, -11, 25.6, 34.2, '#b8e2b8', ec='#3e783e', lw=1.5, z=3)
rect(7.5, -11, 2.5, 30, '#77a977', ec='#3e783e', lw=0.8, z=4)
rect(28.5, -11, 2.5, 30, '#77a977', ec='#3e783e', lw=0.8, z=4)
rect(18, -32, 11, 3.2, 'white', ec='#c51820', lw=1.4, z=6)
rect(44, 11, 12.2, 18.5, '#efe39a', ec='#927f35', lw=1.5, z=3)

# Wire paths (conceptual)
ax.plot([-40,-40,-46], [30,22,-18], color='#c51820', lw=2.0, zorder=8)
ax.plot([-27,-32,-40], [-18,-6,-3], color='#c51820', lw=2.0, zorder=8)
ax.plot([-8,-1,6], [12,2,-2], color='#1764aa', lw=1.8, zorder=8)
ax.plot([6,37], [-2,6], color='#6a3ea1', lw=1.5, zorder=8)

# Labels
label('M12-Kabelverschraubung\nBohrung Ø 12,2 mm\nKabel ≤ 6,5 mm wählen', (-40,32), (-75,36.5))
label('Kabelbinder-Anker\nZugentlastung AC-Zuleitung', (-40,21), (-75,25))
label('HLK-PM01 34 × 20 mm\nPins nach unten in die Aussparung', (-40,5), (-75,5))
label('Schutzträger 36 × 18 mm\nF1/F2 TE5 1 A träge\nMOV 10D561K stehend', (-35,-22), (-75,-31))
label('5-V/Signal-Durchführung\nin der Trennwand', (-8,12), (-4,34))
label('CC2500 12,2 × 18,5 mm\nAntennenbereich frei halten', (44,11), (46,35))
label('D1 mini 25,6 × 34,2 mm\nUSB-Buchse zeigt nach vorn', (18,-11), (42,-33))
label('USB-Öffnung', (18,-32), (1,-34.8))
label('rote HV-Abdeckung\nauf vier Pfosten verschraubt', (-14,24), (8,22))

# Dimensions and notes
ax.annotate('', xy=(-66,-39), xytext=(66,-39), arrowprops=dict(arrowstyle='<->', color='#26313b', lw=1.1))
ax.text(0,-41.0,'132 mm außen',ha='center',va='top',fontsize=9.5,color='#26313b')
ax.annotate('', xy=(70,-32), xytext=(70,32), arrowprops=dict(arrowstyle='<->', color='#26313b', lw=1.1))
ax.text(72,0,'64 mm außen',ha='left',va='center',fontsize=9.5,color='#26313b',rotation=90)
ax.text(-5,-44.3,'TE5: 8,5 × 4,0 × 8,0 mm, Pitch 5,08 mm',fontsize=8.8,color='#333d46',ha='left')
ax.text(-5,-47.1,'MOV: max. Ø 12,5 mm, Höhe 15,5 mm, Dicke 5,9 mm; Kupfer-/Lötflächen freihalten',fontsize=8.8,color='#333d46',ha='left')

# Legend
legend_items=[
    Line2D([0],[0],color='#c51820',lw=2,label='230-V-AC-Weg'),
    Line2D([0],[0],color='#1764aa',lw=2,label='5-V/Masse-Weg'),
    Line2D([0],[0],color='#6a3ea1',lw=2,label='D1 ↔ CC2500'),
]
ax.legend(handles=legend_items,loc='lower left',bbox_to_anchor=(0.01,0.0),frameon=True,fontsize=9)

out=str(Path(__file__).resolve().parent / 'einbauplan-v0.7.png')
fig.savefig(out,bbox_inches='tight',facecolor=fig.get_facecolor())
print(out)
