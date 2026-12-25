"""jpguns_layer.py - layer "jpguns" of scale_release_stage (25.12): the main guns of Japanese heavy cruisers and of the 41 cm battleships do a little more
damage per shell than the US gun of the same class. STAGED only: no install.
Owner, 25.12: the US keeps slightly better heavy AA, "doi lai phao cua BBs / CAs Nhat thuong damage manh hon ti"; start at +5 to +10 % per shell.
What the data gave (mean of DamageMin / DamageMax; per hit through armour, 144 duels of tools/balance/duel.py):
  gun                      Japan   US                      per hit in duels (Japan / US)        here
  46 cm Type 94            405     375 16 in/50            292 / 182                            unchanged (+8 % already)
  36 cm 41st Year          340     290 14 in/45            344 / 238                            unchanged (+17 % already)
  41 cm 3rd Year           250     250 16 in/45            160 / 189                            270 (+8 %)
  20.3 cm No. 2            185     210 8 in/55             176 / 230                            220 (+5 %)
Why a hit does less than the table: the Type 91 shell has a 0.4 s fuze (US 0.033 s) and often leaves the far side before it bursts (damage_model.h kOverpen).
That is history (navalgazing.net Shells Part 3) and stays, like penetration, range, dispersion and rate of fire.
History of the shells (navweaps.com, read 25.12): 20.3 cm Type 91 AP 125.85 kg with 3.11 kg of burster, US 8 in AP Mark 19 118 kg with 1.7 kg: heavier and 1.8 x
the charge. 41 cm Type 91 1,020 kg / 14.89 kg, US 16 in AP Mark 5 1,016 kg / 15.2 kg: equal; that +8 % is the owner's balance wish, not history.
A new file only, SHOTS = {bullet id: (min, max)}: read after classtables/one_mode_bullets.lua and one_mode_shells.lua. Order in the stage: any, nothing else sets these.
  python -B jpguns_layer.py stage OUT OVERLAY .. GAME      python -B jpguns_layer.py check OUT OVERLAY .. GAME [--plant]
  BSP_STAGE_OUT=<dir> python -B jpguns_layer.py [--check] [--plant]
Checks: G1 the file is exactly this table's; G2 with every table read as the game reads it, Japan's mean is 3 to 20 % over the US gun of the class (all four
classes); G3 no other table sets these after it; G4 the shell belongs to a Japanese gun. G5 files.tsv. A plant for each."""
import csv, os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__)); STAGE = os.environ.get('BSP_STAGE_OUT') or HERE; GAME = os.environ.get('BSP_GAME') or r'C:\BSP\BSP_Source\out\game'
LAYER, REL, TSV = 'jpguns', 'scripts/datatables/autoload/zz_zjpguns.lua', 'jpguns_changes.tsv'; TABLES = 'scripts/datatables/classtables/'
SHOTS = {28: (210, 230), 165: (210, 230), 1348: (115, 128), 1374: (115, 128),        # 20.3 cm: APHE, HE (US HE 110-121)
         101: (260, 280), 1242: (260, 280), 1368: (143, 154), 1371: (143, 154)}      # 41 cm, 41 cm in 35 degree turrets (Kaga, Amagi): APHE, HE (US HE 132-143)
CLASSES = [('46 cm', 23, 100), ('36 cm', 25, 1201), ('41 cm', 101, 1240), ('41 cm, 35 deg', 1242, 1240), ('41 cm HE', 1368, 1369), ('20.3 cm', 28, 9), ('20.3 cm HE', 1348, 1309)]


def rd(p): return open(p, 'rb').read().decode('latin-1')
def find(rel, dirs):
    for r in dirs:
        p = r
        for part in rel.split('/'):
            hit = [x for x in (os.listdir(p) if os.path.isdir(p) else []) if x.lower() == part.lower()]
            if not hit: break
            p = os.path.join(p, hit[0])
        else: return p
    raise SystemExit('jpguns_layer: no file %s' % rel)


def text():
    return ('-- written by tools/scale_release_stage/jpguns_layer.py: Japanese 20.3 cm and 41 cm shells a little stronger than the US gun of the class (owner 25.12)\n'
            'local function B(id, k, v) local T = Bullets or ArcadeTable if T and T[id] then T[id][k] = v end end\n'
            + ''.join('B(%d, "DamageMin", %d) B(%d, "DamageMax", %d)\n' % (i, a, i, b) for i, (a, b) in sorted(SHOTS.items())))


def damages(dirs, ours):
    """{id: {Damage..: value, 'nation': ..}} after all tables: the class table, one_mode_bullets (S), one_mode_shells (whole T[id] blocks), our file (B)"""
    out = {}
    def blocks(t, head):
        for m in re.finditer(r'(?ms)^%s\[(\d+)\]\s*=[^\n]*\n?\{?(.*?)^\}' % head, t):
            for k, v in re.findall(r'(?m)^\t\["(Damage(?:Min|Max))"\]\s*=\s*([\d.]+)', m[2]): out.setdefault(int(m[1]), {})[k] = float(v)
    blocks(rd(find(TABLES + 'arcade/bulletclasses.lua', dirs)), 'ArcadeTable')
    b, s = rd(find(TABLES + 'one_mode_bullets.lua', dirs)), rd(find(TABLES + 'one_mode_shells.lua', dirs)); blocks(b, 'T')
    for i, k, v in re.findall(r'(?m)^S\((\d+), "(Damage(?:Min|Max))", ([\d.]+)\)', b): out.setdefault(int(i), {})[k] = float(v)
    blocks(s, 'T')
    for i, k, v in re.findall(r'B\((\d+), "(Damage(?:Min|Max))", ([\d.]+)\)', ours): out.setdefault(int(i), {})[k] = float(v)
    for t in (b, s):
        for m in re.finditer(r'(?ms)^(?:M\((\d+), \{|T\[(\d+)\] = .*?\["Shell"\])(.*?)^\t?\}', t):
            n = re.search(r'\["Nation"\]\s*=\s*"(\w+)"', m[3]); i = int(m[1] or m[2])
            if n: out.setdefault(i, {})['nation'] = n[1]
    return out


def check(ours, dirs, later=None):
    bad = [] if ours == text() else ['G1 %s is not the table of this layer' % REL]; d = damages(dirs, ours); mean = lambda i: (d[i]['DamageMin'] + d[i]['DamageMax']) / 2
    for name, j, u in CLASSES:
        q = mean(j) / mean(u)
        if not 1.03 <= q <= 1.20: bad.append('G2 %s: Japan %.0f, US %.0f: %+.0f %%, wanted +3 to +20' % (name, mean(j), mean(u), 100 * q - 100))
    files = {}
    for r in dirs:                                       # the first overlay wins, as in find
        a = os.path.join(r, 'scripts', 'datatables', 'autoload')
        for f in os.listdir(a) if os.path.isdir(a) else ():
            if f.lower().endswith('.lua') and f.lower() != os.path.basename(REL): files.setdefault(f.lower(), os.path.join(a, f))
    for f, t in [(f, rd(p)) for f, p in files.items() if os.path.getsize(p) < 1 << 20] + list(later or ()):
        for i in SHOTS:
            if re.search(r'(?m)^[^\n-]*(?:\(|\[)%d(?:\]\[|, )"Damage(?:Min|Max)"' % i, t): bad.append('G3 %s sets the damage of shell %d too' % (f, i))
    return bad + ['G4 shell %d is of nation %s' % (i, d[i].get('nation')) for i in SHOTS if i in re_ids(ours) and d[i].get('nation') != 'JP']


def re_ids(ours): return {int(i) for i in re.findall(r'B\((\d+),', ours)}
def plants(dirs):
    t = text()
    yield 'not_ours', check(t + 'B(9, "DamageMax", 500)\n', dirs), 'G1'
    yield 'too_much', check(t.replace('B(28, "DamageMax", 230)', 'B(28, "DamageMax", 310)'), dirs), 'G2 20.3 cm:'
    yield 'gone', check(t.replace('B(1242, "DamageMin", 260)', '').replace('B(1242, "DamageMax", 280)', ''), dirs), 'G2 41 cm, 35'
    yield 'set_later', check(t, dirs, [('zz_zzz.lua', 'B(28, "DamageMin", 100)\n')]), 'G3 zz_zzz'
    SHOTS[9] = (210, 230)
    try: yield 'us_shell', check(text(), dirs), 'G4 shell 9'
    finally: del SHOTS[9]


def report(bad, dirs, plant):
    for b in bad: print('jpguns_layer:', b)
    miss = 0
    if plant:
        for name, got, want in plants(dirs): hit = [g for g in got if g.startswith(want)]; miss += not hit; print('plant jpguns %s: %s' % (name, 'caught: ' + hit[0] if hit else 'NOT CAUGHT'))
    print('jpguns layer: %s (%d shells)' % ('FAIL' if bad or miss else 'PASS', len(SHOTS))); return int(bool(bad or miss))


def main(a):
    plant = '--plant' in a; only = '--check' in a; a = [x for x in a if x not in ('--plant', '--check')]
    if a and a[0] in ('stage', 'check'): out, dirs = a[1], a[2:]
    elif a: raise SystemExit(__doc__)
    else: out, dirs = os.path.join(STAGE, 'overlay'), [os.path.join(STAGE, 'overlay'), GAME]
    p = os.path.join(out, REL); fail = []
    if not a:
        tsv = os.path.join(STAGE, 'files.tsv')
        if not os.path.exists(tsv): raise SystemExit('jpguns_layer: no %s (run it on a built stage)' % tsv)
        rows = list(csv.DictReader(open(tsv, encoding='utf-8', newline=''), delimiter='\t')); cols = list(rows[0]); mine = [r for r in rows if r[cols[0]].replace('\\', '/').lower() == REL]
    if not (only or a and a[0] == 'check'):
        os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'wb').write(text().encode('latin-1')); print('written', REL)
        if not a and not mine:
            mine = [dict({c: 'False' for c in cols}, **{cols[0]: REL, cols[1]: LAYER})]   # False: a new file, nothing of the game under it
            with open(tsv, 'w', encoding='utf-8', newline='') as f: w = csv.DictWriter(f, cols, delimiter='\t', lineterminator='\n'); w.writeheader(); w.writerows(rows + mine)
    if not a and [r[cols[1]] for r in mine] != [LAYER]: fail.append('G5 files.tsv: %s has the rows %s' % (REL, [r[cols[1]] for r in mine]))
    if not os.path.exists(p): fail.append('G1 no %s' % REL); return report(fail, dirs, False)
    return report(fail + check(rd(p), dirs), dirs, plant)


def apply():                                                       # build_release.py: the step on the stage BSP_STAGE_OUT
    if main([]): sys.exit('jpguns_layer: check failed')
def run_checks(plant): return main(['--check'] + (['--plant'] if plant else []))


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
