"""globals_list.py - the names a mission script finds when it begins, taken from real flights (25.12, task scriptnil); read by ../mission_faults.py (F11).
  python -B globals_list.py GAME_DATA MISSION_SCRIPT=LOG ..  [--check]     writes globals.tsv next to this file (--check: only compares, exit 1 when it differs)
To make it again (when the global scripts, the data tables or the program's Lua functions change; F11 finds a name nobody can explain):
  1. put probe.lua IN FRONT of the script of two missions of different campaigns in the save folder of a hidden flight (30 s of play are enough; no
     other change), for example usn/usn_8_cape.lua and ijn/ijn_16_aleutians.lua, and keep guest64.log of each
  2. python -B globals_list.py <the overlay flown> usn/usn_8_cape.lua=A.log ijn/ijn_16_aleutians.lua=B.log
A name is taken when it is there before the script (all flights must agree) or, later, in every flight without the script or its files setting it."""
import os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, os.path.dirname(HERE))
import class_refs as R, mission_faults as F

KIND = {'n': 'number', 'b': 'boolean', 's': 'string', 't': 'table', 'f': 'function', 'u': 'userdata'}
def read(log):
    got, told = {'early': {}, 'late': {}}, {}
    for l in open(log, encoding='latin-1'):
        m = re.search(r'\bMGP (early|late) (.*)', l)
        if not m: continue
        if m[2].startswith('END '): told[m[1]] = int(m[2].split()[1]); continue
        for t in m[2].split():
            name, _, v = t.partition('='); got[m[1]][name] = v
    for when in got:
        if told.get(when) != len(got[when]): sys.exit('%s: %s names read, the flight wrote %s (%s)' % (log, len(got[when]), told.get(when), when))
    return got


def main(a):
    only = '--check' in a; a = [x for x in a if x != '--check']
    if len(a) < 3: sys.exit(__doc__)
    w = F.World(R.Data([a[0]], a[0])); flights = []
    for x in a[1:]:
        rel, _, log = x.partition('='); flights.append((read(log), w.known(F.M + rel.lower(), ())))
    first = flights[0][0]['early']; names = {}
    for got, _ in flights[1:]:
        if set(got['early']) != set(first): sys.exit('the flights do not agree before the script: %s' % sorted(set(got['early']) ^ set(first))[:20])
    for n, v in first.items():
        if not n.startswith('MGP'): names[n] = (v, 'before')
    for n, v in flights[0][0]['late'].items():
        if all(n in got['late'] and n not in own for got, own in flights): names[n] = (v, 'later')
    text = '# written by globals_list.py from %d flights: name, what it is, its value (a number, yes or no), before the mission script or later\n' % len(flights)
    same = lambda n: len({got['early' if when(n) == 'before' else 'late'][n] for got, _ in flights}) == 1
    when = lambda n: names[n][1]
    for n in sorted(names):
        v, at = names[n]; kind = KIND.get(v[0], v)
        text += '%s\t%s\t%s\t%s\n' % (n, kind, v[1:] if v[0] in 'nb' and same(n) else '', at)
    if only:
        old = open(F.LIST, encoding='ascii').read().splitlines()[1:]; new = text.splitlines()[1:]; d = sorted(set(old) ^ set(new)); print('globals.tsv: %s' % ('as flown' if not d else '%d lines differ: %s' % (len(d), d[:10]))); return 1 if d else 0
    open(F.LIST, 'w', encoding='ascii', newline='\n').write(text); print('globals.tsv: %d names, %d of them later' % (len(names), sum(v[1] == 'later' for v in names.values()))); return 0


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
