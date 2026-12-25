"""bspx install FOLDER NAME "NOTE": install a 64-bit package (a BSP64 folder) into out\\game. Python port of
MOD\\tools\\maintenance\\install_pkg.py (the 16/12 installer, lane B / G6; retired 17/12 to MOD\\_retired\\install_scripts_20261217) with the same guarantees; bspx is the one path now.

  Both package layouts: old = start.exe as root exe + bin\\boot.exe + bin\\bsp_guest.exe + bin\\renderer\\bsp_r4.dll;
  g6 = "Battlestations Pacific x64.exe" itself is the root exe (BSP_GUEST resource inside), data in bin\\.
  1. refuses while the game runs (playing.py must say exactly 1 = closed; 2 = its own error = refuse), or any program runs from out\\;
  2. plan: add (missing), replace (differs), skip (same bytes: not touched, so hard links such as bin\\renderer\\analysis stay links);
     old-layout files the g6 package has not (bin\\boot.exe, bin\\bsp_guest.exe, bin\\renderer\\bsp_r4.dll) are moved away;
  3. lock check of every file that is replaced or moved BEFORE anything changes; held -> nothing installed, exit 1, holders named;
  4. nothing is deleted: replaced files are MOVED (rename) to <backup>\\files; the backup folder is MOD\\_backup_game64\\<old build>_<date_time>;
     when that is on another drive than out\\game (a junction to E:) the moved files go to out\\_install_backup\\<name>\\files on the game's drive
     and <backup>\\MOVED_TO.txt says where; user\\ and boot.ini are copied into the backup, the saves also to D:\\BSP_backup\\saves_x64\\<time>;
  5. a replaced file is a NEW file (never written through a hard link); copy, then byte compare; any error -> every step rolled back
     (files this install added go to <backup>\\failed, moved files come back), "ROLLED BACK, nothing changed", exit 1;
  6. user\\ and boot.ini are never written; SAVES_UNCHANGED is printed after the check;
  7. bin\\build.txt = NAME; one line in both install logs (MOD\\install_log.txt, out\\game\\_ultra_tools\\docs\\install_log.txt) and in
     MOD\\docs\\handoff\\COORDINATOR.md, text as install_pkg.py wrote it.

With --game DIR (a scratch copy for tests) every side path moves next to DIR (DIR_bspx_side\\...): the real backup folder, the real logs and
D:\\BSP_backup are not touched. Test switches (only with --game): BSPX_INSTALL_FAULT=copy|compare|at:<file>, BSPX_INSTALL_BACKUP_ROOT=<folder>.
"""
import datetime
import filecmp
import hashlib
import os
import shutil

from . import core, winproc
from .core import P, Refused

LAUNCHER = 'Battlestations Pacific x64.exe'
OLD_ONLY = [os.path.join('bin', 'boot.exe'), os.path.join('bin', 'bsp_guest.exe'), os.path.join('bin', 'renderer', 'bsp_r4.dll')]   # old-layout files a g6 package has not
GAME_NAMES = ('battlestations pacific x64.exe', 'boot.exe', 'bsp_guest.exe')


def _files(root):
    """relative paths (with os.sep) of every file under root, sorted"""
    out = []
    for d, _, fs in os.walk(root):
        for f in fs:
            out.append(os.path.relpath(os.path.join(d, f), root))
    return sorted(out)


def _same_tree(a, b):
    """-> list of relative paths that differ (missing in b or other bytes). Files only in b are not counted (cp -r merges)."""
    bad = []
    for r in _files(a):
        x, y = os.path.join(a, r), os.path.join(b, r)
        if not os.path.isfile(y) or not filecmp.cmp(x, y, shallow=False):
            bad.append(r)
    return bad


def _equal_trees(a, b):
    return not _same_tree(a, b) and not _same_tree(b, a)


def _hashes(root):
    h = {}
    for r in _files(root):
        with open(os.path.join(root, r), 'rb') as f:
            h[r] = hashlib.md5(f.read()).hexdigest()
    return h


def _copytree(src, dst):
    shutil.copytree(src, dst, copy_function=shutil.copy2, dirs_exist_ok=True)


def _free_name(path):
    if not os.path.exists(path):
        return path
    k = 2
    while os.path.exists('%s_%d' % (path, k)):
        k += 1
    return '%s_%d' % (path, k)


def _norm(p):
    return os.path.normcase(os.path.abspath(p)).rstrip('\\/')


def game_processes(game):
    """processes that are the game, or run from out\\ or from the target folder: [(pid, name, path)]"""
    roots = [_norm(os.path.join(P['src'], 'out')) + os.sep, _norm(game) + os.sep]
    hit = []
    # 23.12 (B20.10 install refused by a hidden test flight of the main PC's flight machine): a game started from the hidden flight root is a
    # test run in its own copy (tools/win4060/machines/main.env M_ROOT), it holds no file of the target folder; anything else named like the game still counts
    test = [_norm(r) + os.sep for r in os.environ.get('BSPX_TEST_ROOTS', r'C:\BSP_test_main;D:\BSP_test_main').split(';') if r]
    for pid, name, path in winproc.processes():
        if path and any(_norm(path).startswith(t) for t in test) and not any(_norm(path).startswith(r) for r in roots):
            continue
        if name.lower() in GAME_NAMES or (path and any(_norm(path).startswith(r) for r in roots)):
            hit.append((pid, name, path))
    return hit


def sides(game, real):
    """where backups and log lines go"""
    if real and not core.has_mod():   # a fresh PC (only BSP_Source): everything beside the game folder, nothing outside BSP_Source
        side = os.path.join(os.path.dirname(_norm(game)), '_install_backup')
        return {
            'backup_root': side,
            'saves_root': os.path.join(side, 'saves'),
            'logs': [os.path.join(game, '_ultra_tools', 'docs', 'install_log.txt')],
            'coordinator': None,
        }
    if real:
        return {
            'backup_root': os.path.join(P['mod'], '_backup_game64'),
            'saves_root': r'D:\BSP_backup\saves_x64',
            'logs': [os.path.join(P['mod'], 'install_log.txt'), os.path.join(game, '_ultra_tools', 'docs', 'install_log.txt')],
            'coordinator': os.path.join(P['mod'], 'docs', 'handoff', 'COORDINATOR.md'),
        }
    side = _norm(game) + '_bspx_side'
    return {
        'backup_root': os.path.join(side, '_backup_game64'),
        'saves_root': os.path.join(side, 'saves_x64'),
        'logs': [os.path.join(side, 'install_log.txt'), os.path.join(game, '_ultra_tools', 'docs', 'install_log.txt')],
        'coordinator': os.path.join(side, 'COORDINATOR.md'),
    }


def _layout(root):
    return 'g6' if not os.path.exists(os.path.join(root, 'bin', 'boot.exe')) else 'old'


def _md5(p):
    h = hashlib.md5()
    with open(p, 'rb') as f:
        for b in iter(lambda: f.read(1 << 20), b''):
            h.update(b)
    return h.hexdigest()


def _same(a, b):
    return os.path.getsize(a) == os.path.getsize(b) and _md5(a) == _md5(b)


def install(ctx, pkg, name, note, game=None):
    say = ctx.log.say
    real_game = P['game']
    game = os.path.abspath(game or real_game)
    real = _norm(game) == _norm(real_game)
    if not real and (_norm(game).startswith(_norm(real_game) + os.sep) or _norm(real_game).startswith(_norm(game) + os.sep)):
        raise Refused('--game %s overlaps the real game folder' % game)
    fault = os.environ.get('BSPX_INSTALL_FAULT', '') if not real else ''
    S = sides(game, real)
    if not real and os.environ.get('BSPX_INSTALL_BACKUP_ROOT'):
        S['backup_root'] = os.environ['BSPX_INSTALL_BACKUP_ROOT']
    pkg = os.path.abspath(pkg)
    G = game
    say('install %s (%s) from %s into %s%s' % (name, note, pkg, G, '' if real else '   [scratch: side files in %s_bspx_side]' % _norm(G)))

    # 0. the package and the game folder look right
    if not os.path.isfile(os.path.join(pkg, LAUNCHER)) or not os.path.isfile(os.path.join(pkg, 'bin', 'clean', 'replace.ini')):
        raise Refused('STOP: %s is not a package (no root exe or bin\\clean\\replace.ini)' % pkg)
    first = not os.path.isfile(os.path.join(G, LAUNCHER)) and not os.path.isfile(os.path.join(G, 'start.exe'))
    if first and not (os.path.isdir(os.path.join(G, 'models')) and os.path.isdir(os.path.join(G, 'scripts'))):
        raise Refused('not a game folder: %s has no program and no game data (place the data first: tools/build/assets.py place)' % G)
    if first:   # 17/12 (fresh PC): the game data is placed (assets.py place) but no program was ever installed: a first install
        say('first install: %s has the game data but no program yet' % G)
    new, old = _layout(pkg), _layout(G)
    if new == 'g6':
        with open(os.path.join(pkg, LAUNCHER), 'rb') as h:
            if 'BSP_GUEST'.encode('utf-16-le') not in h.read():
                raise Refused('STOP: g6 package whose root exe has no BSP_GUEST resource')

    # 1. the game must not run. BSPX_INSTALL_SCRATCH_WHILE_PLAYING=1 (scratch folder only, for tests of bspx itself) looks only
    #    at programs started from the scratch folder; the real game is always guarded (playing.py exit 1 only).
    if not real and os.environ.get('BSPX_INSTALL_SCRATCH_WHILE_PLAYING') == '1':
        say('scratch test: the real game is not asked (BSPX_INSTALL_SCRATCH_WHILE_PLAYING=1)')
        g = [x for x in game_processes(G) if x[2] and _norm(x[2]).startswith(_norm(G) + os.sep)]
    else:
        core.guard(ctx, 'install')
        g = game_processes(G)
    if g:
        raise Refused('STOP: game runs: ' + ', '.join('%s %d' % (n, pid) for pid, n, _ in g))

    # 2. the plan
    # 23.12 (B20.8b: nvngx_dlss.dll and THIRD_PARTY_NOTICES.txt beside the exe were never copied; release.py's check caught it): every file at the
    # package root goes in, not a fixed list; boot.ini keeps its own rule below, folders other than bin (user, setup) are never written
    root = sorted(f for f in os.listdir(pkg) if os.path.isfile(os.path.join(pkg, f)) and f.lower() != 'boot.ini')
    pkgfiles = [LAUNCHER] + [f for f in root if f != LAUNCHER] + [os.path.join('bin', f) for f in _files(os.path.join(pkg, 'bin'))]
    if not os.path.exists(os.path.join(G, 'boot.ini')) and os.path.isfile(os.path.join(pkg, 'boot.ini')):
        pkgfiles.append('boot.ini')   # only when the game has none (first install); an existing boot.ini is never written
    plan = []
    for f in pkgfiles:
        t = os.path.join(G, f)
        if not os.path.exists(t):
            plan.append(('add', f))
        elif not _same(os.path.join(pkg, f), t):
            plan.append(('replace', f))
    away = [f for f in OLD_ONLY if new == 'g6' and os.path.exists(os.path.join(G, f)) and f not in pkgfiles]

    # 3. lock check of every file that is replaced or moved
    targets = [os.path.join(G, f) for k, f in plan if k == 'replace'] + [os.path.join(G, f) for f in away]
    busy = [t for t in targets if winproc.locked(t)]
    say('lock check: %d files replaced or moved, %d in use' % (len(targets), len(busy)))
    if busy:
        say('STOP: files in use, nothing installed:')
        for t in busy[:20]:
            say('  ' + t)
        for h in winproc.holders(busy[:50]):
            say('  held by %s' % h)
        return 1
    oldname = 'none'
    if os.path.isfile(os.path.join(G, 'bin', 'build.txt')):
        with open(os.path.join(G, 'bin', 'build.txt'), encoding='utf-8', errors='replace') as h:
            oldname = h.read().strip() or 'none'
    t0 = datetime.datetime.now()
    T, H, D = t0.strftime('%Y%m%d_%H%M%S'), t0.strftime('%H:%M'), t0.strftime('%d/%m/%Y')
    B = os.path.join(S['backup_root'], '%s_%s' % (oldname.replace(' ', '_'), T))
    if ctx.dry:
        say('DRY-RUN: %s -> %s layout, add %d, replace %d, move away %d, same %d; backup would be %s'
            % (oldname, new, sum(k == 'add' for k, _ in plan), sum(k == 'replace' for k, _ in plan), len(away), len(pkgfiles) - len(plan), B))
        return 0

    # 4. backup folder, moved files
    B = _free_name(B)
    os.makedirs(B)
    same_vol = os.stat(B).st_dev == os.stat(G).st_dev
    MV = os.path.join(B if same_vol else os.path.join(os.path.dirname(G), '_install_backup', os.path.basename(B)), 'files')
    FL = os.path.join(os.path.dirname(MV), 'failed')
    os.makedirs(MV)
    if not same_vol:
        with open(os.path.join(B, 'MOVED_TO.txt'), 'w') as h:
            h.write('the files this install moved out of %s are in\n%s\n(same drive as the game: renamed, never copied)\n' % (G, MV))
    say('install %s (%s layout) over %s (%s layout): add %d, replace %d, move away %d, same %d; backup %s%s'
        % (name, new, oldname, old, sum(k == 'add' for k, _ in plan), sum(k == 'replace' for k, _ in plan), len(away), len(pkgfiles) - len(plan), B,
           '' if same_vol else ', moved files in ' + MV))
    if os.path.exists(os.path.join(G, 'boot.ini')):
        shutil.copy2(os.path.join(G, 'boot.ini'), os.path.join(B, 'boot.ini'))
    user0 = _hashes(os.path.join(G, 'user')) if os.path.isdir(os.path.join(G, 'user')) else {}
    if os.path.isdir(os.path.join(G, 'user')):
        shutil.copytree(os.path.join(G, 'user'), os.path.join(B, 'user'))
        shutil.copytree(os.path.join(G, 'user'), _free_name(os.path.join(S['saves_root'], T)))
    touched = {f: _md5(os.path.join(G, f)) for k, f in plan if k == 'replace'}
    touched.update({f: _md5(os.path.join(G, f)) for f in away})
    journal = []                                      # ('moved', f): G\f is now MV\f ; ('added', f): G\f is from the package

    def rollback(why):
        say('STOP: %s - rolling back' % why)
        for k, f in reversed(journal):
            t = os.path.join(G, f)
            if os.path.exists(t):                     # what this install put there: to <backup>\failed (moved, not deleted)
                q = os.path.join(FL, f)
                os.makedirs(os.path.dirname(q), exist_ok=True)
                os.replace(t, q)
            if k == 'moved':
                os.makedirs(os.path.dirname(t), exist_ok=True)
                os.replace(os.path.join(MV, f), t)
        bad = [f for f, h in touched.items() if not os.path.exists(os.path.join(G, f)) or _md5(os.path.join(G, f)) != h] \
            + [f for k, f in journal if k == 'added' and os.path.exists(os.path.join(G, f))]
        say('ROLLED BACK, nothing changed' if not bad else 'ROLLBACK INCOMPLETE: %s' % bad[:10])
        return 1

    # 5. move, copy, compare
    try:
        for f in away:
            q = os.path.join(MV, f)
            os.makedirs(os.path.dirname(q), exist_ok=True)
            os.replace(os.path.join(G, f), q)
            journal.append(('moved', f))
        n = 0
        for k, f in plan:
            t = os.path.join(G, f)
            if k == 'replace':
                q = os.path.join(MV, f)
                os.makedirs(os.path.dirname(q), exist_ok=True)
                os.replace(t, q)
                journal.append(('moved', f))
            os.makedirs(os.path.dirname(t), exist_ok=True)
            if k == 'add':
                journal.append(('added', f))
            shutil.copy2(os.path.join(pkg, f), t)
            n += 1
            if fault == 'at:' + f or (fault == 'copy' and n == 3):
                raise OSError('simulated failure (BSPX_INSTALL_FAULT=%s)' % fault)
        if fault == 'compare' and plan:
            with open(os.path.join(G, plan[0][1]), 'ab') as h:
                h.write(b' simulated damage')
        diff = [f for k, f in plan if not _same(os.path.join(pkg, f), os.path.join(G, f))]
        if diff:
            return rollback('files differ after copy: %s' % diff[:5])
        if _layout(G) != new:
            return rollback('layout after install is %s, not %s' % (_layout(G), new))
    except Exception as e:
        return rollback('%s: %s' % (type(e).__name__, e))
    say('copied %d files, all equal to the package' % n)

    # 6. saves and boot.ini unchanged
    saves_ok = (_hashes(os.path.join(G, 'user')) if os.path.isdir(os.path.join(G, 'user')) else {}) == user0
    say('SAVES_UNCHANGED' if saves_ok else 'WARNING: user\\ CHANGED during the install (backup: %s)' % os.path.join(B, 'user'))
    bootini_ok = not os.path.exists(os.path.join(B, 'boot.ini')) or _same(os.path.join(B, 'boot.ini'), os.path.join(G, 'boot.ini'))
    if not bootini_ok:
        say('boot.ini CHANGED (backup: %s)' % os.path.join(B, 'boot.ini'))
    if 'README.txt' in pkgfiles and os.path.exists(os.path.join(G, 'HUONG_DAN.txt')):   # a stale help file of the old name: moved to the backup
        os.replace(os.path.join(G, 'HUONG_DAN.txt'), os.path.join(MV, 'HUONG_DAN.txt'))

    # 7. build name, logs
    with open(os.path.join(G, 'bin', 'build.txt'), 'w', newline='') as h:
        h.write(name)
    with open(os.path.join(G, LAUNCHER if new == 'g6' else os.path.join('bin', 'boot.exe')), 'rb') as h:
        sha = hashlib.sha256(h.read()).hexdigest()[:12]
    bk = os.path.basename(B)
    line = '%s %s %s (%s layout, boot.exe %s) -> out\\game. %s L\u00f9i: _backup_game64\\%s.\n' % (D, H, name, new, sha, note, bk)
    for f in S['logs']:
        if os.path.isdir(os.path.dirname(f)) or not real or not core.has_mod():
            os.makedirs(os.path.dirname(f), exist_ok=True)
            with open(f, 'a', encoding='utf-8', newline='') as h:
                h.write(line)
    if S['coordinator']:
        os.makedirs(os.path.dirname(S['coordinator']), exist_ok=True)
        with open(S['coordinator'], 'a', encoding='utf-8', newline='') as h:
            h.write('- %s C\u00c0I %s (%s layout, boot.exe %s). %s L\u00f9i: %s.\n' % (H, name, new, sha, note, bk))
    say('installed %s (%s layout) %s, backup %s' % (name, new, sha, B))
    return 0 if saves_ok and bootini_ok else 4
