# farm.py - one queue of flights for both laptops: each machine takes the next flight when it is free, so a slow one holds up nobody.
#   python -B autotrain/farm.py TRAIN SWITCHES NAME MISSION:SECONDS[:nocount] ...     results: obj/trains/TRAIN/farm_NAME.tsv; calls per function are added up in obj/trains/TRAIN/calls.tsv
import collections, os, queue, sys, threading, time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import ROOT, Train, read, write
import remote

MACHINES = ('LG', 'Lap')


class Farm:
    """put(...) flights, done() waits for all; every answer goes to the function tell(flight, result)"""
    def __init__(self, say, freeze, tell, machines=MACHINES):
        self.say, self.freeze, self.tell, self.todo, self.left = say, freeze, tell, queue.Queue(), []
        self.threads = [threading.Thread(target=self.work, args=(m,), daemon=True) for m in machines]
        for t in self.threads:
            t.start()

    def put(self, label, switches, mission, seconds, count=None):
        self.todo.put(dict(label=label, switches=switches, mission=mission, seconds=seconds, count=count, tries=0))

    def work(self, name):
        while True:
            flight = self.todo.get()
            time.sleep(5)                                                   # whoever waits for this machine (tour.py, a second list) gets his turn
            start = time.time()
            try:
                r = remote.machine(name).play(self.say, flight['label'], self.freeze, flight['switches'], flight['mission'], flight['seconds'], count=flight['count'])
                flight['took'] = time.time() - start
                self.tell(flight, r)
            except BaseException as e:                                       # this machine is out (a program stays there, no connection): the flight goes to the other one
                self.say(name, 'takes no more flights:', type(e).__name__, str(e)[:300])
                self.left.append(name)
                if len(self.left) < len(self.threads):
                    self.todo.put(flight)
                else:
                    self.tell(flight, dict(ok=False, kind='no machine', why=str(e)[:300], result={}, functions=[], pictures=None, machine=name))
                    self.drain()
                return
            finally:
                self.todo.task_done()

    def drain(self):
        while not self.todo.empty():
            flight = self.todo.get()
            self.tell(flight, dict(ok=False, kind='no machine', why='all machines are out', result={}, functions=[], pictures=None, machine='-'))
            self.todo.task_done()

    def done(self):
        self.todo.join()


def add_calls(train, label, mission, seconds, ok):
    """calls.tsv: ADDRESS, calls, seconds, missions (only flights that went to the end)"""
    path, text = train.path('calls.tsv'), read(ROOT + '/obj/run/%s/calls.txt' % label)
    if not ok or not text:
        return 0
    all_ = {l.split('\t')[0]: l.split('\t')[1:] for l in read(path).split('\n')[1:] if l}
    for l in text.split('\n'):
        if ' ' in l:
            va, n = l.split()
            old = all_.get(va, ['0', '0', ''])
            missions = set(filter(None, old[2].split(',')))
            all_[va] = [str(int(old[0]) + int(n)), str(int(old[1]) + (seconds if int(n) else 0)), ','.join(sorted(missions | ({mission} if int(n) else set())))]
    write(path, 'address\tcalls\tseconds\tmissions\n' + ''.join('%s\t%s\n' % (k, '\t'.join(v)) for k, v in sorted(all_.items())))
    return sum(1 for l in text.split('\n') if ' ' in l and not l.endswith(' 0'))


def main(train, switches, name, flights):
    t, lock, rows = Train(train), threading.Lock(), []

    def tell(f, r):
        with lock:
            called = add_calls(t, f['label'], f['mission'], f['seconds'], r['ok'])
            rows.append('\t'.join(map(str, (time.strftime('%H:%M:%S'), r.get('machine'), f['mission'], f['seconds'], 'PASS' if r['ok'] else 'FAIL', r['kind'], r['why'][:300].replace('\n', ' '), r['result'].get('mean'), r['result'].get('worst'), r.get('pictures'), called))))
            print(rows[-1], flush=True)
            write(t.path('farm_%s.tsv' % name), '\n'.join(rows) + '\n')
    farm = Farm(lambda *a: print(*a, flush=True), t.path('freeze'), tell)
    for i, x in enumerate(flights):
        m, s, *more = x.split(':')
        farm.put('%s_%d_%s' % (name, i, m), switches, m, int(s), None if more else ROOT + '/obj/count_all.txt')
    farm.done()
    print('FARM DONE', sum('\tPASS\t' in r for r in rows), 'of', len(rows), flush=True)


if __name__ == '__main__':
    main(sys.argv[1], sys.argv[2], sys.argv[3], sys.argv[4:])
