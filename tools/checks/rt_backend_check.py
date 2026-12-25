r"""rt_backend_check.py - the two ray-tracing backends (Linux rt_vk.cpp + rt_shade.comp, Windows rt_dxr.cpp + rt_shade.hlsl) shade the same way.
The shared host (bsp_r4host_rt.inl) hands both the same rtvk::Frame. A backend that ignores a field of it, or keeps an older bias / noise line, draws
wrong or flickering shadows on that platform only (23.12: Frame::camRel = positions relative to the eye; read as world, every shadow is wrong).
The lines are taken from rt_shade.comp and compared after the GLSL / HLSL spelling is levelled, so a later change there is followed.
  python -B tools/checks/rt_backend_check.py [--selftest]      last line RT BACKENDS OK | FAIL; --selftest: + plants, all must be CAUGHT
A tree without rt_dxr.cpp (before branch rtwin is merged) checks the Linux backend alone and says so."""
import os, re, sys

D = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'src', 'x64', 'renderer')
F = dict(glsl='rt_vk/rt_shade.comp', vk='rt_vk/rt_vk.cpp', host='src/host_dx11/bsp_r4host_rt.inl', hlsl='rt_vk/rt_shade.hlsl', dxr='rt_vk/rt_dxr.cpp')
LINES = [('ray start bias', r'float bias = [^;]+;'), ('footprint bias', r'float foot = [^;]+;'), ('world position', r'return w\.xyz / w\.w[^;]*;'),
         ('noise sequence', r'k = uint\([^;]+;'), ('noise steps', r'uvec2\(hx, hy\) \+ k \* uvec2\([^)]*\)')]


def level(t):
    t = re.sub(r'//[^\n]*', '', t); t = re.sub(r'\bpc\.', '', t)
    for a, b in (('uvec', 'uint'), ('ivec', 'int'), ('vec', 'float')): t = re.sub(r'\b%s([234])\b' % a, b + r'\1', t)
    return re.sub(r'\s+', '', t)


def faults(T):
    bad = []; g = level(T['glsl'])
    want = [(n, re.search(p, re.sub(r'//[^\n]*', '', T['glsl']))) for n, p in LINES]
    for n, m in want:
        if not m: bad.append('rt_shade.comp: no %s line (update LINES here with the shader)' % n)
        elif 'hlsl' in T and level(m[0]) not in level(T['hlsl']): bad.append('rt_shade.hlsl: %s differs from rt_shade.comp (%s)' % (n, m[0]))
    if 'f.camRel=true' in level(T['host']):
        for sh, c in (('glsl', 'vk'), ('hlsl', 'dxr')):
            if c not in T: continue
            if not re.search(r'cam\[3\]=f\.camRel\?1\.f:0\.f', level(T[c])): bad.append(F[c] + ': Frame::camRel is not handed to the shader')
            if 'cam.xyz*cam.w' not in level(T[sh]): bad.append(F[sh] + ': positions relative to the eye are taken as world')
    # q.w = 3 asks for object motion, not for the debug picture (Medium / High drew the distance to the blocker until 23.12)
    for sh in ('glsl', 'hlsl'):
        if sh in T and re.search(r'if\(q\.w>1\.5\)', level(T[sh])): bad.append(F[sh] + ': the debug picture also comes with object motion (q.w = 3)')
    return bad


def main():
    T = {k: open(os.path.join(D, p), encoding='utf-8', errors='replace').read() for k, p in F.items() if os.path.exists(os.path.join(D, p))}
    both = 'hlsl' in T and 'dxr' in T; bad = faults(T)
    if '--selftest' in sys.argv:
        S = dict(T)
        if not both: S['hlsl'] = T['glsl']; S['dxr'] = T['vk']      # no Windows backend yet: its place is taken by a copy of the Linux one
        def sub(k, a, b): assert a in S[k], (k, a); return dict(S, **{k: S[k].replace(a, b)})
        q = re.search(r'if \((?:pc\.)?q\.w > 1\.5 && (?:pc\.)?q\.w < 2\.5\)', S['hlsl'])
        P = [('camRel not handed on', sub('dxr', 'f.camRel ? 1.f : 0.f', '0.f')), ('old bias', sub('hlsl', ' + min(foot, 1.0)', '')), ('old noise step', sub('hlsl', '3242174889u', '7919u')),
             ('debug picture with motion', dict(S, hlsl=S['hlsl'].replace(q[0], 'if (q.w > 1.5)')) if q else S)]
        for n, t in P:
            c = len(faults(t)) > len(faults(S)); print('RT BACKENDS PLANT %s %s' % (n, 'CAUGHT' if c else 'MISSED'))
            if not c: bad.append('plant missed: ' + n)
    for b in bad: print(b)
    print('RT BACKENDS %s (%s)' % ('FAIL' if bad else 'OK', 'Linux + Windows' if both else 'Linux only: no rt_dxr.cpp in this tree')); return 1 if bad else 0


if __name__ == '__main__': sys.exit(main())
