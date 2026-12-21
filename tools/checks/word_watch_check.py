# word_watch_check.py - check (21/12): the word watch finds every kind of reader of a moved word, names it, and says nothing about code that asks the owner.
#   python -B tools/checks/word_watch_check.py     builds src/x64/clean/tests/native64/word_watch_test.cpp with the switches of player.py --word-watch and runs it: once clean, once for each plant
#   also: the same test built as the player's units are has no trace of the watch. Exit 1 = a fault. Windows only (cl).
import os, shutil, subprocess, sys
R = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..')).replace('\\', '/')
CLEAN = R + '/src/x64/clean'; WORK = R + '/out/word_watch'
sys.path.insert(0, R + '/tools/build'); sys.path.insert(0, R + '/tools/native64')
import word_watch
PLANTS = {'widget': ('read', 'D', 'oldWidget'), 'helper': ('read', '10F', 'helper'), 'copy': ('read', '0', 'copyAll'), 'translated': ('read', '10C', 'translated'), 'vector': ('read', '10C', 'vectorLoad'), 'string': ('read', '10C', 'stringMove'), 'late': ('read', 'C', 'helper'), 'lent': ('read', 'C', 'helper'),
          'wrote': ('read', 'D', 'writeThenRead'), 'stale': ('read', 'D', 'writeThenRead'), 'moved': ('read', 'D', 'writeMoveRead')}
OWN_VALUE = {'wrote': False, 'stale': True, 'moved': True}   # read back right after its own write: not behind; a frame later, or the owner moved on in between: behind

def build(watched, runtime_checked=False, unpaused=False):
    import toolchain
    d = WORK + ('/checked_runtime' if runtime_checked else '/unpaused' if unpaused else '/watched' if watched else '/plain'); shutil.rmtree(d, ignore_errors=True); os.makedirs(d)
    env = dict(os.environ); env.update(toolchain.env()); cl, link = toolchain.tool('cl.exe'), toolchain.tool('link.exe')
    if unpaused:                                                          # plant: the marshal's import without its pause
        header = '/own/native64/marshal_device_history.h'; os.makedirs(os.path.dirname(d + '/plant' + header))
        text = open(CLEAN + header, encoding='utf-8').read(); lines = [l for l in text.split('\n') if 'const ::game::watch::Pause importing{}' not in l]
        if len(lines) == len(text.split('\n')): return None, 'the marshal has no pause in its import'
        open(d + '/plant' + header, 'w', encoding='utf-8').write('\n'.join(lines))
    if watched: os.makedirs(d + '/watch'); shutil.copy(R + '/' + word_watch.RUNTIME, d + '/' + word_watch.STAGED)   # the run time where player.py stages it, by the same name
    units = [CLEAN + '/tests/native64/word_watch_test.cpp'] + ([word_watch.STAGED] if watched else [])
    objects = []
    for u in units:
        o = d + '/' + os.path.basename(u)[:-4] + '.obj'; objects.append(o)
        cmd = [cl, '/nologo', '/c', '/O2', '/GS-', '/EHs', '/std:c++20', '/fp:precise', '/w', '/FI' + CLEAN + '/pre_x64.h', '/DBSP_LIFT_PLAIN_COUNTER=1', '/DDCALL_ENABLE=0', '/DX64_PORT=1', '/I' + CLEAN, '/Fo' + o, u]
        if unpaused: cmd.insert(cmd.index('/I' + CLEAN), '/I' + d + '/plant')
        if watched: cmd[1:1] = word_watch.flags('x.cpp' if runtime_checked and u == word_watch.STAGED else u) + ['/I' + R + '/src/x64/watch']   # plant: the run time with the checks
        r = subprocess.run(cmd, env=env, cwd=d, capture_output=True, text=True, errors='replace')
        if r.returncode: return None, u + ' does not compile\n' + (r.stdout + r.stderr)[-2500:]
    if watched:
        r = subprocess.run([toolchain.tool('lib.exe'), '/nologo', '/OUT:' + d + '/' + word_watch.LIBRARY, objects.pop()], env=env, cwd=d, capture_output=True, text=True, errors='replace')
        if r.returncode: return None, 'no library\n' + r.stdout + r.stderr
        objects += word_watch.link_flags(d)
    # as the game is linked: a fixed low address, so that the program's own data lies below 4 GB, too
    r = subprocess.run([link, '/nologo', '/OUT:' + d + '/t.exe', '/MAP:' + d + '/t.map', '/INCREMENTAL:NO', '/BASE:0x3F0000', '/FIXED', '/DYNAMICBASE:NO'] + objects, env=env, cwd=d, capture_output=True, text=True, errors='replace')
    return (d + '/t.exe', '') if not r.returncode else (None, 'does not link\n' + (r.stdout + r.stderr)[-2500:])
def headers():
    """plant (21/12 ww_fix): a unit that includes winnt.h (windows.h) or intrin.h after the renaming of the string intrinsics, in either order, compiles quietly
    and its __stosw still calls the run time; without the switch of flags() that quiets C4163 the same unit warns (so the plant sees the case)"""
    import toolchain
    d = WORK + '/headers'; shutil.rmtree(d, ignore_errors=True); os.makedirs(d)
    env = dict(os.environ); env.update(toolchain.env()); cl = toolchain.tool('cl.exe'); bad = []
    body = 'void fill(unsigned short* p, size_t n) { __stosw(p, 7, n); }\nvoid copy(unsigned long* a, const unsigned long* b, size_t n) { __movsd(a, b, n); }\n'
    orders = {'winnt_last': '#include <intrin.h>\n#include <windows.h>\n', 'winnt_first': '#include <windows.h>\n#include <intrin.h>\n', 'winnt_only': '#include <windows.h>\n'}
    flags = word_watch.flags('x.cpp')
    for name, head in orders.items():
        open(d + '/' + name + '.cpp', 'w').write(head + body)
        for quiet in (True, False):
            used = flags if quiet else [f for f in flags if f != '/wd4163']
            o = d + '/' + name + ('' if quiet else '_loud') + '.obj'
            r = subprocess.run([cl, '/nologo', '/c', '/O2', '/W3', '/std:c++20'] + used + ['/Fo' + o, name + '.cpp'], env=env, cwd=d, capture_output=True, text=True, errors='replace')
            out = r.stdout + r.stderr
            if not quiet:
                if 'C4163' not in out: bad.append('plant headers %s: without the switch no C4163 either, the plant no longer sees the case' % name)
                continue
            if r.returncode or 'C4163' in out: bad.append('plant headers %s: exit %d\n%s' % (name, r.returncode, out[-800:])); continue
            if b'word_watch_stosw' not in open(o, 'rb').read() or b'word_watch_movsd' not in open(o, 'rb').read(): bad.append('plant headers %s: __stosw/__movsd do not call the run time' % name)
    if not bad: print('word_watch plant headers    caught: windows.h and intrin.h in %d orders compile quietly and call the run time' % len(orders))
    return bad
def run(exe, what):
    log = os.path.dirname(exe) + '/word_watch.log'
    if os.path.exists(log): os.remove(log)
    r = subprocess.run([exe, what], capture_output=True, text=True, errors='replace', timeout=60, creationflags=0x08000000)
    made, hits = word_watch.read(log, exe[:-4] + '.map') if os.path.exists(log) else ({}, [])
    return r.returncode, r.stdout + r.stderr, made, hits

def main():
    if os.name != 'nt': print('word_watch_check: cl only; not here'); return 0
    bad = []
    if word_watch.flags('x.asm') or any('/fsanitize=kernel-address' in word_watch.flags(p) for p in (word_watch.STAGED, 'C:/t/' + word_watch.STAGED, word_watch.RUNTIME)): bad.append('flags: assembler and the run time itself must not be checked')
    bad += headers()
    plain, why = build(False)
    if not plain: print(why); return 1
    if b'__asan' in open(plain[:-4] + '.map', 'rb').read() or 'played on' not in run(plain, 'good')[1]: bad.append('a build without the watch holds something of it')
    exe, why = build(True)
    if not exe: print(why); return 1
    code, out, made, hits = run(exe, 'good')
    if code or 'played on' not in out or hits or made != {'DeviceHistory': 2}: bad.append('clean run: exit %d, %s, made %s, %s' % (code, out.strip()[-300:], made, hits))
    for what, (how, offset, function) in PLANTS.items():
        code, out, made, hits = run(exe, what)
        if code or 'played on' not in out or not any(h[0] == how and h[1] == 'DeviceHistory' and h[2] == offset and function in h[4] for h in hits): bad.append('plant %s not caught: exit %d, %s, %s' % (what, code, out.strip()[-300:], hits))
        else: print('word_watch plant %-10s caught: %s' % (what, ' '.join(map(str, hits[0]))))
        if what in ('widget', 'helper') and any((h[6] > 0) != (what == 'widget') for h in hits): bad.append('%s: behind the owner or not is told wrongly: %s' % (what, hits))
        if what in OWN_VALUE and not any(h[0] == 'read' and h[4].startswith(function) and (h[6] > 0) == OWN_VALUE[what] for h in hits): bad.append('%s: behind the owner or not is told wrongly: %s' % (what, hits))
        elif what in OWN_VALUE: print('word_watch plant %-10s %s' % (what, 'behind, as it should be' if OWN_VALUE[what] else 'not behind: the function read its own write'))
        if what == 'widget':
            d = os.path.dirname(exe); r = subprocess.run([sys.executable, '-B', word_watch.__file__, d + '/t.map', d + '/word_watch.log'], capture_output=True, text=True, errors='replace')
            if r.returncode != 1 or 'FAULT\tDeviceHistory\t+D now\tread\toldWidget\t2\t2\twatched 2' not in r.stdout: bad.append('the list does not name the old widget: ' + r.stdout[-600:] + r.stderr[-300:])
    bare, why = build(True, unpaused=True)                                # plant: an import that is counted as a reader
    if not bare: bad.append('plant unpaused does not build: ' + why[-400:])
    else:
        code, out, made, hits = run(bare, 'good')
        if code or not any(h[1] == 'DeviceHistory' for h in hits): bad.append('plant unpaused not caught: exit %d, %s' % (code, hits))
        else: print('word_watch plant unpaused   caught: the import counted as a reader')
    sick, why = build(True, runtime_checked=True)                         # plant (W106watch): a run time built with the checks calls itself at the first read and dies
    if not sick: bad.append('plant runtime_checked does not build: ' + why[-400:])
    else:
        code, out, made, hits = run(sick, 'good')
        if code == 0 and 'played on' in out: bad.append('plant runtime_checked not caught: the program started and ended normally')
        else: print('word_watch plant runtime_checked caught: exit %X at start' % (code & 0xFFFFFFFF))
    for b in bad: print(b)
    print('word_watch_check: ' + ('%d faults' % len(bad) if bad else 'ok'))
    return 1 if bad else 0
if __name__ == '__main__': sys.exit(main())
