# sweep.py - 32 missions on both laptops, one command:   python -B autotrain/sweep.py TRAIN [SWITCHES.ini] [NAME] [--only120]
# First every mission 120 s of game time at x2, then 300 s for those that passed. Longest flight first (sweep_times.tsv holds the measured running times), one common list: a laptop that is finished takes the next one of it.
# Report: obj/trains/TRAIN/sweep_NAME.txt. The same command again goes on where it stopped.
import json, os, sys, threading, time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import ROOT, Train, read, write
import farm

MISSIONS = ('IJN01 IJN02 IJN05 IJN07 IJN12 IJN15 IJN26 IJN29 IJN30 IJN36 IJN38 USNRM01 USN05 USN08 USN13 USN15 USN18 USN19 USN20 FINAL USNAS USNSY CHG08 BSM03 BSM11 JM07 JM16 TRN1 TRN9 '
            'ESMP01 LOMP01 PRCP01').split()                                  # the last three: skirmish and multiplayer maps
TIMES = ROOT + '/autotrain/sweep_times.tsv'                                  # mission, play seconds, machine, running time in s


def main(words):
    quick = '--only120' in words
    words = [w for w in words if w[:2] != '--']
    t = Train(words[0])
    switches = words[1] if len(words) > 1 else t.path('switches.ini')
    name = words[2] if len(words) > 2 else 'T'
    keep = t.path('sweep_%s.json' % name)
    done, lock = json.loads(read(keep) or '{}'), threading.Lock()
    times = {tuple(l.split('\t')[:3]): float(l.split('\t')[3]) for l in read(TIMES).split('\n') if l.count('\t') == 3}

    def guess(m, s):
        known = [v for (a, b, _), v in times.items() if a == m and b == str(s)]
        return sum(known) / len(known) if known else 1000 + s               # a mission nobody has timed yet: first

    def table(say=True):
        ms = list(MISSIONS)
        lines = ['%-8s %-30s %-30s' % ('mission', '120 s', '300 s')]
        for m in ms:
            cell = []
            for s in (120, 300):
                r = done.get('%s/%d' % (m, s))
                cell.append('-' if not r else '%s %s %s ms, worst %s%s' % ('PASS' if r['ok'] else 'FAIL', r['machine'], r['mean'], r['worst'], '' if r['ok'] else '  ' + r['kind']))
            lines.append('%-8s %-30s %-30s' % (m, *cell))
        bad = [(k, r) for k, r in done.items() if not r['ok']]
        good = [sum(r['ok'] for k, r in done.items() if k.endswith('/%d' % s)) for s in (120, 300)]
        lines += ['', 'passed: 120 s %d of %d, 300 s %d of %d' % (good[0], len(ms), good[1], len(ms))] + ['%s: %s %s' % (k, r['kind'], r['why']) for k, r in bad]
        write(t.path('sweep_%s.txt' % name), '\n'.join(lines) + '\n')
        return lines

    def tell(f, r):
        with lock:
            k = '%s/%d' % (f['mission'], f['seconds'])
            if r['kind'] == 'no machine':
                print('not flown:', k, r['why'], flush=True)
                return
            done[k] = dict(ok=r['ok'], kind=r['kind'], why=r['why'][:400].replace('\n', ' '), machine=r['machine'], mean=r['result'].get('mean'), worst=r['result'].get('worst'), functions=r['functions'][:8], called=farm.add_calls(t, f['label'], f['mission'], f['seconds'], r['ok']), took=round(f['took']))
            times[f['mission'], str(f['seconds']), r['machine']] = round(f['took'])
            write(TIMES, ''.join('%s\t%s\t%s\t%s\n' % (*a, b) for a, b in sorted(times.items())))
            write(keep, json.dumps(done, indent=0))
            print(time.strftime('%H:%M:%S'), 'PASS' if r['ok'] else 'FAIL', k, r['machine'], '%d s' % f['took'], r['kind'], done[k]['why'][:200], done[k]['mean'], done[k]['worst'], done[k]['called'], flush=True)
            table()
    q = farm.Farm(lambda *a: print(*a, flush=True), t.path('freeze'), tell)
    for s in (120,) if quick else (120, 300):
        for m in sorted(MISSIONS, key=lambda m: -guess(m, s)):
            if '%s/%d' % (m, s) not in done and (s == 120 or done.get(m + '/120', {}).get('ok')):
                q.put('S%s%d_%s' % (name, s, m), switches, m, s, ROOT + '/obj/count_all.txt' if s == 120 else None)
        q.done()
    print('\n'.join(table()), '\nSWEEP DONE', flush=True)


if __name__ == '__main__':
    main(sys.argv[1:])
