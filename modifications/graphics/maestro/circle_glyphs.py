#!/usr/bin/env python3
"""Generate the circle renderer's original monoline glyph and circle masks. Standard library only."""
import math
from pathlib import Path

# All path points use a unit-height coordinate system, baseline y=1.
# Curves are polylines sampled at small intervals, avoiding a font dependency.
def arc(cx, cy, rx, ry, a, b, n=20):
    return [(cx+rx*math.cos(math.radians(a+(b-a)*i/n)),cy+ry*math.sin(math.radians(a+(b-a)*i/n))) for i in range(n+1)]
def oval(w): return arc(w/2,.5,w/2,.5,-90,270)
def curve(a,b,c,d,n=16):
    return [tuple((1-u)**3*a[k]+3*(1-u)**2*u*b[k]+3*(1-u)*u*u*c[k]+u**3*d[k] for k in (0,1)) for u in (i/n for i in range(n+1))]
def bowl(x,y,w,h): return curve((x,y),(x+w*1.35,y),(x+w*1.35,y+h),(x,y+h))
G={
'A':(.72,[[(0,1),(.36,0),(.72,1)],[(.14,.62),(.58,.62)]]),
'B':(.66,[[(0,1),(0,0),(.30,0)]+bowl(.30,0,.28,.48)[1:]+[(0,.48),(.32,.48)]+bowl(.32,.48,.34,.52)[1:]+[(0,1)]]),
'C':(.72,[arc(.36,.5,.36,.5,35,325)]),
'D':(.72,[[(0,1),(0,0),(.24,0)]+curve((.24,0),(.90,0),(.90,1),(.24,1))[1:]+[(0,1)]]),
'E':(.61,[[(.61,0),(0,0),(0,1),(.61,1)],[(0,.49),(.50,.49)]]),
'F':(.61,[[(0,1),(0,0),(.61,0)],[(0,.49),(.50,.49)]]),
'G':(.73,[arc(.365,.5,.365,.5,35,325),[(.73,.57),(.40,.57)],[(.73,.57),(.73,.84)]]),
'H':(.67,[[(0,0),(0,1)],[(.67,0),(.67,1)],[(0,.48),(.67,.48)]]),
'J':(.59,[[(.59,0),(.59,.72)]+curve((.59,.72),(.59,1.10),(0,1.10),(0,.75))[1:]]),
'M':(.83,[[(0,1),(0,0),(.415,.57),(.83,0),(.83,1)]]),
'S':(.66,[curve((.64,.12),(.43,-.12),(0,-.03),(0,.25))+curve((0,.25),(0,.62),(.66,.40),(.66,.76))[1:]+curve((.66,.76),(.66,1.08),(.17,1.10),(0,.89))[1:]]),
'0':(.65,[oval(.65)]),
'1':(.37,[[(0,.21),(.29,0),(.29,1)]]),
'2':(.65,[curve((0,.23),(0,-.10),(.65,-.10),(.65,.24))+curve((.65,.24),(.65,.51),(0,.66),(0,1))[1:]+[(.65,1)]]),
'3':(.65,[curve((0,.08),(.55,-.14),(.95,.32),(.32,.47))+curve((.32,.47),(.90,.47),(.80,1.18),(0,.92))[1:]]),
'4':(.68,[[(.48,1),(.48,0),(0,.67),(.68,.67)]]),
'5':(.65,[[(.64,0),(0,0),(0,.48)]+curve((0,.48),(.83,.21),(.92,1.17),(0,.92))[1:]]),
'6':(.65,[curve((.59,.06),(.07,-.20),(-.06,.40),(0,.70))+curve((0,.70),(0,1.14),(.65,1.14),(.65,.70))[1:]+curve((.65,.70),(.65,.30),(0,.30),(0,.70))[1:]]),
'7':(.65,[[(0,0),(.65,0),(.17,1)]]),
'8':(.65,[arc(.325,.25,.30,.25,0,360),arc(.325,.75,.325,.25,0,360)]),
'9':(.65,[curve((.06,.94),(.58,1.20),(.71,.60),(.65,.30))+curve((.65,.30),(.65,-.14),(0,-.14),(0,.30))[1:]+curve((0,.30),(0,.70),(.65,.70),(.65,.30))[1:]]),
'b':(.43,[[(0,0),(0,1)]+curve((0,1),(.66,.75),(.58,.42),(0,.57))[1:]]),
'#':(.57,[[(.15,1),(.23,0)],[(.36,1),(.44,0)],[(0,.39),(.57,.25)],[(0,.72),(.57,.58)]]),
'+':(.62,[[(0,.5),(.62,.5)],[(.31,.19),(.31,.81)]]),
'?':(.62,[curve((0,.20),(0,-.10),(.62,-.10),(.62,.22))+curve((.62,.22),(.62,.45),(.31,.44),(.31,.72))[1:],[(.31,.99),(.31,1)]]),
}
# Display-only ASCII tokens: o = diminished circle,
# @ = half-diminished circle with slash. All use the same monoline stroke.
G.update({
    'm':(.85,[[(0,1),(0,.35)],[(0,.50)]+curve((0,.50),(.20,.19),(.43,.28),(.43,.58))[1:]+[(.43,1)],[(.43,.50)]+curve((.43,.50),(.65,.19),(.85,.28),(.85,.58))[1:]+[(.85,1)]]),
    'a':(.55,[arc(.265,.67,.265,.33,0,360),[(.53,.34),(.53,1)]]),
    'd':(.55,[arc(.265,.67,.265,.33,0,360),[(.53,0),(.53,1)]]),
    'i':(.12,[[(.06,.36),(.06,1)],[(.06,.12),(.06,.14)]]),
    'n':(.55,[[(0,1),(0,.35)],[(0,.52)]+curve((0,.52),(.18,.18),(.55,.28),(.55,.57))[1:]+[(.55,1)]]),
    's':(.48,[curve((.46,.41),(.27,.25),(0,.30),(0,.51))+curve((0,.51),(0,.76),(.48,.58),(.48,.82))[1:]+curve((.48,.82),(.48,1.04),(.12,1.06),(0,.91))[1:]]),
    'u':(.55,[[(0,.35),(0,.78)]+curve((0,.78),(0,1.11),(.37,1.04),(.55,.83))[1:],[(.55,.35),(.55,1)]]),
    'o':(.43,[arc(.215,.33,.215,.215,0,360)]),
    '@':(.57,[arc(.285,.48,.25,.25,0,360),[(.03,.82),(.54,.14)]]),
})
SIZES=range(8,25)
CHARS='ABCDEFGM0123456789b#+?mad insuo@'.replace(' ','')
def dist2(x,y,a,b):
    dx,dy=b[0]-a[0],b[1]-a[1]; q=dx*dx+dy*dy
    u=max(0,min(1,((x-a[0])*dx+(y-a[1])*dy)/q)) if q else 0
    return (x-a[0]-u*dx)**2+(y-a[1]-u*dy)**2

def glyph(ch,h):
    w,paths=G[ch]; stroke=max(1.05,min(1.35 if h<=19 else 1.55,h*.085)); r=stroke/2
    if ch in "o@": r*=.90
    # One pixel pad each side; all glyph masks share the same height and baseline.
    width=max(3,math.ceil(w*(h-3)+3)); height=h
    segments=[]
    for path in paths:
        coords=[(1.5+x*(h-3),1.5+y*(h-3)) for x,y in path]
        segments+=list(zip(coords,coords[1:]))
    # Evaluate a soft-edged stroke at each pixel centre; coverage transition ~1 px.
    data=[]
    for y in range(height):
        for x in range(width):
            d=math.sqrt(min(dist2(x+.5,y+.5,a,b) for a,b in segments))
            data.append(round(255*max(0,min(1,r+.5-d))))
    return width,data

def emit():
    data=[]; widths=[]; offsets=[]
    for h in SIZES:
        for ch in CHARS:
            w,d=glyph(ch,h); offsets.append(len(data)); widths.append(w); data.extend(d)
    # Circle geometry for the circular tile renderer; two independent coverage masks.
    CIRCLE_SIDE=51
    centre=CIRCLE_SIDE/2
    outer=centre
    inner=outer-1.3
    selected_inner=outer-2.0
    outside=[]; inside=[]; selected=[]
    for y in range(CIRCLE_SIDE):
        for x in range(CIRCLE_SIDE):
            d=math.hypot(x+.5-centre,y+.5-centre)
            outside.append(round(255*max(0,min(1,outer-d))))
            inside.append(round(255*max(0,min(1,inner-d))))
            selected.append(round(255*max(0,min(1,selected_inner-d))))
    def array(typ,name,vals):
        return 'static const '+typ+' '+name+'['+str(len(vals))+'] = {\n'+''.join('    '+','.join(map(str,vals[i:i+24]))+',\n' for i in range(0,len(vals),24))+'};\n'
    out='// Generated by circle_glyphs.py. Original geometric stroke glyphs.\n#pragma once\n'
    out+='enum { CIRCLE_FONT_MIN=%d, CIRCLE_FONT_MAX=%d };\n' % (min(SIZES),max(SIZES))
    out+='static const char CIRCLE_CHARS[] = "'+CHARS+'";\n'
    out+=array('unsigned char','CIRCLE_GLYPH_WIDTH',widths)+array('unsigned int','CIRCLE_GLYPH_OFFSET',offsets)+array('unsigned char','CIRCLE_GLYPH_MASK',data)
    out+=array('unsigned char','CIRCLE_OUTSIDE',outside)+array('unsigned char','CIRCLE_INSIDE',inside)+array('unsigned char','CIRCLE_SELECTED_INSIDE',selected)
    Path(__file__).with_name('build_maestro_circle_masks.h').write_text(out)
if __name__=='__main__': emit()
