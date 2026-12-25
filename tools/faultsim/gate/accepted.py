"""accepted.py - rows of known.tsv marked KINDS: the owner accepted ONE known way in which they differ from the exe (accepted_kinds.tsv: address<TAB>kind, '-' = no difference on record).
Unlike the other lines of known.tsv they are not waived: gate step U3k judges each of them again, writes down EVERY difference it can see (the first one of each case over all cases, and for the cases shown
all calls, all words and the way each side ended) and fails on any kind that is not in the list. A second fault in an accepted row is therefore red, also when it lies behind the accepted one.
  python -B accepted.py list BUILD [ADDRESS ...]   the kinds of a build of the judge, for triage     python -B accepted.py check BUILD     python -B accepted.py selftest
Not seen: what lies behind the first difference in a case after the 20th of a seed (three seeds), an argument of a call behind the first accepted difference (the judge keeps none there), and the place of a word inside the game's memory pool."""
import collections, os, re, subprocess, sys
import judge_host
HERE = os.path.dirname(os.path.abspath(__file__)); R = '~/bsp_ci/agents/faultsim'; SEEDS = (1, 2, 3)

def marked(path=None):
    return {l.split('\t')[0] for l in open(path or os.path.join(HERE, 'known.tsv'), encoding='utf-8') if l.strip() and l[0] != '#' and '\tKINDS: ' in l}
def load(path=None):
    d = collections.defaultdict(set)
    for l in open(path or os.path.join(HERE, 'accepted_kinds.tsv'), encoding='utf-8'):
        if l.strip() and l[0] != '#': a, k = l.rstrip('\n').split('\t')[:2]; d[a].add(k)
    return d
def plain(k):
    k = re.sub(r'^(?:TINY |NAN )', '', k); k = re.sub(r'made-up object \d+', 'made-up object', k); k = re.sub(r'(allocated memory|caller local) \+[0-9A-F]+', r'\1', k)
    k = re.sub(r'\b(the exe|C\+\+) calls (?!import|virtual)[0-9A-F]{1,8}\b', r'\1 calls a made-up address', k); k = re.sub(r'ecx exe [0-9A-F]{8}, C\+\+ [0-9A-F]{8}', 'another ecx', k); k = re.sub(r'ONLY EXE [0-9A-F]+$', 'ONLY EXE a place of the heap', k)
    k = re.sub(r'(takes a block of \d+ bytes|gives back a block of \d+ bytes) \(exe \d+, C\+\+ \d+\)', r'\1', k); return re.sub(r'\bcall \d+\b', 'call', k).strip()
def words(place, was, exe, ours):
    place = plain(place); b = [i for i in range(4) if (exe ^ ours) >> 8 * i & 255]
    if place in ('allocated memory', 'caller local'): return 'word in %s' % place
    part = sum((ours >> 8 * i & 255) << 8 * n for n, i in enumerate(b)); small = part < 0x100 or part >> 16 == 0x8007
    if ours == was: return 'word %s: C++ leaves it, exe writes it' % place
    return 'word %s%s: C++ %s, exe %s' % (place, '' if len(b) == 4 or ours < 0x100 and exe < 0x10000 else ' byte %s' % ','.join(map(str, b)), '%X' % part if small else 'another value', 'leaves it' if exe == was else 'writes it')
def of_case(lines):
    """every difference of one case as the judge shows it"""
    if 'verdict equal' in lines: return set()
    calls = {'exe': collections.Counter(), 'C++': collections.Counter()}; w = []; end = ''; out = set()
    for l in lines:
        m = re.match(r'call  (exe|C\+\+) (.*?)(?: ecx [0-9A-F]{8}.*)?$', l)
        if m: calls[m[1]][m[2]] += 1; continue
        m = re.match(r'write \* [0-9A-F]{8} (.*?) +before ([0-9A-F]{8})(?: \(.*?\))?  exe ([0-9A-F]{8})(?: \(.*?\))?  C\+\+ ([0-9A-F]{8})', l)
        if m: w.append(words(m[1], int(m[2], 16), int(m[3], 16), int(m[4], 16))); continue
        if l.startswith('end '): end = l
    for k in (calls['exe'] - calls['C++']): out.add(plain('only the exe calls %s' % k))
    for k in (calls['C++'] - calls['exe']): out.add(plain('only C++ calls %s' % k))
    m = re.match(r'end +exe (.*?), eax ([0-9A-F]{8}).*?; C\+\+ (.*?)(?:, eax [0-9A-F]{8}.*)?$', end)
    if m and m[1] != m[3]:                                            # the words behind a fault say nothing: the place where the exe was and its answer do
        b = re.search(r'last exe block ([0-9A-F]+)', end); return out | {'the exe %s with %s, C++ %s%s' % (re.sub(r' at address.*', '', m[1]), m[2] if int(m[2], 16) < 0x100 else 'another value', re.sub(r' at address.*| \(.*', '', m[3]), ' behind block ' + b[1] if b else '')}
    return out | set(w)
def parse(text):
    """{address: [verdict, kinds]} of the judge's output with ORA_KINDS=1 and ORA_CASE_SHOW=address"""
    res = {}; case = None; va = None; shown = set()                   # the cases come before the line of their run; a run the judge calls equal has no difference
    def put():
        if case: shown.update(of_case(case))
    for l in text.splitlines():
        m = re.match(r'=== case show fn ([0-9A-F]{8}) ', l)
        if m: put(); va, case = m[1], []; continue
        f = l.split('\t')
        if len(f) >= 6 and re.fullmatch(r'[0-9A-F]{8}', f[0]) and f[3] in ('equal', 'diff', 'crash', 'abi', 'nocase', 'timeout', 'nobody', 'nofunc', 'died'):
            put(); case = None; r = res.setdefault(f[0], ['', set()]); r[1].update(shown if f[3] != 'equal' else ()); shown.clear(); r[0] = f[3] if r[0] in ('', 'equal', 'nocase') else r[0]
            for k, example in re.findall(r'<\d+> (.*?) \{case \d+: ([^{}]*)\}', f[5]):
                b = re.search(r'last exe block ([0-9A-F]+)', example); r[1].add('first: ' + (plain(k) if not k.startswith('ours reads') else 'C++ faults behind block ' + (b[1] if b else '?')))
            if f[3] in ('diff', 'crash', 'abi') and 'LIST KINDS' not in f[5]: 
                b = re.search(r'C\+\+ (?:faults|divides).*?last exe block ([0-9A-F]+)', f[5]); r[1].add('first: ' + ('C++ faults behind block ' + b[1] if b else plain(re.sub(r'.*?case \d+, \d+ bit: | \|.*', '', f[5]))))
            continue
        if case is not None: case.append(l)
    return res
def faults(res, kinds, rows):
    """what fails: [(address, text)]"""
    out = []
    for a in sorted(rows):
        if not kinds.get(a): out.append((a, 'no line in accepted_kinds.tsv')); continue
        if a not in res or res[a][0] in ('', 'died', 'nofunc'): out.append((a, 'no result')); continue
        out += [(a, k) for k in sorted(res[a][1] - kinds[a])]
        if res[a][0] in ('diff', 'crash', 'abi') and not res[a][1]: out.append((a, res[a][0] + ' of no known kind'))
    return out
def captured(line):
    """True: the result line of an accepted row (recorded inputs, step U5) shows something else than its accepted kinds"""
    return bool(faults(parse(line), load(), [line.split('\t')[0]]))
def commit_of(build, ssh=None):
    """21.12: the source commit a judge build was made from (builds/BUILD/COMMIT.txt, written by the uploader); a build without it is not judged"""
    if ssh is None:
        import lua_static_prove; ssh = lua_static_prove.ssh
    r = ssh('cat %s/builds/%s/COMMIT.txt 2>/dev/null' % (R, build)); c = (r.stdout or '').strip().split()
    if r.returncode != 0 or not c or not all(ch in '0123456789abcdef' for ch in c[0]) or len(c[0]) < 7:
        raise SystemExit('judge: builds/%s has no COMMIT.txt (the source commit it was built from); it is not judged' % build)
    return c[0]
def core_of(build, ssh=None):
    """21.12: the lifted exe core a judge build is linked with (core=... in builds/BUILD/judge.cmd); it must equal the tree lifter in every FLRET function (judge/core_pin.py)"""
    if ssh is None:
        import lua_static_prove; ssh = lua_static_prove.ssh
    r = ssh('cat %s/builds/%s/judge.cmd 2>/dev/null' % (R, build)); m = re.search(r'\bcore=(\S+)/core(?:_trap)?\.a\b', r.stdout or '')
    if r.returncode != 0 or not m: raise SystemExit('judge: builds/%s has no core=... in judge.cmd; it is not judged' % build)
    sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'judge')); import core_pin
    core_pin.require(m.group(1), ssh); return m.group(1)
def run(build, rows, seeds=SEEDS, n=60):
    commit_of(build); core_of(build)
    cmd = ("cd %s && for v in %s; do for s in %s; do echo $v $s; done; done | xargs -P %d -L 1 bash -c 'D=$(mktemp -d); F=$PWD; B=$F/builds/%s; cd $D; for x in dict.txt bsp_hybrid.exe cases.txt recipes.txt zdata; do ln -s $F/$x .; done; "
           "ORA_TRAP_HOST=1 ORA_GUARD=1 ORA_GIANT=0x8000000 ORA_MOVED=$B/moved_all.tsv FS_DATA=$F/zdata ORA_SWITCHES=$B/sw.ini JUDGE=$B ORA_KINDS=1 ORA_CASE_SHOW=$0 nice -n 5 timeout 180 $B/judge test $0 --n %d --seed $1 > $F/out/acc_%s_$0_$1.txt 2>&1; rm -rf $D'; "
           "for v in %s; do for s in %s; do grep -a -h \"^=== case\\|^call\\|^write \\*\\|^end\\|^verdict\\|^$v\" out/acc_%s_${v}_$s.txt; done; done; rm -f out/acc_%s_*.txt" % (R, ' '.join(rows), ' '.join(map(str, seeds)), min(14, judge_host.threads()), build, n, build, ' '.join(rows), ' '.join(map(str, seeds)), build, build))
    import lua_static_prove; return lua_static_prove.ssh(cmd, timeout=3600).stdout          # the host of the other steps
LAST = []   # what the last check() found: [(address, kind)]
def against(prev, path):
    """25.12: report only. Writes every difference of the last check() to path and says how many of them the installed build PREV shows as well (they are not new)"""
    if not LAST: return ''
    old = set(faults(parse(run(prev, sorted({a for a, _ in LAST}))), load(), sorted({a for a, _ in LAST}))) if prev else set(); new = [x for x in LAST if x not in old]
    open(path, 'w', encoding='utf-8').write(''.join('%s\t%s\t%s\n' % ('new' if x in new else 'old' if prev else '?', *x) for x in LAST))
    return ('%d of these %d are also in %s: %d new%s' % (len(LAST) - len(new), len(LAST), prev, len(new), ''.join('; %s %s' % x for x in new[:6])) if prev else 'no installed build to compare with') + '; all in ' + path
def check(build):
    rows = sorted(marked())
    if not rows: return True, 'no accepted rows'
    res = parse(run(build, rows)); bad = faults(res, load(), rows); LAST[:] = bad; v = collections.Counter(r[0] for r in res.values())
    return not bad, '%d rows the owner accepted judged again (%s): %d difference(s) that are not the accepted ones%s' % (len(rows), ', '.join('%s %d' % x for x in v.most_common()), len(bad), ''.join('; %s %s' % x for x in bad[:8]))
def selftest():
    """plants: the accepted difference passes; a second fault in the same row fails: in another case, in the same case behind the accepted one, as a fault, and in a row with no difference on record"""
    ok = ('=== case show fn 00A4AC40 X case 0, 24 bit\ncall  exe import #5277 ecx 0F805860 args C25F6EE0 (-55.8) 0000800B\ncall  exe import #5300 ecx 00000000 args\ncall  C++ import #5300 ecx 00000000 args\n'
          'end   exe returns, eax 00000000; C++ returns, eax 00000000\n00A4AC40\tauto_network\tXLiveSession_Create\tdiff\t60\t60 of 60: LIST KINDS <60> call 1 import #5277 (returns to A4AC93): C++ calls import #5300 instead {case 0: x y} case 0, 24 bit: x\n')
    kinds = {'00A4AC40': {'only the exe calls import #5277', 'first: call import #5277 (returns to A4AC93): C++ calls import #5300 instead'}, '00588A80': {'-'}}; one = ['00A4AC40']
    assert faults(parse(ok), kinds, one) == [], faults(parse(ok), kinds, one)
    word = 'write * 0F806E0C this+4C                            before 00000001  exe 00000002  C++ 00000007\n'
    p = ok.replace('end   exe', word + 'end   exe'); assert [x[1] for x in faults(parse(p), kinds, one)] == ['word this+4C: C++ 7, exe writes it'], 'a wrong word behind the accepted call must fail: %r' % faults(parse(p), kinds, one)
    p = ok.replace('<60> call', '<2> memory this+10; the exe leaves it alone {case 7: x} <60> call'); assert len(faults(parse(p), kinds, one)) == 1, 'another first difference in other cases must fail'
    p = ok.replace('C++ returns', 'C++ faults at address 00000004 (code 1, last exe block A4AC99)'); assert 'C++ faults behind block A4AC99' in faults(parse(p), kinds, one)[0][1], 'a fault must fail'
    p = ok.replace('call  C++ import #5300', 'call  C++ import #5301'); assert len(faults(parse(p), kinds, one)) == 2, 'another call must fail'
    q = '00588A80\tauto_menu\tX\tdiff\t40\t1 of 40: case 3, 24 bit: memory this+8: before 1, exe 2, C++ 3 |branches 1/2\n'; assert faults(parse(q), kinds, ['00588A80']), 'a row with no difference on record: any difference must fail'
    assert faults(parse(q.replace('diff', 'equal')), kinds, ['00588A80']) == [] and faults({}, kinds, one) == [('00A4AC40', 'no result')] and faults(parse(ok), {}, one), 'equal passes; no result or no list fails'
    assert not captured('00A4AC40\tm\tn\tdiff\t1\t1 of 1: case 0, 24 bit: call 1 import #5277 (returns to A4AC93): C++ calls import #5300 instead |sides 1') and captured('00A4AC40\tm\tn\tdiff\t1\t1 of 1: case 0, 24 bit: memory this+4: before 1, exe 2, C++ 3 |sides 1'), 'recorded inputs'
    known = marked(); have = load(); assert known == set(have), 'known.tsv KINDS lines and accepted_kinds.tsv name different rows: %s' % ' '.join(sorted(known ^ set(have)))
    print('accepted ok: %d rows, 5 plants caught' % len(known)); return 0

if __name__ == '__main__':
    a = sys.argv[1:]
    if a[:1] == ['selftest']: sys.exit(selftest())
    if a[:1] == ['check']: o, t = check(a[1]); print(t); sys.exit(0 if o else 1)
    if a[:1] == ['list']:
        rows = [x.zfill(8).upper() for x in a[2:]] or sorted(marked())
        for v, (verdict, ks) in sorted(parse(run(a[1], rows)).items()): print('# %s %s' % (v, verdict)); print(''.join('%s\t%s\n' % (v, k) for k in sorted(ks)), end='')
        sys.exit(0)
    print(__doc__); sys.exit(2)
