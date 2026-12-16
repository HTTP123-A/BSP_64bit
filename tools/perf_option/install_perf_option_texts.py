# install_perf_option_texts.py - PERFOPT_1217: the texts of Options > Game > "Performance Overlay" (owner 17/12: the FPS / CPU / GPU line is switched
# in the game's own options, Scroll Lock stays as a second way). The row itself is C++ (src/x64/clean/own/menu/options/perf_overlay_option.*, needs the
# build that has it); this script only adds its two lockit texts, so the row shows words and not its key:
#   FE opt_game_perfoverlay        "Performance Overlay"                    (label; the value is the game's own Enabled / Disabled)
#   FE opt_game_perfoverlay_help   "Show / Hide FPS, CPU and GPU Usage"     (help line, in the style of "Enable / Disable Subtitles")
# into lockit\englishauthentic.lan (the only language file of out\game), just before FE opt_game_subtitles (the game's own neighbours).
# Lockit record: ASCII "<group> <key> ", the text in UTF-16LE, then the bytes 00 0A 00 0D (memory bsp-exe-disasm-capstone).
# No Lua changes: the options screen is built by the exe (OptionsScreen_BuildGamePage), interface\fe_options.lua is only its widget template.
#   python -B tools/perf_option/install_perf_option_texts.py stage <empty dir>   writes the changed .lan there from out\game (no game write) and checks it
#   python -B tools/perf_option/install_perf_option_texts.py install             only when playing.py says 1 (game closed): backup, write in place, both install logs
#   python -B tools/perf_option/install_perf_option_texts.py uninstall           only when closed: the file back from the backup
#   python -B tools/perf_option/install_perf_option_texts.py check               reads out\game: installed or not, every record well formed
# Written with r+b + truncate (the hard links of out\game <-> assets stay one file). install twice = "already installed", nothing written.
import datetime, hashlib, os, shutil, subprocess, sys

GAME = r'C:\BSP\BSP_Source\out\game'
LAN = os.path.join('lockit', 'englishauthentic.lan')
BACKUP = r'C:\BSP\Battlestation Pacifics\MOD\_backup_KK_original\pre_PERFOPT_20261217'
LOGS = [r'C:\BSP\Battlestation Pacifics\MOD\install_log.txt', os.path.join(GAME, r'_ultra_tools\docs\install_log.txt')]
PLAYING = r'C:\BSP\BSP_Source\tools\build\playing.py'
TAG = 'PERFOPT_1217'
TEXTS = [(b'FE', b'opt_game_perfoverlay', 'Performance Overlay'),
         (b'FE', b'opt_game_perfoverlay_help', 'Show / Hide FPS, CPU and GPU Usage')]
BEFORE = b'FE opt_game_subtitles '                                         # our two records go in front of this one
END = b'\x00\n\x00\r'                                                     # after the text of every record

def record(group, key, text):
    return group + b' ' + key + b' ' + text.encode('utf-16-le') + END

def records(data):
    """[(group, key, text, offset)] of a whole .lan; raises ValueError when a record is not well formed"""
    out, i = [], 0
    while i < len(data):
        a = data.find(b' ', i)
        b = data.find(b' ', a + 1)
        if a < 0 or b < 0:
            raise ValueError('record at %d: no group / key' % i)
        j = b + 1
        while data[j:j + 2] != END[:2]:
            if j + 2 > len(data):
                raise ValueError('record at %d: no end' % i)
            j += 2
        if data[j:j + 4] != END:
            raise ValueError('record at %d: end is %r' % (i, data[j:j + 4]))
        out.append((data[i:a], data[a + 1:b], data[b + 1:j].decode('utf-16-le'), i))
        i = j + 4
    return out

def starts(data, at):
    """offset of the record that starts with these bytes (at a record boundary), or -1"""
    for g, k, t, o in records(data):
        if data.startswith(at, o):
            return o
    return -1

def changed(old):
    """the .lan with our records, or None when they are there already"""
    have = {(g, k) for g, k, t, o in records(old)}
    if all((g, k) in have for g, k, t in TEXTS):
        return None
    if any((g, k) in have for g, k, t in TEXTS):
        raise SystemExit('%s: only one of the two texts is in %s: look at the file, nothing written' % (TAG, LAN))
    at = starts(old, BEFORE)
    if at < 0:
        raise SystemExit('%s: %r not found at a record start in %s: nothing written' % (TAG, BEFORE, LAN))
    new = old[:at] + b''.join(record(*t) for t in TEXTS) + old[at:]
    check(new, len(records(old)) + len(TEXTS))
    return new

def check(data, count=None):
    r = records(data)
    found = {(g, k): t for g, k, t, o in r}
    for g, k, t in TEXTS:
        if found.get((g, k)) != t:
            raise SystemExit('%s: %s %s is %r, wanted %r' % (TAG, g.decode(), k.decode(), found.get((g, k)), t))
    if count is not None and len(r) != count:
        raise SystemExit('%s: %d records, wanted %d' % (TAG, len(r), count))
    return len(r)

def md5(data): return hashlib.md5(data).hexdigest().upper()

def write_in_place(path, data):                                            # r+b: the same file (its hard links keep pointing at it)
    with open(path, 'r+b') as f:
        f.write(data)
        f.truncate()

def closed():
    return subprocess.run([sys.executable, '-B', PLAYING]).returncode == 1

def log(lines):
    for path in LOGS:
        with open(path, 'a', encoding='utf-8') as f:
            f.write('\n'.join(lines) + '\n')
    print('\n'.join(lines))

def stage(out):
    old = open(os.path.join(GAME, LAN), 'rb').read()
    new = changed(old)
    dst = os.path.join(out, LAN)
    os.makedirs(os.path.dirname(dst), exist_ok=True)
    open(dst, 'wb').write(new if new is not None else old)
    n = check(open(dst, 'rb').read())
    print('staged', dst, '(already installed in the game)' if new is None else '', '%d records, %s -> %s' % (n, md5(old), md5(new or old)))

def install():
    stamp = datetime.datetime.now().strftime('%Y-%m-%d %H:%M')
    dst = os.path.join(GAME, LAN)
    old = open(dst, 'rb').read()
    new = changed(old)
    if new is None:
        return log(['%s %s: %s already has the texts, not written' % (stamp, TAG, LAN)])
    b = os.path.join(BACKUP, LAN)
    os.makedirs(os.path.dirname(b), exist_ok=True)
    if not os.path.exists(b):
        shutil.copy2(dst, b)
    write_in_place(dst, new)
    check(open(dst, 'rb').read())
    log(['%s %s (CHUA THU): %s: + FE opt_game_perfoverlay / _help (Options > Game > Performance Overlay). %s -> %s. Backup %s. '
         'Undo: tools/perf_option/install_perf_option_texts.py uninstall. The row needs the build with perf_overlay_option (branch perf_option).'
         % (stamp, TAG, LAN, md5(old), md5(new), b)])

def uninstall():
    stamp = datetime.datetime.now().strftime('%Y-%m-%d %H:%M')
    b, dst = os.path.join(BACKUP, LAN), os.path.join(GAME, LAN)
    if not os.path.exists(b):
        return log(['%s %s uninstall: no backup of %s, left as it is' % (stamp, TAG, LAN)])
    write_in_place(dst, open(b, 'rb').read())
    log(['%s %s uninstall: %s back from %s' % (stamp, TAG, LAN, b)])

def main():
    what = sys.argv[1] if len(sys.argv) > 1 else ''
    if what == 'stage' and len(sys.argv) == 3:
        return stage(sys.argv[2])
    if what == 'check':
        data = open(os.path.join(GAME, LAN), 'rb').read()
        have = {(g, k) for g, k, t, o in records(data)}
        return print('%s: %d records, texts %s' % (LAN, len(have), 'installed' if all((g, k) in have for g, k, t in TEXTS) else 'NOT installed'))
    if what in ('install', 'uninstall'):
        if not closed():
            sys.exit('%s: the game runs (playing.py is not 1): nothing written' % TAG)
        return install() if what == 'install' else uninstall()
    sys.exit('usage: install_perf_option_texts.py stage <dir> | check | install | uninstall')

if __name__ == '__main__':
    main()
