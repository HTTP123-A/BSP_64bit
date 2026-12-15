# group.py - group testing of generated functions on both laptops (rules of the coordinator, 15.12): many functions in one flight; a flight that fails is cut until one function is left.
#   python -B autotrain/group.py cover TRAIN MISSION:SECONDS ...            one flight per mission with none of them on: which are called there (a function that is never called proves nothing)
#   python -B autotrain/group.py fly TRAIN SIZE SECONDS [STATES=proven]     sets of SIZE per mission, everything not finished yet
#   python -B autotrain/group.py all TRAIN SECONDS                          all good ones together, every mission
# obj/trains/TRAIN/group.json: {"cover": {mission: {address: calls}}, "good": {address: [missions]}, "bad": {address: reason}, "pairs": [[...]]}; group_crash/: log of every flight that failed, for the offline search
import collections, json, os, random, shutil, sys, threading, time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import ROOT, TREE, Train, read, write
import farm, switches as S

t = Train(sys.argv[2])
KEEP = t.path('group.json')
state = dict(cover={}, good={}, bad={}, pairs=[], runs=0)
state.update(json.loads(read(KEEP) or '{}'))
lock = threading.RLock()


def save():
    write(KEEP, json.dumps(state, indent=0))


def say(*a):
    print(time.strftime('%H:%M:%S'), *a, flush=True)


def table():
    """{address: state} of the generated functions that may be flown: compiled, no hand-written row for the address, the answer known"""
    by_hand = {l.split('\t')[0] for l in read(ROOT + '/obj/trains/T5/rows.tsv').split('\n') if l}
    linked = {l.split('\t')[0] for l in read(t.path('linked.tsv')).split('\n') if l} - set(read(t.path('exclude.txt')).split()) - {l.split('\t')[0] for l in read(t.path('suspects.tsv')).split('\n') if l}
    out = {}
    for l in read(TREE + '/clean/own/generated.tsv').split('\n'):
        f = l.split('\t')
        if len(f) > 7 and f[0] not in by_hand and f[0] in linked and f[7] != 'open' and f[1] not in ('wrong', 'calls'):
            out[f[0]] = f[1]
    return out


def switch_file(name, on):
    path = t.path('sets/%s.ini' % name)
    os.makedirs(os.path.dirname(path), exist_ok=True)
    write(path, read(t.path('base.ini')).rstrip('\n') + '\n' + ''.join('%s=1\n' % a for a in sorted(on)))
    return path


def calls(label):
    return {l.split()[0]: int(l.split()[1]) for l in read(ROOT + '/obj/run/%s/calls.txt' % label).split('\n') if ' ' in l}


def cover(flights):
    every = t.path('every.txt')
    write(every, '\n'.join(sorted(table())) + '\n')

    def tell(f, r):
        with lock:
            n = calls(f['label'])
            if r['ok'] and n:
                state['cover'][f['mission']] = {a: c for a, c in n.items() if c}
            say('cover', f['mission'], r.get('machine'), r['ok'], r['kind'], r['why'][:200], 'called', len([1 for c in n.values() if c]), 'of', len(n), r['result'].get('mean'))
            save()
    q = farm.Farm(say, t.path('freeze'), tell)
    for x in flights:
        m, s = x.split(':')
        q.put('GC_' + m, switch_file('none', ()), m, int(s), every)
    q.done()
    say('COVERED', len(set().union(*state['cover'].values()) if state['cover'] else ()), 'of', len(table()))


class Search:
    def __init__(self, seconds):
        self.seconds, self.open, self.q = seconds, {}, farm.Farm(say, t.path('freeze'), self.tell)

    def put(self, mission, on, parent=None):
        with lock:
            state['runs'] += 1
            label = 'G%04d_%s' % (state['runs'], mission)
            self.open[label] = dict(mission=mission, on=sorted(on), parent=parent)
            path = t.path('sets/%s.txt' % label)
            os.makedirs(os.path.dirname(path), exist_ok=True)
            write(path, '\n'.join(sorted(on)) + '\n')
            self.q.put(label, switch_file(label, on), mission, self.seconds, path)

    def tell(self, f, r):
        with lock:
            job = self.open.pop(f['label'])
            on, mission, n = job['on'], job['mission'], calls(f['label'])
            say('PASS' if r['ok'] else 'FAIL', f['label'], r.get('machine'), len(on), 'functions', r['kind'], r['why'][:260].replace('\n', ' '), r['result'].get('mean'), 'called', sum(1 for a in on if n.get(a)))
            if r['kind'] == 'no machine':
                return
            if r['ok']:
                for a in on:
                    if n.get(a):
                        state['good'].setdefault(a, [])
                        if mission not in state['good'][a]:
                            state['good'][a].append(mission)
            else:
                self.cut(f, r, job)
            g = job['parent']
            if g:                                                            # both halves went well, the whole did not: two functions that fail only together, or a stop that does not come every time
                g['left'] -= 1
                g['failed'] += not r['ok']
                if not g['left'] and not g['failed']:
                    state['pairs'].append(dict(mission=mission, on=g['on']))
                    say('TOGETHER ONLY', mission, len(g['on']), 'functions: the halves pass')
            save()
            if r['ok']:
                shutil.rmtree(ROOT + '/obj/run/' + f['label'], ignore_errors=True)

    def cut(self, f, r, job):
        on, mission = job['on'], job['mission']
        crash = t.path('group_crash/' + f['label'])
        shutil.copytree(ROOT + '/obj/run/' + f['label'], crash, dirs_exist_ok=True, ignore=shutil.ignore_patterns('*.png','*.exe','*.dll','*.pdb','game','renderer','imports'))
        write(crash + '/set.txt', '\n'.join(on) + '\n')
        if len(on) == 1:
            state['bad'][on[0]] = '%s in %s: %s' % (r['kind'], mission, r['why'][:300])
            state['good'].pop(on[0], None)
            say('BAD', on[0], state['bad'][on[0]])
            return
        named = [a for a in dict.fromkeys(x[0] for x in r['functions']) if a in on]
        if named and r['kind'] == 'stop':                                    # its own function stands on the stack of the stop: the rest without it, and it alone
            self.put(mission, [named[0]])
            self.put(mission, [a for a in on if a != named[0]])
            return
        half = len(on) // 2
        random.Random(len(on)).shuffle(on)
        group = dict(left=2, failed=0, on=on)
        for part in (on[:half], on[half:]):
            self.put(mission, part, group)


def fly(size, seconds, states, only=()):
    rows = {a: s for a, s in table().items() if s in states and a not in state['bad']}
    s = Search(seconds)
    todo = {a for a in rows if a not in state['good']}
    order = sorted(state['cover'], key=lambda m: -len(todo & set(state['cover'][m])))
    order = [m for m in only if m in state['cover']] or order
    for m in order:                                                          # each function in the mission of the biggest group that calls it
        here = sorted(todo & set(state['cover'][m]))
        todo -= set(here)
        random.Random(1).shuffle(here)
        for i in range(0, len(here), size):
            s.put(m, here[i:i + size])
    say('sets', len(s.open), 'never called in these missions', len(todo))
    write(t.path('never_called.txt'), '\n'.join(sorted(todo)) + '\n')
    s.q.done()
    count()


def count():
    size = {l.split('\t')[0]: int(l.split('\t')[4]) for l in read(TREE + '/clean/own/generated.tsv').split('\n') if l.count('\t') > 6}
    good = [a for a in state['good'] if a not in state['bad']]
    say('IN THE GAME (passed in a set and called there):', len(good), 'functions,', sum(size.get(a, 0) for a in good), 'instructions; bad', len(state['bad']), 'only together', len(state['pairs']))


def missions(seconds, names, states):
    """in each mission everything that is called there, all at once"""
    rows, s = table(), Search(seconds)
    for m in names:
        s.put(m, sorted(a for a in rows if rows[a] in states and a in state['cover'][m] and a not in state['bad']))
    s.q.done()
    count()


def all_(seconds):
    good = [a for a in state['good'] if a not in state['bad'] and a in table()]
    s = Search(seconds)
    for m in state['cover']:
        s.put(m, good)
    s.q.done()
    count()


if __name__ == '__main__':
    what, rest = sys.argv[1], sys.argv[3:]
    if what == 'cover':
        cover(rest)
    elif what == 'fly':
        fly(int(rest[0]), int(rest[1]), set((rest[2] if len(rest) > 2 else 'proven').split(',')), rest[3].split(',') if len(rest) > 3 else ())
    elif what == 'missions':                                                 # missions TRAIN SECONDS USN15,IJN01 [STATES]
        missions(int(rest[0]), rest[1].split(','), set((rest[2] if len(rest) > 2 else 'proven').split(',')))
    else:
        all_(int(rest[0]))
