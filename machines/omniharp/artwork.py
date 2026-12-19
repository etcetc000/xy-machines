"""Generate three groups of eight keys for the compact display."""
from pathlib import Path

parts = ['<g id="omniharp_panel">', '<rect x="0" y="38" width="480" height="182" fill="#000000"/>']


def caption(x, y, label, size, ident=''):
    parts.append(f'<text {ident} transform="matrix(1 0 0 1 {x} {y})" fill="#EEEEEE" font-family="UniversNextPro-Light" font-size="{size}">{label}</text>')


caption(240, 82, 'Pick root', 24, 'id="omniharp_text"')
for group, label in enumerate(['A','B','+']):
    origin=16+155*group
    caption(origin+60,114,label,15)
    parts.append(f'<path d="M{origin} 121 h137" fill="none" stroke="#777777" stroke-width="1"/>')
    for key in range(8):
        i=group*8+key
        name='F#G#A#BC#D#E'[i%12]
        x=origin+6+18*key
        y=144 if name=='#' else 171
        fill='#333333' if name=='#' else '#777777'
        parts.append(f'<rect x="{x-7}" y="{y-11}" width="14" height="22" fill="{fill}"/>')
        parts.append(f'<circle id="omniharp_dot_{i}" transform="matrix(1 0 0 1 {x} {y})" cx="0" cy="0" r="6" fill="#FFFFFF" stroke="#FFFFFF" stroke-width="1"/>')
        caption(x-4,204,name,13)
parts.append('</g>')
Path(__file__).with_name('panel.svg.fragment').write_text('\n'.join(parts)+'\n')
