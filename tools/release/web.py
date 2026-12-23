"""web.py - the only way to change the progress page. Page texts are Vietnamese.

  web.py done "text" [--row MATCH]      a line for "Vừa xong"; --row also takes the finished row out of the table
  web.py row MATCH [--pct N] [--note T] [--text T] [--effort T] [--eta T] [--risk thấp|vừa|cao]     MATCH = part of the row's text, must fit one row only
  web.py add GROUP "text" [the same options]        a new row (GROUP A port, B test, C speed, D models, E features, F tidy)
  web.py news "text" [--time HH:MM]     the log of the day (exit32.json), not shown on the page
  web.py now MATCH "text" | now MATCH --drop        a line of "Đang làm gì" (MATCH "-" = new line)
  web.py pic FILE "caption"             copies the picture (as jpg, at most 1920 wide) and puts it first; the page shows the six newest
  web.py show                           rows with their numbers, the newest news, the lines of "Đang làm gì" with their age and a warning when one is old
  web.py push                           makes the pages, looks for private words, uploads, compares what arrived
Every command takes --dry: shows what would change, writes and sends nothing. Old versions of the files stay in bak_web beside them."""
import argparse, json, os, re, shutil, sys, tempfile, time
import kit
from kit import cfg, refuse
SHOWN = 6                                                                    # pictures on the page (bspprogress.PICS_SHOWN)
NAMES = ('plan', 'exit32', 'pics')


def dash(): return cfg('mod') + '/analysis/dash'
def load(n): return json.load(open('%s/%s.json' % (dash(), n), encoding='utf-8'))


class Lock:
    """two agents must not edit the files at the same time (the last one would win)"""
    def __enter__(s):
        s.p = dash() + '/web.lock'
        for k in range(100):
            try: os.close(os.open(s.p, os.O_CREAT | os.O_EXCL)); return s
            except FileExistsError:
                if time.time() - os.path.getmtime(s.p) > 120: os.replace(s.p, s.p + '.stale'); continue
                time.sleep(0.2)
        refuse('another web.py holds %s' % s.p)

    def __exit__(s, *a): os.remove(s.p)


def save(n, j, dry):
    new = json.dumps(j, ensure_ascii=False, indent=1); p = '%s/%s.json' % (dash(), n)
    if dry: return
    b = dash() + '/bak_web'; os.makedirs(b, exist_ok=True); shutil.copy2(p, '%s/%s_%s.json' % (b, n, time.strftime('%Y%m%d_%H%M%S') + '_%03d' % (time.time() * 1000 % 1000)))
    kit.write(p, new)


def one(rows, match, text):
    hit = [k for k, r in enumerate(rows) if match.casefold() in text(r).casefold()]
    if len(hit) != 1: refuse('"%s" fits %d rows, it must fit one%s' % (match, len(hit), ''.join('\n  %d: %s' % (k, text(rows[k])[:100]) for k in hit[:8])))
    return hit[0]


def options(r, a):
    """row = group, task, effort, eta, risk, percent, how counted"""
    while len(r) < 7: r.append(None if len(r) == 5 else '')
    for at, v in ((1, a.text), (2, a.effort), (3, a.eta), (6, a.note)):
        if v is not None: r[at] = kit.check_text(v)
    if a.risk is not None:
        if a.risk not in ('thấp', 'vừa', 'cao', '—'): refuse('--risk is thấp, vừa or cao')
        r[4] = a.risk
    if a.pct is not None:
        if not 0 <= a.pct <= 100: refuse('--pct is 0 to 100')
        if isinstance(r[5], (int, float)) and a.pct < r[5] and not getattr(a, 'lower', False):
            refuse(f'--pct {a.pct} is below the row\'s {r[5]}%: progress on the web never goes down by mistake; '
                   'if the scope really changed, say why in --note and add --lower')
        r[5] = a.pct


def edit(a):
    with Lock():
        now = time.strftime('%H:%M'); day = time.strftime('%d/%m'); J = {n: load(n) for n in NAMES}; before = json.dumps(J, ensure_ascii=False); ch = set()
        if a.cmd == 'done':
            J['plan']['done'].insert(0, [day, kit.check_text(a.text)]); ch.add('plan'); print('+ Vừa xong: %s %s' % (day, a.text))
            if a.row: k = one(J['plan']['rows'], a.row, lambda r: r[1]); print('- row: ' + J['plan']['rows'].pop(k)[1])
        elif a.cmd in ('row', 'add'):
            R = J['plan']['rows']; ch.add('plan')
            if a.cmd == 'add':
                if a.group not in 'ABCDEF' or len(a.group) != 1: refuse('GROUP is one of A B C D E F')
                r = [a.group, '', 'chưa ước tính', '—', 'vừa', 0, 'chưa bắt đầu']; a.text = a.new; options(r, a); R.append(r); print('+ row: %s' % r)
            else:
                r = R[one(R, a.match, lambda r: r[1])]; old = list(r); options(r, a)
                if r == old: refuse('nothing to change: give --pct, --note, --text, --effort, --eta or --risk with a new value')
                for k, n in enumerate(('group', 'task', 'effort', 'eta', 'risk', 'pct', 'note')):
                    if k >= len(old) or r[k] != old[k]: print('  %s: %s -> %s' % (n, old[k] if k < len(old) else None, r[k]))
        elif a.cmd == 'news':
            if a.time and not re.fullmatch(r'[0-2]\d:[0-5]\d', a.time): refuse('--time is HH:MM')
            J['exit32']['news'].insert(0, [a.time or now, kit.check_text(a.text)]); ch.add('exit32'); print('+ news: %s %s' % tuple(J['exit32']['news'][0]))
        elif a.cmd == 'now':
            N = J['exit32']['now']; ch.add('exit32')
            if a.match == '-': N.insert(0, kit.check_text(a.text or '')); print('+ now: ' + N[0])
            else:
                k = one(N, a.match, str); print('- now: ' + N[k])
                if a.drop: N.pop(k)
                else: N[k] = kit.check_text(a.text or ''); print('+ now: ' + N[k])
            at = J['exit32'].get('now_at', {}); J['exit32']['now_at'] = {x: at.get(x) or kit.stamp() for x in N}                     # when each line was written
        elif a.cmd == 'pic':
            J['pics']['items'].insert(0, {'src': picture(a.file, a.dry), 'cap': kit.check_text(a.text)}); J['pics']['title'] = 'Hình mới (%s)' % day; ch.add('pics'); print('+ picture: %(src)s | %(cap)s' % J['pics']['items'][0])
        for n in ('plan', 'exit32'):
            if ch & {'plan', 'exit32'}: J[n]['updated'] = kit.stamp(); ch.add(n)
        assert json.dumps(J, ensure_ascii=False) != before
        for n in sorted(ch): save(n, J[n], a.dry)
    print('DRY: nothing written' if a.dry else 'written: %s. Send it with: web.py push' % ', '.join(n + '.json' for n in sorted(ch)))


def picture(f, dry):
    from PIL import Image
    if not os.path.isfile(f): refuse('no picture ' + f)
    n = re.sub(r'[^a-z0-9_.-]', '_', os.path.splitext(os.path.basename(f))[0].lower())
    if kit.private_hits(n.replace('_', ' ')): refuse('the file name holds a private word: ' + n)
    rel = 'pics%s/%s.jpg' % (time.strftime('%d%m'), n); p = dash() + '/' + rel
    im = Image.open(f).convert('RGB')                                        # written again: the camera and path data inside the file do not go along
    if im.width > 1920: im = im.resize((1920, round(im.height * 1920 / im.width)))
    t = (p if not dry else os.path.join(tempfile.mkdtemp(), 'x.jpg')); os.makedirs(os.path.dirname(t), exist_ok=True)
    im.save(t + '.new.jpg', quality=88)
    if os.path.exists(p) and kit.digest(p) != kit.digest(t + '.new.jpg'): os.remove(t + '.new.jpg'); refuse('another picture with the name %s is there already: rename the file' % rel)
    os.replace(t + '.new.jpg', t)
    return rel


def build_no(t): return [(int(x), int(y), z) for x, y, z in re.findall(r'\bB(\d+)\.(\d+)([a-z]?)\b', t)]


def stale(e):
    """[(line, age, warning)] of "Đang làm gì": a line that names only builds older than the installed one is out of date (found 20/12)"""
    have = build_no(kit.installed()[0]); out = []
    for x in e['now']:
        at = e.get('now_at', {}).get(x); h = (time.time() - time.mktime(time.strptime(at, '%d/%m/%Y %H:%M'))) / 3600 if at else None; w = []
        if have and build_no(x) and max(build_no(x)) < have[0]: w.append('names %s, installed is %s' % ('B%d.%d%s' % max(build_no(x)), 'B%d.%d%s' % have[0]))
        if h is not None and h > 12: w.append('not touched for %d hours' % h)
        out.append((x, 'age unknown' if h is None else '%.1f h' % h, ', '.join(w)))
    return out


def warn_stale():
    for x, age, w in stale(load('exit32')):
        if w: print('OLD LINE in "Đang làm gì" (%s): %s\n   change it: web.py now "..." "new text"   or   web.py now "..." --drop' % (w, x[:110]))


def show(a):
    for k, r in enumerate(load('plan')['rows']): print('%2d %s %4s %s | %s' % (k, r[0], '—' if len(r) < 6 or r[5] is None else '%d%%' % r[5], r[1][:110], (r[6] if len(r) > 6 else '')[:80]))
    e = load('exit32'); print('news:', *('  %s %s' % tuple(x) for x in e['news'][:4]), 'now:', *('  [%s] %s' % (g, x[:130]) for x, g, _ in stale(e)), sep='\n'); warn_stale()


def make(out):
    """the two generators, in a folder of their own; the caller puts the pages in place after the checks"""
    b = cfg('mod') + '/tools/bsptool'; env = {'PYTHONPATH': b}
    r = kit.run([sys.executable, '-B', '-c', 'import sys,types; m=types.ModuleType("save_guard"); m.take=lambda *a: ""; sys.modules["save_guard"]=m; import bsptool; sys.exit(bsptool.main(sys.argv[1:]))',
                 'progress', '--out', out], cwd=cfg('mod'), env=env)
    if r.returncode or not os.path.exists(out + '/progress.html'): refuse('bsptool progress failed: ' + r.stdout[-400:])
    os.makedirs(out + '/t/tools/bsptool'); os.makedirs(out + '/t/analysis/dash'); shutil.copy(b + '/plan_page.py', out + '/t/tools/bsptool'); shutil.copy(dash() + '/plan.json', out + '/t/analysis/dash')
    r = kit.py(out + '/t/tools/bsptool/plan_page.py')
    if r.returncode or not os.path.exists(out + '/t/analysis/dash/plan.html'): refuse('plan_page.py failed: ' + r.stdout[-400:])
    shutil.copy(out + '/t/analysis/dash/plan.html', out); shutil.copy(dash() + '/pics.json', out); shutil.copy(out + '/progress.html', out + '/index.html')


def check_pages(out):
    import html
    P = {n: open(out + '/' + n, encoding='utf-8').read() for n in ('progress.html', 'plan.html', 'pics.json')}; bad = []
    for n, t in P.items():
        if n.endswith('.json'): t = '\n'.join(x['src'] + ' ' + x['cap'] for x in json.loads(t)['items'])
        bad += ['%s: %s: ...%s' % (n, w, c) for w, c in kit.private_hits(t)]
        if '\ufffd' in t: bad.append(n + ': broken letters')
    e, p, t = load('exit32'), load('plan'), html.unescape(P['progress.html'])   # a generator that fails quietly leaves the old page
    if 'cập nhật ' + p['updated'] not in t: bad.append('progress.html has not the time of plan.json (%s)' % p['updated'])
    for what, L in (('plan row', [r[1] for r in p['rows']]), ('line of "Vừa xong"', [x[1] for x in p['done'][:3]]), ('line of "Đang làm gì"', e['now'])):
        bad += ['progress.html lacks the %s: %s' % (what, x[:80]) for x in L if x not in t]
    if 'progress.html#plan' not in P['plan.html']: bad.append('plan.html does not lead to progress.html#plan')
    for x in load('pics')['items'][:SHOWN]:
        if not os.path.exists(dash() + '/' + x['src']): bad.append('picture is missing: ' + x['src'])
    return bad


def push(a):
    out = tempfile.mkdtemp(prefix='bspweb_').replace('\\', '/'); make(out); bad = check_pages(out)
    if bad: refuse('nothing sent:\n  ' + '\n  '.join(bad[:12]))
    warn_stale()
    host, _, folder = cfg('web').partition(':'); ssh = ['ssh', '-n', '-o', 'BatchMode=yes', '-o', 'ConnectTimeout=10', host]; pages = ['progress.html', 'index.html', 'plan.html', 'pics.json']
    want = {x['src']: kit.digest(dash() + '/' + x['src']) for x in load('pics')['items'][:SHOWN]}
    r = kit.run(ssh + ['cd %s && sha256sum %s pics*/* 2>/dev/null; true' % (folder, ' '.join(pages))])
    if r.returncode: refuse('the web host does not answer: ' + r.stdout[-200:].replace(host, '<host>'))
    have = dict(reversed(l.split(None, 1)) for l in r.stdout.splitlines() if re.match(r'[0-9a-f]{64} ', l)); send = [s for s in want if have.get(s) != want[s]]
    print('pages ok, no private word. To send: %s%s' % (', '.join(p for p in pages if have.get(p) != kit.digest(out + '/' + p)) or 'no page', ''.join('\n  ' + s for s in send)))
    if a.dry: print('DRY: nothing sent. Pages to look at: ' + out); return
    for n in pages[:3]: shutil.copy(out + '/' + n, dash() + '/' + n + '.new'); os.replace(dash() + '/' + n + '.new', dash() + '/' + n)
    scp = ['scp', '-q', '-o', 'BatchMode=yes', '-o', 'ConnectTimeout=10']
    for d in sorted({os.path.dirname(s) for s in send}):
        if kit.run(ssh + ['mkdir -p %s/%s' % (folder, d)]).returncode or kit.run(scp + [dash() + '/' + s for s in send if os.path.dirname(s) == d] + ['%s:%s/%s/' % (host, folder, d)]).returncode: refuse('the pictures of %s were not sent' % d)
    if kit.run(scp + [out + '/' + p for p in pages] + ['%s:%s/' % (host, folder)]).returncode: refuse('the pages were not sent')
    want.update({p: kit.digest(out + '/' + p) for p in pages}); r = kit.run(ssh + ['cd %s && sha256sum %s' % (folder, ' '.join(want))])
    have = dict(reversed(l.split(None, 1)) for l in r.stdout.splitlines() if re.match(r'[0-9a-f]{64} ', l)); bad = [n for n in want if have.get(n) != want[n]]
    if bad: refuse('sent, but the web host holds something else: ' + ', '.join(bad))
    print('uploaded %s, %d files compared equal on the web host' % (time.strftime('%H:%M:%S'), len(want)))


def main(argv=None):
    d = argparse.ArgumentParser(add_help=False); d.add_argument('--dry', action='store_true')
    o = argparse.ArgumentParser(add_help=False); o.add_argument('--pct', type=int); o.add_argument('--lower', action='store_true'); [o.add_argument('--' + n) for n in ('note', 'effort', 'eta', 'risk')]
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter, parents=[d]); s = p.add_subparsers(dest='cmd', required=True)
    x = s.add_parser('done', parents=[d]); x.add_argument('text'); x.add_argument('--row')
    x = s.add_parser('row', parents=[d, o]); x.add_argument('match'); x.add_argument('--text')
    x = s.add_parser('add', parents=[d, o]); x.add_argument('group'); x.add_argument('new')
    x = s.add_parser('news', parents=[d]); x.add_argument('text'); x.add_argument('--time')
    x = s.add_parser('now', parents=[d]); x.add_argument('match'); x.add_argument('text', nargs='?'); x.add_argument('--drop', action='store_true')
    x = s.add_parser('pic', parents=[d]); x.add_argument('file'); x.add_argument('text'); s.add_parser('push', parents=[d]); s.add_parser('show', parents=[d])
    a = p.parse_args(argv)
    try: {'push': push, 'show': show}.get(a.cmd, edit)(a)
    except kit.Refused as e: print('REFUSED: %s' % e); return 1
    return 0


if __name__ == '__main__': sys.exit(main())
