"""Frozen package files: every file a package installs is a copy inside the package folder
(packages\\<name>\\files\\<dst>) with its MD5 written in the manifest ("md5"). A build output that keeps changing
(MOD\\native\\out\\bsp_ultra.dll ...) can then never be installed by an older package, and a re-install or roll-forward
gives back exactly the bytes that were tested.

  bsptool freeze <pkg> [--dry-run]                      copy the current sources in, write md5 (refuses if a source
                                                        differs from an md5 already in the manifest)
  bsptool freeze <pkg> --from-record main|laptop        pin the bytes the LAST INSTALL on that machine wrote (md5_after
                                                        of the install record), found by MD5 in the source, the game
                                                        folder, _ultra_tools\\symbols and every backup folder
install does the plain freeze by itself for a package that is not frozen yet (and refuses when the same package was
installed before from other bytes); install / verify refuse a source whose MD5 is not the manifest md5."""
import glob
import json
import os
import shutil

import bsptext as T


def frozen_dir(m):
    return os.path.join(os.path.dirname(m['_path']), m['name'].lower(), 'files')


def is_frozen(m, f):
    """inside the package folder and pinned by md5"""
    inside = os.path.normcase(os.path.abspath(f['src_abs'])).startswith(os.path.normcase(os.path.abspath(frozen_dir(m))) + os.sep) \
        or os.path.normcase(os.path.abspath(f['src_abs'])).startswith(os.path.normcase(os.path.abspath(os.path.join(os.path.dirname(m['_path']), m['name'].lower()))) + os.sep)
    return bool(f.get('md5_pinned')) and inside


def _candidates(game, dst):
    """local files that may hold an earlier copy of dst (same file name)"""
    base = os.path.basename(dst).lower()
    roots = [os.path.join(game, dst)]
    roots += glob.glob(os.path.join(glob.escape(game), '_ultra_tools', 'symbols', '*', '*'))
    roots += glob.glob(os.path.join(glob.escape(game), '_ultra_tools', 'backup', '*', '**', '*'), recursive=True)
    roots += glob.glob(os.path.join(glob.escape(game), '_ultra_tools', 'backup', '*', '*'))
    return [p for p in dict.fromkeys(roots) if os.path.isfile(p) and os.path.basename(p).lower() == base]


def plan(m, want=None, game=None, extra_dirs=()):
    """-> (actions, problems). want: {dst: md5} to pin (default: manifest md5, else the current source).
    action = {'i', 'dst', 'md5', 'from', 'to', 'src_rel'}"""
    acts, problems = [], []
    fdir = frozen_dir(m)
    for i, f in enumerate(m['files']):
        d = f['dst']
        target = (want or {}).get(d) or f.get('md5_pinned')
        cur = T.md5_file(f['src_abs']) if os.path.isfile(f['src_abs']) else None
        if target is None:
            if cur is None:
                problems.append(f'{d}: source missing: {f["src_abs"]}')
                continue
            target = cur
        target = target.upper()
        src = f['src_abs'] if cur == target else None
        if src is None and game:
            for p in _candidates(game, d) + [q for e in extra_dirs for q in glob.glob(os.path.join(e, '**', os.path.basename(d)), recursive=True)]:
                if T.md5_file(p) == target:
                    src = p
                    break
        if src is None:
            problems.append(f'{d}: no file with MD5 {target} (source is {cur or "missing"})')
            continue
        to = os.path.join(fdir, *d.replace('\\', '/').split('/'))
        rel = os.path.relpath(to, os.path.dirname(m['_path'])).replace('\\', '/')
        acts.append({'i': i, 'dst': d, 'md5': target, 'from': src, 'to': to, 'src_rel': rel})
    return acts, problems


def apply(m, acts, note=None):
    """copy the files in and rewrite the manifest (other keys and their order kept)"""
    for a in acts:
        if os.path.normcase(os.path.abspath(a['from'])) != os.path.normcase(os.path.abspath(a['to'])):
            os.makedirs(os.path.dirname(a['to']), exist_ok=True)
            shutil.copyfile(a['from'], a['to'])
        if T.md5_file(a['to']) != a['md5']:
            raise RuntimeError(f'{a["to"]}: copy is not {a["md5"]}')
    raw = json.load(open(m['_path'], encoding='utf-8'))
    for a in acts:
        e = raw['files'][a['i']]
        if e.get('src') != a['src_rel']:
            e.setdefault('built_from', e.get('src'))
        e['src'] = a['src_rel']
        e['md5'] = a['md5']
    if note:
        raw['warning'] = note
    with open(m['_path'], 'w', encoding='utf-8', newline='\n') as f:
        json.dump(raw, f, ensure_ascii=False, indent=2)
        f.write('\n')


def record_md5(rec):
    """{dst: md5_after} of an install record"""
    return {f['dst']: (f.get('md5_after') or '').upper() for f in (rec or {}).get('files', []) if f.get('md5_after')}


def cmd_freeze(a):
    import bspinstall as I
    from bsptargets import make_target
    m = I.load_manifest(a.pkg)
    want, game = None, None
    if a.from_record:
        tgt = make_target(a.from_record)
        if tgt.kind == 'laptop':
            raise ValueError('--from-record laptop: the files must be found on this machine; use main (or copy them here first)')
        rec = I._find_record(tgt, m['name'])
        if not rec:
            raise ValueError(f'{m["name"]}: no install record on {tgt.label}')
        want = {os.path.normpath(k.replace('\\', '/')): v for k, v in record_md5(rec).items()}
        want = {f['dst']: want.get(f['dst']) for f in m['files'] if want.get(f['dst'])}
        game = tgt.game
        print(f'{m["name"]}: pin the files of the install {rec.get("installed_at")} on {tgt.label} (backup {rec.get("backup")})')
    acts, problems = plan(m, want, game or a.game, a.search or ())
    for x in acts:
        same = os.path.normcase(x['from']) == os.path.normcase(x['to'])
        print(f'  {x["dst"]}  {x["md5"][:8]}  {"(already frozen)" if same else "<- " + x["from"]}')
    for p in problems:
        print('  PROBLEM ' + p)
    if problems:
        print('  nothing written')
        return 1
    if a.dry_run:
        print('  [dry run] nothing written')
        return 0
    apply(m, acts, a.note)
    print(f'  frozen: {frozen_dir(m)}; manifest {m["_path"]} has md5 for {len(acts)} file(s)')
    return 0


def register(sub):
    f = sub.add_parser('freeze', help='copy a package\'s files into its folder and pin their MD5 in the manifest')
    f.add_argument('pkg')
    f.add_argument('--from-record', metavar='TARGET', help='pin what the last install on this target wrote (main)')
    f.add_argument('--game', help='game folder to search for older copies (default: the target of --from-record)')
    f.add_argument('--search', action='append', help='more folders to search by file name + MD5')
    f.add_argument('--note', help='text for the manifest "warning" field')
    f.add_argument('--dry-run', action='store_true')
    f.set_defaults(fn=cmd_freeze)
