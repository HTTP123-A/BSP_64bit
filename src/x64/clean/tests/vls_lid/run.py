# run.py - builds and runs the offline test of the VLS cell lids (own/weapons/missiles/vls_lid.h), then the same test against planted copies
# of vls_lid.h, each of which must FAIL (the test would catch that fault).
#   python -B src/x64/clean/tests/vls_lid/run.py      no game, no install
import os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
SRC = os.path.join(C, 'own', 'weapons', 'missiles')
# fault -> (text in vls_lid.h, planted text)
PLANTS = {
    'lid never closes': ('    if (now < m.closeAt) return openingShare(m, now, k);', '    if (true) return openingShare(m, now, k);'),
    'missile waits forever': ('if (now < openAt && age < kMostWaitSeconds)', 'if (now < openAt)'),
    'missile does not wait for the lid': ('if (now < openAt && age < kMostWaitSeconds)', 'if (now < openAt && age < 0.0f)'),
    'lid walk stops at the first child': ('        if (n->firstChild != nullptr) { n = n->firstChild; continue; }', ''),
    'lid walk never ends on a broken tree': ('        if (steps >= kMostModelNodes) return false;', ''),
    'a busy lid is chosen again in a salvo': ('        if (!busy[i] && sq <= freeSq) { freeSq = sq; bestFree = i; }', '        if ((busy[i] || true) && sq <= freeSq) { freeSq = sq; bestFree = i; }'),
    'tags ignored': ('inline bool mayOpen(const Spec& k, int32_t vehicle, bool steep, bool anyLid) { return anyLid || (k.vehicle == 0 ? steep : k.vehicle == vehicle); }',
                     'inline bool mayOpen(const Spec& k, int32_t vehicle, bool steep, bool anyLid) { (void)k; (void)vehicle; return anyLid || steep; }'),
    'open time suffix ignored': ('        if (bit == 4u) { if (v < 50 || v > 5000) return 0; k.openSeconds = static_cast<float>(v) * 0.001f; }', '        if (bit == 4u) { if (v < 50 || v > 5000) return 0; }'),
    'bad suffix taken as a lid': ('        if (bit == 0 || (seen & bit) != 0) return 0;', '        if (false) return 0;'),
    'reach suffix ignored': ('        if (sq > specs[i].reachMeters * specs[i].reachMeters) continue;     // out of this lid\'s reach',
                             '        if (sq > kLidReachMeters * kLidReachMeters) continue;'),
    'no reach limit': ('        if (sq > specs[i].reachMeters * specs[i].reachMeters) continue;     // out of this lid\'s reach', ''),
    'a repeated device keeps only its first copy': ('            if (numberOf[i] == k) lids[count++] = seen[i];',
                                                    '            if (numberOf[i] == k) { lids[count++] = seen[i]; break; }'),
    'elevation suffix ignored': ('        if (bit == 32u) { if (v < 1 || v > 89) return 0; k.launchDegrees = static_cast<float>(v); }', '        if (bit == 32u) { if (v < 1 || v > 89) return 0; }'),
    'shot leaves flat along the lid': ('Place d{forward.x * c + up.x * s, forward.y * c + up.y * s, forward.z * c + up.z * s};', 'Place d{forward.x, forward.y, forward.z}; (void)c; (void)s; (void)up;'),
    'shot starts at the hinge': ('return Along{Place{hinge.x + d.x * middleMeters, hinge.y + d.y * middleMeters, hinge.z + d.z * middleMeters}, d};', 'return Along{hinge, d}; (void)middleMeters;'),
    'a lid on a wrecked device is chosen': ('if (!mayOpen(specs[i], vehicle, steep, anyLid) || (gone != nullptr && gone[i])) continue;', 'if (!mayOpen(specs[i], vehicle, steep, anyLid) || (gone != nullptr && false)) continue;'),
    'shot starts below its lid': ('return cellHeight > lidMiddleHeight ? cellHeight : lidMiddleHeight; }', 'return (void)lidMiddleHeight, cellHeight; }'),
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
