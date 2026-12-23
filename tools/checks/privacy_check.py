"""Privacy check: no machine addresses, user or account names in tracked source (they would reach the published tree); no private audio files.
ONE implementation, three callers:
  python tools/checks/privacy_check.py            tracked tree (git grep)   <- tools/build/player.py (build gate) and publish
  python tools/checks/privacy_check.py --staged   only the lines ADDED in the index  <- tools/hooks/pre-commit
Exit 0 = clean, 1 = hit(s), 2 = could not run. docs/git_scan.md lists the names on purpose and is skipped.
Patterns: UNTRACKED privacy_patterns.local.txt (one regex per line, # comments), looked up in this checkout, then in the
main checkout (git common dir's parent), then C:/BSP/BSP_Source; the built-in list is the fallback."""
import os, re, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)).replace('\\', '/')
REPO = os.path.dirname(os.path.dirname(HERE))
SKIP = 'docs/git_scan.md'
FALLBACK = [r'10\.119\.', r'140\.118\.', r'\bngq' r'ua\b', 'M113' '09813', 'phu' 'ong@']

def git(args, cwd, binary=True):
    return subprocess.run(['git'] + args, cwd=cwd, capture_output=True, creationflags=0x08000000 if os.name == 'nt' else 0)

HOME = r'/home/[a-z][a-z0-9_-]+/'   # a home folder names an account; always on, also with a local pattern file (20/12: three scripts passed)
HOME_OK = re.compile(r'/home/x/')                                   # the made-up account of a selftest

def patterns(repo=REPO):
    dirs = [repo]
    r = git(['rev-parse', '--git-common-dir'], repo)
    if r.returncode == 0:
        c = os.path.abspath(os.path.join(repo, r.stdout.decode().strip())).replace('\\', '/')
        dirs.append(os.path.dirname(c))
    dirs.append('C:/BSP/BSP_Source')
    for d in dirs:
        f = d + '/privacy_patterns.local.txt'
        if os.path.exists(f):
            p = [l.strip() for l in open(f, encoding='utf-8') if l.strip() and not l.startswith('#')]
            if p: return p
    return FALLBACK

# private FILES (SFX_1223, 23.12): audio is never tracked. The sound layer (tools/sfx_layer) holds a friend's pack without a licence: it lives in
# D:\BSP_work\audio_1223\sfx_layer and the owner's install only. Any wave / bank / mp3 / ogg path, or a sound_layer folder, in the tree is a hit.
PRIVATE_FILE = re.compile(r'(?i)(^|/)sound_layer/|\.(wav|fsb|fev|mp3|ogg|flac|aiff?)$')

def private_files(staged, repo=REPO):
    r = git(['diff', '--cached', '--name-only', '--diff-filter=ACR'] if staged else ['ls-files'], repo)
    if r.returncode != 0: return []
    return ['%s:0: private file (audio / sound layer: never in git, tools/sfx_layer)' % f for f in r.stdout.decode('utf-8', 'replace').splitlines() if PRIVATE_FILE.search(f)]

def check(staged=False, repo=REPO):
    """returns (hits, error): hits = list of 'file:line: text' strings"""
    hits, err = check_text(staged, repo)
    return (hits + private_files(staged, repo), err) if not err else (hits, err)

def check_text(staged=False, repo=REPO):
    rx = '|'.join(patterns(repo) + [HOME])
    if not staged:
        r = git(['grep', '-nIE', rx, '--', '.', ':!' + SKIP], repo)
        if r.returncode not in (0, 1): return [], 'git grep failed: ' + r.stderr.decode('utf-8', 'replace')[:200]
        return [l for l in r.stdout.decode('utf-8', 'replace').splitlines() if re.search('|'.join(patterns(repo)), l) or re.search(HOME, HOME_OK.sub('', l))], None
    # staged: scan only the added lines of the index diff (fast, and an old hit elsewhere cannot block an unrelated commit)
    r = git(['diff', '--cached', '--no-color', '--no-ext-diff', '-U0', '--diff-filter=ACMR', '--', '.', ':!' + SKIP], repo)
    if r.returncode != 0: return [], 'git diff --cached failed: ' + r.stderr.decode('utf-8', 'replace')[:200]
    pat, hits, f, ln = re.compile(rx), [], '?', 0
    for line in r.stdout.decode('utf-8', 'replace').splitlines():
        if line.startswith('+++ '): f = line[6:] if line.startswith('+++ b/') else line[4:]; continue
        m = re.match(r'@@ -\S+ \+(\d+)', line)
        if m: ln = int(m.group(1)); continue
        if line.startswith('+') and not line.startswith('+++'):
            if pat.search(HOME_OK.sub('', line)): hits.append('%s:%d:%s' % (f, ln, line[1:]))
            ln += 1
    return hits, None

def main(argv):
    staged = '--staged' in argv
    hits, err = check(staged)
    if err: print('privacy check: ' + err, file=sys.stderr); return 2
    print('privacy %d %s' % (len(hits), 'added staged lines' if staged else 'tracked lines') + ''.join('\n  ' + h[:160] for h in hits[:10]))
    if hits: print('privacy check FAILED: %d line(s) name a machine or account. Remove them (docs/git_scan.md is the only allowed place).' % len(hits), file=sys.stderr)
    return 1 if hits else 0

if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
