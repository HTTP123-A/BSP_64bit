"""judge_pin.py (poison1219 19.12): the gate's judge must be built with the judge rules of the TREE, not with whatever big has deployed.
Bug class: the repo's judge/build_judge.sh named o4fs30 from 18.12 on, but the gate ran big's own copy of build_judge.sh (default o4fs27) - every gate since judged
without the o4fs28..30 rules, and gate1095 took the difference for an rdtsc effect (23 POISON-RDTSC rows). gate.py U1 now uploads the tree's build_judge.sh and
checks the result here:
  (1) judge.cmd of the build names the objects dir that the tree's build_judge.sh has as its default (O=${O4FS:-$JD/o4fsNN});
  (2) that dir's SOURCE.txt (written by judge/mk_o4fs.sh) lists the base and the md5 of each eps patch of judge/o4fs.txt, as the patch files are in the tree.
problems(...) returns a list of texts (empty = pinned). python -B judge_pin.py --selftest: planted stale judges must fail."""
import hashlib, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); JUDGE = os.path.normpath(os.path.join(HERE, '..', 'judge'))
def tree_default(bj_text):
    m = re.search(r'O=\$\{O4FS:-\$JD/(o4fs\d+)\}', bj_text); return m[1] if m else None
def recipe(text, name):
    for l in text.splitlines():
        if l.startswith('#') or not l.strip(): continue
        f = l.split('\t')
        if f[0] == name: return f[1], f[2].split()
    return None
def expected_source(judge_dir, name, read=None):   # read(relative path under judge/) -> bytes; default: the files on disk (gate.py passes git show REV:...)
    read = read or (lambda rel: open(os.path.join(judge_dir, rel), 'rb').read())
    r = recipe(read('o4fs.txt').decode('utf-8'), name)
    if not r: return None
    lines = ['base ' + r[0]]
    for p in r[1]:
        b = read('eps/' + p)   # 21.12: the bytes exactly as git stores them (.gitattributes * -text), as mk_o4fs.sh hashes the uploaded file; the old CRLF->LF here made the pin refuse
                               # every o4fs53+ (patch_freshlive.py is stored with CRLF: SOURCE.txt ff3b6a8e.., pin wanted 50fd12bc..), B10.107 gate INFRA
        lines.append(hashlib.md5(b).hexdigest() + ' ' + p)
    return lines
def starts_sum(files):
    """md5 (8 hex) of the tree's hand start states as build_judge.sh sums them: `cat starts/*.cpp starts/*.h | md5sum` in the C locale (cpp files first, each group by name); files = {name: bytes}, LF."""
    cpp = sorted(n for n in files if n.endswith('.cpp') and n.startswith('setup_')); hh = sorted(n for n in files if n.endswith('.h'))
    if not any(n.startswith('setup_') and n.endswith('.cpp') for n in files): return 'none'
    h = hashlib.md5()
    for n in sorted(n for n in files if n.endswith('.cpp')) + hh: h.update(files[n].replace(b'\r\n', b'\n'))
    return h.hexdigest()[:8]
def problems(bj_text, judge_cmd, source_txt, expected, starts=None):
    out = []; want = tree_default(bj_text)
    if not want: return ['the tree\'s build_judge.sh names no default objects dir (O=${O4FS:-$JD/o4fsNN})']
    m = re.search(r'o4fs=\S*/(o4fs\d+)\b', judge_cmd or '')
    if not m: out.append('judge.cmd names no o4fs dir (%r)' % (judge_cmd or '')[:80])
    elif m[1] != want: out.append('judge linked with %s, the tree\'s build_judge.sh says %s (stale deployed build_judge.sh?)' % (m[1], want))
    if starts is not None:   # crit5_1219: the hand start states of judge/starts (fake renderer, mesh destructor ...) are part of the judge: judge.cmd carries their md5 (build_judge.sh: starts=NNNNNNNN)
        m2 = re.search(r'\bstarts=(\S+)', judge_cmd or '')
        if not m2: out.append('judge.cmd has no starts= field (a build_judge.sh without the tree\'s hand start states: the starts rows are judged from made-up states again)')
        elif m2[1] != starts: out.append('judge linked with hand start states %s, the tree\'s judge/starts are %s (stale upload, or a start that does not compile)' % (m2[1], starts))
    if expected is None: out.append('judge/o4fs.txt has no recipe for %s' % want)
    elif [l.strip() for l in (source_txt or '').splitlines() if l.strip()] != expected:
        out.append('%s/SOURCE.txt on big does not match the tree\'s patches (rebuild it: judge/mk_o4fs.sh %s %s)' % (want, want[4:], ' '.join(x.split()[1] for x in expected[1:])))
    return out
if __name__ == '__main__' and '--selftest' in sys.argv:
    bj = 'O=${O4FS:-$JD/o4fs31}; AO=$A/o;'
    exp = ['base ora_fs28', '0123 patch_a.py', '4567 patch_b.py']
    good_cmd = 'o4fs=/home/x/autocpp_judge/o4fs31 core=/c/core_trap.a e08 cov=o_cov_trap'; good_src = 'base ora_fs28\n0123 patch_a.py\n4567 patch_b.py\n'
    assert problems(bj, good_cmd, good_src, exp) == [], problems(bj, good_cmd, good_src, exp)
    assert problems(bj, good_cmd.replace('o4fs31', 'o4fs27'), good_src, exp), 'planted: judge from big\'s stale build_judge.sh (o4fs27) must FAIL'
    assert problems(bj, good_cmd, good_src.replace('4567', '9999'), exp), 'planted: a patch changed in the tree but o4fs31 not rebuilt must FAIL'
    assert problems(bj, good_cmd, '', exp), 'planted: o4fs31 never built on big (no SOURCE.txt) must FAIL'
    assert problems('O=$JD/o4fs31', good_cmd, good_src, exp), 'no default in build_judge.sh must FAIL'
    import hashlib as _h; crlf = b'x = 1\r\ny = 2\r\n'; files = {'o4fs.txt': b'o4fs31\tora_fs28\tpatch_c.py\n', 'eps/patch_c.py': crlf}   # planted 21.12: a patch stored with CRLF is hashed as stored (mk_o4fs.sh md5sum of the file)
    e2 = expected_source(None, 'o4fs31', files.__getitem__); built = 'base ora_fs28\n%s patch_c.py\n' % _h.md5(crlf).hexdigest()
    assert problems(bj, good_cmd, built, e2) == [], 'planted: a CRLF-stored patch hashed as mk_o4fs.sh hashes it must PASS: %s' % problems(bj, good_cmd, built, e2)
    assert problems(bj, good_cmd, 'base ora_fs28\n%s patch_c.py\n' % _h.md5(crlf.replace(b'\r\n', b'\n')).hexdigest(), e2), 'planted: a SOURCE.txt of other bytes (CR dropped) must FAIL'
    sf = {'setup_00AAAAAA.cpp': b'A\n', 'setup.h': b'H\n'}; ss = starts_sum(sf); gc = good_cmd + ' starts=' + ss
    assert problems(bj, gc, good_src, exp, ss) == [], problems(bj, gc, good_src, exp, ss)
    assert problems(bj, good_cmd, good_src, exp, ss), 'planted: a judge built without the starts field must FAIL'
    assert problems(bj, good_cmd + ' starts=none', good_src, exp, ss), 'planted: starts not uploaded (none) must FAIL'
    assert problems(bj, gc, good_src, exp, starts_sum({'setup_00AAAAAA.cpp': b'B\n', 'setup.h': b'H\n'})), 'planted: a changed start file but an old judge must FAIL'
    assert starts_sum({'setup.h': b'x'}) == 'none' and problems(bj, good_cmd + ' starts=none', good_src, exp, 'none') == []
    # the tree itself: its build_judge.sh default has a recipe and every patch file exists
    t = open(os.path.join(JUDGE, 'build_judge.sh'), encoding='utf-8').read(); d = tree_default(t)
    assert d and expected_source(JUDGE, d), 'tree: build_judge.sh default %s has no recipe in judge/o4fs.txt' % d
    print('judge_pin selftest ok (5 + 3 starts + 2 line-end plants; tree default %s = %d patches)' % (d, len(expected_source(JUDGE, d)) - 1))
