"""vq_check.py - the page table behind VirtualQuery of the Linux boot sees every change of the guest's pages (mthread, 24.12).

  python -B tools/checks/vq_check.py [--plant]      exit 0 = every rule holds (and, with --plant, every plant is caught)

src/x64/clean/linux/boot/inc/windows.h answers VirtualQuery from a table of its own reservations. The table is right as long as nobody changes pages
inside a reservation without telling it. The kernel gives other callers (malloc, thread stacks, dlopen, drivers) only addresses that are free, so only
our own sources can do that. Rules, over src/ and vendor/ (tests left out):
  V1 a direct call of mmap / munmap / mprotect / mremap / madvise / ... stands only in the files of ALLOWED, as often as written there
  V2 MAP_FIXED (which overwrites; MAP_FIXED_NOREPLACE does not) stands only in the boot's windows.h: once for the plant, once for MEM_DECOMMIT
  V3 every changing call of the boot's windows.h is followed by the table's change; low_stack and the native windows.h go through VirtualProtect /
     bsp_vm_protect
What it cannot see (a library that would unmap memory it was not given) a flight with G64_VQ=check does. The answers themselves: linux/boot/vq_test.sh.
"""
import os, re, subprocess, sys

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
L = 'src/x64/clean/linux/'
CALL = r'\b(mmap|mmap64|munmap|mprotect|mremap|madvise|remap_file_pages|pkey_mprotect|shmat|shmdt|SYS_m(?:map|unmap|protect|remap|advise)|__NR_m(?:map|unmap|protect|remap|advise))\s*[(,)]'
BOOT, NATIVE, LOW = L + 'boot/inc/windows.h', L + 'native/inc/windows.h', 'src/x64/clean/lowstack.h'
ALLOWED = {   # file -> calls, why the table need not know
    BOOT: (8, 'the table itself; its driver hole and a reservation that failed are not in the table'),
    NATIVE: (3, 'pages of its own; VirtualProtect asks bsp_vm_protect first (V3)'),
    'src/x64/runtime/rt.cpp': (1, 'the image at 400000, NOREPLACE, not a reservation of the table'),
    'src/x64/clean/own/shared/handles.h': (7, 'pages of its own, NOREPLACE or anywhere: guard pages, the owner region (ownerRegion, given back at once if its address does not fit / ownerRegionEnds), big blocks'),
    'src/x64/clean/own/shared/retired_watch.cpp': (1, "the image's own data pages (stop mode)"),
    'src/x64/renderer/linux/win_shim_impl.cpp': (1, 'pages of its own'),
}
OTHER = (L + 'boot/eh_test.cpp', L + 'boot/rt_test.cpp', L + 'boot/vq_test.cpp', L + 'boot/vk_probe.cpp', L + 'bsp_linux_sim.cpp', L + 'snapshot.cpp', L + 'media/', L + 'native_player/')   # programs of their own


def strip(s):
    s = re.sub(r'/\*.*?\*/', lambda m: re.sub(r'[^\n]', ' ', m[0]), s, flags=re.S)
    return re.sub(r'//[^\n]*', '', s)


def files():
    r = subprocess.run(['git', 'grep', '-lE', r'\b(mmap|mmap64|munmap|mprotect|mremap|madvise|remap_file_pages|pkey_mprotect|shmat|shmdt|MAP_FIXED|SYS_m[a-z]+|__NR_m[a-z]+)\b', '--',
                        'src', 'vendor', ':!*/tests/*', ':!*.py', ':!*.md', ':!*.sh', ':!*.txt', ':!*.tsv'], cwd=REPO, capture_output=True, text=True)
    out = {}
    for f in sorted(set(r.stdout.split('\n') + [LOW]) - {''}):
        if f.startswith(OTHER): continue
        with open(os.path.join(REPO, f), encoding='utf-8', errors='replace') as h: out[f] = h.read().replace('\r\n', '\n')
    return out


def check(t):
    bad = []
    for f, s in t.items():
        s = strip(s); n = len(re.findall(CALL, s)); want = ALLOWED.get(f, (0, ''))[0]
        if n != want: bad.append(('V1', '%s: %d direct calls, %d known' % (f, n, want)))
        m = len(re.findall(r'\bMAP_FIXED\b', s)); want = 2 if f == BOOT else 0
        if m != want: bad.append(('V2', '%s: MAP_FIXED %d times, %d known' % (f, m, want)))
    for f in ALLOWED:
        if f not in t: bad.append(('V1', '%s: listed here, no direct call in it' % f))
    b = strip(t.get(BOOT, ''))
    for m in re.finditer(r'const bool ok = (?:mprotect|mmap)\([^;]*;\s*(\S*)', b):
        if not m[1].startswith('changed('): bad.append(('V3', BOOT + ': a change of pages without the table: ' + m[0][:80]))
    if len(re.findall(r'const bool ok = (?:mprotect|mmap)\(', b)) != 3: bad.append(('V3', BOOT + ': commit, decommit and protect must each be `const bool ok = ...; changed(...)`'))
    if 'reserved().erase(base)' not in b: bad.append(('V3', BOOT + ': a released reservation stays in the table'))
    if 'bsp_vm_protect ? bsp_vm_protect(' not in strip(t.get(NATIVE, '')) or 'int bsp_vm_protect(' not in b: bad.append(('V3', NATIVE + ': VirtualProtect does not ask bsp_vm_protect'))
    low = strip(t.get(LOW, '')); low = low[low.find('#else'):]
    if low.count('VirtualProtect(') != 2: bad.append(('V3', LOW + ': the Linux low_stack does not go through VirtualProtect'))
    return bad


PLANTS = [
    ('direct_mprotect_in_low_stack', 'V1', LOW, 'VirtualProtect(p + 0x10000, 0x1000, PAGE_NOACCESS, &o)', 'mprotect(p + 0x10000, 0x1000, PROT_NONE) == 0'),
    ('native_not_routed', 'V3', NATIVE, 'bsp_vm_protect ? bsp_vm_protect(', 'false ? bsp_vm_protect('),
    ('commit_not_told', 'V3', BOOT, 'changed(a, e, prot(protect), ok, "vqcommit");', ''),
    ('decommit_not_told', 'V3', BOOT, 'changed(s, e, PROT_NONE, ok, "vqdecommit");', ''),
    ('fixed_over_the_image', 'V2', 'src/x64/runtime/rt.cpp', 'MAP_FIXED_NOREPLACE', 'MAP_FIXED'),
    ('madvise_somewhere', 'V1', 'src/x64/runtime/rt.cpp', '#include', 'inline void drop(void* p) { madvise(p, 4096, 4); }\n#include'),
    ('new_file', 'V1', 'src/x64/runtime/new.cpp', '', 'void f(void* p) { munmap(p, 4096); }'),
]


def main():
    t = files(); bad = check(t)
    for r, m in bad: print('FAIL %s %s' % (r, m))
    ok = not bad and len(t) > 5
    if '--plant' in sys.argv:
        for name, rule, f, old, new in PLANTS:
            p = dict(t); s = p.get(f, '')
            if old and old not in s: print('plant %s: NOT PLACED' % name); ok = False; continue
            p[f] = s.replace(old, new, 1) if old else new
            hit = [r for r, _ in check(p) if (r, _) not in bad]
            print('plant %s -> %s' % (name, 'CAUGHT ' + rule if rule in hit else 'NOT CAUGHT %s' % hit)); ok &= rule in hit
    print('vq_check: %d files with direct calls, %s' % (len(t), 'OK' if ok else 'FAILED')); return 0 if ok else 1


sys.exit(main())
