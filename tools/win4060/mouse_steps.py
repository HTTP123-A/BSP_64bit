"""mouse_steps.py - no flight script may aim the menu mouse by counts from a screen edge: python -B tools/win4060/mouse_steps.py [--selftest]
24.12 (B20.11c siege11 on the main PC): 'move:-5000:-5000 ... move:70:430; click' hits START in the 4:3 layout only; in the wide one (a wide desktop) the left edge lies 80 counts
further out and the click fell beside the button. The steps at:X:Y / over:WIDGET (hidden_run.ps1) steer by the game's own pointer instead.
1 rule: after a move to the edge (1000 counts or more) no relative move may follow in the same step text before the pointer is placed by at: / over:. Parking there is fine; so is a line that tests a "$..._PLANT" switch.
2 the steering itself: hidden_run.ps1 -SelfTest 2 (two screen shapes, a faster mouse, planted wrong size / covered button / missing button / half a file)."""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
STEP = re.compile(r'(?<![\w:])(move:(?:-?\d+|\$[^;:\s"\'|]+|%d):(?:-?\d+|\$[^;:\s"\'|]+|%d)|(?:at|over):[\w.%$])')


def faults(text):
    """line numbers where a relative move starts from a screen edge"""
    r = []
    for n, line in enumerate(text.splitlines(), 1):
        if '_PLANT"' in line: continue                                  # a flight script's own live plant (SIEGE_PLANT=counts)
        edge = False
        for s in STEP.findall(re.sub(r'\$\(\([^;]*?\)\)', '$x', line)):
            if not s.startswith('move:'): edge = False; continue
            far = any(re.fullmatch(r'-?\d+', v) and abs(int(v)) >= 1000 for v in s.split(':')[1:])
            if edge and not far: r.append(n); break
            edge = edge or far
    return r


def scan():
    bad = []; seen = 0
    for d, _, files in os.walk(os.path.join(ROOT, 'tools')):
        for f in files:
            if not f.endswith(('.sh', '.py', '.txt', '.ps1')) or f in ('mouse_steps.py', 'hidden_run.ps1'): continue
            p = os.path.join(d, f)
            if os.path.getsize(p) > 2000000: continue
            t = open(p, encoding='utf-8', errors='replace').read()
            if 'move:' not in t: continue
            seen += 1; bad += ['%s:%d' % (os.path.relpath(p, ROOT).replace('\\', '/'), n) for n in faults(t)]
    return seen, bad


def selftest():
    plants = ('START="move:-5000:-5000;w:0.3;move:300:300;w:0.3;move:-230:130;w:0.4;click:150"', 'at() { echo "move:-5000:-5000;w:0.2;move:$(( ($1-4)*10/13 )):$(( $2+4 ));w:0.6"; }',
              "return 'move:-5000:-5000;w:0.2;move:%d:%d;w:0.6;'%(x,y)")
    good = ('park | T_single | move:-5000:-5000;w:0.5;key:40 | 2', 'START="over:Left2_pc_FrameBox:60;click:150"', 'x | - | @510,300;mdown;move:0:25;move:0:25;mup | 2', 'move:-5000:-5000;w:1;at:0.5:0.5;move:10:0')
    return ['plant not caught: ' + p for p in plants if not faults(p)] + ['good line refused: ' + g for g in good if faults(g)]


def steering():
    """'' = the self-test passed, None = not run (no Windows here), else the fault"""
    if os.name != 'nt': return None
    r = subprocess.run(['powershell.exe', '-NoProfile', '-ExecutionPolicy', 'Bypass', '-File', os.path.join(ROOT, 'tools/win4060/hidden_run.ps1'), '-Name', 'x', '-SelfTest', '2'],
                       capture_output=True, text=True, errors='replace', creationflags=0x08000000, timeout=120)
    return '' if r.returncode == 0 and 'MOUSE SELFTEST PASS' in r.stdout else 'steering: ' + (r.stdout + r.stderr)[-700:]


if __name__ == '__main__':
    bad = selftest(); seen, found = scan()
    bad += ['%s: a mouse move counted from a screen edge (another place in the wide layout): use at:X:Y or over:WIDGET' % f for f in found]
    s = steering(); bad += [s] if s else []
    print('MOUSE STEPS ' + ('FAIL\n  ' + '\n  '.join(bad) if bad else 'PASS (%d files with moves, 3 plants caught, steering self-test %s)' % (seen, 'NOT RUN: no Windows here' if s is None else 'ok'))); sys.exit(bool(bad))
