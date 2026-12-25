"""test_newmis.py - a mission of the newmis layer (River Plate) through the whole kit: new -> edit -> validate -> compile -> C1-C7 -> mock.

  python -B tests/test_newmis.py [STAGE] [WORKDIR]        STAGE = data stage with layer newmis (default D:/BSP_work/b2011/data_B2011)
The edit is the example of README.md: HMS Cumberland (a copy of Exeter's entity) joins from the south as a wave of stage 2, with a text in 5
languages; Graf Spee's script, objectives, win and loss stay as they are. Nothing is written into missions/.
"""
import json, os, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__)); KIT = os.path.dirname(HERE)
sys.path.insert(0, KIT)
STAGE = os.path.abspath(sys.argv[1] if len(sys.argv) > 1 else 'D:/BSP_work/b2011/data_B2011')
WORK = os.path.abspath(sys.argv[2] if len(sys.argv) > 2 else 'D:/BSP_work/missionkit/rplate')
fails = []


def mk(*a, want=0, has=None, name=''):
    r = subprocess.run([sys.executable, '-B', os.path.join(KIT, 'mk.py'), '--from', STAGE] + list(a), capture_output=True, text=True, encoding='utf-8', errors='replace', cwd=KIT)
    t = r.stdout + r.stderr
    ok = (r.returncode == 0) == (want == 0) and (has is None or has in t)
    print('%-34s %s' % (name or a[0], 'PASS' if ok else 'FAIL rc %d\n%s' % (r.returncode, t[-1800:])))
    if ok and has: print('    ' + next(l.strip() for l in t.splitlines() if has in l)[:200])
    if not ok: fails.append(name or a[0])
    return t


def edit(m):
    ex = next(u for u in m['units'] if u['name'] == 'Exeter')
    m['units'].append(dict(ex, name='Cumberland', copy_of='Exeter', x=6000, z=-20000, hdg=330, hidden=True, group='Cumberland'))
    m['groups'].append({'id': 'Cumberland', 'side': 'Allied', 'role': 'reinforcement', 'leader': 'Cumberland', 'units': ['Cumberland'], 'stage': 2, 'spawn': 'wave',
                        'path': 'MK_CumberlandPath', 'mode': 'simple', 'lua_table': None, 'formation': True})
    m['paths'].append({'name': 'MK_CumberlandPath', 'new': True, 'points': [[6000, -20000], [2000, -12000], [-6000, 0]]})
    m['stages'][0].update(title='mk_ww2rplt_s1', end={'t': 240})
    m['stages'].append({'n': 2, 'title': 'mk_ww2rplt_s2', 'start': {'after': 1}, 'objectives': [], 'orders': [],
                        'waves': [{'group': 'Cumberland', 'side': 'Allied', 'at': {'t': 60}, 'how': 'GenerateObject', 'text': 'mk_ww2rplt_w1'}]})
    T = lambda en, ja, zh, th, vi: {'en': en, 'ja': ja, 'zh-TW': zh, 'th': th, 'vi': vi}
    m['strings'] = {'mk_ww2rplt_s1': T('The cruisers close in', '巡洋艦隊の接近', '巡洋艦逼近', 'เรือ|ลาดตระเวน|เข้า|ใกล้', 'Các tuần dương hạm áp sát'),
                    'mk_ww2rplt_s2': T('Reinforcement from the south', '南からの増援', '南方增援', 'กำลัง|เสริม|จาก|ทาง|ใต้', 'Tăng viện từ phía nam'),
                    'mk_ww2rplt_w1': T('HMS Cumberland joins from the south.', '重巡カンバーランドが南から合流する。', '坎伯蘭號重巡洋艦自南方加入。', 'เรือ|คัมเบอร์แลนด์|เข้า|ร่วม|จาก|ทาง|ใต้', 'Tàu HMS Cumberland từ phía nam đến nhập trận.')}
    for r in m['unit_select']['rows']:
        if r['class'] == ex['class']: r['count'] += 1
    m['mk']['mock'] = {'skip': ['loss_fleet'], 'want': {'win': 'won', 'loss': 'lost'}}
    return m


def main():
    import mk_extract
    os.makedirs(WORK, exist_ok=True)
    js = os.path.join(WORK, 'ww2_river_plate.json'); out = os.path.join(WORK, 'stage')
    for f in (js,):
        if os.path.exists(f): os.remove(f)
    mk('new', 'newmis/ww2_river_plate', 'ww2_river_plate', '--out', js, has='adapter', name='new (adapter)')
    if fails: return 1
    m = json.load(open(js, encoding='utf-8'))
    save = lambda m, p: open(p, 'w', encoding='utf-8', newline='\n').write(mk_extract.to_text(m).rstrip('\n') + '\n')
    save(m, js); mk('compile', js, '--src', STAGE, '--out', out, name='compile, nothing changed')
    save(edit(m), js)
    mk('validate', js, name='validate')
    mk('compile', js, '--src', STAGE, '--out', out, has='C3 PASS', name='compile + C1-C7')
    mk('mock', js, '--stage', out, '--scenario', 'win,loss,idle', '--difficulty', '1', '--tmax', '1500', '--log', os.path.join(WORK, 'mock'), name='mock win, loss, idle')
    mk('view', js, '--out', os.path.join(WORK, 'view.html'), '--png', name='view')
    bad = json.loads(json.dumps(m)); g = next(g for g in bad['groups'] if g['id'] == 'Cumberland'); g['units'] = ['Achilles']; g['leader'] = 'Achilles'
    p = os.path.join(WORK, 'planted.json'); save(bad, p)
    mk('compile', p, '--src', STAGE, '--out', os.path.join(WORK, 'planted'), want=1, has='looks up Achilles itself', name='plant: wave of a unit the script uses')
    print('test_newmis: %s' % ('PASS' if not fails else 'FAIL ' + ', '.join(fails)))
    return bool(fails)


if __name__ == '__main__': sys.exit(main())
