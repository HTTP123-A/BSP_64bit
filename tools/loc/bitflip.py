"""bitflip.py - finds lines damaged by faulty memory: a line that differs from the line of another version only in single flipped bits is no edit.

  python -B tools/loc/bitflip.py BASE [REV] [-- path ...]     every changed file between two commits (REV default: the working tree)
  python -B tools/loc/bitflip.py --plant

24.12: a build machine with bad RAM changed 22 lines of data/loc/ja.tsv and zh-TW.tsv while they were written: "usn10.obj_h1" became "usn10.obj]h1"
(0x5f -> 0x5d), and in the texts one kanji became another, which no other check can see. An edit by a person changes digits too ("6" -> "4" is one bit):
those lines are listed as well, look at them. The memory can also hit this program itself: run it again, real damage stays; the exit code is 1 only for damage in a key, or outside digits and letters a-z."""
import collections, os, subprocess, sys

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
REPEATED = 3                                                                     # lines with the same change: a replacement, no damage
MAX = 3                                                                          # flipped bits in one line


def flips(old, new):
    """[(line before, line after, [(place, byte, byte)])] of two versions (bytes)"""
    a, b = old.split(b'\n'), new.split(b'\n')
    sa, sb = set(a), set(b)
    by = {}
    for l in b:
        if l not in sa:
            by.setdefault(len(l), []).append(l)
    out = []
    for l in a:
        for m in by.get(len(l), []) if l not in sb else []:
            if sum(p != q for p, q in zip(l, m)) <= MAX:
                d = [(i, p, q) for i, (p, q) in enumerate(zip(l, m)) if p != q]
                if all(bin(p ^ q).count('1') == 1 for _, p, q in d):
                    out.append((l, m, d))
    return out


def is_edit(l, m, d):
    """a digit for a digit, or a letter for a letter, behind the key column: a person may have done it"""
    word = lambda c: chr(c).isdigit() or (c < 128 and chr(c).isalpha())
    return all(word(p) and word(q) and chr(p).isdigit() == chr(q).isdigit() and i > l.find(b'\t') for i, p, q in d)


def around(l, x):
    """the change with the bytes before it: the same one in many lines is a spelling that was replaced everywhere; damage does not repeat itself"""
    return l[max(0, x[0] - 9):x[0] + 1], x[2]


def git(*a):
    return subprocess.run(['git', '-C', REPO] + list(a), capture_output=True, check=True).stdout


def main():
    if '--plant' in sys.argv:
        old = 'mp01.obj_h1\t6a441a0d\t日本の輸送船団を撃滅せよ！\nmp01.obj_p1\tabc\tSink 6 ships\n'.encode()
        key = old.replace(b'obj_h1', b'obj]h1')
        k = old.index('撃'.encode()) + 1
        text = old[:k] + bytes([old[k] ^ 2]) + old[k + 1:]
        edit = old.replace(b'Sink 6', b'Sink 4')
        ok = True
        for name, new, want in (('key', key, False), ('kanji', text, False), ('edit', edit, True)):
            f = flips(old, new)
            good = len(f) == 1 and is_edit(*f[0]) == want
            ok &= good
            print('  plant %-6s %s' % (name, ('taken as an edit' if want else 'caught') if good else 'NOT CAUGHT'))
        return 0 if ok else 1
    args = sys.argv[1:]
    paths = args[args.index('--') + 1:] if '--' in args else []
    revs = args[:args.index('--')] if '--' in args else args
    base, rev = revs[0], revs[1] if len(revs) > 1 else None
    found = []
    names = git('diff', '--name-only', '--diff-filter=M', base, *([rev] if rev else []), '--', *paths).decode().split('\n')
    bad = 0
    for n in filter(None, names):
        new = git('show', '%s:%s' % (rev, n)) if rev else open(os.path.join(REPO, n), 'rb').read()
        found += [(n, l, m, d) for l, m, d in flips(git('show', '%s:%s' % (base, n)), new)]
    same = collections.Counter(k for _, l, _, d in found for k in {around(l, x) for x in d})
    for n, l, m, d in found:
        e = is_edit(l, m, d) or all(same[around(l, x)] >= REPEATED or is_edit(l, m, [x]) for x in d)
        bad += not e
        print('%s %s: %s | %s' % ('edit?  ' if e else 'DAMAGE ', n, m[:60].decode('utf-8', 'replace'), ' '.join('@%d %02x->%02x' % x for x in d)))
    print('%d files, damaged lines: %d' % (len([n for n in names if n]), bad))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
