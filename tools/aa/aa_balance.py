# aa_balance.py - balance of anti-aircraft fire ([aa] of bsp_ultra.ini, own/weapons/aa/aa_rules.h): ranges of the tables against the realism
# audit, and rounds per plane downed from a flight's "aa:" lines (log_s=30) against the war. No game, no install.
#
#   python -B tools/aa/aa_balance.py ranges [--tables DIR] [--audit aa.tsv]
#       range of each AA bullet in the arcade tables (V0 x FlyTime, engine metres) against engine_m of the realism audit (aa.tsv: 1 km shown =
#       500 m, ranges of the war): too long / too short by more than 20 %.
#   python -B tools/aa/aa_balance.py log FILE [--hp 150] [--game 0.05]
#       the last "aa:" line of a log: per band rounds fired, hits on planes, hits per 1000 rounds, rounds per plane downed (hp / damage of a hit
#       of the band), against the war x --game (battles are minutes, not hours: 0.05 = twenty times as deadly as 1944-45), and the damage_<band>
#       that would bring each band there. The order of the bands is what must hold: heavy (VT) deadliest per round, then 40 mm, 20 mm, .50.
#   python -B tools/aa/aa_balance.py --selftest      a made-up log; plant: the hits of two bands swapped must change the advice
import argparse, math, os, re, sys

# rounds fired per plane downed, US Navy 1944-45 (OPNAV / Bureau of Ordnance AA summaries, rounded): 5"/38 with VT fuze ~ 1,000 (common
# fuze ~2,500), 40 mm Bofors ~ 2,400, 20 mm Oerlikon ~ 5,000; .50 is a guess beyond 20 mm. CIWS: modern, treated as 20 mm.
WAR_ROUNDS_PER_KILL = {'heavy': 1000, 'medium': 2400, 'light': 5000, 'mg': 8000, 'ciws': 5000}
# mean damage of one hit per band (arcade bulletclasses.lua 22/12: 20 mm 25-30, 25 mm 30-35, 40 mm 40-45, .50 20-25, CIWS 55-65; 5"/38 burst 35)
HIT_DAMAGE = {'mg': 22.5, 'light': 29.0, 'medium': 42.5, 'heavy': 35.0, 'ciws': 60.0}
AA_IDS = [14, 39, 40, 41, 42, 43, 44, 45, 46, 49, 107, 108, 114, 174, 175, 196, 201]
BANDS = ['mg', 'light', 'medium', 'heavy', 'ciws']

def read_tables(path):
    text = open(path, encoding='utf-8', errors='replace').read()
    out = {}
    for m in re.finditer(r'^\w+Table\[(\d+)\]\s*=.*?\n\{(.*?)\n\}', text, re.S | re.M):
        body = m.group(2)
        def num(key):
            k = re.search(r'\["%s"\]\s*=\s*([-0-9.]+)' % key, body)
            return float(k.group(1)) if k else None
        name = re.search(r'\["Name"\]\s*=\s*"([^"]*)"', body)
        out[int(m.group(1))] = {'name': name.group(1) if name else '?', 'v0': num('V0'), 'fly': num('FlyTime')}
    return out

def ranges(tables_dir, audit):
    tables = read_tables(os.path.join(tables_dir, 'classtables', 'arcade', 'bulletclasses.lua'))
    want = {}
    for line in open(audit, encoding='utf-8'):
        f = line.rstrip('\n').split('\t')
        if f and f[0].isdigit(): want[int(f[0])] = (f[1], float(f[6]))
    bad = 0
    print('%4s  %-34s %8s %8s %6s' % ('id', 'bullet', 'game m', 'war m', 'ratio'))
    for i in AA_IDS:
        t = tables.get(i)
        if not t or not t['v0'] or not t['fly']: print('%4d  %-34s %8s' % (i, t['name'] if t else '-', 'no V0/FlyTime')); continue
        game = t['v0'] * t['fly']
        if i not in want: print('%4d  %-34s %8.0f %8s' % (i, t['name'][:34], game, '-')); continue
        ratio = game / want[i][1]
        flag = '' if 0.8 <= ratio <= 1.25 else ('  LONG' if ratio > 1 else '  SHORT')
        bad += flag != ''
        print('%4d  %-34s %8.0f %8.0f %6.2f%s' % (i, t['name'][:34], game, want[i][1], ratio, flag))
    print('%d of %d AA bullets outside 0.8-1.25 of the war (fix in the tables or the realism overlay zz_realism_weapons.lua)' % (bad, len(AA_IDS)))
    return bad

def parse_log(lines):
    last = None
    for line in lines:
        if 'aa: t ' in line: last = line
    if last is None: return None
    out = {}
    for m in re.finditer(r'\| (\w+) fired (\d+) drawn (\d+) planehits (\d+) bursts (\d+) puffs (\d+)', last):
        out[m.group(1)] = {k: int(v) for k, v in zip(('fired', 'drawn', 'planehits', 'bursts', 'puffs'), m.groups()[1:])}
    return out

def advise(bands, hp, game):
    rows = {}
    for b in BANDS:
        d = bands.get(b)
        if not d: continue
        fired = d['bursts'] if b == 'heavy' else d['fired']
        hits = d['planehits']
        hits_needed = math.ceil(hp / HIT_DAMAGE[b])
        rpk = fired / hits * hits_needed if hits else float('inf')
        target = WAR_ROUNDS_PER_KILL[b] * game
        factor = rpk / target if hits else None                       # damage_<band> = factor brings rounds per kill to the target (hits fixed)
        rows[b] = {'fired': fired, 'hits': hits, 'per1000': 1000.0 * hits / fired if fired else 0.0, 'rpk': rpk, 'target': target, 'factor': factor,
                   'drawn': d['drawn'] / fired if fired else 0.0, 'puffs': d['puffs'] / d['bursts'] if d['bursts'] else 0.0}
    return rows

def show(rows):
    print('%-7s %9s %7s %8s %12s %10s %9s %7s' % ('band', 'rounds', 'hits', 'hits/1k', 'rounds/kill', 'target', 'damage_x', 'drawn'))
    for b, r in rows.items():
        f = '%.2f' % max(0.25, min(4.0, r['factor'])) if r['factor'] else '-'
        print('%-7s %9d %7d %8.2f %12.0f %10.0f %9s %6.0f%%' % (b, r['fired'], r['hits'], r['per1000'], r['rpk'], r['target'], f,
                                                             100 * (r['puffs'] if b == 'heavy' else r['drawn'])))

def selftest():
    log = ['x', 'aa: t 600 | mg fired 20000 drawn 4000 planehits 300 bursts 0 puffs 0 | light fired 30000 drawn 7500 planehits 600 bursts 0 puffs 0'
           ' | medium fired 8000 drawn 2700 planehits 200 bursts 0 puffs 0 | heavy fired 0 drawn 0 planehits 10 bursts 900 puffs 400 | ciws fired 0 drawn 0 planehits 0 bursts 0 puffs 0']
    rows = advise(parse_log(log), 150, 0.05)
    ok = abs(rows['light']['rpk'] - 30000 / 600 * 6) < 1e-6 and abs(rows['mg']['factor'] - 20000 / 300 * 7 / 400) < 1e-9 and abs(rows['heavy']['puffs'] - 400 / 900) < 1e-9
    swapped = [log[1].replace('planehits 300', 'planehits X').replace('planehits 200', 'planehits 300').replace('planehits X', 'planehits 200')]
    planted = advise(parse_log(swapped), 150, 0.05)
    caught = planted['mg']['factor'] != rows['mg']['factor'] and planted['medium']['factor'] != rows['medium']['factor']
    show(rows)
    print('aa_balance selftest: %s, plant (hits of mg and medium swapped) %s' % ('right' if ok else 'WRONG', 'caught' if caught else 'NOT caught'))
    return 0 if ok and caught else 1

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('what', nargs='?', choices=['ranges', 'log'])
    ap.add_argument('file', nargs='?')
    ap.add_argument('--tables', default='C:/BSP/BSP_Source/assets/tables')
    ap.add_argument('--audit', default='C:/BSP/Battlestation Pacifics/MOD/agents/sub/wave_2012/realism_stage/aa.tsv')
    ap.add_argument('--hp', type=float, default=150.0)
    ap.add_argument('--game', type=float, default=0.05)
    ap.add_argument('--selftest', action='store_true')
    a = ap.parse_args()
    if a.selftest: return selftest()
    if a.what == 'ranges': ranges(a.tables, a.audit); return 0
    if a.what == 'log' and a.file:
        bands = parse_log(open(a.file, encoding='utf-8', errors='replace'))
        if not bands: print('no "aa:" line (set [aa] log_s=30)'); return 1
        show(advise(bands, a.hp, a.game)); return 0
    ap.print_help(); return 2

if __name__ == '__main__':
    sys.exit(main())
