"""Emit a standalone SDK 1.41 drawn player from the same portable note source."""
from pathlib import Path
import json
import shutil
import sys

here = Path(__file__).resolve().parent
src = here.parent
out = Path(sys.argv[1])
out.mkdir(parents=True)
for name in ['machine', 'definition']:
    d = json.loads((src / (name+'.json')).read_text())
    if name == 'machine':
        d['sdk'] = '1.41'
    else:
        d['resources'].update(lifecycle=1,controlUpdates=1,projectState=1)
        d['resources']['display'] = dict(stateBytes=28,stateAlignment=4,paths=4,points=14,nodes=18,texts=27,palette=1)
    (out / (name+'.json')).write_text(json.dumps(d, indent=2)+'\n')
for name in ['display.h','display.cpp']:
    shutil.copyfile(here/name,out/name)
shutil.copyfile(src/'player.cpp',out/'player.cpp')
shutil.copytree(src/'tests',out/'tests')

parts = [(here/'header.svg.fragment').read_text()]
def path(d,fill,stroke='#171717',width=1,node=None):
    binding = '' if node is None else f'id="omniharp_node_{node}" '
    parts.append(f'<path {binding}d="{d}" fill="{fill}" stroke="{stroke}" stroke-width="{width}"/>')

def circle(x,y,r,fill,stroke,node=None):
    binding = '' if node is None else f'id="omniharp_node_{node}" '
    parts.append(f'<circle {binding}cx="{x}" cy="{y}" r="{r}" fill="{fill}" stroke="{stroke}" stroke-width="1"/>')

# A small chord zither. The bridge arches toward the treble end.
path('M151 51 L456 102 L466 112 L466 199 L457 208 L151 208 L142 199 L142 60 Z','#191919','#999999')
path('M152 54 L455 105 L460 111 L460 118 L149 66 L149 59 Z','#969696')
path('M149 184 L460 184 L460 199 L455 203 L154 203 L149 198 Z','#4B4B4B')
circle(304,142,36,'#111111','#4B4B4B')
circle(304,142,30,'#000000','#969696')
circle(304,142,26,'#000000','#4B4B4B')
# Pierced sound hole with a six-petal rosette.
for x,y in [(304,130),(314,136),(314,148),(304,154),(294,148),(294,136)]:
    circle(x,y,11,'none','#696969')
for x,y in [(152,80),(456,132),(152,193),(456,193)]:
    circle(x,y,3,'#151515','#AAAAAA')
    path(f'M{x-2} {y+1} l4 -2','none','#aaaaaa')
for i in range(24):
    x=166+12*i
    top=62+2*i
    path(f'M{x} {top} V194','none','#797979' if i%4==0 else '#555555',1)
    circle(x,top,3,'#191919','#cccccc')
    circle(x,194,2,'#191919','#111111')
# Keybed index, three groups of eight. Black keys sit a little higher.
for i in range(24):
    x=158+12*i+8*(i//8)
    black=i%12 in (1,3,5,8,10)
    y=212 if black else 215
    if i%8==0:
        path(f'M{x-4} 209 h8 v9 h-8 Z','#FFFFFF','#FFFFFF',0.5)
    else:
        path(f'M{x-4} {y} h8','none','#888888' if black else '#CCCCCC',2)
for i in range(4):
    pts = [(0,j*15-45) for j in range(7)] + [(2,j*15-45) for j in reversed(range(7))]
    path('M'+' L'.join(f'{x} {y}' for x,y in pts)+' Z','#eeeeee','#ededed',0.6,i)
    circle(0,0,4,'#eeeeee','#eeeeee',i+12)
circle(0,0,5,'#191919','#eeeeee',16)
circle(0,0,4,'#111111','#FFFFFF',17)
for i,size in enumerate([26,15]+[15]*8+[13]):
    parts.append(f'<text id="omniharp_text_{16+i}" transform="matrix(1 0 0 1 0 0)" fill="#EEEEEE" font-family="UniversNextPro-Light" font-size="{size}px">-</text>')
parts.append('<circle id="omniharp_palette_0" cx="-25" cy="-25" r="1" fill="#CDCDCD" stroke="#CDCDCD" stroke-width="1"/>')
parts.append('</g>')
(out/'panel.svg.fragment').write_text('\n'.join(parts)+'\n')
