"""weigh.py - which of the NEW red rows of step U3 stop a release (rule of the owner, 21.12.2026). gate.py asks it for every row it would fail on; nothing is hidden: what does not stop a release is written to
the list "open, small" with its counts, and the verdict line gives the number, the new names and a rise of more than RISE rows.
STOPS a release
  1 crash     C++ faults, divides, stops or never ends where the exe does neither
  2 decision  another word, flag, count, pointer, call, order of calls, block of memory or result
  3 number    a float off by more than 1 % AND more than SMALL, in more than 1 % of the cases
  0 unknown   a difference this file cannot read, no answer of the judge, a row that died, abi: never small
DOES NOT (the reason is in the list)
  refused     the owner's import refuses a made-up object; only while the row has no start by hand: an owner that refuses a whole object is kind 1
  no result   the register of a function without a result (void_rows.tsv: address, reason, who read its callers)
  number      smaller than that
  1 %         1 % of the cases or fewer, and the row has no start by hand
  installed   the INSTALLED build gives the same verdict with the same kinds in about as many cases, judged here and now with the same rows, starts and seeds
  unchanged   the machine code of the row and of everything it calls is that of the installed build (unchanged.py): no fault that this release brings. Its data can be new, and no start of the judge shows
              that: a word that moved is found by owned_fields / owned_trace and by the flights, not here
  accepted    the owner accepted this very difference in another row (accepted_kinds.tsv) and the row only calls it: the same word of the same global object, last written by the same block of the exe, with the same value
              here; and the row differs in nothing else
  nocase      nothing was compared
  deliberate  the difference is on purpose (21.12): src/x64/clean/MOD_CHANGES.tsv of the judged commit has a line for the row, not of the kind exe, with a switch,
              a proof (FILE#FUNCTION#CODE, guard_proofs.py: the code is there and its body runs) and the 9th column "judge": the first differences of the judge it
              covers, exact texts, " | " between them. EVERY first difference of the row must be among them; a crash, an abi or an unknown difference is never on
              purpose. A line that does not cover the row is named in the text and the row still stops.
              One stop is on purpose: a line of the kind removal whose row stops by name through game::removedRow (own/shared/removed.h, "C++ stops: our owner
              code: removed: ..."), when that stop is every first difference of the row (B10.107, functions of the removed network play).
              known.tsv lines that say "MOD_CHANGES X" need a line X there (known_links, gate U3).
Recorded inputs (U5), accepted rows (U3k), heap findings and all static steps are not asked here: they stay as they were.
SMALL: a word has no unit in the judge. Angles of the game are radians: 0.001 is 0.06 degrees; for a place it is 1 mm, stricter than the 0.05 m of the rule, and 1 % of the cases still passes.
  python -B weigh.py selftest"""
import collections, os, re, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); SMALL = 0.001; PART = 0.01; FEW = 0.01; RISE = 10
REFUSED = 'native64: owner memory stops'
STOPPED = 'C++ stops: our owner code: removed: '                    # own/shared/removed.h, as the judge prints it

def starts(tree, rev):
    """rows with a start by hand IN THE JUDGED COMMIT (the judge is built with those): a difference there is never excused by a made-up object"""
    folder = 'tools/faultsim/judge/starts'
    def git(*a):
        r = subprocess.run(['git', '-C', tree, *a], capture_output=True)
        if r.returncode: raise RuntimeError('the starts of %s cannot be read: %s' % (rev, r.stderr.decode('utf-8', 'replace')[:200]))
        return r.stdout.decode('utf-8', 'replace')
    out = {m[1] for m in re.finditer(r'setup_([0-9A-F]{8})\.cpp', git('ls-tree', '--name-only', '-r', rev, folder))}
    return out | {x.strip()[2:].upper().zfill(8) for x in git('grep', '-h', '-o', '-E', '0x[0-9A-Fa-f]{6,8}', rev, '--', folder + '/*.cpp').split() if 0x401000 <= int(x, 16) < 0xCE0000}
def void_rows(path=None):
    path = path or os.path.join(HERE, 'void_rows.tsv')
    return {l.split('\t')[0] for l in open(path, encoding='utf-8') if l.strip() and l[0] != '#'}

def number(text):
    """(is a float, value) of 'C4DA099A (-1744.30005)'"""
    m = re.match(r'([0-9A-F]{8})(?: \((.*?)\))?', text.strip())
    if not m: return False, 0.0
    if int(m[1], 16) >> 23 & 255 == 255: return True, float('inf')       # infinity or no number; beside a word that is no float it stays a decision
    if m[2] is None: return m[1] in ('00000000', '80000000'), 0.0
    try: return True, float(m[2])
    except ValueError: return False, 0.0
def differ(exe, ours):
    """'equal enough', 'number' or 'decision' for two words"""
    (a, x), (b, y) = number(exe), number(ours)
    if not (a and b) or (x == 0 and y == 0): return 'decision'
    if x != x or y != y or abs(x) == float('inf') or abs(y) == float('inf'): return 'number'
    d = abs(x - y); return 'small' if d <= SMALL or d <= PART * max(abs(x), abs(y)) else 'number'
def verdict_kind(text, void):
    """the first difference in words, where no word of memory tells it"""
    if REFUSED in text: return 'refused'
    if re.match(r'result eax\b', text) and void: return 'no result'
    if re.search(r'C\+\+ (?:faults|divides|stops|runs too long|throws|ends the program|status)', text): return 'crash'
    m = re.match(r'(?:result st\d|memory .*?): .*?exe (\S+(?: \(.*?\))?), C\+\+ (\S+(?: \(.*?\))?)(?:;|$)', text)
    if m:
        a, b = m[1], m[2]
        if text.startswith('result st'):                              # printed as plain numbers
            try: x, y = float(a), float(b)
            except ValueError: return 'number'
            return 'small' if abs(x - y) <= SMALL or abs(x - y) <= PART * max(abs(x), abs(y)) else 'number'
        return differ(a, b)
    if re.match(r'(?:result|register|memory|call|pool|stack|x87|fresh memory|ONLY|before|import|stop)', text): return 'decision'
    return 'unknown'
WORST = ('crash', 'unknown', 'decision', 'number', 'refused', 'no result', 'small')
def of_case(lines, void):
    """the worst kind of one case, None = equal"""
    verdict = next((l[8:] for l in reversed(lines) if l.startswith('verdict ')), None)
    if verdict == 'equal': return None
    if verdict is None: return 'unknown'
    first = verdict_kind(verdict, void)
    if first in ('refused', 'crash', 'unknown'): return first         # the words behind a stop say nothing
    found = {first}; calls = {'exe': [], 'C++': []}
    for l in lines:
        m = re.match(r'write \* [0-9A-F]{8} .*?  exe ([0-9A-F]{8}(?: \(.*?\))?)  C\+\+ ([0-9A-F]{8}(?: \(.*?\))?)', l)
        if m: found.add(differ(m[1], m[2])); continue
        m = re.match(r'call  (exe|C\+\+) (.*?)(?: ecx [0-9A-F]{8}.*)?$', l)
        if m: calls[m[1]].append(m[2])
    if calls['exe'] != calls['C++']: found.add('decision')
    return min(found, key=WORST.index)
ANSWERS = ('equal', 'diff', 'crash', 'abi', 'nocase', 'timeout', 'nobody', 'nofunc', 'died')
Row = collections.namedtuple('Row', 'verdict compared wrong kinds firsts words')
def parse(text, void=()):
    """{address: Row} of the judge's output with ORA_KINDS=1 and ORA_CASE_SHOW, all seeds together. kinds counts the SHOWN cases; firsts = the judge's own list of first differences"""
    import accepted
    res = {}; case = None; shown = collections.Counter(); words = set()
    def put():
        if case:
            k = of_case(case, case[0] in void)
            if k: shown[k] += 1; words.update(accepted.of_case(case))
    for l in text.splitlines():
        m = re.match(r'=== case show fn ([0-9A-F]{8}) ', l)
        if m: put(); case = [m[1]]; continue
        f = l.split('\t')
        if len(f) >= 5 and re.fullmatch(r'[0-9A-F]{8}', f[0]) and f[3] in ANSWERS:   # not the heap findings, which begin with the address, too
            put(); case = None; n = int(f[4]) if f[4].strip().isdigit() else 0; d = f[5] if len(f) > 5 else ''; m = re.match(r'(\d+) of (\d+):', d)
            old = res.get(f[0], Row('', 0, 0, collections.Counter(), set(), set())); kinds = collections.Counter()
            if f[3] in ('diff', 'crash', 'abi'):
                kinds = shown.copy(); seen = bool(shown)
                for count, k, example in re.findall(r'<(\d+)> (.*?) \{case \d+: ([^{}]*)\}', d):   # also the cases after the last one shown
                    k1 = verdict_kind(example, f[0] in void)
                    if not seen: kinds['unknown' if k1 in ('small', 'no result') else k1] += int(count)   # no case was shown: what lies behind a small first difference is not known
                    else: kinds[k1] += 0
                    old.firsts.add(accepted.plain(re.sub(r'(= )[0-9A-F]{8}|\(block at .*?\)', '', k)) if REFUSED not in k else 'refused')
                if not kinds: kinds['unknown'] += 1
            rank = ('', 'nocase', 'equal', 'diff', 'abi', 'crash', 'died')
            v = f[3] if rank.index(f[3] if f[3] in rank else 'died') > rank.index(old.verdict if old.verdict in rank else 'died') else old.verdict
            res[f[0]] = Row(v, old.compared + n, old.wrong + (int(m[1]) if m else n if f[3] in ('diff', 'crash', 'abi') else 0), old.kinds + kinds if kinds else old.kinds, old.firsts, old.words | words if kinds else old.words)
            for k in kinds:                                            # Counter addition drops the zeroes: a kind seen only in the list counts as one case
                if k not in res[f[0]].kinds: res[f[0]].kinds[k] = 1
            shown.clear(); words = set(); continue
        if case is not None: case.append(l)
    return res
def alike(now, before):
    """the installed build has the fault, too: same verdict, no kind that it does not have, and not clearly more cases"""
    if before is None or before.verdict != now.verdict or not before.compared or now.firsts - before.firsts or not now.firsts: return False
    if any(k not in before.kinds for k in now.kinds): return False
    return now.wrong / max(now.compared, 1) <= 1.5 * before.wrong / before.compared + FEW
def called(now, accepted_kinds=None):
    """the difference belongs to an accepted row that this one calls: every first difference and every differing word is on the list, as a word of a global object"""
    import accepted
    if accepted_kinds is None: accepted_kinds = set().union(*accepted.load().values())
    mine = {'first: ' + k for k in now.firsts} | now.words
    return bool(now.firsts and now.words) and all('object of global' in k and k in accepted_kinds for k in mine)
def weigh(va, now, before=None, by_hand=False, code=('unknown', '')):
    """(stops a release, kind, text with the counts)"""
    if now is None or now.verdict in ('', 'died'): return True, 'unknown', 'no answer of the judge'
    if now.verdict == 'equal': return False, 'equal', 'equal alone (%d cases, three seeds)' % now.compared
    if now.verdict == 'nocase' or not now.compared: return False, 'nocase', 'nothing compared'
    share = now.wrong / now.compared; seen = sum(now.kinds.values()) or 1; part = {k: share * c / seen for k, c in now.kinds.items()}
    text = '%s %d of %d cases (%s)' % (now.verdict, now.wrong, now.compared, ', '.join('%s %d' % x for x in now.kinds.most_common()))
    hard = [k for k in WORST[:4] if part.get(k)] + (['crash'] if by_hand and part.get('refused') else [])
    if by_hand and hard == ['crash'] and 'crash' not in part: text += '; the owner refuses a start made by hand'
    if now.verdict == 'abi' and not alike(now, before): return True, 'unknown', text
    if not hard: return False, next(k for k in WORST[4:] if part.get(k)), text
    if hard == ['number'] and part['number'] <= FEW: return False, 'number', text
    if not by_hand and called(now): return False, 'accepted', text
    if code[0] == 'same': return False, 'unchanged', text + '; code as in the installed build, ' + code[1]
    if code[0] == 'changed': text += '; look at ' + code[1]
    if alike(now, before): return False, 'installed', text + '; installed build %d of %d' % (before.wrong, before.compared)
    if 'unknown' not in hard and not by_hand and sum(part.get(k, 0) for k in hard) <= FEW: return False, '1 %', text
    return True, hard[0], text

def ledger(old, build, small, rows_run):
    """the list "open, small" after this build: (lines, number, new addresses, text for the verdict). Rows of this run are replaced, the others stay"""
    keep = {l.split('\t')[0]: l for l in old if l.strip() and l[0] != '#'}; before = set(keep)
    since = {a: (l.split('\t') + ['?'] * 5)[4] for a, l in keep.items()}
    for a in rows_run: keep.pop(a, None)
    for a, name, kind, text in small: keep[a] = '\t'.join((a, name, kind, text, since.get(a, build)))
    new = sorted(a for a in keep if a not in before); rise = len(keep) - len(before)
    words = '%d rows in "open, small" (%+d)%s%s' % (len(keep), rise, ': new ' + ' '.join('%s %s' % (a, keep[a].split('\t')[2]) for a in new[:12]) + (' ...' if len(new) > 12 else '') if new else '',
                                                     '; RISE of more than %d in one build' % RISE if rise > RISE else '')
    return [keep[a] for a in sorted(keep)], len(keep), new, words

MODF = 'src/x64/clean/MOD_CHANGES.tsv'
def mod_lines(text):
    """{address: [fields]} of MOD_CHANGES.tsv"""
    out = collections.defaultdict(list)
    for l in (text or '').split('\n'):
        f = l.rstrip('\r').split('\t')
        if len(f) >= 8 and re.fullmatch(r'[0-9A-F]{8}', f[0]): out[f[0]].append(f)
    return out
def deliberate(now, lines, prove):
    """(covered, why not): prove(fields) = None or what is wrong with the proof"""
    if not lines: return False, 'no MOD_CHANGES line'
    # a removed function (kind removal, B10.107): its body is game::removedRow, which stops the game by name. That stop is the only crash on purpose, and only
    # when every first difference is it: a fault, a divide or another stop of the same row still stops a release
    removed = all((f + [''] * 9)[2] == 'removal' for f in lines) and bool(now and now.firsts) and all(STOPPED in x for x in now.firsts)
    if now is None or now.verdict not in ('diff',) + (('crash',) if removed else ()): return False, 'a %s is never on purpose' % (now.verdict if now else 'missing answer')
    if 'unknown' in now.kinds or ('crash' in now.kinds and not removed) or not now.firsts: return False, 'a difference the judge cannot read is never on purpose'
    covered, why = set(), []
    for f in lines:
        f = f + [''] * (9 - len(f))
        if f[2] == 'exe': why.append('kind exe'); continue
        if not f[5].strip() or f[5].strip() == '-': why.append('no switch'); continue
        if not f[7].strip(): why.append('no proof'); continue
        if not f[8].strip(): why.append('no judge column'); continue
        wrong = prove(f)
        if wrong: why.append('proof: ' + wrong); continue
        covered |= {x.strip() for x in f[8].split(' | ') if x.strip()}
    left = sorted(now.firsts - covered)
    if covered and not left: return True, ''
    return False, '; '.join(why) if not covered else 'not covered: ' + ' | '.join(left[:3]) + (' ...' if len(left) > 3 else '')
def known_links(known, mods):
    """known.tsv lines that point at a MOD_CHANGES line that is not there"""
    return ['%s points at MOD_CHANGES %s, which has no line' % (l.split('\t')[0], x) for l in known.split('\n') if l.strip() and l[0] != '#'
            for x in re.findall(r'MOD_CHANGES ([0-9A-F]{8})', l) if x not in mods]
class GitTree:
    """the files of the judged commit, for guard_proofs.prove"""
    def __init__(self, tree, rev): self.tree, self.rev, self.kept = tree, rev, {}
    def read(self, path):
        if path not in self.kept:
            r = subprocess.run(['git', '-C', self.tree, 'show', '%s:%s' % (self.rev, path)], capture_output=True)
            self.kept[path] = r.stdout.decode('utf-8', 'replace') if r.returncode == 0 else None
        return self.kept[path]
def prover(tree):
    sys.path.insert(0, os.path.join(HERE, '..', '..', 'checks')); import guard_proofs as g
    ini = g.switches(tree.read(g.INI)); names = g.names_of(tree)
    return lambda f: g.prove(tree, int(f[0], 16), f[7], ini, names)

def new_rows(bad, judge, installed, tree, rev, path=None, code=None):
    """(rows that stop a release, rows for the list): bad = the red rows of U3 as lists of fields; judge(build, rows) = the output of both seeds and kinds; installed = the build of the installed release or None; code = {row: (same | changed | unknown, what)} against it"""
    rows = sorted({b[0] for b in bad}); void = void_rows(path); hand = starts(tree, rev)
    now = parse(judge(rev_name(rev), rows), void); before = parse(judge(installed, rows), void) if installed else {}
    stop = []; small = []; git = GitTree(tree, rev); mods = mod_lines(git.read(MODF)); prove = None
    for b in bad:
        red, kind, text = weigh(b[0], now.get(b[0]), before.get(b[0]), b[0] in hand, (code or {}).get(b[0], ('unknown', '')))
        if red and b[0] in mods:
            prove = prove or prover(git); ok, why = deliberate(now.get(b[0]), mods[b[0]], prove)
            if ok: red, kind, text = False, 'deliberate', text + '; on purpose: ' + mods[b[0]][0][3][:120]
            else: text += '; MOD_CHANGES has a line, but ' + why
        if b[3] == 'nocase' and kind in ('equal', 'nocase'): kind, text = 'nocase', 'nothing compared in the gate; alone: ' + text
        (stop if red else small).append((b, kind, text))
    return stop, small
def rev_name(rev): return 'g_' + rev

def selftest():
    show = '=== case show fn %s X case %d, 24 bit\n'
    def row(va, verdict, n, body, count=None, shown=1):
        """one judged row: body = (lines of a differing case, first difference)"""
        lines, first = body; c = count or 1
        return ''.join(show % (va, i) + lines + 'verdict ' + first + '\n' for i in range(shown)) + show % (va, 99) + 'verdict equal\n' + '%s\tm\tn\t%s\t%d\t%d of %d: LIST KINDS <%d> %s {case 0: %s} case 0, 24 bit: %s\n' % (va, verdict, n, c, n, c, re.sub(r': before.*', '', first), first, first)
    end = 'end   exe returns, eax 00000000; C++ returns, eax 00000000\n'
    def word(exe, ours): return 'write * 0F803010 this+10                            before 00000000  exe %s  C++ %s\n' % (exe, ours) + end, 'memory this+10: before 00000000, exe %s, C++ %s' % (exe, ours)
    crash = (end.replace('C++ returns', 'C++ faults at address 00000008'), 'exe returns, C++ faults at address 00000008 (code 1, last exe block 414E10)')
    refuse = (end.replace('C++ returns', 'C++ stops'), 'exe returns, C++ stops: our owner code: native64: owner memory stops: effects +4 = 0F802400 invalid vector bounds (block at 0xf802220) (near 59D218)')
    A = '00401000'
    def w(text, before=None, hand=False, void=()): return weigh(A, parse(text, void).get(A), parse(before, void).get(A) if before else None, hand)[:2]
    # plants of the kinds that stop a release
    assert w(row(A, 'crash', 100, crash, 20)) == (True, 'crash'), 'planted crash'
    assert w(row(A, 'crash', 400, crash, 1), hand=True) == (True, 'crash'), 'one crash with a start by hand'
    assert w(row(A, 'crash', 30, refuse, 30), hand=True) == (True, 'crash'), 'an owner that refuses a whole object'
    assert w(row(A, 'diff', 100, word('00000001', '00000000'), 20)) == (True, 'decision'), 'planted flag'
    assert w(row(A, 'diff', 400, word('0F800400', '0F800800'), 1), hand=True) == (True, 'decision'), 'one wrong pointer with a start by hand'
    assert w(row(A, 'diff', 100, ('call  exe 00401100 ecx 00000000 args\n' + end, 'call 1: the exe calls 00401100, C++ makes no more calls'), 20)) == (True, 'decision'), 'planted order of calls'
    assert w(row(A, 'diff', 100, word('42C80000 (100)', '42CC0000 (102)'), 2)) == (True, 'number'), 'planted number: 2 % off in 2 % of the cases'
    assert w(row(A, 'diff', 100, word('3F800000 (1)', 'FF800000 (-inf)'), 2)) == (True, 'number'), 'planted infinity'
    assert w(row(A, 'diff', 100, ('', 'something this file does not know'), 1)) == (True, 'unknown'), 'an unread difference is never small'
    assert w('') == (True, 'unknown') and w('%s\tm\tn\tdied\t0\t\n' % A) == (True, 'unknown'), 'no answer is never small'
    assert w(row(A, 'diff', 100, word('42C80000 (100)', '42C80001 (100.000008)'), 50, 0)) == (True, 'unknown'), 'a small first difference without its case'
    assert w('%s\tm\tn\tdiff\t60\t20 of 60: case 0, 24 bit: memory this+4: x\n' % A) == (True, 'unknown'), 'a red line without its cases is never small'
    hidden = word('42C80000 (100)', '42C80001 (100.000008)'); hidden = ('write * 0F803020 this+20                            before 00000000  exe 00000001  C++ 00000000\n' + hidden[0], hidden[1])
    assert w(row(A, 'diff', 100, hidden, 20)) == (True, 'decision'), 'a flag behind a small number'
    # what does not stop it
    small = row(A, 'diff', 100, word('42C80000 (100)', '42C80001 (100.000008)'), 50)
    assert w(small, hand=True) == (False, 'small') and w(row(A, 'diff', 100, word('42C80000 (100)', '42CC0000 (102)'), 1), hand=True) == (False, 'number')
    assert w(row(A, 'crash', 30, refuse, 30)) == (False, 'refused') and w(row(A, 'crash', 400, crash, 1)) == (False, '1 %') and w(row(A, 'diff', 400, word('1', '0')[0:1] + ('memory this+10: before 00000000, exe 00000001, C++ 00000000',), 3)) == (False, '1 %')
    eax = (end, 'result eax: exe 080FDFE4, C++ 00000003'); assert w(row(A, 'diff', 100, eax, 20)) == (True, 'decision') and w(row(A, 'diff', 100, eax, 20), void={A}) == (False, 'no result')
    assert w('%s\tm\tn\tnocase\t0\t\n' % A) == (False, 'nocase')
    same = row(A, 'diff', 100, word('00000001', '00000000'), 20); assert w(same, same) == (False, 'installed')
    # the installed build excuses only its own fault
    assert w(row(A, 'crash', 100, crash, 20), same) == (True, 'crash'), 'worse than installed'
    assert w(row(A, 'diff', 100, word('00000001', '00000000'), 60), same) == (True, 'decision'), 'three times as many cases'
    broken = parse(row(A, 'crash', 100, crash, 20))[A]; assert weigh(A, broken, None, True, ('same', '33 functions compared'))[:2] == (False, 'unchanged') and all(weigh(A, broken, None, False, c)[0] for c in (('changed', 'ships::copyWake'), ('unknown', '')))
    assert 'look at ships::copyWake' in weigh(A, broken, None, False, ('changed', 'ships::copyWake'))[2]
    other = same.replace('this+10', 'this+14'); assert w(other, same) == (True, 'decision'), 'another place'
    # the accepted difference, seen through a caller: passes alone, not with a second word, not written by another block
    online = ('write * 0F8060E0 object of global E198B4, +20       before 00000008  exe 0000000F  C++ 00000010\n' + end, 'memory object of global E198B4, +20: before 00000008, exe 0000000F, C++ 00000010; the exe writes it last in block 4BEF48')
    def seen(body): return row(A, 'diff', 100, body, 20).replace('<20> memory object of global E198B4, +20 ', '<20> memory object of global E198B4, +20; the exe writes it last in block 4BEF48 ')
    assert w(seen(online)) == (False, 'accepted'), w(seen(online))
    assert w(seen((online[0].replace(end, word('00000001', '00000000')[0]), online[1]))) == (True, 'decision'), 'a second word behind the accepted one'
    assert w(seen(online).replace('4BEF48', '4BEF99')) == (True, 'decision') and w(seen((online[0].replace('C++ 00000010', 'C++ 00000011'), online[1]))) == (True, 'decision'), 'another block, another value'
    # the list
    old = ['# head', A + '\tn\tsmall\tx\tB1', '00402000\tn\t1 %\tx\tB1']
    lines, n, new, words = ledger(old, 'B2', [('00403000', 'n', 'nocase', 'x')], {A, '00403000'}); assert n == 2 and new == ['00403000'] and 'new 00403000' in words and 'RISE' not in words and lines[0].startswith('00402000')
    assert 'RISE' in ledger(old, 'B2', [('0050%04X' % i, 'n', 'nocase', 'x') for i in range(11)], set())[3], 'a rise of more than 10 rows must be shown'
    here = os.path.join(HERE, '..', '..', '..'); hand = starts(here, 'HEAD'); assert len(hand) > 50 and '00424C40' in hand, 'no starts by hand found'
    assert '005ED450' in void_rows()
    # the whole way of U3, with the judge replaced: a crash stops, a fault of the installed build and a row without cases go to the list, a row without an answer stops
    B = '00402000'; C = '00403000'; D = '00404000'; said = {'g_new': row(A, 'crash', 100, crash, 20) + same.replace(A, B), 'g_old': same.replace(A, B), None: ''}
    bad = [[a, 'm', 'n', v] for a, v in ((A, 'crash'), (B, 'diff'), (C, 'nocase'), (D, 'diff'))]; said['g_new'] += '%s\tm\tn\tnocase\t0\t\n' % C
    import unittest.mock as mock
    with mock.patch(__name__ + '.starts', lambda t, r: set()): stop, small = new_rows(bad, lambda b, rows: said[b], 'g_old', '', 'new'); alone = new_rows(bad, lambda b, rows: said[b], None, '', 'new')[0]
    assert [b[0][0] for b in stop] == [A, D] and [(b[0][0], b[1]) for b in small] == [(B, 'installed'), (C, 'nocase')], (stop, small)
    assert [b[0][0] for b in alone] == [A, B, D], 'without the judge of the installed release nothing is excused by it'
    # on purpose (MOD_CHANGES, 21.12): only a line with switch, proof and judge column that covers every first difference
    flag = parse(row(A, 'diff', 100, word('00000001', '00000000'), 20))[A]; first = sorted(flag.firsts)[0]; ok = lambda f: None
    line = [A, 'm', 'feature', 'on purpose', 'own/x', '[x] on=1', 'in_clean', 'x.cpp#f#return 1234567;', first]
    assert deliberate(flag, [line], ok) == (True, ''), 'a covered difference'
    assert not deliberate(flag, [], ok)[0], 'planted: no line'
    assert deliberate(flag, [line[:7] + ['', first]], ok)[1] == 'no proof', 'planted: a line without a proof'
    assert deliberate(flag, [line[:8]], ok)[1] == 'no judge column', 'planted: a line without the judge column'
    assert deliberate(flag, [line[:5] + [''] + line[6:]], ok)[1] == 'no switch', 'planted: a line without a switch'
    assert deliberate(flag, [line], lambda f: 'x.cpp has lost the code')[1].startswith('proof: '), 'planted: a proof whose code is gone'
    assert deliberate(flag, [line[:2] + ['exe'] + line[3:]], ok)[1] == 'kind exe', 'planted: a dropped change'
    assert deliberate(flag, [line[:8] + ['memory this+14: something else']], ok)[1].startswith('not covered: '), 'planted: another difference than the line covers'
    two = parse(row(A, 'diff', 100, ('write * 0F803014 this+14                            before 00000000  exe 00000001  C++ 00000000\n' + end, 'memory this+14: before 00000000, exe 00000001, C++ 00000000'), 20) + row(A, 'diff', 100, word('00000001', '00000000'), 20))[A]
    assert len(two.firsts) == 2 and not deliberate(two, [line], ok)[0], 'planted: a second difference beside the covered one'
    assert not deliberate(parse(row(A, 'crash', 100, crash, 20))[A], [line[:8] + [sorted(parse(row(A, 'crash', 100, crash, 20))[A].firsts)[0]]], ok)[0], 'planted: a crash is never on purpose'
    gone = (end.replace('C++ returns', 'C++ stops'), 'exe returns, C++ stops: our owner code: removed: 007D8330 writeRecord (network play was removed, no caller is left)')
    stopped = parse(row(A, 'crash', 100, gone, 20))[A]; dropped = [A, 'm', 'removal', 'gone', 'own/x', '[x] on=1', 'closed', 'x.cpp#f#removedRow("x");', sorted(stopped.firsts)[0]]
    assert deliberate(stopped, [dropped], ok) == (True, ''), 'a removed function stops by its name'
    assert not deliberate(stopped, [dropped[:2] + ['feature'] + dropped[3:]], ok)[0], 'planted: only a removal may stop on purpose'
    assert not deliberate(parse(row(A, 'crash', 100, crash, 20))[A], [dropped[:8] + [sorted(parse(row(A, 'crash', 100, crash, 20))[A].firsts)[0]]], ok)[0], 'planted: a removal does not excuse a fault'
    assert known_links('%s\tON PURPOSE (MOD_CHANGES 00401000, x)\n' % B, mod_lines('\t'.join(line))) == [] and known_links('%s\tON PURPOSE (MOD_CHANGES 00409999, x)\n' % B, mod_lines('\t'.join(line))), 'planted: an ON PURPOSE line that points at nothing'
    modt = '\t'.join(line) + '\n' + '\t'.join([D] + line[1:8] + ['memory this+14: something else'])
    with mock.patch(__name__ + '.starts', lambda t, r: set()), mock.patch.object(GitTree, 'read', lambda s, p: modt), mock.patch(__name__ + '.prover', lambda g: ok):
        said['g_new'] = row(A, 'diff', 100, word('00000001', '00000000'), 20) + row(D, 'diff', 100, word('00000001', '00000000'), 20)
        stop, small = new_rows([[A, 'm', 'n', 'diff'], [D, 'm', 'n', 'diff']], lambda b, rows: said[b], None, '', 'new')
    assert [(b[0][0], b[1]) for b in small] == [(A, 'deliberate')] and [b[0][0] for b in stop] == [D] and 'MOD_CHANGES has a line, but not covered' in stop[0][2], (stop, small)
    print('weigh ok: 29 plants stop a release, 11 kinds go to the list, a removed function stops on purpose'); return 0
if __name__ == '__main__':
    sys.exit(selftest() if sys.argv[1:] == ['selftest'] else (print(__doc__), 2)[1])
