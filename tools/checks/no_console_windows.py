"""no_console_windows.py [ROOT] : our tools must never show a console window on the PC a person works at.  exit 0 = clean.
Flags (git-tracked files under tools/, or ROOT):
  .py   a line that sets DETACHED_PROCESS / CREATE_NEW_CONSOLE (name, or 0x8 / 0x10 / 0x00000008 as a creationflags value) without CREATE_NO_WINDOW (0x08000000)
        on the same line: DETACHED_PROCESS voids NO_WINDOW and leaves the child without a console, so each of its children flashes a window.
        Use creationflags=nowin.flags(...) / `import nowin` (tools/build/nowin.py) or CREATE_NO_WINDOW | CREATE_NEW_PROCESS_GROUP.
  .ps1  Start-Process without -WindowStyle Hidden (or -NoNewWindow); .sh/.bat/.cmd  `start ` that opens a window.
  A line that really starts a GUI program (the game) says `# window-ok` (or `REM window-ok`)."""
import os, re, subprocess, sys
ROOT = os.path.abspath(sys.argv[1]) if len(sys.argv) > 1 else os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
PY_BAD = re.compile(r'DETACHED_PROCESS|CREATE_NEW_CONSOLE|creationflags\s*=[^#\n]*\b0x0*(8|10)\b|\bfl\s*=\s*0x0*(8|10)\b')
PY_OK = re.compile(r'CREATE_NO_WINDOW|0x0?8000000|nowin\.flags')
SKIP = ('tools/build/nowin.py', 'tools/checks/no_console_windows.py', 'tools/_retired/')
def files():
    r = subprocess.run(['git', '-C', ROOT, 'ls-files', '-z', '--', 'tools'], capture_output=True, text=True, creationflags=0x08000000 if os.name == 'nt' else 0)
    got = [f for f in r.stdout.split('\0') if f]
    if got: return got
    return [os.path.relpath(os.path.join(d, f), ROOT).replace('\\', '/') for d, _, fs in os.walk(os.path.join(ROOT, 'tools')) for f in fs]
def check(rel):
    if rel.startswith(SKIP) or rel in SKIP: return []
    ext = os.path.splitext(rel)[1].lower(); out = []
    if ext not in ('.py', '.ps1', '.sh', '.bat', '.cmd'): return out
    try: lines = open(os.path.join(ROOT, rel), encoding='utf-8', errors='replace').read().splitlines()
    except OSError: return out
    for n, l in enumerate(lines, 1):
        if 'window-ok' in l: continue
        if ext == '.py':
            code = re.sub(r'\s#.*$', '', l) if not l.lstrip().startswith('#') else ''
            if PY_BAD.search(code) and not PY_OK.search(code): out.append((rel, n, 'DETACHED/NEW_CONSOLE without CREATE_NO_WINDOW', l.strip()[:110]))
        elif ext == '.ps1':
            if l.lstrip().startswith('#'): continue
            code = re.sub(r'\s#.*$', '', l); k = n   # a backtick-continued statement is one line
            while code.rstrip().endswith('`') and k < len(lines): code += ' ' + lines[k]; k += 1
            if re.search(r'\bStart-Process\b|\bsaps\b', code.split('#')[0]) and not re.search(r'-WindowStyle[\x27\x22,\s]+Hidden|-NoNewWindow', code): out.append((rel, n, 'Start-Process without -WindowStyle Hidden', l.strip()[:110]))
        else:
            if re.match(r'\s*(cmd\s+/c\s+)?start\s+(?!/b\b)', l, re.I) and not l.lstrip().startswith(('#', 'REM', '::')): out.append((rel, n, '`start` opens a window', l.strip()[:110]))
    return out
def main():
    bad = [b for f in files() for b in check(f)]
    for rel, n, why, t in bad: print('%s:%d: %s: %s' % (rel, n, why, t))
    print('no_console_windows: %d problem(s)' % len(bad)); return 1 if bad else 0
if __name__ == '__main__': sys.exit(main())
