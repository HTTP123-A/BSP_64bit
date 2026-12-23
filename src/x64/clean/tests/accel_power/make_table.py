# make_table.py - J3 (owner 21/12 18:44): the per-class table of displacement, shaft power and top speed behind [realism] accel_power
# (own/ships/accel_power.h). Source rows: MOD realism_stage ships.tsv (222 ship classes, history from realism/ship_hist.tsv) plus the
# submerged numbers of the submarines below (SUBMERGED). Writes
#   tests/accel_power/ships_power.tsv          the table (one row per Class.ID, source column)
#   own/ships/accel_power_table.h               the same numbers for the C++ (generated: never edit by hand)
#   <realism_stage>/ships_power.tsv             a copy beside ships.tsv (MOD staging, not in git), if that folder exists
# Run: python -B src/x64/clean/tests/accel_power/make_table.py [--check]   (--check: the header must equal what the tsv gives; run.py uses it)
import csv, os, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE))
STAGE = r'C:/BSP/Battlestation Pacifics/MOD/agents/sub/wave_2012/realism_stage'
TSV = os.path.join(HERE, 'ships_power.tsv')
HEADER = os.path.join(C, 'own', 'ships', 'accel_power_table.h')
# proxy:X rows (paper ships, realism.py): the hull of X at the game's speed; when the game's speed did not parse, X's own speed (realism.py ref_kn)
REF_KN = {'Malta': 33, 'Essex': 33, 'Yorktown': 32.5, 'Midway': 33, 'Yamato': 27, 'Nagato': 25, 'Iowa': 33, 'Colorado': 21,
          'H39': 30, 'Agano': 35, 'Mogami': 35, 'PrinzEugen': 32.5, 'Alaska': 33, 'Algerie': 31, 'Zara': 32}
# submerged: tonnes, shaft hp of the electric motors (nuclear: the plant), knots. Wikipedia / navypedia / uboat.net figures, +-10 %
SUBMERGED = {
    'Gato': (2424, 2740, 8.75, 'Gato class: 2,424 t submerged, 4 x GE motors 2,740 shp, 8.75 kn'),
    'Cachalot': (1650, 1600, 8.0, 'Cachalot class: 1,650 t submerged, motors 1,600 shp, 8 kn'),
    'I400': (6560, 2400, 6.5, 'I-400 class: 6,560 t submerged, motors 2,400 shp, 6.5 kn'),
    'TypeB': (3654, 2000, 8.0, 'Type B1 (I-15): 3,654 t submerged, motors 2,000 shp, 8 kn'),
    'TypeVII': (871, 750, 7.6, 'Type VIIC: 871 t submerged, 2 x AEG motors 750 shp, 7.6 kn'),
    'TypeXXI': (1819, 4400, 17.2, 'Type XXI: 1,819 t submerged, 2 x SSW GU365 4,400 PS, 17.2 kn'),
    'Typhoon': (48000, 100000, 27.0, 'Project 941: 48,000 t submerged, 2 x OK-650 plants 100,000 shp, 27 kn'),
    'Akula': (12770, 43000, 35.0, 'Project 971: 12,770 t submerged, OK-650B plant 43,000 shp, 35 kn (ship_hist)'),
    'Kilo': (3950, 5900, 17.0, 'Project 877: 3,950 t submerged, main motor 5,900 shp, 17 kn'),
    'KoHyoteki': (46, 600, 19.0, 'Ko-hyoteki Type A: 46 t, one 600 hp motor, 19 kn submerged (ship_hist)'),
    'Kaiten': (8.3, 550, 30.0, 'Kaiten Type 1: 8.3 t, Type 93 torpedo engine 550 hp, 30 kn'),
}
COLS = ['id', 'name', 'key', 'kind', 'quality', 'tonnes', 'shp', 'kn', 'L_m', 'sub_tonnes', 'sub_shp', 'sub_kn', 'source']


def num(s):
    try: return float(s)
    except (TypeError, ValueError): return None


def from_stage():
    rows = []
    for r in csv.DictReader(open(os.path.join(STAGE, 'ships.tsv'), encoding='utf-8'), delimiter='\t'):
        q = r['quality']
        kn = num(r['hist_kn'])
        if kn is None:                                                     # proxy: the game's speed (realism.py dynamics), or X's own
            kn = num(r['game_kn']) or REF_KN[q.split(':')[1]]
        sub = SUBMERGED.get(r['key']) if r['kind'] == 'SS' else None
        src = 'ship_hist.tsv %s (Wikipedia / navypedia / NavWeaps, +-5 %%)' % q if q == 'hist' else \
              'ship_hist.tsv %s (estimate)' % q if q == 'est' else 'ship_hist.tsv %s: hull of %s, power by admiralty law at the game speed' % (q, q.split(':')[1])
        shp = float(r['shp'])
        if sub: src += '; submerged: ' + sub[3]
        if sub and sub[2] > kn:                                            # surfaced slower than submerged (XXI, Kilo, Akula, Typhoon): the surfaced speed is
            shp = min(shp, round(sub[1] * (kn / sub[2]) ** 3 * 2.0))        # wave-limited, not power-limited: the power for it by admiralty law x 2
            src += '; surfaced shp = submerged plant x (kn / sub_kn)^3 x 2 (wave-limited hull, not the plant)'
        rows.append(dict(id=int(r['id']), name=r['comment'], key=r['key'], kind=r['kind'], quality=q, tonnes=float(r['disp_t']),
                         shp=shp, kn=kn, L_m=float(r['L_hist']), sub_tonnes=sub[0] if sub else 0, sub_shp=sub[1] if sub else 0,
                         sub_kn=sub[2] if sub else 0, source=src))
    rows.sort(key=lambda d: d['id'])
    return rows


def read_tsv(path=TSV):
    out = []
    for r in csv.DictReader(open(path, encoding='utf-8'), delimiter='\t'):
        out.append(dict(r, id=int(r['id']), **{k: float(r[k]) for k in ('tonnes', 'shp', 'kn', 'L_m', 'sub_tonnes', 'sub_shp', 'sub_kn')}))
    return out


def g(x): return ('%.6g' % x) + ('.0f' if '.' not in '%.6g' % x and 'e' not in '%.6g' % x else 'f')


def header(rows):
    hull = {'PT': 'kPlaning', 'SS': 'kSubmarine'}
    lines = ['// accel_power_table.h - GENERATED by tests/accel_power/make_table.py from tests/accel_power/ships_power.tsv: do not edit.',
             '// One row per Class.ID (VehicleClass +70h): full-load tonnes, shaft hp, top knots (history), waterline length m, hull,',
             '// submerged tonnes / shaft hp / knots (submarines, else 0). Source of every row: the tsv.',
             '#pragma once', '#include "accel_power.h"', '', 'namespace accel_power {',
             'inline constexpr ClassPower kClassPower[] = {']
    for r in rows:
        lines.append('    {%d, %s, %s, %s, %s, %s, %s, %s, %s},   // %s' % (r['id'], g(r['tonnes']), g(r['shp']), g(r['kn']), g(r['L_m']),
                     hull.get(r['kind'], 'kDisplacement'), g(r['sub_tonnes']), g(r['sub_shp']), g(r['sub_kn']), r['name']))
    lines += ['};', '}  // namespace accel_power', '']
    return '\n'.join(lines)


def write_tsv(rows, path):
    with open(path, 'w', encoding='utf-8', newline='') as f:
        f.write('\t'.join(COLS) + '\n')
        for r in rows:
            f.write('\t'.join(str(r[c]) if not isinstance(r[c], float) else ('%g' % r[c]) for c in COLS) + '\n')


def main():
    if '--check' in sys.argv:
        want = header(read_tsv())
        have = open(HEADER, encoding='utf-8').read() if os.path.exists(HEADER) else ''
        if want != have: print('FAIL accel_power_table.h is not what ships_power.tsv gives: run make_table.py'); return 1
        print('accel_power_table.h matches ships_power.tsv (%d classes)' % len(read_tsv())); return 0
    rows = from_stage()
    write_tsv(rows, TSV)
    rows = read_tsv()                                                      # the header from the tsv as written (one path for --check too)
    open(HEADER, 'w', encoding='utf-8', newline='\n').write(header(rows))
    if os.path.isdir(STAGE): write_tsv(rows, os.path.join(STAGE, 'ships_power.tsv'))
    print('%d classes -> %s, %s' % (len(rows), TSV, HEADER)); return 0


if __name__ == '__main__':
    sys.exit(main())
