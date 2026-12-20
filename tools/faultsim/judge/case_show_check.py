"""case_show_check.py DUMP [DUMP...] | --selftest : a case dump of the judge (ORA_CASE_SHOW=VA:K, judge/eps/patch_caseshow.py, o4fs41+) holds what a worker needs to
prove a C++ fix of a diff row: the case's inputs (registers, arguments, the made-up objects and their start words), the callee answers of both sides, both call logs,
how each side ended, every word either side wrote, and the verdict text. Exit 1 when a dump lacks one of these sections (or a patch emits other section names).
s2a_s1 20.12 (coordinator: 9 INIT rows of 19.12 could not be proven because the judge printed only the first diff).
Use on big:  ORA_CASE_SHOW=00781740:17 ORA_CASE_SHOW_OUT=show.txt <judge> test 00781740 --n 40 ; python3 case_show_check.py show.txt"""
import os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__))
# section -> line prefix as patch_caseshow.py prints it
NEED = [('header', '=== case show fn '), ('registers', 'in    ecx '), ('objects', 'obj   '), ('start words', 'in      +'), ('ends', 'end   exe '), ('writes', 'write '), ('verdict', 'verdict ')]
OPTIONAL = [('arguments', 'in    arg '), ('callee answers', 'ret   '), ('exe calls', 'call  exe '), ('C++ calls', 'call  C++ ')]


def cases(text):
    parts = re.split(r'(?m)^(?==== case show fn )', text)
    return [p for p in parts if p.startswith('=== case show fn ')]


def problems(text):
    cs = cases(text)
    if not cs: return ['no "=== case show fn" block (ORA_CASE_SHOW not set, wrong row, or no compared case with that number)']
    out = []
    for c in cs:
        head = c.splitlines()[0]
        lines = c.splitlines()
        for name, pre in NEED:
            if not any(l.startswith(pre) for l in lines): out.append('%s: no %s lines ("%s")' % (head, name, pre.strip()))
        # the dump must explain its own verdict: 'memory PLACE: before B, exe X, C++ Y' has the '*' write line of that place with the same three values
        v = next((l[8:] for l in lines if l.startswith('verdict ')), '')
        m = re.match(r'(?:fresh memory: )?memory (.+?): before ([0-9A-F]{8}).*?, exe ([0-9A-F]{8}).*?, C\+\+ ([0-9A-F]{8})', v)
        if m and not any(l.startswith('write *') and m[1] in l and re.search(r'before %s\b.*exe %s\b.*C\+\+ %s\b' % (m[2], m[3], m[4]), l) for l in lines):
            out.append('%s: the verdict names %s but no "write *" line shows it' % (head, m[1]))
    return out


def selftest():
    good = ('=== case show fn 00781740 initThing case 17, 53 bit\nin    ecx 0F800400  edx 00000000  esp 080FFE00\nin    arg 1 = 00000003\n'
            'obj   this            0F801000 size 310 key 0\nin      +1C   3F800000 (1)\nret   exe 00BF9410 -> eax 0F800800 (made-up answer)\ncall  exe 00BF9410 ecx 00000000 args 00000020\n'
            'call  C++ 00BF9410 ecx 00000000 args 00000020\nend   exe returns, eax 00000001; C++ returns, eax 00000001\nwrite * 0F80101C this+1C  before 00000000  exe 00000001  C++ 00000000\nverdict memory this+1C: before 00000000, exe 00000001, C++ 00000000\n')
    assert problems(good) == [], problems(good)
    for name, pre in NEED:
        planted = '\n'.join(l for l in good.splitlines() if not l.startswith(pre)) + '\n'
        assert problems(planted), 'planted: a dump without its %s section must FAIL' % name
    assert problems(good.replace('exe 00000001  C++ 00000000\nverdict', 'exe 00000002  C++ 00000000\nverdict')), 'planted: a write line that does not match the verdict must FAIL'
    assert problems(good.replace('write * 0F80101C this+1C', 'write   0F80101C this+20')), 'planted: the differing word missing from the writes must FAIL'
    assert problems(''), 'an empty dump must FAIL'
    # the patch prints exactly these section names (a renamed section in the judge must fail here, not in a worker's hands)
    pt = open(os.path.join(HERE, 'eps', 'patch_caseshow.py'), encoding='utf-8').read()
    for name, pre in NEED + OPTIONAL:
        assert '"' + pre in pt or '"' + pre.rstrip() in pt, 'patch_caseshow.py no longer prints the %s section ("%s")' % (name, pre)
    print('case_show_check selftest ok: a full dump passes, %d planted dumps (one section missing each), 2 whose writes do not explain the verdict and an empty one fail; patch_caseshow.py prints all %d sections' % (len(NEED), len(NEED + OPTIONAL)))


if __name__ == '__main__':
    a = sys.argv[1:]
    if a == ['--selftest']: selftest(); sys.exit(0)
    if not a: print(__doc__); sys.exit(2)
    bad = []
    for p in a: bad += ['%s: %s' % (p, x) for x in problems(open(p, encoding='utf-8', errors='replace').read())]
    for x in bad: print('FAIL ' + x)
    if not bad: print('case_show_check ok: %d dump(s), %d case(s), every section present' % (len(a), sum(len(cases(open(p, encoding='utf-8', errors='replace').read())) for p in a)))
    sys.exit(1 if bad else 0)
