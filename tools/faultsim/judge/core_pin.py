# core_pin.py (21.12): the judge's exe side runs a LIFTED core (big: faultsim/core_*/gen_tk, linked into every judge build as core=... in judge.cmd).
# A judge core lifted before a lifter fix judges the exe wrongly: core_g2e6daa8a7b7_1216 predates c644657e9 (a ret of a flags-answering function,
# x32lift.FLRET, uses the flags), so its 125162A dropped "or eax,1" and the last cmp and always answered ZF=1: in 7C0D90 the exe side skipped every rack
# while the C++ (right) did not, and the row was red for a judge fault (b1106, 21.12).
# check(core_dir) lifts every FLRET function with the tree's lifter (as gen_all.lift1 does) and compares it with the same function in the core's gen_tk
# (TK(...) marks removed). A core whose text differs is refused; accepted.run refuses to judge a build linked with it.
import os, re, sys
H = os.path.dirname(os.path.abspath(__file__)); LIFT = os.path.normpath(os.path.join(H, '..', '..', 'lifter'))


def _norm(t):
    return [l.strip() for l in re.sub(r' ?TK\(0x\w+u\);', '', t).split('\n') if l.strip()]


_mine = {}


def lifted(v):
    """f_<v> as the tree's lifter writes it today"""
    if v not in _mine:
        sys.path.insert(0, LIFT)
        import gen_all as G
        if not _mine: G.init([])
        r = G.lift1(v)[1]
        if not r or r.startswith('ERR'): raise SystemExit('core_pin: the tree lifter cannot lift %08X: %s' % (v, r))
        _mine[v] = r
    return _mine[v]


def fn_cmd(core_dir, v):
    return 'f=$(grep -l "^void f_%08X(Cpu" %s/gen_tk/*.cpp | head -1); [ -n "$f" ] && awk "/^void f_%08X\\(Cpu/{p=1} p{print} p&&/^}/{exit}" $f' % (v, core_dir, v)


def check(core_dir, ssh=None):
    """[] when every FLRET function of the core equals the tree lifter's; else the differing addresses"""
    sys.path.insert(0, LIFT)
    import x32lift
    if ssh is None:
        sys.path.insert(0, os.path.join(H, '..', 'gate')); import lua_static_prove; ssh = lua_static_prove.ssh
    bad = []
    for v in sorted(x32lift.FLRET):
        r = ssh(fn_cmd(core_dir, v)); t = r.stdout or ''
        if r.returncode != 0 or 'void f_%08X' % v not in t or _norm(t) != _norm(lifted(v)): bad.append('%08X' % v)
    return bad


def require(core_dir, ssh=None):
    bad = check(core_dir, ssh)
    if bad: raise SystemExit('judge: core %s was lifted by an older lifter (differs from the tree lifter in %s); it is not used' % (core_dir, ', '.join(bad)))


if __name__ == '__main__':
    print(check(sys.argv[1]) or 'ok')
