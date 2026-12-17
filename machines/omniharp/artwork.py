"""Generate a two-hand guide with one live marker per physical key."""
from pathlib import Path

parts = ['<g id="omniharp_panel">', '<rect x="0" y="38" width="480" height="182" fill="#000000"/>']
def caption(x, y, label, size, ident=''):
    parts.append(f'<text {ident} transform="matrix(1 0 0 1 {x} {y})" fill="#EEEEEE" font-family="UniversNextPro-Light" font-size="{size}">{label}</text>')

def marker(i, x, y):
    parts.append(f'<circle id="omniharp_dot_{i}" transform="matrix(1 0 0 1 {x} {y})" cx="0" cy="0" r="7" fill="#FFFFFF" stroke="#FFFFFF" stroke-width="1"/>')

caption(20, 57, 'CHORDS', 16)
caption(262, 57, 'STRINGS', 16)
caption(125, 102, 'Pick root', 32, 'id="omniharp_text"')
for i, (name, x) in enumerate(zip('FFGGAABCCDDE', (0,1,2,3,4,5,6,8,9,10,11,12))):
    x = 30 + x*16
    black = i in (1,3,5,8,10)
    y = 131 if black else 174
    parts.append(f'<circle cx="{x}" cy="{y}" r="11" fill="#393939"/>')
    marker(i, x, y)
    caption(x-5, y+28, '#' if black else name, 14)
    x = 268 + 17*i
    y = 73 + i*4
    parts.append(f'<path d="M{x} {y} V200" fill="none" stroke="#BCBCBC" stroke-width="{3 if i%3==0 else 1}"/>')
    marker(i+12, x, (y+200)//2)
parts.append('</g>')
Path(__file__).with_name('panel.svg.fragment').write_text('\n'.join(parts)+'\n')
