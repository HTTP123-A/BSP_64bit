"""mk_new.py - starts the redesign of a mission: a description to edit, from the mission as it is.

  python -B mk.py [--from STAGE] new <scene-id> <name> [--data-only | --own-script]
Writes missions/<name>.json. Three ways, by how much of the mission script changes:
  (default)      adapter: the mission's script stays as it is; stages, waves, orders and texts of the JSON run beside it. For a mission that has its
                 own small script (tools/newmis: River Plate) or a stock one whose objectives are fine
  --data-only    positions, headings, paths, fleet only; no stages
  --own-script   lua/<name>.lua = copy of the script to rewrite (objectives, win and loss through the stage runtime), as Fiji does
"""
import argparse, json, os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
if HERE not in sys.path: sys.path.insert(0, HERE)


def ready_of(lua, think):
    """the script's own sign that its set-up is done"""
    if re.search(r'\b(?:this|Mission)\.Started\s*=\s*true', lua): return 'Mission.Started'
    if re.search(r'\bMission\.MissionPhase\s*=\s*1\b', lua): return 'Mission.MissionPhase and Mission.MissionPhase >= 1'
    return 'true'


def make(js, name, lua, mode):
    m = {k: v for k, v in js.items() if k not in ('extract', 'format', 'id')}
    m = dict(format='missionkit/1', id=js['id'], **m)
    think = re.findall(r'SetThink\s*\(\s*this\s*,\s*"(\w+)"', lua)
    if not think: raise SystemExit('mk_new: no SetThink(this, "...") in %s: write mk.think by hand' % js['source']['lua'])
    mk = {'script': 'lua/%s.lua' % name if mode == 'own' else None, 'runtime': None if mode == 'data' else 'runtime/mk_stages.lua',
          'key_prefix': 'mk_%s_' % re.sub(r'\W', '', (js.get('tree_id') or name).lower()), 'log_id': name, 'think': think[0], 'tick': think[0], 'hooks': {}}
    if mode == 'adapter': mk['adapter'] = {'think': think[0], 'ready': ready_of(lua, think[0])}
    m['mk'] = mk
    m['stages'] = [{'n': 1, 'title': None, 'start': {'t': 0}, 'objectives': [r for s in js.get('stages', []) for r in s.get('objectives', [])], 'orders': [], 'waves': []}] if mode != 'data' else []
    m['strings'] = {}
    m['release'] = False
    return m


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('scene'); ap.add_argument('name'); ap.add_argument('--data-only', action='store_true'); ap.add_argument('--own-script', action='store_true')
    ap.add_argument('--out', help='another file than missions/<name>.json')
    a = ap.parse_args(argv)
    import mk_extract, mklib as M
    out = a.out or os.path.join(HERE, 'missions', a.name + '.json')
    if os.path.exists(out): raise SystemExit('%s exists' % out)
    js = mk_extract.extract(a.scene, M.Classes(), False)
    p = M.game_path(js['source']['lua'])
    lua = open(p, encoding='latin-1').read().replace('\r', '')
    mode = 'data' if a.data_only else 'own' if a.own_script else 'adapter'
    m = make(js, a.name, lua, mode)
    open(out, 'w', encoding='utf-8', newline='\n').write(mk_extract.to_text(m).rstrip('\n') + '\n')
    if mode == 'own':
        w = os.path.join(HERE, 'lua', a.name + '.lua')
        if not os.path.exists(w): open(w, 'w', encoding='latin-1', newline='\n').write(lua)
        print('script to rewrite: %s (call MK_Start, MK_Tick, MK_End, MK_BuildObjectives; then mk.py script pack)' % w)
    print('%s: %s, %d units, %d groups, %d objectives; think %s%s' % (out, mode, len(m['units']), len(m['groups']), len(m['objectives']), m['mk']['think'],
                                                                     ', ready when ' + m['mk']['adapter']['ready'] if mode == 'adapter' else ''))
    return 0


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
