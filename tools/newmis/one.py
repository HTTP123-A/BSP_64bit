"""one.py - scene, nav and script of single missions of this layer from the sources, without a release stage (balance work, hidden flights).
  python -B tools/newmis/one.py cmp   IN ID [ID ..]           the generated files against the ones IN has (unchanged sources must say "same")
  python -B tools/newmis/one.py write IN OUT ID [ID ..]       the files that differ from IN go to OUT (the mission's nav, tree entry and English texts too when IN lacks them)
  python -B tools/newmis/one.py check IN ID [ID ..]           N2 N3 N4 N7 of layer.py on the generated files + their plants on these missions
IN = an overlay (read only), e.g. D:/BSP_work/ultra_t3data/quick_overlay; what it lacks comes from the game (BSP_GAME). The text builders and the
checks are layer.py's own; nothing of a stage (files.tsv, fonts, translations) is made here. The missionkit layer's staged versions are not in this."""
import os, re, sys
import layer as L, missions as MS, scn
import lan


def gen(ov, m):
    """{rel: bytes} as layer.build writes them for this mission"""
    read = lambda ext: open(L.stage_file(ov, 'universe/scenes/' + m['template'] + ext), 'rb').read()
    return {L.lua_rel(m): L.staged_lua(m, L.rd(L.lua_src(m))).encode('latin1'), L.scn_rel(m): L.scene_text(m, read('.scn').decode('latin1')).encode('latin1'), L.nav_rel(m): read('.nav')}


def old(ov, rel): p = os.path.join(ov, rel); return open(p, 'rb').read() if os.path.exists(p) else None


def shared(ov, ms):
    """tree and English of ov + the entries / texts of ms it lacks: {rel: bytes}"""
    out = {}; tree = L.rd(L.stage_file(ov, L.MT)); ids = {e['id'] for _, _, _, es in L.groups_of(tree) for e in es}; add = [m for m in ms if m['id'] not in ids]
    if add:
        keep, MS.MISSIONS = MS.MISSIONS, add
        try: out[L.MT] = L.edit_tree(tree).encode('latin1')
        finally: MS.MISSIONS = keep
    recs = lan.read_lan(L.stage_file(ov, L.EN_LAN)); have = dict(recs)
    new = [(i, t) for m in ms for i, t in L.menu_records(m) + [(L.nmt_key(m, n), e) for n, e in L.nmt(L.rd(L.lua_src(m)))] if have.get(i) != t]
    if new: d = dict(new); out[L.EN_LAN] = lan.lan_bytes([(i, d.pop(i, t)) for i, t in recs] + [(i, t) for i, t in new if i in d])
    return out


def loaded(ov, ms):
    """the object layer.py's checks read, made of the generated files"""
    real, mine = L.stage_file, {L.lua_rel(m): L.lua_src(m) for m in MS.MISSIONS}
    L.stage_file = lambda o, rel: mine.get(rel) or real(o, rel)                 # N3 asks whether the scene's script is there: these are written from lua/
    o = {'ov': ov, 'enums': L.rd(L.stage_file(ov, L.ENUMS)), 'vc': L.rd(L.stage_file(ov, L.VC)), 'unitlib': L.rd(L.stage_file(ov, L.UNITLIB))}
    for m in ms:
        g = gen(ov, m); o.update({'lua:' + m['id']: g[L.lua_rel(m)].decode('latin1'), 'scn:' + m['id']: g[L.scn_rel(m)].decode('latin1'), 'nav:' + m['id']: True, 'src:' + m['id']: L.rd(L.lua_src(m))})
    return o


CHECKS = {'N3': L.check_lua, 'N2': L.check_units, 'N4': L.check_place, 'N7': L.check_range}
def checks(o, ms, only=CHECKS): return [b for m in ms for f in only for b in CHECKS[f](o, m)]


def plants(o, ms):
    """one fault of each kind per mission: what the checks say of it"""
    for m in ms:
        i = m['id']; foe = next(u for u in m['units'] if u['party'] != ('Japanese' if m['side'] == 'japanese' else 'Allied')); own = next(u for u in m['units'] if u['player'])
        point = next(n for n in [*m['paths'], *m['points']] if 'FindEntity("%s")' % n in o['lua:' + i])
        def sub(k, a, b): return lambda p: p.__setitem__(k + i, re.sub(a, b, p[k + i], count=1))
        for want, name, f in (('N2', 'unknown_class', sub('scn:', r'ShipClasses : \w+', 'ShipClasses : NoSuchShip')), ('N3', 'missing_entity', sub('scn:', 'entity "%s"' % own['name'], 'entity "Gone"')),
                              ('N3', 'missing_point', sub('scn:', 'entity "%s"' % point, 'entity "Gone"')), ('N3', 'missing_objective', sub('lua:', r'(luaObj_Add\("primary", )1', r'\g<1>9')),
                              ('N4', 'out_of_nav', lambda p: L._move(p, i, foe['name'], 60000, 0)), ('N4', 'overlap', lambda p: L._move(p, i, foe['name'], own['x'] + 60, own['z'])),
                              ('N7', 'in_range', lambda p: L._move(p, i, foe['name'], own['x'] + 1500, own['z']))):
            p = dict(o); f(p); got = checks(p, [m], [want])
            yield i, name, got[0] if got else None


def main():
    cmd, ov = sys.argv[1], os.path.abspath(sys.argv[2]); out = os.path.abspath(sys.argv[3]) if cmd == 'write' else ''; ids = sys.argv[4 if out else 3:]
    ms = [next(m for m in MS.MISSIONS if m['id'] == i) for i in ids]; L.OUT_OV, L._WL = ov, None; bad = 0
    if cmd == 'cmp':
        for m in ms:
            for rel, b in gen(ov, m).items():
                was = old(ov, rel); same = was == b; bad += not same; print('%-8s %-60s %s' % (m['id'], rel, 'same' if same else 'not there' if was is None else 'DIFFERS (%d / %d bytes)' % (len(was), len(b))))
    elif cmd == 'write':
        if out == ov or out.startswith(ov + os.sep): raise SystemExit('OUT must not be in IN')
        files = {rel: b for m in ms for rel, b in gen(ov, m).items()}; files.update(shared(ov, ms))
        for rel, b in files.items():
            if old(ov, rel) != b: L.wr(os.path.join(out, rel), b); print('wrote', rel, len(b))
    elif cmd == 'check':
        o = loaded(ov, ms); faults = checks(o, ms); bad = len(faults)
        for b in faults: print('FAIL', b)
        for i, name, got in plants(o, ms): bad += not got; print('  plant %-8s %-18s -> %s' % (i, name, 'caught: ' + got[:110] if got else 'NOT CAUGHT'))
        print('one.py N2 N3 N4 N7 on %s: %s' % (' '.join(ids), 'FAIL' if bad else 'PASS'))
    else: raise SystemExit(__doc__)
    return bad != 0


if __name__ == '__main__': sys.exit(main())
