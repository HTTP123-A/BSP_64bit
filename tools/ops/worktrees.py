"""worktrees.py - which worktrees and packages can leave C: (23.12, workflow review). It REMOVES NOTHING: it writes a report and a script
that the coordinator runs after the owner says yes.

  python -B tools/ops/worktrees.py [--root C:/BSP/w] [--into b20rel] [--idle-days 1] [--cold E:/BSP_cold] [--no-size]
      -> out/ops/worktrees_<date>.tsv     every worktree under --root: name, branch, last commit, idle days, merged into --into, dirty files, out/ size
         out/ops/packages_<date>.tsv      every folder of <release tree>/out/package: keep (installed / newest built / building) or move
         out/ops/cleanup_<date>.sh        ONE command: bash out/ops/cleanup_<date>.sh  (moves out/ of each candidate and old packages to --cold, then
                                          `git worktree remove` WITHOUT --force: a worktree with changes stays and is named; branches are kept)
Candidate worktree = its HEAD is in --into, no changed tracked file, nothing committed or touched for --idle-days, not a protected name.
Protected: the release tree, wf, and every worktree whose branch is checked out by a running job (a *.lock file in its gitdir)."""
import argparse, json, os, subprocess, sys, time
from concurrent.futures import ThreadPoolExecutor
HIDDEN = 0x08000000 if os.name == 'nt' else 0
TREE = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..')).replace('\\', '/')
PROTECT = {'wf', 'g2d_wt'}
# 23.12: the data stage and the release config name worktrees by path (build_release.py REPO = C:\\BSP\\w\\b208): those stay
REFS = ['C:/BSP/Battlestation Pacifics/MOD/agents/sub/wave_2012/scale_release_stage', 'C:/BSP/BSP_Source/local.json.release', 'C:/BSP/BSP_Source/local.json']


def referenced():
    """{worktree name: file that names it} from the *.py / *.json / *.sh / local.json* files of REFS (not recursive into sub folders)"""
    import re
    out = {}
    for r in REFS:
        fs = [os.path.join(r, f) for f in os.listdir(r)] if os.path.isdir(r) else [r]
        for f in fs:
            if not os.path.isfile(f) or not (f.endswith(('.py', '.json', '.sh', '.ps1', '.release')) or os.path.basename(f) == 'local.json'): continue
            try: t = open(f, encoding='utf-8', errors='replace').read()
            except OSError: continue
            for m in re.finditer(r'(?i)C:[\\/]+BSP[\\/]+w[\\/]+([\w.-]+)', t): out.setdefault(m[1].lower(), os.path.basename(f))
    return out


def git(*a, cwd=TREE):
    r = subprocess.run(['git', *a], cwd=cwd, capture_output=True, text=True, encoding='utf-8', errors='replace', stdin=subprocess.DEVNULL, creationflags=HIDDEN)
    return r.returncode, r.stdout.strip()


def worktrees():
    out, cur = [], {}
    for l in git('worktree', 'list', '--porcelain')[1].splitlines() + ['']:
        if not l:
            if cur: out.append(cur); cur = {}
            continue
        k, _, v = l.partition(' '); cur[k] = v or True
    return out


def size(p, limit=120):
    """bytes under p; (bytes, False) when the walk took longer than limit seconds (then it is a lower bound)"""
    t0, n = time.time(), 0
    for d, _, fs in os.walk(p):
        for f in fs:
            try: n += os.lstat(os.path.join(d, f)).st_size
            except OSError: pass
        if time.time() - t0 > limit: return n, False
    return n, True


def look(w, a, refs):
    p = w['worktree'].replace('\\', '/'); name = p.rstrip('/').split('/')[-1]; head = w.get('HEAD', '')
    br = w['branch'].replace('refs/heads/', '') if 'branch' in w else '(detached)'
    _, ct = git('log', '-1', '--format=%ct', head, cwd=p); ct = int(ct or 0)
    gd = git('rev-parse', '--git-dir', cwd=p)[1]; gd = gd if os.path.isabs(gd) else os.path.join(p, gd)
    touched = max([ct] + [os.path.getmtime(os.path.join(gd, f)) for f in ('HEAD', 'logs/HEAD') if os.path.exists(os.path.join(gd, f))])
    locked = any(f.endswith('.lock') for f in os.listdir(gd)) if os.path.isdir(gd) else False
    merged = git('merge-base', '--is-ancestor', head, a.into)[0] == 0
    rc, st = git('--no-optional-locks', 'status', '--porcelain', '--untracked-files=no', cwd=p); dirty = len(st.splitlines()) if rc == 0 else -1
    o = p + '/out'; sz, whole = (size(o) if os.path.isdir(o) and not a.no_size else (0, True))
    idle = (time.time() - touched) / 86400
    why = []
    if name in PROTECT or p.rstrip('/') == TREE: why.append('protected')
    if name.lower() in refs: why.append('named by ' + refs[name.lower()])
    if locked: why.append('git lock file (a job runs)')
    if w.get('locked'): why.append('worktree locked')
    if not merged: why.append('not in ' + a.into)
    if dirty: why.append('%s changed files' % (dirty if dirty > 0 else 'unknown'))
    if idle < a.idle_days: why.append('active %.1f d ago' % idle)
    return dict(name=name, path=p, branch=br, head=head[:9], last_commit=time.strftime('%Y-%m-%d %H:%M', time.localtime(ct)) if ct else '?', idle_days=round(idle, 1),
                merged='yes' if merged else 'no', dirty=dirty, out_gb=round(sz / 2**30, 2), out_exact=whole, remove='yes' if not why else 'no', why='; '.join(why) or 'merged, clean, idle')


def packages(a):
    t = TREE if os.path.isdir(TREE + '/out/package') else 'C:/BSP/g2d_wt'
    pk = t + '/out/package'; st = t + '/out/release'
    if not os.path.isdir(pk): return []
    inst = ''
    for c in ('C:/BSP/BSP_Source/out/game/bin/build.txt',):
        if os.path.exists(c): inst = open(c).read().strip()
    built = []
    for f in os.listdir(st) if os.path.isdir(st) else []:
        if f.endswith('.json'):
            try: d = json.load(open(os.path.join(st, f), encoding='utf-8'))
            except ValueError: continue
            s = d.get('steps', {})
            if s.get('pack'): built.append((os.path.getmtime(os.path.join(st, f)), f[:-5], False))
            elif s.get('tree'): built.append((os.path.getmtime(os.path.join(st, f)), f[:-5], True))     # being built: always kept
    newest = {n for t, n, b in sorted(x for x in built if not x[2])[-1:]} | {n for t, n, b in built if b}   # the newest packed one + every one being built
    rows = []
    for n in sorted(os.listdir(pk)):
        if not os.path.isdir(os.path.join(pk, n)) or n.startswith(('_', 'L')): continue                 # _failed, and the Linux lane (its packages live on big)
        keep = 'installed' if n == inst else 'newest built or building' if n in newest else ''
        rows.append(dict(name=n, path=pk + '/' + n, keep=keep or '-', move='no' if keep else 'yes'))
    return rows


def main(argv):
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('--root', default='C:/BSP/w'); p.add_argument('--into', default='b20rel'); p.add_argument('--idle-days', type=float, default=1.0)
    p.add_argument('--cold', default='E:/BSP_cold'); p.add_argument('--no-size', action='store_true'); a = p.parse_args(argv)
    root = a.root.replace('\\', '/').rstrip('/').lower()
    W = [w for w in worktrees() if w['worktree'].replace('\\', '/').lower().startswith(root + '/')]
    refs = referenced()
    with ThreadPoolExecutor(8) as ex: R = sorted(ex.map(lambda w: look(w, a, refs), W), key=lambda r: (r['remove'] != 'yes', -r['out_gb'], r['name']))
    P = packages(a); day = time.strftime('%m%d_%H%M'); od = TREE + '/out/ops'; os.makedirs(od, exist_ok=True)
    cols = ['name', 'branch', 'last_commit', 'idle_days', 'merged', 'dirty', 'out_gb', 'remove', 'why', 'path']
    with open('%s/worktrees_%s.tsv' % (od, day), 'w', encoding='utf-8', newline='\n') as f:
        f.write('\t'.join(cols) + '\n')
        for r in R: f.write('\t'.join(str(r[c]) + ('+' if c == 'out_gb' and not r['out_exact'] else '') for c in cols) + '\n')
    with open('%s/packages_%s.tsv' % (od, day), 'w', encoding='utf-8', newline='\n') as f:
        f.write('name\tkeep\tmove\tpath\n')
        for r in P: f.write('%(name)s\t%(keep)s\t%(move)s\t%(path)s\n' % r)
    cold = a.cold.rstrip('/'); sh = '%s/cleanup_%s.sh' % (od, day)
    with open(sh, 'w', encoding='utf-8', newline='\n') as f:
        f.write('#!/bin/bash\n# written by tools/ops/worktrees.py %s. Run ONLY after the owner said yes. Nothing is deleted: out/ folders and packages\n'
                '# move to %s, then `git worktree remove` (no --force) drops the checkout; the branches stay. Stops at the first error.\nset -e\n' % (time.strftime('%d/%m %H:%M'), cold))
        f.write('mkdir -p "%s/wt_out" "%s/packages"\n' % (cold, cold))
        for r in R:
            if r['remove'] != 'yes': continue
            if os.path.isdir(r['path'] + '/out'): f.write('[ -d "%s/out" ] && mv "%s/out" "%s/wt_out/%s_out"\n' % (r['path'], r['path'], cold, r['name']))
            f.write('git -C "%s" worktree remove "%s" || echo "KEPT %s (git refused: changes or untracked files)"\n' % (TREE, r['path'], r['name']))
        for r in P:
            if r['move'] == 'yes': f.write('mv "%s" "%s/packages/%s"\n' % (r['path'], cold, r['name']))
        f.write('git -C "%s" worktree prune\necho done\n' % TREE)
    gb = sum(r['out_gb'] for r in R if r['remove'] == 'yes')
    print('%d worktrees under %s: %d can go (merged into %s, clean, idle > %g d), their out/ %.1f GB%s; %d kept' % (
        len(R), a.root, sum(r['remove'] == 'yes' for r in R), a.into, a.idle_days, gb, ' or more' if any(not r['out_exact'] for r in R) else '', sum(r['remove'] != 'yes' for r in R)))
    print('packages: %s' % ', '.join('%s %s' % (r['name'], 'KEEP (' + r['keep'] + ')' if r['move'] == 'no' else 'move') for r in P))
    print('report %s/worktrees_%s.tsv, %s/packages_%s.tsv\nafter the owner says yes: bash %s' % (od, day, od, day, sh))
    return 0


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
