"""bsptool backup report: what is in <game>\\_ultra_tools\\backup. READ ONLY - it never deletes or moves anything.
Per backup folder: date, files, size; per file kind (by file name): how many copies, how many different contents (MD5),
how many bytes are exact duplicates of an older copy; copies equal to the file now in the game."""
import collections
import datetime
import os
import re

from bsptext import MOD, md5_file
from bsptargets import MAIN_GAME

CLASS_TABLES = {'vehicleclasses.lua', 'unitlib.lua', 'deviceclasses.lua', 'bulletclasses.lua'}


def _mb(n):
    return f'{n / 1048576:.1f} MB'


def scan(root):
    dirs = []
    for d in sorted(os.listdir(root)):
        full = os.path.join(root, d)
        if not os.path.isdir(full):
            continue
        m = re.match(r'^pre_(.+?)_(\d{8})(?:_.*)?$', d) or re.match(r'^(.+?)_(\d{8})', d)
        name, date = (m.group(1), m.group(2)) if m else (d, '')
        files = []
        for base, _, fs in os.walk(full):
            for f in fs:
                p = os.path.join(base, f)
                files.append({'rel': os.path.relpath(p, full), 'size': os.path.getsize(p), 'md5': md5_file(p),
                              'mtime': os.path.getmtime(p)})
        dirs.append({'dir': d, 'name': name, 'date': date, 'files': files, 'size': sum(f['size'] for f in files),
                     'bsptool': any(f['rel'] == '_bsptool.json' for f in files)})
    return dirs


def report(root=None, game=None, out=None, say=print):
    game = game or MAIN_GAME
    root = root or os.path.join(game, '_ultra_tools', 'backup')
    dirs = scan(root)
    # every game file name -> current game file MD5 (looked up by the relative path if the backup keeps it)
    allfiles = [(d, f) for d in dirs for f in d['files'] if f['rel'] != '_bsptool.json']
    total = sum(f['size'] for _, f in allfiles)
    by_kind = collections.defaultdict(list)
    for d, f in allfiles:
        by_kind[os.path.basename(f['rel']).lower()].append((d, f))
    # duplicates: same MD5 seen in an older backup (sort by folder date, then file time)
    seen, dup_bytes, dup_by_dir = {}, 0, collections.Counter()
    for d, f in sorted(allfiles, key=lambda x: (x[0]['date'], x[1]['mtime'])):
        if f['md5'] in seen:
            dup_bytes += f['size']; dup_by_dir[d['dir']] += f['size']
        else:
            seen[f['md5']] = d['dir']
    cur_cache = {}

    def current_md5(rel):
        p = os.path.join(game, rel)
        if p not in cur_cache:
            cur_cache[p] = md5_file(p)
        return cur_cache[p]

    L = []
    w = L.append
    w(f'# Bao cao backup ({datetime.datetime.now():%Y-%m-%d %H:%M}) - CHI BAO CAO, khong xoa gi')
    w('')
    w(f'Thu muc: `{root}`')
    w('')
    w(f'- {len(dirs)} thu muc backup, {len(allfiles)} file, {_mb(total)}.')
    w(f'- Trung noi dung (cung MD5 voi mot ban cu hon o backup khac): {_mb(dup_bytes)} ({100 * dup_bytes / max(total, 1):.0f}%).')
    w(f'- Thu muc do bsptool tao (co _bsptool.json): {sum(d["bsptool"] for d in dirs)}.')
    nodate = [d['dir'] for d in dirs if not d['date']]
    if nodate:
        w(f'- Khong doc duoc ngay tu ten: {", ".join(nodate)}')
    w('')
    w('## Theo loai file (ten file)')
    w('')
    w('| File | So ban | Noi dung khac nhau | Tong | Trung | Ban nao = file game hien tai |')
    w('|---|---:|---:|---:|---:|---|')
    rows = []
    for kind, lst in by_kind.items():
        size = sum(f['size'] for _, f in lst)
        uniq = len({f['md5'] for _, f in lst})
        dsize = sum(f['size'] for d, f in lst if seen.get(f['md5']) != d['dir'])
        same = sorted({d['dir'] for d, f in lst if '\\' in f['rel'] and f['md5'] == current_md5(f['rel'])})
        rows.append((size, kind, len(lst), uniq, dsize, same))
    for size, kind, n, uniq, dsize, same in sorted(rows, reverse=True)[:40]:
        flag = ' **(bang class)**' if kind in CLASS_TABLES else ''
        w(f'| {kind}{flag} | {n} | {uniq} | {_mb(size)} | {_mb(dsize)} | {", ".join(same[:3]) + (" ..." if len(same) > 3 else "") if same else "-"} |')
    w('')
    w('## Bang class (vehicleclasses / unitlib / deviceclasses / bulletclasses)')
    w('')
    for kind in sorted(CLASS_TABLES):
        lst = by_kind.get(kind, [])
        if not lst:
            continue
        w(f'- `{kind}`: {len(lst)} ban trong {len({d["dir"] for d, _ in lst})} thu muc, {len({f["md5"] for _, f in lst})} noi dung khac nhau, '
          f'{_mb(sum(f["size"] for _, f in lst))}.')
    w('')
    w('## Theo thu muc (lon nhat truoc)')
    w('')
    w('| Thu muc | Ngay | File | Kich thuoc | Trung ban cu hon | bsptool |')
    w('|---|---|---:|---:|---:|---|')
    for d in sorted(dirs, key=lambda d: -d['size']):
        w(f'| {d["dir"]} | {d["date"] or "?"} | {len(d["files"])} | {_mb(d["size"])} | {_mb(dup_by_dir[d["dir"]])} | {"x" if d["bsptool"] else ""} |')
    w('')
    w('## Goi y don (CHUA LAM, can user duyet)')
    w('')
    w(f'- Xoa cac ban trung noi dung voi mot ban cu hon se giai phong khoang {_mb(dup_bytes)}; van giu ban cu nhat cua moi noi dung,')
    w('  nhung cac lenh rollback cu tro vao duong dan cu the (vd `pre_BOMBSLOT_20261207`), nen chi nen thay file trung bang mot file ghi chu "xem <thu muc goc>", khong xoa thu muc.')
    w('- Tuy chon an toan hon: nen (zip) cac thu muc cu hon 30 ngay, giu nguyen ten.')
    text = '\r\n'.join(L) + '\r\n'
    if out:
        os.makedirs(os.path.dirname(out), exist_ok=True)
        with open(out, 'w', encoding='utf-8', newline='') as f:
            f.write(text)
        say(f'report: {out}')
    say(f'{len(dirs)} backups, {len(allfiles)} files, {_mb(total)}; duplicates of an older copy {_mb(dup_bytes)}')
    return 0


def register(sub):
    b = sub.add_parser('backup', help='backup report (read only)')
    bs = b.add_subparsers(dest='bcmd', required=True)
    r = bs.add_parser('report', help='statistics of _ultra_tools\\backup, never deletes')
    r.add_argument('--root', help='backup folder (default: main game _ultra_tools\\backup)')
    r.add_argument('-o', '--out', default=os.path.join(MOD, 'tools', 'bsptool', 'reports', f'backup_report_{datetime.date.today():%Y%m%d}.md'))
    r.set_defaults(fn=lambda a: report(a.root, None, a.out))
