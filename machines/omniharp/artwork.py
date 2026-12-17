"""Generate two octaves with markers in four-key phrase groups."""
from pathlib import Path

parts = ['<g id="omniharp_panel">', '<rect x="0" y="38" width="480" height="182" fill="#000000"/>']


def caption(x, y, label, size, ident=''):
    parts.append(f'<text {ident} transform="matrix(1 0 0 1 {x} {y})" fill="#EEEEEE" font-family="UniversNextPro-Light" font-size="{size}">{label}</text>')


caption(240, 82, 'Pick root', 24, 'id="omniharp_text"')
for octave in range(2):
    origin = 13 + 233*octave
    for group in range(3):
        x = origin + group*75
        caption(x+29, 114, 'ABC'[group], 15)
        parts.append(f'<path d="M{x} 121 h65" fill="none" stroke="#777777" stroke-width="1"/>')
    for key, name in enumerate('F#G#A#BC#D#E'):
        x = origin + 8 + (key//4)*75 + 16*(key%4)
        y = 144 if name == '#' else 171
        fill = '#333333' if name == '#' else '#777777'
        parts.append(f'<rect x="{x-7}" y="{y-11}" width="14" height="22" fill="{fill}"/>')
        i = octave*12+key
        parts.append(f'<circle id="omniharp_dot_{i}" transform="matrix(1 0 0 1 {x} {y})" cx="0" cy="0" r="6" fill="#FFFFFF" stroke="#FFFFFF" stroke-width="1"/>')
        caption(x-4, 204, name, 13)
parts.append('</g>')
Path(__file__).with_name('panel.svg.fragment').write_text('\n'.join(parts)+'\n')
