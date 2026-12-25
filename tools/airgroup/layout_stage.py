# layout_stage.py - the layout part of the air group panel (MOD docs/proposals/airgroup_presets_1222.md; code: own/menu/airgroup_panel.cpp):
# interface/gui_support_full.lua (the Support Manager) + airgroup_back_Icon (plain black, see-through until the code shows it; the counter glass of
# before 25.12 has a silver rim that grew with the height and lay over the title and the last line)
# and twelve Text widgets airgroup_Text, airgroup_1_Text .. airgroup_11_Text (empty until the code writes them), between the support disc and the
# engine telegraph (until 25.12 it lay right of the middle: over the telegraph on a 4:3 screen).
#   python -B tools/airgroup/layout_stage.py [GAME] [OUT]     GAME default C:\BSP\BSP_Source\out\game, OUT default out/airgroup_stage
#       writes OUT/before/interface/gui_support_full.lua (as found) and OUT/overlay/interface/gui_support_full.lua (changed): a release data
#       layer, or <package>\BSP64\user\interface\ for a test package.
#   python -B tools/airgroup/layout_stage.py --check [OUT] [--game GAME] [--plant]   the overlay parses as one table, has every widget, lies on the
#       screen at 4:3 .. 21:9 and covers no part of the ship's HUD (telegraph, damage buttons, unit bar), of the support bar, the support disc
#       or the key help at 4:3 / 16:10 / 16:9; --plant: the place until 25.12 and two more bad places must be caught
# Places: SCREEN units of the game's layouts (x 0..1 over the 4:3 width, y 0..1 top down; a widget's Pos is relative to the screen's Pos),
# as tools in MOD agents/sub/wave_2012/hud_stage/make.py work them out. The screen is "WideScreenAlign Left": wider screens add room right.
import os, re, sys
REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
GAME = r'C:\BSP\BSP_Source\out\game'
FILE = os.path.join('interface', 'gui_support_full.lua')
MARK = '-- ultra mod 2026-12-22 air group panel'
LINES = 12                                                              # kLines of airgroup_panel.cpp
X0, Y0, W, PITCH, H = 0.297, 0.625, 0.445, 0.0255, 0.0301              # first line's left edge and middle, width, line pitch, line box height (Arial15)
SLOTS = 4                                                               # the most squadron slots a carrier of the game has (scenes: NumSlots 2..4)
USED = 2 + SLOTS + 2 + 1                                                # the lines that leaves: title, keys, slots, hangar, outside, message
def glass(rows): return X0 - 0.006, Y0 - PITCH * 0.7, W + 0.011, PITCH * (rows + 0.4)     # x, y, width, height; airgroup_panel.cpp sets the height
NAMES = ['airgroup_Text'] + ['airgroup_%d_Text' % i for i in range(1, LINES)]

def screen_pos(text):
    m = re.search(r'GuiScreen\["Pos"\] = \{ *(-?[\d.]+), *(-?[\d.]+)', text)
    return float(m.group(1)), float(m.group(2))

def widgets(sp):
    sx, sy = sp
    out = ('    GuiScreen["airgroup_back_Icon"] = { %s: dark ground behind the lines, shown by airgroup_panel.cpp\r\n'
           '\t    ["Pos"] = { %.6f, %.6f, -3.000000 },\r\n'
           '\t    ["Size"] = { %.6f, %.6f },\r\n'
           '\t    ["Pivot"] = { 0.000000, 0.000000 },\r\n'
           '\t    ["Color"] = { 1.000000, 1.000000, 1.000000, 0.000000 },\r\n'
           '\t    ["geOrder"] = 0,\r\n'
           '\t    ["States"] = {\r\n'
           '\t\t    [1] = {\r\n'
           '\t\t\t    ["Texture"] = "common/elements/black_bar.tga",\r\n'
           '\t\t\t},\r\n'
           '        }\r\n'
           '\t}\r\n') % (MARK, glass(LINES)[0] - sx, glass(LINES)[1] - sy, glass(LINES)[2], glass(LINES)[3])
    for i, name in enumerate(NAMES):
        out += ('    GuiScreen["%s"] = { %s: text set by airgroup_panel.cpp\r\n'
                '\t    ["Pos"] = { %.6f, %.6f, -17.000000 },\r\n'
                '\t    ["Size"] = { %.6f, %.6f },\r\n'
                '\t    ["Pivot"] = { 0.000000, 0.500000 },\r\n'
                '\t    ["Color"] = { 1.000000, 1.000000, 1.000000, 1.000000 },\r\n'
                '\t    ["geOrder"] = 1,\r\n'
                '\t    ["Font"] = "Arial15",\r\n'
                '\t    ["Align"] = "Left",\r\n'
                '\t    ["Multiline"] = false,\r\n'                              # never breaks: airgroup_panel.cpp makes a wide line smaller
                '\t    ["VerticalAlign"] = "Center",\r\n'
                '\t    ["DefaultShadow"] = 0,\r\n'
                '\t    ["DefaultText"] = "",\r\n'
                '\t}\r\n') % (name, MARK, X0 - sx, Y0 + i * PITCH - sy, W, H)
    return out

def make(game, out):
    src = open(os.path.join(game, FILE), 'rb').read().decode('latin-1')
    before = src
    if MARK in src:                                                         # the game has the layer already: start from before\
        prev = os.path.join(out, 'before', FILE)
        if not os.path.exists(prev): sys.exit('layout_stage: %s already has the panel and %s is missing' % (FILE, prev))
        before = open(prev, 'rb').read().decode('latin-1')
    nl = '\r\n' if '\r\n' in before else '\n'
    text = before.rstrip() + nl + widgets(screen_pos(before)).replace('\r\n', nl)
    for sub, body in (('before', before), ('overlay', text)):
        p = os.path.join(out, sub, FILE)
        os.makedirs(os.path.dirname(p), exist_ok=True)
        open(p, 'wb').write(body.encode('latin-1'))
    print('layout_stage: %s -> %s (%d widgets)' % (FILE, os.path.join(out, 'overlay', FILE), len(NAMES) + 1))

# what stands on the screen with the Support Manager of a ship: layouts of the game that the check reads (gui_support_infopanel's texts have boxes
# much wider than their words, so its name plate is one of the measured ones)
AROUND = ('gui_ship.lua', 'gui_ship_damage.lua', 'gui_unit.lua')
# parts whose place the game works out in code: measured on pictures of a flight, 1024x768 (24.12); x0, y0, x1, y1 in SCREEN units, "Left"
MEASURED = {'support disc': (0.0, 0.60, 0.284, 0.88), 'name plate of the carrier': (0.0, 0.896, 0.360, 0.95), 'key help': (0.0, 0.40, 0.356, 0.600)}
SIZES = ((1024, 768), (1280, 960), (1280, 800), (1920, 1200), (1280, 720), (1920, 1080))

def covered(text, game):
    """what the panel (as high as a carrier with SLOTS slots makes it) covers"""
    sys.path.insert(0, os.path.join(REPO, 'tools', 'hud'))
    import hud_layout as L, tempfile
    with tempfile.TemporaryDirectory() as d:
        p = os.path.join(d, 'panel.lua')
        open(p, 'wb').write(text.encode('latin-1'))
        own = L.screen_of(p)
    atlas, bad = L.Atlas(game), []
    others = {f: L.screen_of(os.path.join(game, 'interface', f)) for f in AROUND}
    back, seen = own['widgets']['airgroup_back_Icon'], 0
    back = dict(back, size=(back['size'][0], back['size'][1] * (USED + 0.4) / (LINES + 0.4)))
    first = own['widgets'][NAMES[0]]
    if first['size'][0] > back['size'][0]: bad.append('the lines are wider than the glass')
    for w, h in SIZES:
        sc = L.Screen(w, h)
        x0, y0, x1, y1 = L.widget_box(own, back, sc, atlas)
        def test(name, b):
            if b and min(x1, b[2]) - max(x0, b[0]) > 0.5 and min(y1, b[3]) - max(y0, b[1]) > 0.5: bad.append('%dx%d: covers %s' % (w, h, name))
        for f, scr in others.items():
            for name, o in scr['widgets'].items():
                if o['font'] or not o['textures']: continue
                b = L.widget_box(scr, o, sc, atlas)
                if not b: bad.append('%s %s: no picture found in %s' % (f, name, game)); continue
                seen += 1
                test(f + ' ' + name, b)
        left = sc.shift('Left')
        for name, m in MEASURED.items():
            test(name, (sc.left + (m[0] + left) * sc.unit, sc.top + m[1] * sc.fh, sc.left + (m[2] + left) * sc.unit, sc.top + m[3] * sc.fh))
    if seen < 6 * len(SIZES): bad.append('only %d parts of the HUD found in %s' % (seen, game))
    return bad

def faults(text, game):
    wrong = ['missing %s' % n for n in NAMES + ['airgroup_back_Icon'] if 'GuiScreen["%s"]' % n not in text]
    if text.count('["Multiline"] = false') < len(NAMES): wrong.append('a line of the panel may break in two (Multiline)')
    depth = 0
    for ch in re.sub(r'"(?:\\.|[^"\\])*"|--[^\n]*', '', text):
        depth += ch == '{'
        depth -= ch == '}'
        if depth < 0: wrong.append('a } too many'); break
    if depth: wrong.append('braces do not close (%d open)' % depth)
    for aspect in (4 / 3, 16 / 10, 16 / 9, 21 / 9):                         # Left aligned: the 4:3 box is the left part of a wider screen
        if X0 < 0 or X0 + W > 1.0 + (aspect / (4 / 3) - 1.0) or Y0 - PITCH < 0 or Y0 + PITCH * LINES > 1.0: wrong.append('off screen at %.2f' % aspect)
    return wrong if wrong else covered(text, game)

def check(out, game, plant=False):
    global X0, Y0, W
    p = os.path.join(out, 'overlay', FILE)
    text = open(p, 'rb').read().decode('latin-1')
    wrong = faults(text, game)
    if wrong: print('FAIL layout_stage: ' + '; '.join(wrong[:12])); return 1
    print('layout_stage: %s parses, %d widgets, on screen at 4:3 .. 21:9, clear of the HUD at 4:3 / 16:10 / 16:9' % (p, len(NAMES) + 1))
    if not plant: return 0
    before = text[:text.index('    GuiScreen["airgroup_back_Icon"]')]
    good, missed = (X0, Y0, W), 0
    for name, place in (('until 25.12 (telegraph)', (0.525, 0.589, 0.465)), ('over the disc', (0.25, 0.625, 0.445)), ('over the key help', (0.297, 0.590, 0.445))):
        X0, Y0, W = place
        bad = faults(before + widgets(screen_pos(before)), game)
        print('plant %-24s -> %s' % (name, 'caught: ' + bad[0] if bad else 'NOT CAUGHT')); missed += not bad
    X0, Y0, W = good
    bad = faults(text.replace('["Multiline"] = false', '["Multiline"] = true', 1), game)
    print('plant %-24s -> %s' % ('a line that breaks', 'caught: ' + bad[0] if bad else 'NOT CAUGHT')); missed += not bad
    return 1 if missed else 0

def main():
    argv = sys.argv[1:]
    game = GAME
    if '--game' in argv: i = argv.index('--game'); game = argv[i + 1]; del argv[i:i + 2]
    args = [a for a in argv if not a.startswith('--')]
    stage = os.path.join(REPO, 'out', 'airgroup_stage')
    if '--check' in argv: return check(args[0] if args else stage, game, '--plant' in argv)
    make(args[0] if args else GAME, args[1] if len(args) > 1 else stage)
    return check(args[1] if len(args) > 1 else stage, args[0] if args and '--game' not in sys.argv else game)

if __name__ == '__main__':
    sys.exit(main())
