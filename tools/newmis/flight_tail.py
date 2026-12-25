"""flight_tail.py ID - the auto-play tail for a hidden flight of a round-3 mission (B20.12 NEWMIS3): the NMA config line from FLIGHT of its module
tools/newmis/r3_<key>.py + tools/win4060/flights/newmis_tail.lua, printed to stdout (fly/nm3_fly.sh appends it to the staged script).
FLIGHT = dict(think='luaX_think', own=[...], foe=[...], prio=[...], stand=3000, nomove=False)
MK_FLIGHT=win|loss|soak|careful|average|careless in the environment: the tail of tools/missionkit instead (flights/mk_tail.lua), for a mission rebuilt there (any round); then
flights/MISSIONKIT.sh with JUDGE= judges the engine.log, not the verdict line of nm3_fly.sh (flights/mk_linux.sh does both)."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import missions as MS


def lua_names(xs): return ', '.join('"%s"' % x for x in xs)


def mk_tail(mid, mode):
    kit = os.path.join(os.path.dirname(HERE), 'missionkit'); sys.path.insert(0, kit)
    import glob, json, tempfile, mk_compile
    if mode not in ('win', 'loss', 'soak', 'careful', 'average', 'careless'): raise SystemExit('flight_tail: MK_FLIGHT=%s (win, loss, soak; careful, average, careless with a bot of its own)' % mode)
    ms = [m for m in (json.load(open(p, encoding='utf-8')) for p in sorted(glob.glob(os.path.join(kit, 'missions', '*.json')))) if m.get('tree_id') == mid and m.get('mk')]
    if not ms: raise SystemExit('flight_tail: tools/missionkit has no mission %s' % mid)
    with tempfile.TemporaryDirectory(prefix='mkhead_') as d:
        p = os.path.join(d, 'head.lua'); mk_compile.write_flight_head(ms[0], p); head = open(p, encoding='latin1').read()
    p = os.path.join(kit, 'flights', 'mk_tail.lua')
    if mode in ('careful', 'average', 'careless'):
        import mk_mock; p = mk_mock.own_bot(ms[0])
        if not p: raise SystemExit('flight_tail: %s has no bot of its own (flights/bot_<name>.lua)' % mid)
    return '\n' + head + 'MKT.mode = "%s"\n' % mode + open(p, encoding='latin1').read()


def tail(mid):
    if os.environ.get('MK_FLIGHT'): return mk_tail(mid, os.environ['MK_FLIGHT'])
    mod = [m for m in MS.R3 if m.MISSION['id'] == mid]
    if not mod: raise SystemExit('flight_tail: %s is no round-3 mission (r3_*.py)' % mid)
    f = mod[0].FLIGHT
    head = '\n-- ==== NEWMIS flight tail ====\nNMA = { think = "%s", own = { %s }, foe = { %s }, prio = { %s }, stand = %d, nomove = %s }\n' % (
        f['think'], lua_names(f['own']), lua_names(f['foe']), lua_names(f.get('prio', [])), f.get('stand', 2500), 'true' if f.get('nomove') else 'false')
    return head + open(os.path.join(os.path.dirname(os.path.dirname(HERE)), 'tools', 'win4060', 'flights', 'newmis_tail.lua'), encoding='latin1').read()


if __name__ == '__main__':
    sys.stdout.write(tail(sys.argv[1]))
