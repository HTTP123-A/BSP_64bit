#!/usr/bin/env python3
"""kuser_page_check.py PROGRAM | --links | --selftest - the Linux program must carry the page 7FFE0000 (KUSER_SHARED_DATA, main_linux.cpp) as a segment of its own.
The exe and our C++ read their clock there. Until train 3 the program asked for the page with mmap when it started; the kernel had by then put the
heap at a random place in the 1 GB above the program (70000000 ..), and in about 1 start of 900 on that very page: the clock was then whatever the
heap held (USDA in the sweep of 24.12, "7FFE0000 not free"). As the program's last segment the page is mapped by the kernel itself, before it places
the heap, and the heap goes above it. boot.mk runs this after the link. Last line: "KUSER PAGE OK ..." / "KUSER PAGE FAIL ..." (exit 1).
--links (in --selftest too): every link command of the tree that takes main_linux.o places the page. main_linux.cpp ends the program at its start
without it, and the renderer lanes (aa_lane_pctest.sh, rt_lane_pctest.sh) link the lane's objects with a command of their own."""
import os, re, struct, sys
PAGE = 0x7FFE0000
ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), *['..'] * 5))
FLAG = '--section-start=.kuser_page=0x7FFE0000'


def link_files():
    """{path: text} of the scripts and makefiles that name the object of main_linux.cpp"""
    out = {}
    for top in ('src', 'tools'):
        for d, _, fs in os.walk(os.path.join(ROOT, top)):
            for f in fs:
                if not f.endswith(('.sh', '.mk')): continue
                t = open(os.path.join(d, f), encoding='utf-8', errors='replace').read()
                if 'bootm_main_linux' in t: out[os.path.relpath(os.path.join(d, f), ROOT).replace(os.sep, '/')] = t
    return out


def link_faults(files):
    """the link commands (g++ ... -o without -c) of these files that take the object, by name or as $OBJ / $(..), and do not place the page"""
    bad = []; seen = 0
    for name, text in sorted(files.items()):
        text = re.sub(r'\\\n', ' ', text); flags = dict(re.findall(r'(?m)^(\w+)\??=(.*)$', text))
        for line in text.split('\n'):
            line = line.split('||')[0]                                       # what follows a failed link (grep, uniq -c) is no part of it
            if not re.search(r'\bg\+\+ ', line) or re.search(r' -c ', line) or line.lstrip().startswith('#'): continue
            line = re.sub(r'\$\((\w+)\)', lambda m: flags.get(m[1], m[0]), line)
            if 'bootm_main_linux' not in line and not re.search(r'\$OBJ\b', line): continue
            seen += 1
            if FLAG not in line: bad.append('%s: %s' % (name, line.strip()[:120]))
    return bad, seen


def test_faults(files):
    """Python tests that build main_linux.cpp into a program of their own: with the link flags of boot.mk (24.12: lx_boot linked without the page and the
    program ended at its start, which every plant took for "caught")"""
    return ['%s: builds main_linux.cpp without BOOT_LINK of boot.mk' % n for n, t in sorted(files.items())
            if 'main_linux.cpp' in t and re.search(r"""\[['"]g\+\+['"],[^\]\n]*(?!['"]-c['"])['"]-o['"]""", t) and re.search(r"""-no-pie|\*BOOT_LINK""", t) and 'subprocess' in t and not re.search(r"""\['g\+\+', \*BOOT_LINK""", t)]


def test_files():
    out = {}
    for d, _, fs in os.walk(os.path.join(ROOT, 'src', 'x64')):
        for f in fs:
            if f.endswith('.py') and f != 'kuser_page_check.py':
                t = open(os.path.join(d, f), encoding='utf-8', errors='replace').read()
                if 'main_linux.cpp' in t: out[os.path.relpath(os.path.join(d, f), ROOT).replace(os.sep, '/')] = t
    return out


def check(b):
    """-> '' or what is wrong with the program (the bytes of an ELF64 file)"""
    if b[:5] != b'\x7fELF\x02': return 'not a 64-bit ELF file'
    kind, = struct.unpack_from('<H', b, 16); at, = struct.unpack_from('<Q', b, 32); size, n = struct.unpack_from('<HH', b, 54); load = []
    if kind != 2: return 'not linked at a fixed address (-no-pie)'
    for i in range(n):
        t, flags, off, va, _, filesz, memsz, _ = struct.unpack_from('<IIQQQQQQ', b, at + i * size)
        if t == 1: load.append((va, memsz, flags))
    own = [z for z in load if z[0] <= PAGE and z[0] + z[1] >= PAGE + 0x1000]
    if not own: return 'no segment holds 7FFE0000 (boot.mk: --section-start=.kuser_page)'
    if own[0][2] & 7 != 6: return 'the segment of 7FFE0000 is not read + write'
    top = max(z[0] + z[1] for z in load)
    return '' if own[0][0] + own[0][1] == top else 'a segment lies above 7FFE0000 (up to %X)' % top


def elf(kind, segments):
    head = b'\x7fELF\x02\x01\x01'.ljust(16, b'\0') + struct.pack('<HHIQQQIHHHHHH', kind, 62, 1, 0, 64, 0, 0, 64, 56, len(segments), 0, 0, 0)
    return head + b''.join(struct.pack('<IIQQQQQQ', 1, f, 0, va, va, size, size, 0x1000) for va, size, f in segments)


def selftest():
    prog = [(0x70000000, 0x4000000, 5), (0x74959000, 0x828000, 6)]; page = (PAGE, 0x1000, 6)
    cases = [('as it should be', elf(2, prog + [page]), ''), ('train 3: no segment', elf(2, prog), 'no segment'), ('read only', elf(2, prog + [(PAGE, 0x1000, 4)]), 'not read'),
             ('half a page', elf(2, prog + [(PAGE, 0x800, 6)]), 'no segment'), ('something above it', elf(2, prog + [page, (0x80100000, 0x1000, 6)]), 'lies above'),
             ('position independent', elf(3, prog + [page]), 'fixed address'), ('no program', b'MZ', 'not a 64-bit')]
    bad = [n for n, b, want in cases if (want not in check(b)) or (not want and check(b))]
    files = link_files(); wrong, seen = link_faults(files)
    if wrong or seen < 4: bad += ['a link without the page: ' + w for w in wrong] or ['only %d link commands of main_linux.o found' % seen]
    for name in files:                                                       # each file without its flag must be told
        if not link_faults({name: files[name].replace('-Wl,' + FLAG, '')})[0]: bad.append('plant: %s without the flag is not told' % name)
    tests = test_files(); boot = 'src/x64/clean/tests/lx_boot/run.py'; bad += test_faults(tests)
    if not test_faults({boot: tests.get(boot, '').replace('*BOOT_LINK', "'-no-pie', '-pthread'")}): bad.append('plant: lx_boot without BOOT_LINK is not told')
    print('KUSER PAGE SELFTEST %s' % ('FAIL: ' + ', '.join(bad) if bad else 'OK (%d plants caught, %d link commands)' % (len(cases) + len(files), seen))); return 1 if bad else 0


if __name__ == '__main__':
    if sys.argv[1:] == ['--selftest']: sys.exit(selftest())
    if sys.argv[1:] == ['--links']:
        wrong, seen = link_faults(link_files()); wrong += test_faults(test_files())
        print('\n'.join(wrong + ['KUSER PAGE LINKS %s (%d link commands)' % ('FAIL' if wrong else 'OK', seen)])); sys.exit(1 if wrong else 0)
    if len(sys.argv) != 2: print(__doc__); sys.exit(2)
    why = check(open(sys.argv[1], 'rb').read(1 << 16))
    print('KUSER PAGE %s' % ('FAIL %s: %s' % (sys.argv[1], why) if why else 'OK %s' % sys.argv[1])); sys.exit(1 if why else 0)
