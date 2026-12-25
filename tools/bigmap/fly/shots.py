"""shots.py FLIGHT_DIR [--after 6] | --selftest  - one picture per stage out of a flight's shot_clock series, and a check that the pictures show the scene.

shots/<run>/frame_<n>_clock<10 x s>.jpg|png: the number is the mission clock since the load in tenths. Stage starts come from the log ("OKT play stage n .. t T"
or "MKT/MK" lines with the clock beside them), put on the pictures' clock by the "OKT t T game G" lines. For each stage: the first picture at least --after s
after its start that is no flat, black or white picture; copied to stages/stage<n>_<s>s.jpg, all on stages/sheet.jpg. A picture passes when its grey
values spread (standard deviation >= 10), it has at least 40 different grey values, AND something stands in the middle of it: the camera is aimed at a unit
("OKT cam <unit>"), so the middle must have more edges than the sea and sky left and right of it (ratio >= 1.5). Flight T1 (24.12.) had 35 sharp pictures of
empty sea that the grey rule alone let through. The picture is chosen from those 2 .. 28 s after an "OKT cam" line (quiet stages have no camera, a film would stop the time compression: there the player's own view, view()), the best ratio of the stage's first 8."""
import argparse, os, re, shutil, sys

NR = re.compile(r'frame_(\d+)(_clock\d+)?\.(?:jpg|png)$')

RX = re.compile(r'_clock(\d+)\.(?:jpg|png)$')


def rd(p): return open(p, encoding='latin-1', errors='replace').read() if os.path.exists(p) else ''


def look(p):
    from PIL import Image, ImageStat
    im = Image.open(p).convert('L').resize((320, 180)); sd = ImageStat.Stat(im).stddev[0]; n = sum(1 for v in im.histogram() if v)
    return sd >= 10 and n >= 40, 'spread %.0f, %d greys' % (sd, n)


def edges(p):
    """edge strength of the middle box against the boxes left and right of it at the same height (the HUD corners are outside)"""
    from PIL import Image, ImageFilter, ImageStat
    im = Image.open(p).convert('L').resize((640, 360)).filter(ImageFilter.GaussianBlur(1)).filter(ImageFilter.FIND_EDGES); e = lambda x0, x1: ImageStat.Stat(im.crop((x0, 120, x1, 250))).mean[0]
    return e(220, 420) / max(0.3, (e(20, 180) + e(460, 620)) / 2)


def view(p):
    """the same for the player's own view (quiet stages, no camera of the tail): his ship stands in the lower middle, the HUD left and right. Measured 24.12.: empty sea with HUD
    (T1, 9 pictures) 1.10 .. 1.27, HMS Exeter from astern (T2) 1.55 .. 1.81; limit 1.4"""
    from PIL import Image, ImageFilter, ImageStat
    im = Image.open(p).convert('L').resize((640, 360)).filter(ImageFilter.GaussianBlur(1)).filter(ImageFilter.FIND_EDGES); e = lambda x0, x1: ImageStat.Stat(im.crop((x0, 170, x1, 330))).mean[0]
    return e(275, 365) / max(0.3, (e(215, 260) + e(380, 425)) / 2)


def cams(log): return [(m[1], float(m[2])) for m in re.finditer(r'OKT cam (.+?) \S+ t ([\d.]+)', log)]


def starts(log):
    """[(stage, second on the pictures' clock)]"""
    pairs = [(float(a), float(b)) for a, b in re.findall(r'OKT t ([\d.]+) game ([\d.]+)', log)]; out = []
    for n, t in re.findall(r'OKT play stage (\d+) .*? t ([\d.]+)', log):
        off = min(pairs, key=lambda p: abs(p[0] - float(t))) if pairs else (0, 0); out.append((int(n), float(t) + off[1] - off[0] - 0.6))
    return list(dict.fromkeys(out))      # engine.log and guest64.log carry the same lines: each stage once (25.12.: the sheet had stages 1 to 6 twice)


def series(d): return sorted((int(RX.search(f)[1]) / 10, os.path.join(d, f)) for f in (os.listdir(d) if os.path.isdir(d) else []) if RX.search(f))


def page(d):
    """the result page: the mission clock stands there, so shot_clock takes nothing; with shot_every too, the last picture behind the last one of the clock that is not flat.
    -> (path or None, how many pictures there were to choose from, None = the flight had no shot_every)"""
    f = [(int(m[1]), bool(m[2]), os.path.join(d, x)) for x in (os.listdir(d) if os.path.isdir(d) else []) if (m := NR.search(x))]
    if not any(not c for _, c, _ in f): return None, None
    last = max((n for n, c, _ in f if c), default=-1); s = sorted((n, p) for n, c, p in f if not c and n > last)
    return next((p for _, p in reversed(s) if look(p)[0]), None), len(s)


def selftest():
    """a frame of sky and sea with noise (planted: must fail), black (must fail), the same sea with a ship in the middle (must pass)"""
    import random, tempfile
    from PIL import Image, ImageDraw
    random.seed(1); d = tempfile.mkdtemp(); im = Image.new('RGB', (640, 360)); px = im.load(); bad = 0
    for y in range(360):
        for x in range(640): v = int((210 - y * 0.4 if y < 180 else 120 - (y - 180) * 0.4) + random.random() * 3); px[x, y] = (v, v, v)
    im.save(d + '/sea.png'); dr = ImageDraw.Draw(im); dr.polygon([(235, 205), (405, 205), (390, 180), (340, 180), (340, 140), (310, 140), (310, 176), (250, 180)], fill=(30, 35, 40)); [dr.line([(x, 145), (x + 9, 200)], fill=(200, 200, 200)) for x in range(255, 390, 9)]; im.save(d + '/ship.png'); Image.new('RGB', (640, 360)).save(d + '/black.png')
    for n, want in (('sea', False), ('black', False), ('ship', True)): g = look('%s/%s.png' % (d, n))[0] and edges('%s/%s.png' % (d, n)) >= 1.5; print(n, 'passes' if g else 'fails', 'ok' if g == want else 'WRONG'); bad += g != want
    def pages(*names):
        e = tempfile.mkdtemp(); [shutil.copy('%s/%s.png' % (d, src), '%s/frame_%s.png' % (e, n)) for n, src in names]; p, k = page(e); shutil.rmtree(e); return p and os.path.basename(p), k
    for n, got, want in (('result page', pages(('300', 'ship'), ('320_clock150', 'ship'), ('600', 'ship'), ('900', 'black')), ('frame_600.png', 2)),       # the last one is the fade
                         ('no page: the flight ended before it', pages(('300', 'ship'), ('320_clock150', 'ship')), (None, 0)),
                         ('no page: only pictures of the clock', pages(('320_clock150', 'ship')), (None, None))):
        print(n, got, 'ok' if got == want else 'WRONG'); bad += got != want
    one = 'OKT t 10.0 game 12.0\nOKT play stage 1 battle t 5.0\nOKT play stage 2 quiet t 90.0\n'; g = [n for n, _ in starts(one + one)]; print('two logs with the same stages', g, 'ok' if g == [1, 2] else 'WRONG'); bad += g != [1, 2]
    shutil.rmtree(d); print('SHOTS SELFTEST', 'FAIL' if bad else 'PASS'); return bad


def main():
    if '--selftest' in sys.argv: return selftest()
    ap = argparse.ArgumentParser(); ap.add_argument('dir'); ap.add_argument('--after', type=float, default=6); a = ap.parse_args(); out = os.path.join(a.dir, 'stages'); os.makedirs(out, exist_ok=True); got, bad, all_, weak = [], 0, 0, 0
    for run in ('run', 'run2'):
        s = series(os.path.join(a.dir, 'shots', run)) or (series(os.path.join(a.dir, 'shots')) if run == 'run' else []); all_ += len(s)
        if not s: continue
        log = ''.join(rd(os.path.join(a.dir, run, f)) for f in ('engine.log', 'guest64.log')); st = starts(log); cm = cams(log); quiet = {int(x) for x in re.findall(r'OKT play stage (\d+) quiet', log)}
        pairs = [(float(x), float(y)) for x, y in re.findall(r'OKT t ([\d.]+) game ([\d.]+)', log)]; off = pairs[0][1] - pairs[0][0] - 0.6 if pairs else 0
        if not st: st = [(0, 0)]; print('no stage lines in the log: one picture of the start')
        for i, (n, t) in enumerate(st):
            end = st[i + 1][1] if i + 1 < len(st) else 1e9; c_ = []
            for c, p in s:
                if c < t + a.after or c >= end or len(c_) >= 8: continue
                u = next((x for x in reversed(cm) if x[1] + off + 2 <= c), None)
                aimed = bool(u and c - u[1] - off <= 28 and u[1] >= t - off - 1)
                if cm and not aimed and n not in quiet: continue
                ok, why = look(p); c_.append(((edges(p) if aimed else view(p) * 1.5 / 1.4) if ok else 0, c, p, why, u[0] if aimed else "the player's view"))
            if c_ and max(c_)[0] >= 1.5:
                r, c, p, why, u = max(c_); q = os.path.join(out, '%sstage%d_%ds.jpg' % ('load_' if run == 'run2' else '', n, c)); save(p, q); got.append((q, n, c, u + (' (after the load)' if run == 'run2' else ''))); print('stage %d from %.0f s: %s on %s (middle %.1f x the sides, %s)' % (n, t, os.path.basename(p), u, r, why))
            else:
                bad += 1; b = max((x for x in c_ if x[0] > 0), default=None)
                if b: q = os.path.join(out, '%sstage%d_%ds.jpg' % ('load_' if run == 'run2' else '', n, b[1])); save(b[2], q); weak += 1; got.append((q, n, b[1], 'NO UNIT FOUND, look yourself'))      # a dark or quiet stage stays on the sheet
                print('stage %d from %.0f s: NO picture with a unit in it (%s)' % (n, t, ', '.join('%.1f' % x[0] for x in c_) or 'no picture in the stage'))
        end = re.search(r'MK \S+ (won|lost)\b', log); p, k = page(os.path.join(a.dir, 'shots', run))
        if not end: pass
        elif p: save(p, os.path.join(out, '%sresult_page.jpg' % ('load_' if run == 'run2' else ''))); print('result page (%s in the log): %s, LOOK AT IT: it must name the same end' % (end[1], os.path.basename(p)))
        elif k is None: print('result page: not photographed (EXTRA_D3D9=shot_every=300)')
        else: bad += 1; print('result page: NO picture after the end of the mission (%d to choose from)' % k)
    if got:
        from PIL import Image, ImageDraw
        w, h = 640, 360; k = (len(got) + 1) // 2; sh = Image.new('RGB', (2 * w, k * h)); d = ImageDraw.Draw(sh)
        for i, (q, n, c, u) in enumerate(got): x, y = i % 2 * w, i // 2 * h; sh.paste(Image.open(q).convert('RGB').resize((w, h)), (x, y)); d.rectangle((x, y, x + 260, y + 14), fill=(0, 0, 0)); d.text((x + 4, y + 2), 'stage %d  %d s  %s' % (n, c, u), fill=(255, 255, 255))
        sh.save(os.path.join(out, 'sheet.jpg'), quality=88)
    print('SHOTS %d pictures, %d stages shown, %d without' % (all_, len(got) - weak, bad)); return 1 if bad or not got else 0


def save(p, q):
    from PIL import Image
    Image.open(p).convert('RGB').save(q, quality=88)


if __name__ == '__main__': sys.exit(main())
