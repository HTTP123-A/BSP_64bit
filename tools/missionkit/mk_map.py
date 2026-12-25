"""mk_map.py - `mk.py view`: a mission as a map with a time line, one self-contained HTML file (no network, nothing from outside).

  python -B mk.py [--from STAGE] view MISSION [MISSION ...] [--out FILE | DIR] [--edit]     MISSION: USN01 | usn/usn_1_marshall | missions/ww2_okinawa.json
  python -B mk.py [--from STAGE] view --all [--out DIR] [--jobs 3]                          every mission + index.html
  python -B mk.py view --list                                                               the names
  (--compare NEW.json, --png and --no-html: the older page and picture of mk_view.py, for a JSON of the kit)
What is on it: land and depth, map edge, units by side and type, paths, places, capture / landing circles, mines, the zones the script asks for, ranges per unit
(gun, torpedo, missile, radar: mk_ranges.py), steps with what appears and what each one waits for (mk_ask.py), who may be exchanged or upgraded, objectives with
their conditions in Vietnamese, findings (mk_check.py), numbers and texts. The data is made by mk_scene.py, the page is web/map.html + .css + .js.
--edit (= `mk.py edit MISSION`): the same page with editing on. Default place: out/view/<scene id>.html"""
import argparse, concurrent.futures, html, json, os, sys, time, traceback
from pathlib import Path

import mklib as M

WEB = M.HERE / 'web'


def page(data):
    r = lambda f: (WEB / f).read_text(encoding='utf-8')
    text = json.dumps(data, ensure_ascii=False, separators=(',', ':')).replace('</', '<\\/').replace('<!--', '<\\!--')
    t = r('map.html').replace('__TITLE__', html.escape(str(data['title'] or data['id'])), 1).replace('__CSS__', r('map.css'), 1).replace('__JS__', r('map.js'), 1)
    return t.replace('__DATA__', text, 1)


def make(name, out=None, edit=False):
    """writes the page; (path, one line for the index)"""
    import mk_check, mk_scene
    s = mk_scene.load(name); f = mk_check.run(s); d = mk_scene.model(s, findings=f); d['edit'] = edit
    p = Path(out) if out and str(out).lower().endswith('.html') else (Path(out) if out else M.HERE / 'out' / 'view') / (M.file_id(s.id) + ('.edit' if edit else '') + '.html')
    p.parent.mkdir(parents=True, exist_ok=True); p.write_text(page(d), encoding='utf-8', newline='\n')
    row = dict(id=s.id, menu=d['menu'], title=d['title'], player=s.player, file=p.name, ships=sum(u['cat'] == 'ship' for u in d['units']), planes=sum(u['cat'] == 'plane' for u in d['units']), steps=len(d['steps']), fails=sum(x['level'] == 'FAIL' for x in f), warns=sum(x['level'] == 'WARN' for x in f), kb=p.stat().st_size // 1024)
    return p, row


def job(a):
    try: return a[0], make(*a)[1], None
    except BaseException as x:
        if isinstance(x, KeyboardInterrupt): raise
        return a[0], None, '%s: %s' % (type(x).__name__, x) + ('' if isinstance(x, SystemExit) else '\n' + traceback.format_exc(limit=-3))


def index(rows, out):
    e = html.escape
    body = ''.join('<tr><td>%s</td><td><a href="%s">%s</a></td><td>%s</td><td class="n">%d</td><td class="n">%d</td><td class="n">%d</td><td class="n">%s</td><td class="n">%s</td></tr>' % (
        e(str(r['menu'] or '')), e(r['file']), e(str(r['title'])), {'Japanese': 'Nhật / Trục', 'Allied': 'Đồng minh'}.get(r['player'], ''), r['ships'], r['planes'], r['steps'], r['fails'] or '', r['warns'] or '') for r in rows)
    css = (WEB / 'map.css').read_text(encoding='utf-8')
    p = Path(out) / 'index.html'
    p.write_text('<!doctype html><html lang="vi"><head><meta charset="utf-8"><title>Các nhiệm vụ</title><style>%s html,body{height:auto}body{padding:14px;display:block;max-width:1100px}</style></head><body><h1>%d nhiệm vụ</h1><table><tr><th>Mã</th><th>Nhiệm vụ</th><th>Người chơi</th><th>Tàu</th>'
                 '<th>Tốp máy bay</th><th>Chặng</th><th>Lỗi</th><th>Nên xem</th></tr>%s</table></body></html>' % (css, len(rows), body), encoding='utf-8', newline='\n')
    return p


def many(work, jobs):
    """(name, result, fault) of make() for each; several processes, each with its caches"""
    jobs = max(1, min(jobs, len(work)))
    if jobs == 1: yield from map(job, work); return
    with concurrent.futures.ProcessPoolExecutor(jobs) as ex: yield from ex.map(job, work, chunksize=4)


def main(argv=None):
    a = list(sys.argv[1:] if argv is None else argv)
    if any(x.split('=')[0] in ('--compare', '--png', '--no-html') for x in a): import mk_view; return mk_view.main(a)
    ap = argparse.ArgumentParser(prog='mk.py view', description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('mission', nargs='*'); ap.add_argument('--all', action='store_true'); ap.add_argument('--list', action='store_true'); ap.add_argument('--out'); ap.add_argument('--edit', action='store_true'); ap.add_argument('--jobs', type=int, default=3)
    o = ap.parse_args(a)
    import mk_scene
    if o.list:
        for r in mk_scene.names(): print('%-10s %-48s %-34s %s' % (r[0], r[1], r[2], r[3]))
        return 0
    if not o.mission and not o.all: ap.print_help(); return 2
    todo = [r[1] for r in mk_scene.names()] if o.all else o.mission
    if o.all: mk_scene.worth(); mk_scene.classes(); import mk_ranges; mk_ranges.ranges()          # the caches once, not in every process
    out = o.out or (str(M.HERE / 'out' / 'view') if o.all else None)
    if o.all or len(todo) > 1:
        if out and out.lower().endswith('.html'): raise SystemExit('mk view: --out must be a folder for several missions')
    t0 = time.time(); rows, bad = [], 0
    for name, row, err in many([(n, out, o.edit) for n in todo], o.jobs):
        if err: bad += 1; print('%-44s FAIL %s' % (name, err), flush=True); continue
        rows.append(row); print('%-44s %4d ships %3d planes %d steps, %d faults, %d to look at, %d KB  %s' % (row['id'], row['ships'], row['planes'], row['steps'], row['fails'], row['warns'], row['kb'], row['file']), flush=True)
    if o.all: print('index: %s' % index(rows, out))
    if len(todo) > 1: print('%d pages, %d failed, %.0f s' % (len(rows), bad, time.time() - t0))
    elif rows: print('wrote %s' % ((Path(out) if out and out.lower().endswith('.html') else (Path(out) if out else M.HERE / 'out' / 'view') / rows[0]['file'])))
    return 1 if bad else 0


if __name__ == '__main__': sys.exit(main())
