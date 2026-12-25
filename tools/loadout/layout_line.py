# layout_line.py - the layout part of the line of a weapon set (code: own/menu/loadout_line.cpp): interface/gui_support_full.lua (the Support
# Manager) + loadout_back_Icon (plain black, see-through until the code shows it) and one Text widget loadout_Text just over the place of the air group
# panel, to the right of the key help. Not under the panel: there the game puts the row of payload symbols (flown 25.12, the line lay on them), and right of
# the name plate stand the subtitles.
#   python -B tools/loadout/layout_line.py --from FILE OUT [--game GAME]    FILE = the gui_support_full.lua as the layers before this one leave it (the
#       air group panel's: tools/airgroup/layout_stage.py runs first; without that panel the game's own file works too)
#       writes OUT/before/interface/gui_support_full.lua and OUT/overlay/interface/gui_support_full.lua, then checks them
#   python -B tools/loadout/layout_line.py --check OUT [--game GAME] [--plant]    one table, both widgets once, one line, on the screen at 4:3 .. 21:9, clear of
#       the ship's HUD, the support disc, the name plate, the key help and the air group panel (widgets of FILE and this tool's own idea of its place)
# Places: SCREEN units as in tools/airgroup/layout_stage.py, whose measured places and HUD layouts this check uses.
import os, re, sys, tempfile
REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
for d in ('airgroup', 'hud'): sys.path.insert(0, os.path.join(REPO, 'tools', d))
import layout_stage as P
GAME, FILE, MARK = P.GAME, P.FILE, '-- ultra mod 2026-12-25 weapon set line'
TEXT_X, TEXT_Y, TEXT_W, TEXT_H = 0.380, 0.5820, 0.500, P.H                    # left edge and middle of the line, width, box height (Arial15)
# parts whose place the game works out in code, not in P.MEASURED: x0, y0, x1, y1 in SCREEN units, "Left", on pictures of a flight (1920x1080, 25.12)
SYMBOL_X, SYMBOL_Y0, SYMBOL_Y1, SYMBOL_PITCH = 0.256, 0.822, 0.878, 0.0465
def measured(_kept={}):
    if not _kept:
        import loadout_lines as T
        data = T.Data(T.TABLES); most = max(len(data.sets(c)) for c in data.planes().values())       # one symbol a set, F-15: 8
        if most < 2: sys.exit('layout_line: no plane with two sets in %s' % T.TABLES)
        _kept.update(P.MEASURED, **{'the row of payload symbols': (SYMBOL_X, SYMBOL_Y0, SYMBOL_X + SYMBOL_PITCH * (most + 1), SYMBOL_Y1),
                                    'the subtitles': (0.330, 0.895, 0.700, 0.950)})
    return _kept
BACK, TEXT = 'loadout_back_Icon', 'loadout_Text'
def glass(): return TEXT_X - 0.006, TEXT_Y - 0.0125, TEXT_W + 0.011, 0.0240    # x, y, width, height; loadout_line.cpp makes it as wide as the text

def widgets(sp):
    (sx, sy), g = sp, glass()
    return ('    GuiScreen["%s"] = { %s: dark ground behind the line, shown by loadout_line.cpp\r\n'
            '\t    ["Pos"] = { %.6f, %.6f, -3.000000 },\r\n\t    ["Size"] = { %.6f, %.6f },\r\n\t    ["Pivot"] = { 0.000000, 0.000000 },\r\n'
            '\t    ["Color"] = { 1.000000, 1.000000, 1.000000, 0.000000 },\r\n\t    ["geOrder"] = 0,\r\n'
            '\t    ["States"] = {\r\n\t\t    [1] = {\r\n\t\t\t    ["Texture"] = "common/elements/black_bar.tga",\r\n\t\t\t},\r\n        }\r\n\t}\r\n'
            '    GuiScreen["%s"] = { %s: text set by loadout_line.cpp\r\n'
            '\t    ["Pos"] = { %.6f, %.6f, -17.000000 },\r\n\t    ["Size"] = { %.6f, %.6f },\r\n\t    ["Pivot"] = { 0.000000, 0.500000 },\r\n'
            '\t    ["Color"] = { 1.000000, 1.000000, 1.000000, 1.000000 },\r\n\t    ["geOrder"] = 1,\r\n\t    ["Font"] = "Arial15",\r\n\t    ["Align"] = "Left",\r\n'
            '\t    ["Multiline"] = false,\r\n\t    ["VerticalAlign"] = "Center",\r\n\t    ["DefaultShadow"] = 0,\r\n\t    ["DefaultText"] = "",\r\n\t}\r\n') % (
            BACK, MARK, g[0] - sx, g[1] - sy, g[2], g[3], TEXT, MARK, TEXT_X - sx, TEXT_Y - sy, TEXT_W, TEXT_H)

def make(source, out):
    before = open(source, 'rb').read().decode('latin-1')
    if MARK in before: sys.exit('layout_line: %s has the line already: give the file of the layers before this one' % source)
    nl = '\r\n' if '\r\n' in before else '\n'
    for sub, body in (('before', before), ('overlay', before.rstrip() + nl + widgets(P.screen_pos(before)).replace('\r\n', nl))):
        p = os.path.join(out, sub, FILE); os.makedirs(os.path.dirname(p), exist_ok=True)
        open(p, 'wb').write(body.encode('latin-1'))
    print('layout_line: %s -> %s (2 widgets%s)' % (source, os.path.join(out, 'overlay', FILE), ', behind the air group panel' if P.MARK in before else ', no air group panel in it'))

def faults(text, game):
    wrong = ['%s is there %d times' % (n, text.count('GuiScreen["%s"]' % n)) for n in (BACK, TEXT) if text.count('GuiScreen["%s"]' % n) != 1]
    depth = 0
    for ch in re.sub(r'"(?:\\.|[^"\\])*"|--[^\n]*', '', text):
        depth += (ch == '{') - (ch == '}')
        if depth < 0: break
    if depth: wrong.append('braces do not close (%d open)' % depth)
    if wrong: return wrong
    import hud_layout as L
    with tempfile.TemporaryDirectory() as d:
        p = os.path.join(d, 'l.lua'); open(p, 'wb').write(text.encode('latin-1')); own = L.screen_of(p)
    if '["Multiline"] = false' not in text[text.index('GuiScreen["%s"]' % TEXT):]: wrong.append('the line may break in two (Multiline)')
    back, line = own['widgets'][BACK], own['widgets'][TEXT]
    if line['size'][0] > back['size'][0]: wrong.append('the line is wider than its ground')
    atlas, seen = L.Atlas(game), 0
    others = {f: L.screen_of(os.path.join(game, 'interface', f)) for f in P.AROUND}
    # the air group panel as high as a carrier with SLOTS slots and a message makes it, from this layout when it has the panel (an older place too), else where it goes
    pane = own['widgets'].get('airgroup_back_Icon')
    first, second = own['widgets'].get('airgroup_Text'), own['widgets'].get('airgroup_1_Text')
    g = P.glass(P.USED)
    for w, h in P.SIZES + ((2560, 1080),):
        sc = L.Screen(w, h); x0, y0, x1, y1 = L.widget_box(own, back, sc, atlas)
        if x0 < 0 or y0 < 0 or x1 > w or y1 > h: wrong.append('%dx%d: off the screen' % (w, h))
        def test(name, b):
            if b and min(x1, b[2]) - max(x0, b[0]) > 0.5 and min(y1, b[3]) - max(y0, b[1]) > 0.5: wrong.append('%dx%d: covers %s' % (w, h, name))
        if (w, h) not in P.SIZES: continue                                    # the measured places are of these sizes
        for f, scr in others.items():
            for name, o in scr['widgets'].items():
                if o['font'] or not o['textures']: continue
                b = L.widget_box(scr, o, sc, atlas)
                if not b: wrong.append('%s %s: no picture found in %s' % (f, name, game)); continue
                seen += 1; test(f + ' ' + name, b)
        left = sc.shift('Left')
        at = lambda m: (sc.left + (m[0] + left) * sc.unit, sc.top + m[1] * sc.fh, sc.left + (m[2] + left) * sc.unit, sc.top + m[3] * sc.fh)
        for name, m in measured().items(): test(name, at(m))
        if pane and first and second:
            pitch = second['pos'][1] - first['pos'][1]
            test('the air group panel', L.widget_box(own, dict(pane, size=(pane['size'][0], pitch * (P.USED + 0.4))), sc, atlas))
        else: test('the air group panel', at((g[0], g[1], g[0] + g[2], g[1] + g[3])))
    if seen < 6 * len(P.SIZES): wrong.append('only %d parts of the HUD found in %s' % (seen, game))
    return wrong

def check(out, game, plant):
    global TEXT_X, TEXT_Y, TEXT_W
    p = os.path.join(out, 'overlay', FILE); text = open(p, 'rb').read().decode('latin-1')
    wrong = faults(text, game)
    if wrong: print('FAIL layout_line: ' + '; '.join(wrong[:12])); return 1
    print('layout_line: %s: 2 widgets, on the screen at 4:3 .. 21:9, clear of the HUD and the air group panel at 4:3 / 16:10 / 16:9' % p)
    if not plant: return 0
    before, good, missed = text[:text.index('    GuiScreen["%s"]' % BACK)], (TEXT_X, TEXT_Y, TEXT_W), 0
    def moved(x, y, w):
        global TEXT_X, TEXT_Y, TEXT_W
        TEXT_X, TEXT_Y, TEXT_W = x, y, w
        made = before + widgets(P.screen_pos(before)); TEXT_X, TEXT_Y, TEXT_W = good; return made
    for name, t, want in (('over the air group panel', moved(good[0], 0.80, good[2]), 'air group panel'), ('over the support disc', moved(0.20, 0.80, good[2]), 'support disc'),
                          ('over the key help', moved(0.297, good[1], good[2]), 'key help'), ('on the payload symbols (until 25.12 07:00)', moved(P.X0, 0.861, P.W), 'payload symbols'),
                          ('on the subtitles', moved(good[0], 0.921, 0.35), 'subtitles'),
                          ('over the name plate', moved(P.X0, 0.905, good[2]), 'name plate'), ('over the telegraph', moved(good[0], 0.75, 0.70), 'gui_ship'),
                          ('off the screen', moved(good[0], 1.0, good[2]), 'off the screen'), ('the layer put on twice', text + widgets(P.screen_pos(before)), 'times'),
                          ('a line that breaks', text.replace('["Multiline"] = false', '["Multiline"] = true'), 'Multiline'), ('a lost }', text.rstrip()[:-1], 'braces')):
        hit = next((b for b in faults(t, game) if want in b), None)
        print('plant %-26s -> %s' % (name, 'caught: ' + hit if hit else 'NOT CAUGHT')); missed += not hit
    return 1 if missed else 0

def main():
    argv, game, source = sys.argv[1:], GAME, None
    if '--game' in argv: i = argv.index('--game'); game = argv[i + 1]; del argv[i:i + 2]
    if '--from' in argv: i = argv.index('--from'); source = argv[i + 1]; del argv[i:i + 2]
    args = [a for a in argv if not a.startswith('--')]
    if len(args) != 1 or not (source or '--check' in argv): sys.exit('layout_line.py --from FILE OUT [--game GAME] | --check OUT [--game GAME] [--plant]')
    if source: make(source, args[0])
    return check(args[0], game, '--plant' in argv)

if __name__ == '__main__': sys.exit(main())
