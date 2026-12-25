# stage_room.py - may a package be staged on a flight machine? (24.12, B20.11c msl3 on the Lenovo: its C: was full, tar -xf wrote 61 files
# of the package with 0 bytes and the flight crashed in the prop tree load of a "new player" - an INFRA fault that looked like a code FAIL.)
#   python -B tools/win4060/stage_room.py FREE_BYTES PACKAGE_BYTES     exit 0 = room enough, 1 = refused (the reason on stdout)
#   python -B tools/win4060/stage_room.py --selftest                   the plants below must be refused, the normal cases let through
# The staging needs the tar on the machine and its unpacked copy at the same time (2 x the package), plus MARGIN for the game's own writes
# (saves, logs, shots, the shader cache of the run). An unknown free size (no answer) is refused too.
import sys

MARGIN = 2 * 1024 ** 3
GB = 1024 ** 3


def need(package):
    return 2 * package + MARGIN


def check(free, package):
    """-> (ok, line)"""
    if free is None or free < 0: return False, 'free space of the machine unknown: no package is staged'
    if free < need(package):
        return False, '%.1f GB free, the package needs %.1f GB (2 x %.1f GB + %.0f GB margin)' % (free / GB, need(package) / GB, package / GB, MARGIN / GB)
    return True, '%.1f GB free, the package needs %.1f GB' % (free / GB, need(package) / GB)


def selftest():
    pkg = int(1.3 * GB)
    cases = [  # (name, free, package, must pass)
        ('plant: drive full (Lenovo 24.12, 0 GB)', 0, pkg, False),
        ('plant: room for the tar only', pkg + GB // 2, pkg, False),
        ('plant: no answer from the machine', None, pkg, False),
        ('room for tar + copy, no margin', 2 * pkg, pkg, False),
        ('16 GB free', 16 * GB, pkg, True),
        ('exactly enough', need(pkg), pkg, True),
    ]
    bad = 0
    for name, free, package, want in cases:
        ok, line = check(free, package)
        good = ok == want
        bad += not good
        print('%s %-42s %s: %s' % ('ok  ' if good else 'BAD ', name, 'let through' if ok else 'refused', line))
    print('stage_room selftest: %s' % ('all as meant (3 plants refused)' if not bad else '%d wrong' % bad))
    return 1 if bad else 0


def main(argv):
    if argv[:1] == ['--selftest']: return selftest()
    if len(argv) != 2: print(__doc__ if False else 'use: stage_room.py FREE_BYTES PACKAGE_BYTES | --selftest'); return 2
    try: free = int(argv[0])
    except ValueError: free = None
    ok, line = check(free, int(argv[1]))
    print(line)
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
