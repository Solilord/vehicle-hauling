"""Draws the Vehicle Hauling logo and banner as plain SVG. Lettering is converted to outlines."""
from pathlib import Path
from fontTools.ttLib import TTFont
from fontTools.varLib.instancer import instantiateVariableFont
from fontTools.pens.svgPathPen import SVGPathPen
from fontTools.pens.transformPen import TransformPen

HERE = Path(__file__).parent
YELLOW, NAVY, RED, WHITE = '#F0B323', '#14284B', '#B3261E', '#F4F1E8'
_fonts = {}

def text(s, x, y, size, fill, wght=700, wdth=75, track=0):
    key = (wght, wdth)
    if key not in _fonts:
        _fonts[key] = instantiateVariableFont(TTFont('C:/Windows/Fonts/bahnschrift.ttf'), {'wght': wght, 'wdth': wdth})
    f = _fonts[key]; glyphs = f.getGlyphSet(); cmap = f.getBestCmap(); k = size / f['head'].unitsPerEm
    pen = SVGPathPen(glyphs, ntos=lambda v: f'{v:.1f}'.rstrip('0').rstrip('.'))
    for c in s:
        g = cmap[ord(c)]
        glyphs[g].draw(TransformPen(pen, (k, 0, 0, -k, x, y)))
        x += glyphs[g].width * k + track
    return f'<path fill="{fill}" d="{pen.getCommands()}"/>', x - track

def wheel(x, y, r, ink, bg):
    return (f'<circle cx="{x}" cy="{y}" r="{r+5}" fill="{bg}"/><circle cx="{x}" cy="{y}" r="{r}" fill="{ink}"/>'
            f'<circle cx="{x}" cy="{y}" r="{r*.46:.1f}" fill="{bg}"/><circle cx="{x}" cy="{y}" r="{r*.17:.1f}" fill="{ink}"/>')

def rig(ink, bg, accent):
    """Truck on a 660 x 210 field, ground at y=300. Cab right, plate left, car climbing it."""
    cab = ('M478 232V118Q478 108 488 108H548Q556 108 560 115L584 172L640 181Q652 183 652 195V252H478Z')
    window = 'M512 124H545L565 170H512Z'
    car = ('M4 -14V-33Q4 -41 13 -43L40 -47L66 -68Q70 -71 76 -71H118Q124 -71 129 -67L152 -47L180 -42'
           'Q190 -40 190 -31V-14Z')
    glass = 'M52 -47L71 -62H92V-47ZM98 -47V-62H117L136 -47Z'
    return f'''
<path fill="{ink}" d="M232 202H490V222H640V252H262L232 222Z"/>
<path fill="{ink}" d="M466 150H474V204H466Z"/>
<path fill="{ink}" d="{cab}"/><path fill="{bg}" d="{window}"/>
<path fill="{bg}" d="M494 190H512V196H494Z"/>
{wheel(300,270,30,ink,bg)}{wheel(370,270,30,ink,bg)}{wheel(596,270,30,ink,bg)}
<g transform="translate(20 283) rotate(-24)"><path fill="{ink}" d="{car}"/><path fill="{bg}" d="{glass}"/>
{wheel(42,-16,15,ink,bg)}{wheel(150,-16,15,ink,bg)}</g>
<path fill="{accent}" d="M240 202L234 190L-4 296V300H18Z"/>'''

def tape(x, y, w, h, seg):
    """Red and white conspicuity tape, as on the side of a real trailer."""
    out, i = [], 0
    while i * seg < w:
        out.append(f'<path fill="{RED if i % 2 == 0 else WHITE}" d="M{x+i*seg} {y}h{min(seg, w-i*seg)}v{h}h-{min(seg, w-i*seg)}z"/>'); i += 1
    return ''.join(out)

def svg(w, h, title, body):
    return f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {w} {h}" role="img"><title>{title}</title>{body}</svg>\n'

def fitted(s, x, y, width, size, fill, **k):
    """Track the word out so that stacked lines share both edges."""
    _, end = text(s, 0, y, size, fill, **k)
    return text(s, x, y, size, fill, track=(width - end) / (len(s) - 1), **k)[0]

logo = f'<rect width="512" height="512" rx="36" fill="{YELLOW}"/>'
logo += f'<g transform="translate(42 78) scale(.655)">{rig(NAVY, YELLOW, RED)}</g>'
logo += f'<path fill="{NAVY}" d="M40 274H472V281H40Z"/>'
logo += fitted('VEHICLE', 60, 372, 392, 96, NAVY) + fitted('HAULING', 60, 462, 392, 96, NAVY)
(HERE / 'logo.svg').write_text(svg(512, 512, 'Vehicle Hauling', logo), encoding='utf-8')

ban = f'<rect width="1280" height="360" fill="{YELLOW}"/>'
ban += fitted('VEHICLE', 56, 142, 400, 128, NAVY) + fitted('HAULING', 56, 252, 400, 128, NAVY)
ban += text('Car carriers for GTA VI story mode', 60, 294, 24, NAVY, wght=400, wdth=100)[0]
ban += f'<g transform="translate(560 22) scale(1.02)">{rig(NAVY, YELLOW, RED)}</g>'
ban += f'<path fill="{NAVY}" d="M0 328H1280V360H0Z"/>' + tape(0, 336, 1280, 16, 80)
(HERE / 'banner.svg').write_text(svg(1280, 360, 'Vehicle Hauling', ban), encoding='utf-8')
