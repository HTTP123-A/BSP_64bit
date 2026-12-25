# layout_judge.py RUN [--pages N] [--shots DIR] [--expect-fail] [--look DIR] - the layout of the unit selection page (own/menu/order_of_battle.cpp), Windows and Linux.
#   RUN = a flight folder with guest64.log (or the log itself). Three checks, one line each fault, last line "UNITSEL_LAYOUT PASS|FAIL ...":
#   1 rectangles: every "order_of_battle layout" line (what the game drew, measured from its widgets) is judged again here, by the same rules as
#     oob::layoutFault but written apart: rows and titles under the panel's top border and above the help text, no two rows or row + title on each
#     other, the first title there when the list is at its top. The game's own verdict on the line must say the same.
#   2 walk: a page whose list scrolls must have been seen at its top and at its end (first and last row shown); every page has a layout line.
#   3 pictures (--shots, or RUN/shots): the pixels. For every picture taken while a page stood still (picture time against the log's clock) each row
#     of the line has letters where the line says, and between the last row and the help text and between the border and the first title there are none.
#   The plant: a flight with bsp_ultra.ini [oob] band_bottom=814 (the constant of train 3): must FAIL (--expect-fail: exit 0 = PLANT CAUGHT).
#   --want 6/12/0,6/19/0,...: the row counts (designated/upgradeable/bonus) every page must have, in the order of the flight.
#   Windows (tools/win4060): the log has no "INPUT mark" lines; a page ends at the first Escape (key 27) of hidden_run.txt, judged on the machine that flew it, or here from the runner's tar (whole seconds).
#   --look DIR: copies one picture per page (as opened) and one scrolled to the end there.
#   --selftest: the checks on made-up lines, no flight.
import argparse, glob, os, re, shutil, sys, time
PITCH, EDGE, LETTER = 0.027, 0.0015, 0.0105
HEAD = re.compile(r'^\[\s*([\d.]+) t\d+\] (.*)')
PLAN = re.compile(r'order_of_battle: (\d+) rows \((\d+) fixed, (\d+) changeable, (\d+) bonus\)(.*)')
LINE = re.compile(r'order_of_battle layout (OK|FAULT: ([^|]*?)) \| panel ([\d.]+) help ([\d.]+)-([\d.]+) offset ([\d.]+) rows (\d+) first (-?\d+) (-?\d+) (-?\d+) \|(.*)')

def fault(l):
    """the rules, from the rectangles alone"""
    rows, titles, n = l['rows'], l['titles'], l['n']
    if not rows: return 'no row shown'
    for what, r in [('row', rows), ('title', titles)]:
        for i, (a, b) in r.items():
            if a < l['panel'] - EDGE: return "%s %d above the panel's top border" % (what, i)
            if b > l['help'] + EDGE: return '%s %d on the help text' % (what, i)
    mid = {i: (a + b) / 2 for i, (a, b) in rows.items()}
    for i in mid:
        if i + 1 in mid and mid[i + 1] - mid[i] < PITCH - EDGE: return 'rows %d and %d on each other' % (i, i + 1)
    if sorted(rows) != list(range(min(rows), max(rows) + 1)): return 'a hole in the list'
    if l['offset'] == 0 and 0 not in rows: return 'the first row is hidden at the top of the list'
    for s, r in enumerate(l['first']):
        if r < 0:
            if s in titles: return 'title %d without a section' % s
        elif s not in titles:
            if (l['offset'] == 0 and r == 0) or (r in rows and r - 1 in rows): return 'section %d has no title' % s
        else:
            if r in mid and titles[s][1] > mid[r] - LETTER + EDGE: return 'title %d on its first row' % s
            if r - 1 in mid and titles[s][0] < mid[r - 1] + LETTER - EDGE: return 'title %d on the row above' % s
    return None

def read(path):
    pages, bad = [], []
    for raw in open(path, encoding='utf-8', errors='replace'):
        h = HEAD.match(raw.rstrip())
        if not h: continue
        t, x = float(h[1]), h[2]
        if re.search(r'STOP:|guest fault', x): bad.append(x[:150])
        m = PLAN.match(x)
        if m: pages.append(dict(t=t, n=int(m[1]), kinds=tuple(int(m[k]) for k in (2, 3, 4)), scrolls='scrolls' in m[5], lines=[], mark='')); continue
        m = LINE.match(x)
        if m:
            l = dict(t=t, said=m[2] if m[2] else None, panel=float(m[3]), help=float(m[4]), helpEnd=float(m[5]), offset=float(m[6]), n=int(m[7]), first=[int(m[k]) for k in (8, 9, 10)], rows={}, titles={})
            for k, i, a, b in re.findall(r' (T?)(\d+):([\d.]+)-([\d.]+)', m[11]): (l['titles'] if k else l['rows'])[int(i)] = (float(a), float(b))
            if not pages: bad.append('a layout line before any page'); continue
            pages[-1]['lines'].append(l)
        elif x.startswith('INPUT mark ') and pages and x.endswith('_back'):
            pages[-1].setdefault('end', t); pages[-1]['mark'] = x[11:-5].strip()
        end = t if h else 0
    here = os.path.dirname(path); log = next((x for x in (os.path.join(here, 'hidden_run.txt'), os.path.join(os.path.dirname(here), 'hidden_run.txt')) if os.path.exists(x)), '')
    if pages and log:                      # Windows: the driver's own clock (hh:mm:ss of the same PC) against the log's
        stop = os.path.join(here, 'logs', 'guest64.log'); base = os.path.getmtime(stop if os.path.exists(stop) else path) - end
        esc = [int(m[1]) * 3600 + int(m[2]) * 60 + int(m[3]) for m in re.finditer(r'^\ufeff?(\d\d):(\d\d):(\d\d) key 27', open(log, encoding='utf-8', errors='replace').read(), re.M)]
        for p in pages:
            d = time.localtime(base + p['t']); day = d.tm_hour * 3600 + d.tm_min * 60 + d.tm_sec
            after = sorted((e - day) % 86400 for e in esc if (e - day) % 86400 < 600)
            if after: p.setdefault('end', p['t'] + after[0] - 1)
            else: bad.append('no Escape in hidden_run.txt after the page at %.0f s' % p['t'])
    for a, b in zip(pages, pages[1:]): a.setdefault('end', b['t'] - 15)
    if pages: pages[-1].setdefault('end', end)
    return pages, bad, end

def ink(img, a, b):
    """how many pixels of letters stand between the heights a and b in the column of the unit names"""
    import numpy as np
    h, w = img.shape[:2]; y0, y1 = int(round(a * h)), int(round(b * h))
    if y1 <= y0: return 0
    p = img[y0:y1, int(.085 * w):int(.26 * w)].astype(int)
    return int(np.count_nonzero((p[..., 0] > 125) & (p[..., 0] - p[..., 2] > 25)))

def pixels(img, l):
    px = 1.5 / img.shape[0]; last = max(l['rows'])
    for i, (a, b) in l['rows'].items():
        m = (a + b) / 2
        if ink(img, m - LETTER, m + LETTER) < 20: return 'no letters where row %d should be' % i
    if ink(img, l['help'], l['helpEnd']) < 40: return 'no help text where the line says'
    end = l['rows'][last][1]
    if l['help'] - end < 2 * px: return 'no free line between row %d and the help text' % last
    k = ink(img, end + px, l['help'])
    if k > 3: return '%d pixels of letters between the last row and the help text' % k
    if 0 in l['titles']:
        k = ink(img, l['panel'] + 0.002, l['titles'][0][0] - px)
        if k > 3: return '%d pixels of letters over the first title' % k
        if ink(img, *l['titles'][0]) < 40: return 'no letters where the first title should be'
    return None

def judge(run, npages, shots, look, need_pictures=True, want=None):
    log = run if os.path.isfile(run) else os.path.join(run, 'guest64.log')
    if not os.path.exists(log): log = os.path.join(run, 'logs', 'guest64.log')      # a run folder on the Windows machine that flew it
    if not os.path.exists(log): return ['no guest64.log in ' + run], 0, 0
    pages, why, end = read(log); seen = 0
    if want and [p['kinds'] for p in pages] != want: why.append('rows of the pages %s, want %s' % (['%d/%d/%d' % p['kinds'] for p in pages], ['%d/%d/%d' % w for w in want]))
    if len(pages) < npages: why.append('%d unit pages, want %d' % (len(pages), npages))
    for k, p in enumerate(pages):
        name = p['mark'] or 'page %d' % (k + 1); f = None
        if not p['lines']: why.append(name + ': no layout line'); continue
        for l in p['lines']:
            f = fault(l)
            if f or l['said']: why.append('%s at offset %.3f: %s (the game says: %s)' % (name, l['offset'], f or 'no fault', l['said'] or 'OK')); break
        tops = any(0 in l['rows'] and l['offset'] == 0 for l in p['lines']); ends = any(p['n'] - 1 in l['rows'] for l in p['lines'])
        if not tops or not ends: why.append('%s: the %s of the list was never shown' % (name, 'end' if tops else 'top'))
        print('%-8s %d designated %d upgradeable %d bonus | rows seen %s | %d places%s' % ((name,) + p['kinds'] + ('all' if tops and ends else 'NOT ALL', len(p['lines']), ' (scrolls)' if p['scrolls'] else '')))
    pics = sorted((os.path.getmtime(x), x) for x in glob.glob((shots or os.path.join(run, 'shots')) + '/*.png')) if os.path.isdir(run) else []
    if pics:
        import numpy as np; from PIL import Image
        raw = os.path.join(run, 'run', 'guest64.log'); raw = raw if os.path.exists(raw) else os.path.join(run, 'logs', 'guest64.log'); raw = raw if os.path.exists(raw) else log
        base = os.path.getmtime(raw) - end                 # the log's last line was written then
        slack = 1.0 if all(u == int(u) for u, x in pics) else 0.0   # times cut to whole seconds by the tar
        for k, p in enumerate(pages):
            name = p['mark'] or 'page%d' % (k + 1); wrong = None; got = {}
            for i, l in enumerate(p['lines']):
                t1 = p['lines'][i + 1]['t'] if i + 1 < len(p['lines']) else p['end']
                for u, x in pics:
                    if not l['t'] + 1.2 + slack <= u - base <= t1 - 0.7 - slack: continue
                    e = pixels(np.asarray(Image.open(x).convert('RGB')), l); seen += 1
                    got.setdefault('open' if l['offset'] == 0 else 'end' if p['n'] - 1 in l['rows'] else 'mid', x)
                    if e and not wrong: wrong = '%s: %s (%s)' % (name, e, os.path.basename(x))
            if wrong: why.append('picture ' + wrong)
            if look:
                os.makedirs(look, exist_ok=True)
                for w, x in got.items(): shutil.copy2(x, '%s/%s_%s.png' % (look, name, w))
        if not seen: why.append('no picture of a page that stood still')
    elif need_pictures: why.append('no pictures')
    return why, len(pages), seen

def selftest():
    def line(**k):
        l = dict(panel=.175, help=.75, helpEnd=.80, offset=0.0, n=5, first=[0, 3, -1], said=None, rows={0: (.2135, .2445), 1: (.2435, .2745), 2: (.2735, .3045), 3: (.3365, .3675), 4: (.3665, .3975)}, titles={0: (.183, .211), 1: (.306, .334)}); l.update(k); return l
    good = line(); R, T = good['rows'], good['titles']; bad = 0
    cases = [('a good page', good, None), ('row on the help text', line(help=.39), 'on the help text'), ('row over the border', line(panel=.22), 'above the panel'), ('first title gone', line(titles={1: T[1]}), 'section 0 has no title'),
             ('second title gone', line(titles={0: T[0]}), 'section 1 has no title'), ('rows on each other', line(rows={**R, 1: (.2235, .2545)}), 'on each other'), ('hole', line(rows={k: v for k, v in R.items() if k != 1}), 'a hole'),
             ('title on the row above', line(titles={**T, 1: (.29, .318)}), 'on the row above'), ('empty page', line(rows={}), 'no row shown'), ('scrolled, first title gone', line(offset=.05, rows={k: v for k, v in R.items() if k}, titles={1: T[1]}), None)]
    for name, l, want in cases:
        got = fault(l); ok = got is None if want is None else bool(got) and want in got; bad += not ok; print('%-28s -> %-40s %s' % (name, got, 'ok' if ok else 'WRONG'))
    print('LAYOUT_JUDGE SELFTEST', 'FAIL' if bad else 'PASS (%d cases)' % len(cases)); return bool(bad)

if __name__ == '__main__':
    a = argparse.ArgumentParser(); a.add_argument('run', nargs='?'); a.add_argument('--pages', type=int, default=1); a.add_argument('--shots'); a.add_argument('--look'); a.add_argument('--want'); a.add_argument('--expect-fail', action='store_true'); a.add_argument('--selftest', action='store_true')
    a = a.parse_args()
    if a.selftest: sys.exit(selftest())
    why, n, seen = judge(a.run, a.pages, a.shots, a.look, want=[tuple(int(n) for n in w.split('/')) for w in a.want.split(',')] if a.want else None)
    for w in why[:12]: print('  ' + w)
    print('UNITSEL_LAYOUT %s %s | %d pages, %d pictures measured%s' % ('FAIL' if why else 'PASS', os.path.basename(os.path.normpath(a.run)), n, seen, ' | ' + why[0] if why else ''))
    if a.expect_fail:
        hit = [w for w in why if 'help' in w and ('row' in w)]                # the plant is caught only by its own fault, not by a broken flight
        print('UNITSEL_LAYOUT PLANT', 'CAUGHT' if hit else 'NOT CAUGHT'); sys.exit(not hit)
    sys.exit(bool(why))
