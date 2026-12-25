"""rules_judge.py guest64.log | --plants - owner's rules a) and b), 25.12. PER = SAMs of one side in flight at one aircraft at the same time, crews only (1 wanted)."""
import re, sys
T = re.compile(r'^\[\s*([\d.]+)')
def judge(text):
    L = [(float(T.match(l)[1]), l.rstrip()) for l in text if T.match(l)]
    mark = {m[1]: t for t, l in L for m in [re.search(r'INPUT mark MARX (\w+)', l)] if m}
    air, worst, events = {}, {}, []
    own = [t for t, l in L if re.search(r'fire group \d+ type (973|997|998) launcher', l)]
    for t, l in L:
        m = re.search(r'MSL shot (\S+): vehicle (973|997|998) owner (\d+) gun target \d+ target (\d+)(?:.*plane (\d+), side (\d+))?', l)
        if m:
            k = (m[6], m[5] or m[4]); mine = any(0 <= t - f < 2 for f in own); air[m[1]] = (k, mine); n = sum(1 for v, my in air.values() if v == k)
            worst[k] = max(worst.get(k, 0), n)
            if n > 1: events.append((round(t, 1), 'own' if mine else 'crew', 'owner ' + m[3], 'plane ' + k[1], n))
        m = re.search(r'MSL \S+ (\S+) end:', l)
        if m: air.pop(m[1], None)
    print('SAM shots %d at %d aircraft; most in flight at one aircraft %s' % (sum(1 for t, l in L if re.search(r'MSL shot \S+: vehicle (973|997|998)', l)), len(worst), max(worst.values(), default=0)))
    crew = [e for e in events if e[1] == 'crew']; print('PER ', 'PASS' if worst and not crew else 'FAULT', 'a second SAM of a crew at an aircraft that has one:', crew, '| by the player:', [e for e in events if e[1] == 'own'])
    bad = bool(crew) or not worst
    for a, b, want in (('FAR1', 'FAR2', 'TARGET OUT OF REACH'), ('FAR2', 'FAREND', 'NO AIRCRAFT IN REACH')):
        if a not in mark or b not in mark: print(a, 'NOT MEASURED'); bad = True; continue
        seg = [l for t, l in L if mark[a] <= t < mark[b]]; near = [int(m[1]) for l in seg for m in [re.search(r'NEAREST (\d+)', l)] if m]
        said = [l for l in seg if want in l]; shot = [l[:140] for l in seg if 'MSL shot' in l and 'vehicle 973' in l]
        ok = said and not shot and near and min(near) > 7200; bad |= not ok
        print(a, 'PASS' if ok else 'FAULT', 'nearest aircraft %s m, said %d x "%s", SAMs launched %d' % (min(near, default=None), len(said), want, len(shot))); [print('   ', l[:170]) for l in said[:2] + shot[:3]]
    none = [l[:150] for t, l in L if re.search(r'MSL shot \S+: vehicle (973|997|998) .*target [1-9]\d* at .*plane 0, side', l)]; bad |= bool(none)   # a wreck taken for a plane of the squadron (R1)
    print('PLANE', 'FAULT' if none else 'PASS', 'SAMs with a target but no plane number:', none)
    hud = [l[l.index('HUD line'):] for t, l in L if 'HUD line' in l and ' LEFT' in l]; print('LEFT', 'PASS' if hud else 'FAULT', hud[:4], '| SAM line with a number:', sum('SAM' in l for l in hud))
    print('RULES_JUDGE', 'FAIL' if bad or not hud else 'PASS'); return bool(bad or not hud)
def made(second=False, late=False, far_shot=False, untold=False, wreck=False, no_left=False):
    """a small log as the program writes it; each argument plants one fault"""
    out = []; say = lambda t, s: out.append('[%8.3f t1] %s' % (t, s))
    def shot(t, i, plane, end): say(t, 'MSL shot s%d: vehicle 973 owner 17 gun target %d target %d at 40.0 m, 1.05 s after launch, guided 1, plane %d, side 0' % (i, plane or 7, plane or 7, plane)); say(end, 'MSL Standard s%d end: hit at t=1.0 after 6.0 s (vehicle 973 owner 17 target %d, 300 m)' % (i, plane))
    shot(40, 1, 91, 46); shot(43, 2, 91 if second else 92, 49); shot(50, 3, 0 if wreck else 91, 56)      # 91 again after the first one has ended: right
    if not no_left: say(60, 'weapon groups: HUD line "^ANTI-SHIP  RGM-84 Harpoon  24 LEFT"')
    say(100, 'INPUT mark MARX FAR1'); say(101, 'MARX NEAREST 13400 at 90.0')
    say(102, 'weapon groups: fire group 7 type 973 target 24481BB0 refused: NOT FIRED: ' + ('OUT OF RANGE' if untold else 'TARGET OUT OF REACH'))
    if far_shot: shot(103, 4, 93, 110)
    say(112, 'INPUT mark MARX FAR2'); say(113, 'MARX NEAREST 13500 at 101.0'); say(114, 'weapon groups: fire group 7 type 973 target 00000000 refused: NOT FIRED: NO AIRCRAFT IN REACH'); say(124, 'INPUT mark MARX FAREND')
    return sorted(out)
def plants():
    import contextlib, io; wrong = 0
    for name, args, line in (('good', {}, None), ('a second SAM at an aircraft that has one', dict(second=True), 'PER  FAULT'), ('a SAM out of reach is fired', dict(far_shot=True), 'FAR1 FAULT'), ('the player is not told', dict(untold=True), 'FAR1 FAULT'),
                             ('a wreck taken for a plane', dict(wreck=True), 'PLANE FAULT'), ('no number on the weapon line', dict(no_left=True), 'LEFT FAULT'), ('an empty log', None, 'RULES_JUDGE FAIL')):
        o = io.StringIO()
        with contextlib.redirect_stdout(o): bad = judge(made(**args) if args is not None else [])
        ok = (not bad and 'FAULT' not in o.getvalue()) if line is None else (bad and line in o.getvalue()); wrong += not ok; print('OK  ' if ok else 'MISSED', name)
    print('PLANTS', 'FAIL' if wrong else 'PASS'); return wrong
if __name__ == '__main__': sys.exit(bool(plants() if sys.argv[1] == '--plants' else judge(open(sys.argv[1], errors='replace'))))
