r"""cb_slots.py [--plant] - one owner for each constant buffer slot of the DX11 host's pixel shaders.
Fault of 22.12 - 25.12: thin_aa.inl and bsp_r4host_rainfx.inl both used slot b5. The sea is drawn first in every frame and the rain code cleared the slot
(dry weather) or put its own buffer there; thin_aa.inl binds once and trusts the slot. So the ship shaders read zeros: widened wires lost their coverage
(drawn as full 1 px lines: ships shimmered), the hull highlight had no specular AA, railings and nets no alpha mip scale. Nothing said so.
Rule: a slot from b2 on that one file binds with PSSetConstantBuffers is bound by no other file of the host. b0 / b1 are the shared ones (the game's
constants, bound again by every pass through g_b). Compute shaders have their own stage: CSSetConstantBuffers is not looked at.
Also: the shader text of a file (register(bN) in thin_aa.inl) names the slot the file binds.
--plant: thin_aa.inl back on b5 must FAIL, a text / bind mismatch must FAIL, the tree as it is must PASS."""
import glob, os, re, sys
D = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'src', 'x64', 'renderer', 'src', 'host_dx11'))
BIND = re.compile(r'(?<![A-Za-z])PSSetConstantBuffers1?\(\s*(\d+)\s*,\s*(\d+)')


def texts():
    F = [f for p in ('*.cpp', '*.inl', '*.h', 'temporal/*.inl', 'lib/*.inl') for f in glob.glob(os.path.join(D, p))]
    return {os.path.relpath(f, D).replace('\\', '/'): open(f, encoding='utf-8', errors='replace').read() for f in F}


def faults(T):
    own, bad = {}, []
    for f, s in T.items():
        for line in s.splitlines():
            for m in BIND.finditer(line.split('//')[0]):
                for slot in range(int(m[1]), int(m[1]) + int(m[2])):
                    if slot >= 2: own.setdefault(slot, set()).add(f)
    for slot, fs in sorted(own.items()):
        if len(fs) > 1: bad.append('slot b%d is bound by %s: the last one wins, the others read a foreign buffer' % (slot, ' and '.join(sorted(fs))))
    t = T.get('thin_aa.inl', ''); said = set(re.findall(r'cbuffer cbThin : register\(b(\d+)\)', t)); bound = {m[1] for m in BIND.finditer(t)} | set(re.findall(r'GSSetConstantBuffers\(\s*(\d+)', t))
    if len(said) != 1 or said != bound: bad.append('thin_aa.inl: the shader text reads b%s, the code binds b%s' % (','.join(sorted(said)) or '?', ','.join(sorted(bound)) or '?'))
    return bad, own


def main():
    T = texts(); bad, own = faults(T)
    if not own: print('cb_slots: FAIL no binding found in', D); return 1
    for b in bad: print('cb_slots: FAIL', b)
    if '--plant' in sys.argv:
        t = T['thin_aa.inl']; n = re.search(r'cbuffer cbThin : register\(b(\d+)\)', t)[1]
        back = t.replace('register(b%s)' % n, 'register(b5)').replace('SetConstantBuffers(%s,' % n, 'SetConstantBuffers(5,')
        for name, text in (('thin settings back on b5', back), ('text and bind differ', t.replace('register(b%s)' % n, 'register(b12)'))):
            got = [b for b in faults(dict(T, **{'thin_aa.inl': text}))[0] if b not in bad]
            print('cb_slots plant (%s): %s' % (name, 'caught' if got else 'MISSED')); bad += [] if got else ['plant missed']
    print('cb_slots: %s (%s)' % ('FAIL' if bad else 'PASS', ', '.join('b%d %s' % (k, '+'.join(sorted(v))) for k, v in sorted(own.items())))); return 1 if bad else 0


if __name__ == '__main__': sys.exit(main())
