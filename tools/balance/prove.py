"""prove.py - writes docs/balance_flights.tsv, the flights balance_report.py accepts as the proof that the Japanese side can win a mission.
  python -B tools/balance/prove.py ID=VARIANT[,VARIANT] [..]
A flight counts for the scene and script it was flown with: WORK/var/VARIANT over the data layer over the game (as fly.py sends them); the digest of these two
goes into the row, so any later edit of either ends the proof. Variants of one mission must have the same digest. WON counts as won, LOST and TIMEOUT as not
won; a FAULT (the program stopped) has no verdict: it is listed, not counted. A flight with Lua errors is not accepted.
source/newmis rows (the generator's own mission) take the digest of tools/newmis when the flown script and scene are what it makes now (tools/newmis/one.py)."""
import csv, glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(os.path.dirname(HERE)); sys.path.insert(0, os.path.join(ROOT, 'tools', 'newmis'))
import balance_report as R, one, layer as L, missions as MS          # tools/newmis has a missions.py of its own
import importlib.util


def near(name):
    p = importlib.util.spec_from_file_location('balance_' + name, os.path.join(HERE, name + '.py')); m = importlib.util.module_from_spec(p); p.loader.exec_module(m); return m


fly, M = near('fly'), near('missions').M
SCENES = {'CHG06': 'chg/chg_6_forcez', 'CHG08': 'chg/chg_8_persicope', 'CHG09': 'chg/chg_9_coup', 'JM06': 'cotp-ijn/prcpijn/ijn_06_prelude_to_midway', 'IJN11': 'ijn/ijn_11_operation_to',
          'IJN37': 'cotp-ijn/shogo_two', 'ESMP07': 'ijn/esmp/07_surigao', 'ESMP08': 'ijn/esmp/08_engano', 'WW2TASS': 'newmis/ww2_tassafaronga', 'WW2DMST': 'newmis/ww2_denmark_strait', 'WW2RPLS': 'newmis/ww2_river_plate_spee'}
FIELDS = ['scene', 'mission', 'digest', 'flights', 'wins', 'faults', 'seconds', 'variants']; OUT = os.path.join(ROOT, 'docs', 'balance_flights.tsv')


def data(mid, var):
    roots = ['%s/var/%s' % (fly.WORK, var), fly.LAYER + '/quick_overlay', fly.GAME]; from pathlib import Path
    return [R.read(Path(fly.find(rel, roots)[0])) for rel in ('universe/scenes/missions/' + SCENES[mid] + '.scn', M[mid]['script'])]


def tally(lines):
    """(flights, wins, faults, seconds of the wins, refused) from the verdict lines of done.txt"""
    n = w = f = 0; secs, bad = [], []
    for l in lines:
        if re.search(r'lua_errors [1-9]', l) and ' FAULT ' not in l: bad.append(l); continue
        if ' FAULT ' in l: f += 1; continue
        n += 1; m = re.search(r' WON t=(\d+)', l)
        if m: w += 1; secs.append(int(m[1]))
    return n, w, f, secs, bad


def main(a):
    rows = {r['scene']: r for r in csv.DictReader(open(OUT, encoding='utf-8'), delimiter='\t')} if os.path.exists(OUT) else {}; rc = 0
    for arg in a:
        src = arg.startswith('source/'); mid, vs = arg.replace('source/', '').split('='); vs = vs.split(','); texts = [data(mid, v) for v in vs]; dg = {R.digest(*t) for t in texts}
        if len(dg) > 1: print('FAIL %s: the variants differ' % mid); rc = 1; continue
        lines = [open(p, encoding='utf-8').read().strip() for v in vs for p in sorted(glob.glob('%s/flights/%s/%s_r*/done.txt' % (fly.WORK, v, mid)))]
        n, w, f, secs, bad = tally(lines); key, digest = SCENES[mid], dg.pop()
        if bad: print('FAIL %s: Lua errors: %s' % (mid, bad[0][:160])); rc = 1; continue
        if src:                                    # the generator's row: only when it makes these very files now
            m = next(x for x in MS.MISSIONS if x['id'] == mid); now = one.gen(fly.LAYER + '/quick_overlay', m); made = [now[L.scn_rel(m)].decode('latin1'), now[L.lua_rel(m)].decode('latin1')]
            if R.digest(*made) != digest: print('FAIL %s: the generator makes other files now than were flown' % mid); rc = 1; continue
            key, digest = 'source/' + key, R.source_digest(m)
        rows[key] = dict(zip(FIELDS, [key, mid, digest, n, w, f, ' '.join(map(str, secs)), ' '.join(vs)])); print('%-40s won %d of %d, %d without a verdict' % (key, w, n, f))
    with open(OUT, 'w', encoding='utf-8', newline='') as o:
        c = csv.DictWriter(o, FIELDS, delimiter='\t', lineterminator='\n'); c.writeheader(); c.writerows(rows[k] for k in sorted(rows))
    return rc


if __name__ == '__main__': sys.exit(main(sys.argv[1:]) if len(sys.argv) > 1 else print(__doc__) or 2)
