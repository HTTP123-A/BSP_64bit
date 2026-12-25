"""ceilings_table.py [--write] [--plant] [--classes AIRCRAFT.tsv] - the heights of the plane classes: own/planes/ceilings.tsv -> ceilings_table.h.

ceilings.tsv is written by hand (design: ops/altitude/DESIGN.md section 1): class, name, group, ceiling, cruise, attack in MACHINE metres
(the gauge shows twice as much); "-" = as the game's planeglobals.lua. Checks (exit 1 on a fault):
  1. ceilings_table.h is what this script writes (nobody edits the copy);
  2. every class once, in order; ceiling 1500 .. 5000; cruise and attack at least 100 m under the ceiling; the classes of one group share cruise
     and attack; every ceiling lies in its group's box (BOX: the design's table, halved);
  3. with --classes (or the default place): every aircraft of the game is in the table and nothing else (missiles are planes too: not listed,
     ceiling_rules.h kJet).
--plant: each of these faults must be found."""
import csv, io, os, sys
REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
TSV, HDR = (os.path.join(REPO, 'src', 'x64', 'clean', 'own', 'planes', n) for n in ('ceilings.tsv', 'ceilings_table.h'))
CLASSES = r'D:\BSP_work\ops\altitude\data\aircraft.tsv'
COLS = ['class', 'name', 'group', 'ceiling', 'cruise', 'attack']
BOX = {'heavy': (3250, 3250), 'b29': (3250, 3250), 'g4m': (2750, 2750), 'liz': (2250, 2250), 'b25': (2250, 2250), 'early': (2500, 3000), 'late': (3250, 3500), 'long': (3750, 3750),
       'twin': (2250, 3500), 'attack': (1750, 2250), 'dive': (2500, 2750), 'torpedo': (1500, 2750), 'catalina': (1500, 1500), 'flyingboat': (2750, 2750), 'scout': (1750, 3000),
       'transport': (2500, 2500), 'jet': (5000, 5000), 'jetbomber': (5000, 5000), 'su25': (2250, 2250), 'kamikaze': (2750, 5000)}


def rows(text): return list(csv.DictReader(io.StringIO(text), delimiter='\t', quoting=csv.QUOTE_NONE))
def metres(v): return 0 if v == '-' else int(v)
def header(rs):
    return ('// written by tools/altitude/ceilings_table.py from ceilings.tsv: change the table there. Included by ceiling_rules.h. Machine metres; 0 = as planeglobals.lua\n'
            'constexpr Row kRows[] = {\n' + ''.join('    {%s, %d.0f, %d.0f, %d.0f},   // %s, %s\n' % (r['class'], metres(r['ceiling']), metres(r['cruise']), metres(r['attack']), r['name'], r['group']) for r in rs) + '};\n')


def faults(text, hdr, classes):
    bad, rs, group = [], rows(text), {}
    if text.split('\n', 1)[0].split('\t') != COLS: return ['columns are not ' + ' '.join(COLS)]
    ids = [int(r['class']) for r in rs]
    if ids != sorted(set(ids)): bad.append('classes are not in order, each once')
    for r in rs:
        who, top, cruise, attack = '%s %s' % (r['class'], r['name']), metres(r['ceiling']), metres(r['cruise']), metres(r['attack'])
        if r['group'] not in BOX: bad.append(who + ': unknown group ' + r['group']); continue
        lo, hi = BOX[r['group']]
        if not lo <= top <= hi: bad.append('%s: ceiling %d outside %d .. %d of its group' % (who, top, lo, hi))
        if not 1500 <= top <= 5000: bad.append('%s: ceiling %d' % (who, top))
        for v in (cruise, attack):
            if v and not 300 <= v <= top - 100: bad.append('%s: %d is not under its ceiling %d' % (who, v, top))
        if group.setdefault(r['group'], (cruise, attack)) != (cruise, attack): bad.append('%s: not the heights of its group' % who)
    if not bad and hdr != header(rs): bad.append('ceilings_table.h is not what the table gives (--write)')
    if classes is not None:
        for i in sorted(set(classes) - set(ids)): bad.append('class %d %s has no row' % (i, classes[i]))
        for i in sorted(set(ids) - set(classes)): bad.append('class %d is no aircraft of the game' % i)
    return bad


def main(a):
    text = open(TSV, encoding='utf-8').read()
    if '--write' in a: open(HDR, 'w', encoding='utf-8', newline='\n').write(header(rows(text)))
    hdr = open(HDR, encoding='utf-8').read(); path = a[a.index('--classes') + 1] if '--classes' in a else CLASSES
    classes = {int(r['id']): r['name'] for r in csv.DictReader(open(path, encoding='utf-8'), delimiter='\t') if 'missile' not in r['type']} if os.path.exists(path) else None
    bad = faults(text, hdr, classes)
    if bad: print('CEILINGS FAIL\n  ' + '\n  '.join(bad)); return 1
    print('ceilings: %d classes, %s' % (len(rows(text)), 'every aircraft of the game' if classes else 'NOT compared with the game (no %s)' % path))
    if '--plant' not in a: return 0
    def swap(old, new): assert old in text, old; return text.replace(old, new, 1)
    b17 = '116\tB-17 Flying Fortress\theavy\t3250\t2250\t2250'
    plants = {'a hand edit of the header': (text, hdr.replace('3250', '3300', 1)), 'a ceiling outside its group': (swap(b17, b17.replace('3250', '1500')), hdr),
              'a cruise height over the ceiling': (text.replace('\theavy\t3250\t2250\t', '\theavy\t3250\t3200\t'), hdr), 'one class unlike its group': (swap(b17, b17.replace('2250\t2250', '2000\t2250')), hdr),
              'a class twice': (swap(b17, b17 + '\n' + b17), hdr)}
    if classes: plants['an aircraft without a row'] = (swap(b17 + '\n', ''), hdr); plants['a missile in the table'] = (text.rstrip('\n') + '\n2000\tTomahawk\tjet\t5000\t3500\t-\n', hdr)
    missed = [n for n, (t, h) in plants.items() if not faults(t, header(rows(t)) if 'header' not in n else h, classes)]
    print('CEILINGS FAIL: plants not caught: %s' % missed if missed else 'ceilings: %d plants caught' % len(plants)); return 1 if missed else 0
if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
