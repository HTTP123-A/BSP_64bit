"""fx_judge_common.py - what flak_judge.py and bow_judge.py share: one run folder of an fxstage_tail.lua flight, Linux or Windows (guest64.log, engine.log and
job.env are looked for in RUN, RUN/run, RUN/logs, RUN/job; on Windows the job is given by --job JOBDIR or found as ../../jobs/<name without _W>)."""
import os
import re


class Run:
    def __init__(self, d, job=None):
        self.dir = d; self.name = os.path.basename(os.path.normpath(d)); self.files = {}
        for n in ('guest64.log', 'engine.log', 'out.txt', 'remote.txt', 'hidden_run.txt', 'VERDICT.txt'):
            for s in ('run', 'logs', ''):
                p = os.path.join(d, s, n)
                if os.path.exists(p): self.files[n] = open(p, encoding='utf-8', errors='replace').read(); break
        self.log = self.files.get('guest64.log', ''); self.engine = self.files.get('engine.log', '')
        self.text = '\n'.join(self.files.values()); self.ini = {}
        here = [os.path.join(d, 'job'), d] if not job else [job]
        here.append(os.path.join(d, '..', '..', '..', 'jobs', self.name))
        for j in here:
            p = os.path.join(j, 'job.env')
            if os.path.exists(p):
                m = re.search(r'\bINI="([^"]*)"', open(p, encoding='utf-8', errors='replace').read())
                self.ini = dict(kv.split('=', 1) for kv in m.group(1).split()) if m else {}
                break

    def asked(self, key):
        return self.ini.get(key)

    def base(self):
        """(problems, facts): mission loaded, result line, Lua errors, guest faults"""
        bad = []; f = {}
        if not re.search(r'MISSION loaded: id ', self.log): bad.append('mission not loaded')
        m = re.search(r'MISSION RESULT (\S+): (\d+) s game time in \d+ s real, (\d+) frames, frame time mean ([\d.]+) ms, worst 10 s ([\d.]+) ms, longest frame (\d+) ms', self.log)
        if m: f.update(mission=m[1], secs=int(m[2]), mean=float(m[4]), worst=float(m[5]), longest=int(m[6]))
        else: bad.append('no MISSION RESULT line')
        f['lua'] = len(re.findall(r'(?i)lua error|LUA ERR|FXS ERROR|VIS ERROR', self.engine)) or len(re.findall(r'(?i)lua error|LUA ERR|FXS ERROR|VIS ERROR', self.log))
        f['fault'] = len(re.findall(r'guest fault|\bSTOP:|access violation', self.log))
        if f['lua']: bad.append('%d Lua errors' % f['lua'])
        if f['fault']: bad.append('%d guest faults / STOP' % f['fault'])
        return bad, f

    def cost(self, plant):
        """frame time against the plant flight: (problem or None, text)"""
        a, b = self.base()[1], plant.base()[1]
        if 'mean' not in a or 'mean' not in b: return 'no frame times to compare', 'cost ?'
        t = 'frame %.1f / worst 10 s %.1f ms, plant %.1f / %.1f' % (a['mean'], a['worst'], b['mean'], b['worst'])
        slow = a['mean'] > 1.25 * b['mean'] + 1 or a['worst'] > 1.35 * b['worst'] + 2
        return ('frame time collapses' if slow else None), t


def verdict(name, run, word, why, facts):
    print('%s %s %s | %s%s' % (name, word, run.name, (why + ' | ') if why else '', facts))
    return {'PASS': 0, 'FAIL': 1}.get(word, 2)


def args(argv, doc):
    """RUN [--plant RUN] [--job JOBDIR]"""
    a = list(argv); o = {}
    for k in ('--plant', '--job'):
        if k in a: i = a.index(k); o[k] = a[i + 1]; del a[i:i + 2]
    if len(a) != 1: print(doc); raise SystemExit(2)
    return a[0], o.get('--plant'), o.get('--job')
