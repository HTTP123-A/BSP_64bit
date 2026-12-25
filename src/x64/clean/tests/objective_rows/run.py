# run.py - rows of objectives with more than one line (own/menu/objective_rows.h): the pause menu and the result page. No game.
#   python -B src/x64/clean/tests/objective_rows/run.py [--plant] [--cxx g++]      exit 0 = all hold; --plant: every fault put in must be found
#   O1 pause menu: a page on which every text has one line stays as the game places it
#   O2 pause menu: the frame holds the longer of the two lists, is never smaller than in the layout, and ends above the title "Paused" (y 154) as long
#      as the rows leave it a place on the screen
#   O3 result page: a text of one line keeps the game's step of 20 pixels, every further line adds its own height
#   O4 result page: the lines that came are taken from the gaps, nothing else moves off the page; a gap never gets below 4 pixels (or the game's own)
#   O5 tools/loc/objective_layout.py (text_checks.py K14 measures every text of the game with it) gives the same numbers
#   O6 the game code goes through it: both screens, the help line of the objective page, and every widget the code asks for is in the stage layer
import ctypes, itertools, os, subprocess, sys
if os.name == 'nt': ctypes.windll.kernel32.SetErrorMode(3)
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path[:0] = [os.path.join(REPO, 'tools', 'loc'), os.path.join(REPO, 'tools', 'build')]
CXX = sys.argv[sys.argv.index('--cxx') + 1] if '--cxx' in sys.argv else None if os.name == 'nt' else 'g++'
PX = 720.0
LINE, TOP, HIGH, LISTS = 21.0, 40.0, 82.0, 29.0                           # Arial15 and gui_pause_objectives.lua, pixels
OWN = 'src/x64/clean/own/'
SITES = [(OWN + 'generated_menu/xmenu603120o_01.cpp', ['::menu::objective_pages::fitPauseMenu(screen);', '"HudPauseScreen_Enter", enterAndFit']),
         (OWN + 'generated_menu/xmenu62c2c0f_01.cpp', ['::menu::objective_pages::fitResultPage(u32(addressOf(rewardsScreen)));']),
         (OWN + 'menu/objective_pages.h', ['rules::pauseFrame(', 'rules::pauseRowHeight(', 'rules::scoreRowHeight(', 'rules::scoreGap(']),
         ('src/game/ui/gui/menu_parts/command_bar.h', ['"objective_helpline_Text"', 'setVisible(line, onObjectives);']),
         ('tools/loc/objective_stage.py', ['GuiScreen["objective_helpline_Text"]', '["Multiline"] = true, -- objrows'])]
GONE = [(OWN + 'generated_menu/xmenu62c2c0f_01.cpp', ['GuiText_SetEllipsizedSource(exe::GuiWidget_FindChildByName(cloneSubtree4, &local5.field_5C0'])]


def high(n): return ((n - 1) * 0.85 + 1) * LINE


def cases():
    lists = [c for n in range(4) for c in itertools.combinations_with_replacement((1, 2, 3), n)]
    out = [('P', [high(n) for n in a], [high(n) for n in b]) for a in lists for b in lists]
    out += [('R', high(n)) for n in (1, 2, 3)]
    return out + [('G', gap, more, groups) for gap in (2.0, 4.0, 27.0, 60.0, 180.0) for more in (0.0, 17.85, 71.4, 140.0, 400.0) for groups in (1, 2, 3)]


def written(c):
    n = lambda *v: ' '.join('%.9g' % (x / PX) for x in v)
    if c[0] == 'P': return 'P %s %d %s %d %s' % (n(LINE, TOP, HIGH, LISTS), len(c[1]), n(*c[1]), len(c[2]), n(*c[2]))
    if c[0] == 'R': return 'R ' + n(c[1], LINE)
    return 'G %s %d' % (n(c[1], c[2]), c[3])


def build():
    out = os.path.join(REPO, 'out', 't', 'objective_rows'); os.makedirs(out, exist_ok=True)
    src, exe = os.path.join(HERE, 'objective_rows_test.cpp'), os.path.join(out, 'objective_rows_test' + ('.exe' if os.name == 'nt' else ''))
    if CXX: cmd, env = [CXX, '-std=c++20', '-O1', '-Wall', '-Wextra', '-Werror', src, '-o', exe], None
    else:
        import toolchain
        cmd, env = [toolchain.tool('cl.exe'), '/nologo', '/std:c++20', '/EHsc', '/O1', '/W4', '/WX', '/D_CRT_SECURE_NO_WARNINGS', '/Fo' + out + '\\', '/Fe' + exe, src], toolchain.env()
    r = subprocess.run(cmd, env=env, capture_output=True)
    if r.returncode: sys.exit('does not compile:\n' + (r.stdout + r.stderr).decode('utf-8', 'replace')[-2000:])
    return exe


def problems(exe, plant, read, OL):
    cs = cases()
    r = subprocess.run([exe] + ([plant] if plant else []), input='\n'.join(map(written, cs)) + '\n', capture_output=True, text=True)
    lines = r.stdout.split('\n')[:-1]
    if r.returncode or len(lines) != len(cs): return ['O0 the test ended with %d after %d of %d cases' % (r.returncode, len(lines), len(cs))]
    bad, near = [], lambda a, b: abs(a - b) < 0.02
    for c, text in zip(cs, lines):
        got = [float(x) for x in text.split()]
        if c[0] == 'P':
            changes, top, height = bool(got[0]), got[1] * PX, got[2] * PX
            one, need = all(h == LINE for h in c[1] + c[2]), max(sum(h + 2 for h in x) for x in c[1:]) + LISTS + 6      # 2 between two rows, 6 below the last
            if one and (changes or not near(top, TOP) or not near(height, HIGH)): bad.append('O1 %s: the page changes though nothing breaks' % (c,))
            if not one and not changes: bad.append('O2 %s: a text breaks and the page stays' % (c,))
            if not one and height < max(need, HIGH) - 0.02: bad.append('O2 %s: %.1f px high, the rows need %.1f' % (c, height, need))
            if not one and top + height > 154.02 and height <= 142: bad.append('O2 %s: the frame ends at %.1f px, under the title' % (c, top + height))
            if top < 11.98: bad.append('O2 %s: the frame begins at %.1f px' % (c, top))
            want = OL.pause_frame(c[1], c[2], LINE, TOP, HIGH, LISTS)
            if changes != want[0] or not near(top, want[1]) or not near(height, want[2]): bad.append('O5 %s: C++ %s, python %s' % (c, (changes, top, height), want))
        elif c[0] == 'R':
            row = got[0] * PX
            if not near(row, 20 + c[1] - LINE): bad.append('O3 a text %.1f px high gets a row of %.1f px' % (c[1], row))
            if not near(row, OL.score_row(c[1], LINE)): bad.append('O5 row %s: C++ %.2f, python %.2f' % (c, row, OL.score_row(c[1], LINE)))
        else:
            gap = got[0] * PX
            _, before, more, groups = c
            if gap < min(before, 4) - 0.02: bad.append('O4 %s: a gap of %.1f px' % (c, gap))
            if gap > min(before, 4) + 0.02 and not near(gap * (groups + 1) + more, before * (groups + 1)): bad.append('O4 %s: the page gets %.1f px longer' % (c, gap * (groups + 1) + more - before * (groups + 1)))
            if not near(gap, OL.score_gap(before, more, groups)): bad.append('O5 gap %s: C++ %.2f, python %.2f' % (c, gap, OL.score_gap(before, more, groups)))
    bad += ['O6 %s: lost "%s"' % (f, w) for f, want in SITES for w in want if w not in read(f)]
    return bad + ['O6 %s: still has "%s"' % (f, w) for f, old in GONE for w in old if w in read(f)]


def main():
    import objective_layout as OL
    texts = {f: open(os.path.join(REPO, f), encoding='utf-8').read() for f, _ in SITES + GONE}
    exe = build()
    bad = problems(exe, None, texts.get, OL)
    for b in bad[:12]: print('FAIL', b)
    if bad: return 1
    print('objective_rows OK: %d cases, the C++ and tools/loc/objective_layout.py agree' % len(cases()))
    if '--plant' not in sys.argv: return 0
    ok = True
    def judge(name, rule, found):
        nonlocal ok
        hit = [b for b in found if b.startswith(rule)]
        print('  plant %-12s %s' % (name, 'caught: ' + hit[0][:110] if hit else 'NOT CAUGHT')); ok &= bool(hit)
    for name, rule in (('glued', 'O2'), ('oneline', 'O2'), ('primaryonly', 'O2'), ('sum', 'O2'), ('title', 'O2'), ('rowstep', 'O3'), ('gap', 'O4')):
        judge(name, rule, problems(exe, name, texts.get, OL))
    class Other: pause_frame, score_row, score_gap = staticmethod(OL.pause_frame), staticmethod(lambda h, line: 20.0), staticmethod(OL.score_gap)
    judge('python', 'O5', problems(exe, None, texts.get, Other))
    for f, want in SITES:
        for w in want:
            if not any(b.startswith('O6') for b in problems(exe, None, lambda g: texts[g].replace(w, '') if g == f else texts[g], OL)): print('  site plant NOT CAUGHT: %s "%s"' % (f, w)); ok = False
    return 0 if ok else 1


sys.exit(main())
