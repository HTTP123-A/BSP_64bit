# gate.py - step 4b: five missions 60 s, then 300 s at x2 (rules of tests/boot/train.py, whose runs these are), with automatic switching off.
#   a STOP that names one of our functions: that function off, the mission again
#   freeze, wrong end, black picture, STOP without a name, too slow: once more the same; when it happens again, the switched-on parts are halved until one part, then one function is left
import concurrent.futures, os, re, shutil, threading, time
from common import ROOT, TREE, Stop, read, run_lock, sha, write, owner_idle_seconds
import checks, compare, game, switches as S

MISSIONS = ['IJN01', 'IJN15', 'IJN30', 'USN15', 'USN20', 'USN19', 'JM16']      # the last two stopped B4 (sweep of 24 missions)
SHORT, MIDDLE, LONG = 60, 120, 300                                                     # seconds of game time
SLOW = 1.35                                                                 # frame time against the installed build, both run side by side

QUICK = bool(os.environ.get('TRAIN_QUICK'))                                 # the owner waits: never a window, no search for the single function


class Gate:
    def __init__(self, train):
        self.t, self.freeze = train, train.path('freeze')
        self.off = dict(train.get('off', {}))                               # {switch: reason}
        self.done = dict(train.get('runs', {}))                             # {"IJN01/60": result}
        self.lock = threading.Lock()
        self.base = train.get('installed')                                  # folder of the installed build's copy
        self.whole = set(train.get('switches', {}).get('whole', S.WHOLE))
        self.means = compare.base_means(self.base) if self.base else {}
        self.halving = threading.Lock()
        before = S.parse(read(self.base + '/replace.ini')) if self.base else {}
        self.new = {m for m in self.modules() if not S.is_on(before, m, '')}
        self.subject = {m: next((f.split('/')[2] for f in fs if f.startswith('clean/own/') and f.count('/') > 2), m) for m, fs in checks.files_of_switches(self.new).items()}
        self.failed = {}                                                    # {subject: part that failed first}
        self.again = False
        self.budget = 60                                                    # runs for halving in one train

    def file(self, label, off=None, on=None):
        """switch file of one run: the train's file, then what is switched off (and, while halving, single functions on)"""
        rows = S.parse(read(self.t.path('switches.ini')))
        rows.update({k: '0' for k in S.with_partners(self.off if off is None else off)})
        rows.update({k: '1' for k in on or ()})
        path = self.t.path('sw_%s.ini' % label)
        write(path, ''.join('%s=%s\n' % x for x in rows.items()))
        return path

    def note(self, key, reason):
        with self.lock:
            if key in self.off:
                return
            for k in sorted(S.with_partners([key])):
                self.off.setdefault(k, reason if k == key else 'goes with %s' % key)
            if S.with_partners([key]) & self.whole:
                self.again = True                                            # a whole part gone is another program: what passed with it is flown again
            self.t.set(off=self.off)
        self.t.say('OFF', key, '|', reason)

    def modules(self, off=()):
        """switched-on parts and their functions"""
        sw = S.parse(read(self.t.path('switches.ini')))
        sw.update({k: '0' for k in list(self.off) + list(off)})
        out = {}
        for line in read(self.t.path('rows.tsv')).split('\n'):
            c = line.split('\t')
            if len(c) == 4 and S.is_on(sw, c[1], c[0]):
                out.setdefault(c[1], set()).add(c[0])
        return out

    def keep_log(self, name, label=None):
        folder = self.t.path('crash')
        os.makedirs(folder, exist_ok=True)
        shutil.copy2(ROOT + '/obj/run/%s/live.txt' % (label or 'T_' + name), '%s/%s_%s.txt' % (folder, name, time.strftime('%H%M%S')))

    # ---- one mission
    def mission(self, name, seconds, show=False):
        key = '%s/%d' % (name, seconds)
        if key in self.done and self.done[key]['ok']:
            return self.done[key]
        repeated = False
        for start in range(14):
            had = set(self.off)
            r = game.play(self.t.say, 'T_' + name, self.freeze, self.file('T_' + name), name, seconds, visible=show and owner_idle_seconds() > 300)
            renderer = re.findall(r'V: lean \d', read(ROOT + '/obj/run/T_%s/bsp_r4lib.log' % name))
            if r['ok'] and 'lean=2' in read(TREE + '/d3d9/ring.cpp') and renderer != ['V: lean 2']:
                raise Stop('%s: the log of the renderer does not say "V: lean 2": %s' % (name, renderer))
            if r['ok'] and not r.get('pictures'):                        # a build that draws nothing must never pass (B5 was black)
                r.update(ok=False, kind='black', why='no picture of the mission was saved')
            if r['ok'] and self.too_slow(r):
                r.update(ok=False, kind='slow')
            self.t.say('PASS' if r['ok'] else 'FAIL', key, 'start %d' % (start + 1), r['kind'], r['why'], '| %s' % {k: r['result'].get(k) for k in ('mean', 'worst', 'entities')})
            if r['ok']:
                break
            if r['kind'] == 'folder':
                raise Stop(r['why'])
            named = [f for f in r['functions'] if f[0] not in had and f[1] not in had] if r['kind'] == 'stop' else []
            pick = next((f for f in named if f[1] in self.new), None) or (named[0] if named else None)      # what flew in the installed build is only a frame on the stack, the new part is the suspect
            if pick:
                va, part, fn = pick
                self.keep_log(name)
                why = '%s/%s: %s in %s' % (part, fn, r['why'][:120], key)
                subject = self.subject.get(part, part)
                if part not in self.new:
                    self.note(part if part in self.whole else va, why)
                elif subject not in self.failed:                             # first time: the part
                    self.failed[subject] = part
                    self.note(part, why)
                else:                                                        # second time in one subject: all its new parts back to the installed build (rule of the coordinator)
                    for k in sorted(m for m in self.new if self.subject.get(m, m) == subject):
                        self.note(k, 'subject %s failed twice, all new parts of it off: %s' % (subject, why))
            elif set(self.off) != had:
                continue                                                     # another mission switched something off meanwhile
            elif not repeated:
                repeated = True                                              # once is no proof: the same again
            elif not self.halve(name, seconds, r):
                break
            else:
                repeated = False
        r['starts'] = start + 1
        with self.lock:
            self.done[key] = {k: v for k, v in r.items() if k != 'functions'}
            self.t.set(runs=self.done)
        if r['ok']:                                                          # kept for the comparison
            keep = self.t.path('world')
            os.makedirs(keep, exist_ok=True)
            for f in ('world.txt', 'engine.log'):
                if os.path.exists(ROOT + '/obj/run/T_%s/%s' % (name, f)):
                    shutil.copy2(ROOT + '/obj/run/T_%s/%s' % (name, f), keep + '/%s_%d_%s' % (name, seconds, f))
        return r

    def too_slow(self, r):
        """slower than the installed build was in this mission (long round only)? Then both again, side by side, because the PC is never equally busy"""
        old = self.means.get(r['mission'])
        if not old or r['seconds'] != LONG or r['result'].get('mean', 0) < old * 1.2:
            return False
        a, b = self.pair(r['mission'], self.file('P_' + r['mission']))
        r['why'] = 'frame time %.1f ms, installed build beside it %.1f ms' % (a, b)
        return bool(a and b and a > b * SLOW and a > b + 5)

    def pair(self, name, file):
        with concurrent.futures.ThreadPoolExecutor(2) as pool:
            x = pool.submit(game.play, self.t.say, 'P_' + name, self.freeze, file, name, SHORT)
            y = pool.submit(game.play, self.t.say, 'Q_' + name, self.base, self.base + '/replace.ini', name, SHORT)
            return x.result()['result'].get('mean', 0), y.result()['result'].get('mean', 0)

    # ---- halving
    def bad(self, name, seconds, kind, label, off, on=()):
        """the fault comes again with these parts switched off?"""
        with self.lock:
            self.budget -= 1
            if self.budget < 0:
                raise Stop('halving: more than 60 runs, stopped. Switched off so far: %s' % ', '.join(self.off))
        file = self.file(label, list(self.off) + list(off), on)
        if kind == 'slow':
            a, b = self.pair(name, file)
            r = dict(kind='slow' if a > b * SLOW else 'ok')
        else:
            r = game.play(self.t.say, label, self.freeze, file, name, seconds)
        self.t.say('   halving %s: %d parts off, %s' % (label, len(off), r['kind']))
        return r['kind'] != 'ok'

    def halve(self, name, seconds, r):
        """finds what makes this mission fail and switches it off. False = it is not one of the switched parts"""
        with self.halving:
            kind, seconds = r['kind'], seconds if r['kind'] != 'slow' else SHORT
            parts = self.modules()
            for g in S.TOGETHER:                                             # one item for parts that only go together
                for k in sorted(g & set(parts))[1:]:
                    del parts[k]
            installed = S.parse(read(self.base + '/replace.ini')) if self.base else {}
            new = [m for m in parts if not S.is_on(installed, m, '')]
            self.t.say('HALVING', name, kind, r['why'], '|', len(parts), 'parts on,', len(new), 'of them new')
            groups = []
            for line in read(ROOT + '/autotrain/suspects.tsv').split('\n'):  # groups the writers named: off together, not searched further
                if '\t' in line and line[0] != '#':
                    group = [k for k in line.split('\t')[1].split() if k in parts]
                    if group:
                        groups.append((line.split('\t')[0], group))
            with concurrent.futures.ThreadPoolExecutor(3) as pool:           # each group alone off, side by side; the first of the list that helps counts
                bads = list(pool.map(lambda x: self.bad(name, seconds, kind, 'H%d_%s' % (x[0], name), x[1][1]), enumerate(groups)))
            for (title, group), bad in zip(groups, bads):
                if not bad:
                    for k in group:
                        self.note(k, 'group "%s" off: %s in %s/%d' % (title, kind, name, seconds))
                    return True
            if QUICK and new and not self.bad(name, seconds, kind, 'H_' + name, new):      # no search: everything new off
                for k in new:
                    self.note(k, 'all new parts off: %s in %s/%d' % (kind, name, seconds))
                return True
            if new and not self.bad(name, seconds, kind, 'H_' + name, new):
                suspects = new
            elif not self.bad(name, seconds, kind, 'H_' + name, list(parts)):
                suspects = list(parts)
            else:
                self.t.say('   fault stays with every part off: not in the switched functions')
                return False
            found = self.search(name, seconds, kind, sorted(suspects), lambda keep: ([m for m in suspects if m not in keep], ()))
            if len(found) == 1 and found[0] not in self.whole and len(parts[found[0]]) > 1:
                part, functions = found[0], sorted(parts[found[0]])
                single = self.search(name, seconds, kind, functions, lambda keep: ([part] + [a for a in functions if a not in keep], keep))
                if len(single) <= max(1, len(functions) // 4):
                    found = single
            for key in found:
                self.note(key, 'found by halving: %s in %s/%d%s' % (kind, name, seconds, '' if len(found) == 1 else ' (only together)'))
            return True

    def search(self, name, seconds, kind, items, setting):
        """items all on = fault, all off = none. Two halves at the same time"""
        while len(items) > 1:
            half = len(items) // 2
            a, b = items[:half], items[half:]
            with concurrent.futures.ThreadPoolExecutor(2) as pool:
                jobs = []
                for label, keep in (('HA_' + name, a), ('HB_' + name, b)):
                    off, on = setting(set(keep))
                    jobs.append(pool.submit(self.bad, name, seconds, kind, label, off, on))
                first, second = (j.result() for j in jobs)
            if first:
                items = a
            elif second:
                items = b
            else:
                break                                                        # only together
        return items

    # ---- all
    def run(self, rounds):
        with run_lock.Lock(['few'], 5):
            for seconds in rounds:
                while True:
                    self.again = False
                    with concurrent.futures.ThreadPoolExecutor(3) as pool:
                        jobs = [pool.submit(self.mission, m, seconds, m == MISSIONS[0] and not QUICK) for m in MISSIONS]
                        rs = [j.result() for j in jobs]
                    if not self.again:
                        break
                    self.t.say('a part that works only as a whole was switched off: the round of %d s again' % seconds)
                    self.done = {k: v for k, v in self.done.items() if not k.endswith('/%d' % seconds)}
                    self.t.set(runs=self.done)
                if not all(r['ok'] for r in rs):
                    raise Stop('round of %d s not clean: %s' % (seconds, '; '.join('%s %s %s' % (r['mission'], r['kind'], r['why'][:150]) for r in rs if not r['ok'])))


def step(train):
    if sha(train.path('freeze', 'boot.exe')) != train.get('exe'):
        raise Stop('freeze/boot.exe is not the one that was linked')
    g = Gate(train)
    running = g.modules()
    owner = {va: m for m, fs in running.items() for va in fs}
    for key, why in S.held().items():                                       # arrived after the checks. One function of a part that is only right as a whole takes the part with it
        if key in running or key in owner:
            g.note(owner[key] if owner.get(key) in g.whole else key, 'hold list: ' + why)
    g.run((SHORT, MIDDLE))
    finish(train)


def long(train):
    """the round of 300 s, after the package is there; what it switches off goes into the package"""
    compare.baseline(train, (1,))                                            # flown once per installed build
    before = dict(train.get('off', {}))
    Gate(train).run((LONG,))
    finish(train)
    if train.get('off', {}) != before:
        shutil.copy2(train.path('final.ini'), train.path('BSP64') + '/bin/clean/replace.ini')
        train.say('the long round switched something off: the switch file in the package is new')


def finish(train):
    rows = S.parse(read(train.path('switches.ini')))
    rows.update({k: '0' for k in train.get('off', {})})
    off = train.get('off', {})
    write(train.path('final.ini'), '; switch file of the automatic train %s after its gate\n' % train.name + ''.join('%s=%s%s\n' % (k, v, ' ; ' + off[k] if k in off else '') for k, v in rows.items()))
    shutil.copy2(train.path('final.ini'), train.path('freeze', 'replace.ini'))
    import build
    build.seal(train)
