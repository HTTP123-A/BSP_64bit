# eolcheck.py - is this checkout byte-exact? (lane D 17/12) Git for Windows defaults to core.autocrlf=true, which turned LF files into CRLF on a fresh
# PC: the overlay rules of src/x64/clean/port.py ("RULE WITHOUT ITS TEXT") and byte-identical objects then fail. .gitattributes now says "* -text"
# (git keeps the committed bytes), but a checkout made BEFORE that file arrived stays converted until it is checked out again.
#   python -B tools/build/eolcheck.py [--quiet]     exit 0 = every tracked file has its committed line ends, 1 = converted files (fix printed), 2 = no git
import os, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
FIX = ('git config core.autocrlf false\n'
       '    git rm -r --cached -q .\n'
       '    git reset --hard HEAD\n'
       '  (in the repository folder; assets\\, out\\, local.json and other untracked/ignored files stay; local EDITS of tracked files are lost)')


def git(*a):
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    try:
        import toolchain; g = toolchain.git()
    except Exception:
        g = 'git'
    return subprocess.run([g, '-C', ROOT, *a], capture_output=True, text=True, errors='replace')


def main():
    r = git('ls-files', '--eol')
    if r.returncode:
        print('eolcheck: git not usable here:', (r.stderr or '').strip()[:200]); return 2
    bad = []
    for l in r.stdout.splitlines():
        p = l.split(None, 3)
        if len(p) == 4 and p[0] in ('i/lf', 'i/mixed') and p[1] == 'w/crlf':
            bad.append(p[3].split('\t')[-1])
    ac = git('config', 'core.autocrlf').stdout.strip() or '(not set)'
    if bad:
        print('CRLF CHECKOUT: %d tracked files have CRLF line ends but are committed with LF (core.autocrlf=%s), e.g. %s.' % (len(bad), ac, ', '.join(bad[:3])))
        print('The build needs the exact committed bytes. Fix (close the game first):\n    ' + FIX)
        return 1
    if '--quiet' not in sys.argv:
        print('eolcheck: line ends as committed (core.autocrlf=%s)' % ac)
    return 0


if __name__ == '__main__':
    sys.exit(main())
