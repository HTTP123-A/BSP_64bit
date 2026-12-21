# run.py - builds and runs the offline test of the VLS cell lids (own/weapons/missiles/vls_lid.h), then the same test against planted copies
# of vls_lid.h, each of which must FAIL (the test would catch that fault).
#   python -B src/x64/clean/tests/vls_lid/run.py      no game, no install
import os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
SRC = os.path.join(C, 'own', 'weapons', 'missiles')
# fault -> (text in vls_lid.h, planted text)
PLANTS = {
    'lid never closes': ('    if (now < m.closeAt) return openingShare(m, now);', '    if (true) return openingShare(m, now);'),
    'missile waits forever': ('if (now < openAt && age < kMostWaitSeconds)', 'if (now < openAt)'),
    'missile does not wait for the lid': ('if (now < openAt && age < kMostWaitSeconds)', 'if (now < openAt && age < 0.0f)'),
    'lid walk stops at the first child': ('        if (n->firstChild != nullptr) { n = n->firstChild; continue; }', ''),
    'lid walk never ends on a broken tree': ('        if (steps >= kMostModelNodes) return false;', ''),
}
def build(name, include):
    out = os.path.join(C, 'obj', 't', 'vls_lid', name); os.makedirs(out, exist_ok=True)
    exe = os.path.join(out, 'vls_lid_test.exe')
    flags = ['/nologo', '/std:c++20', '/EHsc', '/O1', '/W4', '/WX']
    r = subprocess.run([toolchain.tool('cl.exe')] + flags + ['/I' + include, '/Fo' + out + '\\', '/Fe' + exe, os.path.join(HERE, 'vls_lid_test.cpp')],
                       env=toolchain.env(), capture_output=True)
    if r.returncode: print(r.stdout.decode('mbcs', 'replace')[-3000:]); return None
    return exe
def main():
    exe = build('real', SRC)
    if not exe: return 1
    r = subprocess.run([exe], capture_output=True, text=True); print(r.stdout.strip())
    if r.returncode: return r.returncode
    text = open(os.path.join(SRC, 'vls_lid.h'), encoding='utf-8').read()
    for i, (fault, (good, planted)) in enumerate(PLANTS.items()):
        assert text.count(good) == 1, 'plant %r: its line is not in vls_lid.h any more' % fault
        d = os.path.join(C, 'obj', 't', 'vls_lid', 'plant%d' % i); os.makedirs(d, exist_ok=True)
        open(os.path.join(d, 'vls_lid.h'), 'w', encoding='utf-8').write(text.replace(good, planted))
        pexe = build('plant%d_bin' % i, d)
        if not pexe: return 1
        try:                                                                  # a plant that loops for ever is caught by the time limit
            p = subprocess.run([pexe], capture_output=True, text=True, timeout=20)
            caught, why = p.returncode != 0, (p.stdout.strip().splitlines() or ['exit %d' % p.returncode])[0]
        except subprocess.TimeoutExpired:
            caught, why = True, 'no end within 20 s'
        print('plant "%s": %s' % (fault, 'caught (%s)' % why if caught else 'NOT CAUGHT'))
        if not caught: return 1
    print('vls_lid: PASS, %d plants caught' % len(PLANTS))
    return 0
if __name__ == '__main__':
    sys.exit(main())
