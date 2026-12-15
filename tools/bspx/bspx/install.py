"""bspx install FOLDER NAME "NOTE": install a 64-bit package (a BSP64 folder) into out\\game. Python port of
MOD\\tools\\maintenance\\install_pkg.sh (ad7c, 15/12), with the same guarantees:

  1. refuses while the game runs: "Battlestations Pacific x64.exe", boot.exe, bsp_guest.exe, or any program started from
     out\\ (or from the target folder); also asks tools\\build\\playing.py (the bspx game guard);
  2. lock check BEFORE anything is copied: every file of the game that the package overwrites must open for read+write
     with no sharing; if one does not, nothing is installed and the holders are named;
  3. full backup of bin\\, the launcher, boot.ini, user\\ and the help file into MOD\\_backup_game64\\<old build>_<time>,
     compared byte by byte with the game before going on; the saves (user\\) also go to D:\\BSP_backup\\saves_x64\\<time>;
  4. copy of the launcher and bin\\, then a byte compare of every package file with what landed in the game;
  5. any error in step 4: bin\\ and the launcher come back from the backup (the broken bin\\ is moved into the backup
     folder as bin_failed, not deleted), compared again, exit 1;
  6. saves (user\\) and boot.ini are never written; both are checked unchanged at the end;
  7. one line in both install logs (MOD\\install_log.txt, out\\game\\_ultra_tools\\docs\\install_log.txt) and in
     MOD\\docs\\handoff\\COORDINATOR.md, as the old script wrote them.

With --game DIR (a scratch copy for tests) every side path moves next to DIR (DIR_bspx_side\\...): the real backup
folder, the real logs and D:\\BSP_backup are not touched. BSPX_INSTALL_FAULT=copy|compare simulates a failure (only
with --game, never on the real game) to test the rollback.
"""
import datetime
import filecmp
import hashlib
import os
import shutil

from . import core, winproc
from .core import P, Refused

LAUNCHER = 'Battlestations Pacific x64.exe'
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
    for pid, name, path in winproc.processes():
        if name.lower() in GAME_NAMES or (path and any(_norm(path).startswith(r) for r in roots)):
            hit.append((pid, name, path))
    return hit


def sides(game, real):
    """where backups and log lines go"""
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


def install(ctx, pkg, name, note, game=None):
    say = ctx.log.say
    real_game = P['game']
    game = os.path.abspath(game or real_game)
    real = _norm(game) == _norm(real_game)
    if not real and (_norm(game).startswith(_norm(real_game) + os.sep) or _norm(real_game).startswith(_norm(game) + os.sep)):
        raise Refused('--game %s overlaps the real game folder' % game)
    fault = os.environ.get('BSPX_INSTALL_FAULT', '') if not real else ''
    S = sides(game, real)
    pkg = os.path.abspath(pkg)
    say('install %s (%s) from %s into %s%s' % (name, note, pkg, game, '' if real else '   [scratch: side files in %s_bspx_side]' % _norm(game)))

    # 0. the package and the game folder look right
    for f in (os.path.join(pkg, 'bin', 'boot.exe'), os.path.join(pkg, 'bin', 'clean', 'replace.ini'), os.path.join(pkg, LAUNCHER)):
        if not os.path.isfile(f):
            raise Refused('not a BSP64 package: missing %s' % f)
    for f in (os.path.join(game, 'bin', 'build.txt'), os.path.join(game, LAUNCHER), os.path.join(game, 'boot.ini')):
        if not os.path.isfile(f):
            raise Refused('not an installed game folder: missing %s' % f)
    if not os.path.isdir(os.path.join(game, 'user')):
        raise Refused('not an installed game folder: missing %s' % os.path.join(game, 'user'))

    # 1. the game must not run. BSPX_INSTALL_SCRATCH_WHILE_PLAYING=1 (scratch folder only, for tests of bspx itself) looks only
    #    at programs started from the scratch folder; the real game is always guarded.
    if not real and os.environ.get('BSPX_INSTALL_SCRATCH_WHILE_PLAYING') == '1':
        say('scratch test: the real game is not asked (BSPX_INSTALL_SCRATCH_WHILE_PLAYING=1)')
        g = [x for x in game_processes(game) if x[2] and _norm(x[2]).startswith(_norm(game) + os.sep)]
    else:
        core.guard(ctx, 'install')
        g = game_processes(game)
    if g:
        raise Refused('game runs: ' + ', '.join('%s %d' % (n, pid) for pid, n, _ in g))

    # 2. lock check of every file the package overwrites
    targets = [os.path.join(game, r) for r in _files(pkg) if os.path.isfile(os.path.join(game, r))]
    busy = [t for t in targets if winproc.locked(t)]
    say('lock check: %d files the package overwrites, %d in use' % (len(targets), len(busy)))
    if busy:
        for t in busy[:20]:
            say('  in use: %s' % t)
        for h in winproc.holders(busy[:50]):
            say('  held by %s' % h)
        raise Refused('STOP: files in use, nothing installed')
    if ctx.dry:
        say('DRY-RUN: lock check passed; would back up bin\\, launcher, boot.ini, user\\ into %s, copy, compare, log' % S['backup_root'])
        return 0

    # 3. backup
    t = datetime.datetime.now()
    T, H, D = t.strftime('%Y%m%d_%H%M'), t.strftime('%H:%M'), t.strftime('%d/%m/%Y')
    with open(os.path.join(game, 'bin', 'build.txt'), encoding='utf-8', errors='replace') as h:
        old = ''.join(h.read().split()) or 'unknown'
    B = _free_name(os.path.join(S['backup_root'], '%s_%s' % (old, T)))
    os.makedirs(B)
    say('backup -> %s' % B)
    _copytree(os.path.join(game, 'bin'), os.path.join(B, 'bin'))
    for f in (LAUNCHER, 'boot.ini', 'README.txt', 'HUONG_DAN.txt'):
        if os.path.isfile(os.path.join(game, f)):
            shutil.copy2(os.path.join(game, f), os.path.join(B, f))
    _copytree(os.path.join(game, 'user'), os.path.join(B, 'user'))
    if not _equal_trees(os.path.join(game, 'bin'), os.path.join(B, 'bin')) or not _equal_trees(os.path.join(game, 'user'), os.path.join(B, 'user')):
        raise Refused('STOP: the backup differs from the game (nothing installed yet): %s' % B)
    saves = _free_name(os.path.join(S['saves_root'], T))
    _copytree(os.path.join(game, 'user'), saves)
    say('backup checked byte by byte; saves also in %s' % saves)
    user_before = _hashes(os.path.join(game, 'user'))
    with open(os.path.join(game, 'boot.ini'), 'rb') as h:
        bootini_before = h.read()

    # 4. copy, compare; 5. rollback on any error
    def rollback(why):
        say('STOP: copy failed (%s) - rolling back to %s' % (why, B))
        failed = _free_name(os.path.join(B, 'bin_failed'))
        try:
            os.rename(os.path.join(game, 'bin'), failed)           # kept for a look, not deleted
            say('the broken bin\\ is kept in %s' % failed)
        except OSError:
            shutil.rmtree(os.path.join(game, 'bin'), ignore_errors=True)   # other drive: the backup is the truth
        _copytree(os.path.join(B, 'bin'), os.path.join(game, 'bin'))
        shutil.copy2(os.path.join(B, LAUNCHER), os.path.join(game, LAUNCHER))
        ok = _equal_trees(os.path.join(B, 'bin'), os.path.join(game, 'bin')) and filecmp.cmp(os.path.join(B, LAUNCHER), os.path.join(game, LAUNCHER), shallow=False)
        say('ROLLED BACK, nothing changed' if ok else 'ROLLBACK DIFFERS: restore %s by hand' % B)
        return 1

    try:
        shutil.copy2(os.path.join(pkg, LAUNCHER), os.path.join(game, LAUNCHER))
        n = 0
        for r in _files(os.path.join(pkg, 'bin')):
            dst = os.path.join(game, 'bin', r)
            os.makedirs(os.path.dirname(dst), exist_ok=True)
            shutil.copy2(os.path.join(pkg, 'bin', r), dst)
            n += 1
            if fault == 'copy' and n == 3:
                raise OSError('BSPX_INSTALL_FAULT=copy (simulated)')
    except OSError as e:
        return rollback('%s' % e)
    if fault == 'compare':
        with open(os.path.join(game, 'bin', 'build.txt'), 'ab') as h:
            h.write(b' simulated damage')
    diff = _same_tree(os.path.join(pkg, 'bin'), os.path.join(game, 'bin'))
    if not filecmp.cmp(os.path.join(pkg, LAUNCHER), os.path.join(game, LAUNCHER), shallow=False):
        diff.append('..\\' + LAUNCHER)
    if diff:
        for d in diff[:5]:
            say('  differs after copy: %s' % d)
        return rollback('files differ after copy')
    say('copied %d files of bin\\ + launcher, all equal to the package' % n)

    # the help file: README.txt from B10.7 on (HUONG_DAN.txt before); a stale one of the other name goes into the backup
    if os.path.isfile(os.path.join(pkg, 'README.txt')):
        shutil.copy2(os.path.join(pkg, 'README.txt'), os.path.join(game, 'README.txt'))
        if os.path.isfile(os.path.join(game, 'HUONG_DAN.txt')):
            os.replace(os.path.join(game, 'HUONG_DAN.txt'), _free_name(os.path.join(B, 'HUONG_DAN.removed.txt')))
    elif os.path.isfile(os.path.join(pkg, 'HUONG_DAN.txt')):
        shutil.copy2(os.path.join(pkg, 'HUONG_DAN.txt'), os.path.join(game, 'HUONG_DAN.txt'))

    # 6. saves and boot.ini unchanged
    saves_ok = _hashes(os.path.join(game, 'user')) == user_before
    with open(os.path.join(game, 'boot.ini'), 'rb') as h:
        bootini_ok = h.read() == bootini_before
    say('SAVES_UNCHANGED' if saves_ok else 'WARNING: user\\ changed during the install (backup: %s)' % os.path.join(B, 'user'))
    say('BOOT_INI_UNCHANGED' if bootini_ok else 'WARNING: boot.ini changed during the install (backup: %s)' % os.path.join(B, 'boot.ini'))
    for l in bootini_before.decode('latin-1').splitlines():
        if 'less_draws' in l:
            say('  boot.ini: %s' % l.strip())

    # 7. build name, logs
    with open(os.path.join(game, 'bin', 'build.txt'), 'w', encoding='utf-8', newline='') as h:
        h.write(name)
    with open(os.path.join(game, 'bin', 'boot.exe'), 'rb') as h:
        sha = hashlib.sha256(h.read()).hexdigest()[:12]
    rel = os.path.basename(B)
    line = '%s %s %s (boot.exe %s) -> out\\game. %s Lùi: _backup_game64\\%s.' % (D, H, name, sha, note, rel)
    for f in S['logs']:
        os.makedirs(os.path.dirname(f), exist_ok=True)
        with open(f, 'a', encoding='utf-8', newline='\n') as h:
            h.write(line + '\n')
    os.makedirs(os.path.dirname(S['coordinator']), exist_ok=True)
    with open(S['coordinator'], 'a', encoding='utf-8', newline='\n') as h:
        h.write('- %s CÀI %s (boot.exe %s). %s Lùi: %s.\n' % (H, name, sha, note, rel))
    say('installed %s %s, backup %s' % (name, sha, B))
    return 0 if saves_ok and bootini_ok else 4
