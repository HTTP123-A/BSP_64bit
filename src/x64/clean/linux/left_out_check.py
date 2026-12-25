#!/usr/bin/env python3
# left_out_check.py - parity of the C++ units (owner 23.12: a feature is done only when it works on Windows AND Linux; linuxopts found the Options
# units left out of Linux without anyone noticing). Windows builds every unit of clean/modules.json into clean.lib (port.py lib); the Linux boot
# builds linux/player_sources.py's list (modules.json minus linux/left_out.txt) plus rows.mk BOOT_EXTRA. A Windows unit that the Linux boot does
# not build must be named in linux/left_out_allow.tsv with its reason, or this check fails:
#   python left_out_check.py [--make-log FILE ...]   FILE: rows_make.log or lane_build.sh's rows output; its "FAIL clean/<unit>" lines (a unit rows.mk
#                                                      could not compile falls back to rows_weak.cpp's no-op) count as left out too
#   python left_out_check.py --plant                 five planted faults must be caught: a Windows unit added to left_out.txt, a FAIL line of the
#                                                      rows build, a stale left_out.txt line naming no unit, a unit of clean/ itself that rows.mk does not
#                                                      build, one that rows_run.sh does not send -> "LEFT OUT PLANT CAUGHT (5 of 5)"
# guestrep1 24.12: also the units in clean/ itself (clean/*.cpp: build.py compiles each of them for Windows, modules.json does not name them). draw_calls.cpp
# was missing from Linux from the start and nobody saw it: the translation ran the renderer's draw functions, 15 % of the work of a battle.
# Also refused: a left_out.txt line that names no unit of modules.json (stale), an allow line without a reason or for a unit Linux builds now.
# Last line: "LEFT OUT OK: ..." / "LEFT OUT FAIL: N" (exit 1).
import glob, os, re, sys

H = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, H)
import player_sources                                                    # noqa: E402  the same unit list the Linux host and rows.mk use

ALLOW = os.path.join(H, 'left_out_allow.tsv')
ROWS_MK = os.path.join(H, 'boot', 'rows.mk')
ROWS_RUN = os.path.join(H, 'boot', 'rows_run.sh')                           # sends the units of clean/ itself to the build host
HOST_LIST = os.path.join(H, 'linux_sim.sh')                               # its unit list goes into rows.mk (ultra_x64.cpp)


def boot_extra(path=ROWS_MK):
    """the units rows.mk adds for the Linux boot (BOOT_EXTRA=... and every BOOT_EXTRA+=..., with their continuation lines)"""
    text = open(path, encoding='utf-8').read()
    words = []
    for m in re.finditer(r'^BOOT_EXTRA\+?=((?:[^\n]*\\\n)*[^\n]*)', text, re.M):   # train 2: aitactics adds own/ai/tactics.cpp with BOOT_EXTRA+=
        for line in m.group(1).split('\n'):
            words += line.split('#')[0].replace('\\', ' ').split()
    return set(words)


def top_units():
    """(units of clean/ itself, those the Linux boot builds, those rows_run.sh sends)"""
    windows = {os.path.basename(p) for p in glob.glob(os.path.join(os.path.dirname(H), '*.cpp'))}
    made = boot_extra() | set(re.findall(r'^o/\w+\.o: clean/(\w+\.cpp)', open(ROWS_MK, encoding='utf-8').read(), re.M))
    made |= set(re.findall(r'echo (\w+\.cpp)', open(HOST_LIST, encoding='utf-8').read()))
    sent = set(re.findall(r'"\$X64/clean/(\w+\.cpp)"', open(ROWS_RUN, encoding='utf-8').read()))
    return windows, windows & made, sent


def read_allow(path=ALLOW):
    allow, bad = {}, []
    if os.path.exists(path):
        for n, line in enumerate(open(path, encoding='utf-8'), 1):
            if not line.strip() or line.startswith('#'): continue
            unit, _, why = line.rstrip('\n').partition('\t')
            if len(why.strip()) < 10: bad.append('%s:%d: %s has no reason (unit<TAB>why, at least a few words)' % (os.path.basename(path), n, unit.strip()))
            allow[unit.strip()] = why.strip()
    return allow, bad


def failed_units(logs):
    out = set()
    for log in logs:
        for line in open(log, encoding='utf-8', errors='replace'):
            m = re.match(r'\s*FAIL clean/(\S+\.cpp)', line)
            if m: out.add(m.group(1))
    return out


def check(skip, extra, allow, allow_bad, failed, top=None):
    windows, _ = player_sources.plan(set())                              # port.py lib: every unit of modules.json (test instruments aside)
    linux, _ = player_sources.plan(skip)
    top_win, top_built, top_sent = top or top_units()
    named = set(windows); win = named | top_win
    built = (set(linux) | (extra & win) | top_built) - failed
    problems = list(allow_bad)
    for u in sorted(top_built - top_sent):
        problems.append('%s: rows.mk builds it, but rows_run.sh does not send it to the build host (make would stop without rows.a)' % u)
    missing = sorted(win - built)
    for u in missing:
        if u not in allow:
            why = 'could not compile in rows.mk (FAIL line)' if u in failed else 'left out (linux/left_out.txt)' if u in skip else 'a unit of clean/ itself that rows.mk does not name (BOOT_EXTRA)' if u in top_win else 'left out with its module (the module\'s own unit is in left_out.txt)'
            problems.append('%s: on Windows, not in the Linux boot: %s; build it, or name it in linux/left_out_allow.tsv with the reason' % (u, why))
    for u in sorted(skip - named):
        problems.append('%s: a left_out.txt line that names no unit of modules.json (stale: remove it)' % u)
    for u in sorted(set(allow) - set(missing)):
        problems.append('%s: allowed in left_out_allow.tsv but the Linux boot builds it (remove the line)' % u)
    return problems, len(win), len(built & win), [u for u in missing if u in allow]


def main():
    logs = [sys.argv[i + 1] for i, a in enumerate(sys.argv) if a == '--make-log' and i + 1 < len(sys.argv)]
    skip, extra = player_sources.read_skip(), boot_extra()
    allow, allow_bad = read_allow()
    if '--plant' in sys.argv:
        caught = 0
        windows, made, sent = top_units(); usual = (windows, made, sent)
        plants = [('a Windows unit added to left_out.txt', skip | {'own/menu/options/video_page.cpp'}, set(), usual, 'own/menu/options/video_page.cpp'),
                  ('a FAIL line of the rows build', skip, {'own/render_core.cpp'}, usual, 'own/render_core.cpp'),
                  ('a stale left_out.txt line', skip | {'own/generated_menu/h5f4c90_01.cpp'}, set(), usual, 'own/generated_menu/h5f4c90_01.cpp'),
                  ('a unit of clean/ that rows.mk does not build', skip, set(), (windows, made - {'draw_calls.cpp'}, sent), 'draw_calls.cpp'),
                  ('a unit of clean/ that is not sent', skip, set(), (windows, made, sent - {'count_calls.cpp'}), 'count_calls.cpp')]
        for name, s, f, top, unit in plants:
            problems = check(s, extra if unit in top[1] or '/' in unit else extra - {unit}, allow, allow_bad, f, top)[0]
            hit = any(p.startswith(unit + ':') for p in problems)
            caught += hit
            print('  plant %s (%s): %s' % (name, unit, 'caught' if hit else 'MISSED'))
        print('LEFT OUT PLANT CAUGHT (%d of %d)' % (caught, len(plants)) if caught == len(plants) else 'LEFT OUT PLANT MISSED (%d of %d caught)' % (caught, len(plants)))
        return 0 if caught == len(plants) else 1
    problems, nwin, nbuilt, allowed = check(skip, extra, allow, allow_bad, failed_units(logs))
    for p in problems: print('  ' + p)
    if problems:
        print('LEFT OUT FAIL: %d' % len(problems))
        return 1
    print('LEFT OUT OK: %d Windows units, %d built for the Linux boot, %d allowed%s' % (nwin, nbuilt, len(allowed), (' (' + ', '.join(allowed) + ')') if allowed else ''))
    return 0


if __name__ == '__main__':
    sys.exit(main())
