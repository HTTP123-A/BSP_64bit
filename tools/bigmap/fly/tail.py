"""tail.py ID MODE [--ckpt N] [--mark] [--speed N] [--kit DIR] [--mock STAGE [--scenario S]] --out DIR  - the auto-play appended to a mission's script for one flight.

ID = tree id. MODE: win | help | loss | noeffect | ckpt | soak = okin_tail.lua (its head says what each does) behind the table OKT made here from
<kit>/missions/*.json; careful | average | careless = three ways to play a mission with its own tail (mk.flight.tail, dunk_tail.lua); kit:win | kit:loss | kit:soak = the kit's own tail
(flights/mk_tail.lua); kit:careful | kit:average | kit:careless = the mission's own bot; none = no tail. Writes DIR/tail.lua and DIR/names.txt
(LUA = the script's path in the stage, LOGID = its log id). --kit: the missionkit folder (default tools/missionkit of this tree).
OKT from the JSON: own / foe ships, transports, per stage the targets of its objectives of kind destroy or capture (a destroy target of a stage nobody lists goes to the
objective's own "stage"), pace, effects -> suppress, gun ranges, leaders, border. mk.flight may say more: "stand", "threat", "hunt", "help_s", "stage_s", "base_s", "cam_s" (camera change, 0 = none), "select" (false: the tail leaves the player's ship alone),
"search": [x, z], "land": {"stage": n, "bases": [..]}, "stages": {"<n>": {"targets": [..]}}, "victims": [..].
--mark (mode ckpt): 15 s after the first checkpoint this start saves, the tail sets the clock to x7 once; the engine writes "TIMECOMP x7 (script)" into guest64.log, the only log the
Windows harness can wait for (the scripts' own lines are in engine.log there).
--mock STAGE: the script of STAGE with the tail in the offline engine of the kit (no guns, no AI: it shows Lua faults and the stage logic only)."""
import argparse, glob, json, os, sys
HERE = os.path.dirname(os.path.abspath(__file__)); KIT = os.path.join(HERE, '..', '..', 'missionkit')
MODES = ('win', 'help', 'loss', 'noeffect', 'ckpt', 'soak')
BOTS = ('kit:careful', 'kit:average', 'kit:careless')          # the mission's own bot, flights/bot_<name>.lua of the kit: three players made of orders
STYLES = ('careful', 'average', 'careless')  # three players, for a mission with its own tail (dunk_tail.lua): fair play like win
EARLY = {'ww2_okinawa': 'WW2OKIN'}          # the tree id is written into the JSON only when newmis has given the mission its place
KEYS = {'stand': 4000, 'threat': 9000, 'hunt': 9000, 'help_s': 780, 'stage_s': 900, 'base_s': 420, 'leg_m': 16000, 'cam_s': 30, 'select': True}


def bot(m, kit):
    p = os.path.join(kit, 'flights', 'bot_%s.lua' % m['id'].split('/')[-1])
    if not os.path.isfile(p): raise SystemExit('tail: %s has no bot of its own (%s)' % (m['id'], os.path.basename(p)))
    return p


def find(kit, mid):
    for p in sorted(glob.glob(os.path.join(kit, 'missions', '*.json'))):
        m = json.load(open(p, encoding='utf-8'))
        if m.get('format') == 'missionkit/1' and m.get('mk') and mid in (m.get('tree_id'), EARLY.get(m['mk']['log_id'])): return m
    raise SystemExit('tail: no mission with tree_id %s and an "mk" block in %s/missions' % (mid, kit))


def lua(v):
    if isinstance(v, bool): return 'true' if v else 'false'
    if isinstance(v, (int, float)): return repr(v)
    if isinstance(v, str): return '"%s"' % v.replace('\\', '\\\\').replace('"', '\\"')
    if isinstance(v, list): return '{ ' + ', '.join(lua(x) for x in v) + ' }' if v else '{}'
    return '{ ' + ', '.join('["%s"] = %s' % (k, lua(x)) for k, x in v.items() if x is not None) + ' }' if v else '{}'


def table(m, mode, ckpt, mark=False):
    f = m['mk'].get('flight') or {}; me = m.get('player_party', 'Japanese'); live = [u for u in m['units'] if not u.get('removed')]; ships = [u for u in live if u.get('cat', 'ship') == 'ship']
    own = [u['name'] for u in ships if u['side'] == me]; tr = [u['name'] for u in ships if u['side'] == me and u.get('type') in ('LandingShip', 'Cargo')]
    obj = {'%s/%s' % (o['level'], o['n']): o for o in m['objectives']}; caps = [b['name'] for b in m.get('bases', []) if b.get('capturable') and b['side'] != me]
    sup = [n for e in m.get('effects') or [] for n in (e.get('count_dead') or e.get('when_dead') or [])]; stages, listed = [], set()
    for s in m['stages']:
        listed |= set(s.get('objectives') or [])
    for i, s in enumerate(m['stages'], 1):
        t = ((f.get('stages') or {}).get(str(i)) or {}).get('targets')
        if t is None:
            os_ = [obj[r] for r in s.get('objectives') or [] if r in obj] + [o for r, o in obj.items() if r not in listed and o.get('stage') == i]
            t = [n for o in os_ if o['kind'] in ('destroy', 'capture') and o['level'] != 'hidden' for n in o.get('targets') or []]
        t = list(dict.fromkeys(t)); stages.append({'pace': s.get('pace', 'battle'), 'targets': t, 'sup': any(n in sup for n in t), 'range': (s.get('quiet') or {}).get('contact_range')})
    land = f.get('land') or {}; lb = land.get('bases') or [n for o in m['objectives'] if o['kind'] == 'capture' for n in o.get('targets') or []] or caps
    ls = land.get('stage') or next((i for i, s in enumerate(stages, 1) if any(n in lb for n in s['targets'])), 1)
    vic = f.get('victims') or [n for o in m['objectives'] if o['kind'] == 'protect' and o['level'] == 'primary' for n in o.get('targets') or []] or own
    t = {'id': m['mk']['log_id'], 'mode': mode, 'ckpt': ckpt, 'mark': mark or None, 'think': m['mk'].get('think') or (m['mk'].get('adapter') or {}).get('think', ''), 'own': own, 'foe': [u['name'] for u in ships if u['side'] != me],
         'transports': tr, 'victims': vic, 'suppress': sup, 'stages': stages, 'land': {'stage': ls, 'bases': lb}, 'leaders': {g['leader']: True for g in m['groups'] if g.get('leader') and g['side'] == me},
         'foeleaders': {g['leader']: True for g in m['groups'] if g.get('leader') and g['side'] != me and g['leader'] in {u['name'] for u in ships}},
         'set': dict(x.split('=', 1) for x in os.environ.get('OKT_SET', '').split(',') if x) or None,          # e.g. OKT_SET=YamPath=OKI_YamatoWest: a random choice of the mission held fixed, to fly one case again
         'gun': {u['name']: u['ranges']['gun'] for u in ships if u['side'] == me and (u.get('ranges') or {}).get('gun')}, 'border': [m['map']['border_x'] / 2, m['map'].get('border_y', m['map']['border_x']) / 2]}
    for k, d in KEYS.items(): t[k] = f.get(k, d)
    if f.get('search'): t['search'] = f['search']
    if not t['think']: raise SystemExit('tail: the JSON names no think function (mk.think)')
    return t


def text(m, mode, ckpt, kit, mark=False):
    if mode.startswith('kit:'):
        import tempfile; sys.path.insert(0, kit); import mk_compile
        with tempfile.TemporaryDirectory(prefix='mkhead_') as d:
            p = os.path.join(d, 'h.lua'); mk_compile.write_flight_head(m, p); head = open(p, encoding='latin-1').read()
        return '\n' + head + 'MKT.mode = "%s"\n' % mode[4:] + open(bot(m, kit) if mode in BOTS else os.path.join(kit, 'flights', 'mk_tail.lua'), encoding='latin-1').read()
    own = (m['mk'].get('flight') or {}).get('tail')                             # dunkirk: a mission's own part of the tail, behind the general one
    return '\nOKT = %s\n' % lua(table(m, mode, ckpt, mark)) + open(os.path.join(HERE, 'okin_tail.lua'), encoding='latin-1').read() + ('\n' + open(os.path.join(HERE, own), encoding='latin-1').read() if own else '')


def main():
    ap = argparse.ArgumentParser(); ap.add_argument('id'); ap.add_argument('mode'); ap.add_argument('--ckpt', type=int, default=1); ap.add_argument('--mark', action='store_true'); ap.add_argument('--speed'); ap.add_argument('--kit', default=KIT); ap.add_argument('--out')
    ap.add_argument('--mock'); ap.add_argument('--scenario', default='idle'); ap.add_argument('--tmax', type=int, default=4000)
    a = ap.parse_args(); kit = os.path.abspath(a.kit)
    if a.mode not in MODES + STYLES + BOTS + ('none', 'kit:win', 'kit:loss', 'kit:soak'): raise SystemExit('tail: MODE %s (%s, none, kit:win|loss|soak|careful|average|careless)' % (a.mode, ' '.join(MODES)))
    m = find(kit, a.id)
    if a.mode in STYLES and not (m['mk'].get('flight') or {}).get('tail'): raise SystemExit('tail: mode %s needs a mission with its own tail (mk.flight.tail)' % a.mode)
    t = '' if a.mode == 'none' else text(m, a.mode, a.ckpt, kit, a.mark)
    if a.out:
        os.makedirs(a.out, exist_ok=True); open(os.path.join(a.out, 'tail.lua'), 'w', encoding='latin-1', newline='\n').write(t)
        open(os.path.join(a.out, 'names.txt'), 'w', newline='\n').write("LUA='%s'\nLOGID='%s'\nNSTAGES=%d\nSCENE='%s'\nPARTY=%s\nKEYP='%s'\n" % (m['source']['lua'], m['mk']['log_id'], len(m['stages']), m['source']['scn'], m.get('player_party', 'Japanese'), m['mk'].get('key_prefix', '')))
    if a.mock:
        sys.path.insert(0, os.path.abspath(KIT)); import mk_mock              # this tree's: it reads the game's list of natives from src/ beside it
        s = open(mk_mock.script_of(m, a.mock), encoding='latin-1').read(); print(mk_mock.run(m, a.mock, a.scenario, 1, 1, a.tmax, s + '\n' + t))


if __name__ == '__main__': main()
