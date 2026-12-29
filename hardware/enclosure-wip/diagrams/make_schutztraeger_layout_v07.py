# Generates the annotated v0.7 protection-carrier layout diagram. Requires matplotlib.
from pathlib import Path

import matplotlib.pyplot as plt
from matplotlib.patches import Rectangle, Circle

fig, ax = plt.subplots(figsize=(13.5, 7.2), dpi=140)
fig.patch.set_facecolor('#f3f5f7')
ax.set_facecolor('#f3f5f7')
ax.set_xlim(-7, 43)
ax.set_ylim(-10, 25)
ax.set_aspect('equal')
ax.axis('off')

ax.add_patch(Rectangle((0,0),36,18,facecolor='#f7e9b7',edgecolor='#6b5518',lw=2,zorder=1))
for ix in range(15):
    for iy in range(8):
        x=ix*2.54
        y=iy*2.54
        if x <= 36 and y <= 18:
            ax.add_patch(Circle((x,y),0.28,facecolor='#8a6f2d',edgecolor='none',alpha=.32,zorder=2))

def comp_rect(cx,cy,w,h,fc,ec,label):
    ax.add_patch(Rectangle((cx-w/2,cy-h/2),w,h,facecolor=fc,edgecolor=ec,lw=1.8,zorder=5))
    ax.text(cx,cy,label,ha='center',va='center',fontsize=10,weight='bold',color='white',zorder=6)

def hole(x,y,c):
    ax.add_patch(Circle((x,y),0.72,facecolor='white',edgecolor=c,lw=1.6,zorder=7))
    ax.add_patch(Circle((x,y),0.25,facecolor=c,edgecolor='none',zorder=8))

c=lambda n:n*2.54
r=lambda n:n*2.54
# Correct orientation: fuse lead pitch 5.08 mm along X; MOV lead pitch ~7.62 mm along Y.
comp_rect(c(3), r(5), 8.5, 4, '#cf3f3f', '#7f1e1e', 'F1')
comp_rect(c(3), r(2), 8.5, 4, '#cf3f3f', '#7f1e1e', 'F2')
comp_rect(c(10), (r(2)+r(5))/2, 5.9, 12.5, '#ed8d32', '#96520f', 'MOV')

for x,y,col in [
    (c(2),r(5),'#b71c1c'),(c(4),r(5),'#b71c1c'),
    (c(2),r(2),'#1565c0'),(c(4),r(2),'#1565c0'),
    (c(10),r(5),'#b71c1c'),(c(10),r(2),'#1565c0'),
    (c(13),r(5),'#b71c1c'),(c(13),r(2),'#1565c0')]:
    hole(x,y,col)

lw=2.2
# A path: input -> F1 -> fused node -> upper MOV terminal -> HLK output
ax.plot([-3.5,c(2)],[r(5),r(5)],color='#b71c1c',lw=lw,zorder=4)
ax.plot([c(4),c(10),c(13)],[r(5),r(5),r(5)],color='#b71c1c',lw=lw,zorder=4)
# B path: input -> F2 -> fused node -> lower MOV terminal -> HLK output
ax.plot([-3.5,c(2)],[r(2),r(2)],color='#1565c0',lw=lw,zorder=4)
ax.plot([c(4),c(10),c(13)],[r(2),r(2),r(2)],color='#1565c0',lw=lw,zorder=4)

ax.text(-4.2,r(5),'A Eingang',ha='right',va='center',fontsize=10,color='#b71c1c',weight='bold')
ax.text(-4.2,r(2),'B Eingang',ha='right',va='center',fontsize=10,color='#1565c0',weight='bold')
ax.text(c(13)+1.3,r(5),'A zum HLK',ha='left',va='center',fontsize=10,color='#b71c1c',weight='bold')
ax.text(c(13)+1.3,r(2),'B zum HLK',ha='left',va='center',fontsize=10,color='#1565c0',weight='bold')

# pin-pitch annotations
ax.annotate('',xy=(c(2),r(5)+2.8),xytext=(c(4),r(5)+2.8),arrowprops=dict(arrowstyle='<->',color='#7f1e1e',lw=1.0))
ax.text(c(3),r(5)+3.3,'5,08 mm',ha='center',va='bottom',fontsize=8,color='#7f1e1e')
ax.annotate('',xy=(c(10)+4.2,r(2)),xytext=(c(10)+4.2,r(5)),arrowprops=dict(arrowstyle='<->',color='#96520f',lw=1.0))
ax.text(c(10)+4.8,(r(2)+r(5))/2,'7,5–7,62 mm',ha='left',va='center',fontsize=8,color='#96520f')

ax.annotate('',xy=(0,-2.2),xytext=(36,-2.2),arrowprops=dict(arrowstyle='<->',color='#333'))
ax.text(18,-3.5,'36 mm',ha='center',va='top',fontsize=10)
ax.annotate('',xy=(38,0),xytext=(38,18),arrowprops=dict(arrowstyle='<->',color='#333'))
ax.text(39.2,9,'18 mm',ha='left',va='center',fontsize=10,rotation=90)
ax.text(-6.5,22.8,'Schutzträger v0.7 — 36 × 18 mm Bestückungskonzept',fontsize=17,weight='bold',ha='left')
ax.text(-6.5,20.3,'Draufsicht Bauteilseite; oben = Richtung HLK/+Y im Gehäuse',fontsize=9.8,color='#333d46',ha='left')
ax.text(-6.5,-6.0,'Raster 2,54 mm; Positionen an der echten Platine ausrichten. Bauteilseite oben, Lötseite unten; rote/blaue Linien sind isolierte Verbindungen, keine freien blanken Drähte.',fontsize=9.5,ha='left')
ax.text(-6.5,-8.0,'Wichtig: A und B sind beide potenziell phaseführend; Kupfer mindestens ca. 2–3 mm von Platinenkanten fernhalten.',fontsize=9.5,ha='left',color='#8a1f1f')
ax.text(-6.5,-10.0,'Nur Konzept für Lochraster/Einzelpads — vor 230-V-Betrieb vollständige Prüfung durch Elektrofachkraft.',fontsize=9.5,ha='left',color='#8a1f1f',weight='bold')

out=Path(__file__).resolve().parent / 'schutztraeger-layout-v0.7.png'
fig.savefig(out,bbox_inches='tight',facecolor=fig.get_facecolor())
print(out)
