"""sheet.py - picture sheets of sky flights (tools/sky).
  sheet.py contact OUT.jpg RUN [--cols 2] [--w 960] [--views a,b]          all views of one run, the view's name on each
  sheet.py pair OUT.jpg BEFORE_RUN AFTER_RUN [MORE_RUNS ..] [--w 960] [--views a,b] [--names before,after]   one row per view: before | after [| more]
RUN = a run folder with shots/<view>.png (sky_run.sh names them). Exit 2 when a picture is missing: a hole is never shown as if it were a result."""
import os, sys
from PIL import Image, ImageDraw, ImageFont
VIEWS = ['a', 'b', 'c1', 'c2', 'd', 'f', 'e1', 'e2']
SAYS = dict(a='ship, toward the sun', b='ship, away from the sun', c1='1500 m, level', c2='1500 m, 10 deg down', d='low, toward the coast', f='low, open sea', e1='80 deg up', e2='sky box corner')


def opt(a, k, d):
    if k not in a: return d
    i = a.index(k); v = a[i + 1]; del a[i:i + 2]; return type(d)(v) if d is not None else v


def main(a):
    if len(a) < 3 or a[0] not in ('contact', 'pair'): print(__doc__); return 2
    cols, w = opt(a, '--cols', 2), opt(a, '--w', 960); views = opt(a, '--views', None); names = opt(a, '--names', None); mode, out, runs = a[0], a[1], a[2:]
    path = lambda r, v: os.path.join(r, 'shots', v + '.png'); vs = views.split(',') if views else [v for v in VIEWS if any(os.path.isfile(path(r, v)) for r in runs)]
    miss = [path(r, v) for r in runs for v in vs if not os.path.isfile(path(r, v))]
    if miss or not vs: print('MISSING ' + ' '.join(miss) if miss else 'no pictures'); return 2
    names = names.split(',') if names else [os.path.basename(os.path.normpath(r)) for r in runs]
    cell = [(r, v, '%s  %s: %s' % (names[i], v, SAYS.get(v, ''))) for v in vs for i, r in enumerate(runs)]
    if mode == 'pair': cols = len(runs)
    f = ImageFont.load_default(18); g = 4; im = Image.open(path(*cell[0][:2])); h = w * im.height // im.width; n = -(-len(cell) // cols)
    s = Image.new('RGB', (cols * (w + g), n * (h + g)))
    for i, (r, v, t) in enumerate(cell):
        m = Image.open(path(r, v)).convert('RGB').resize((w, h), Image.LANCZOS); d = ImageDraw.Draw(m); d.rectangle((0, 0, 12 + d.textlength(t, f), 26), fill=(0, 0, 0)); d.text((6, 3), t, fill=(255, 255, 255), font=f)
        s.paste(m, (i % cols * (w + g), i // cols * (h + g)))
    os.makedirs(os.path.dirname(os.path.abspath(out)), exist_ok=True); s.save(out, quality=88); print(out, '%d views, %d run(s)' % (len(vs), len(runs))); return 0


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
