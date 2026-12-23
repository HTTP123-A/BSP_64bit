# layout_stage.py - the layout part of the air group panel (MOD docs/proposals/airgroup_presets_1222.md; code: own/menu/airgroup_panel.cpp):
# interface/gui_support_full.lua (the Support Manager) + airgroup_back_Icon (the game's dark counter glass, see-through until the code shows it)
# and ten Text widgets airgroup_Text, airgroup_1_Text .. airgroup_9_Text (empty until the code writes them), bottom right of the screen.
#   python -B tools/airgroup/layout_stage.py [GAME] [OUT]     GAME default C:\BSP\BSP_Source\out\game, OUT default out/airgroup_stage
#       writes OUT/before/interface/gui_support_full.lua (as found) and OUT/overlay/interface/gui_support_full.lua (changed): a release data
#       layer, or <package>\BSP64\user\interface\ for a test package.
#   python -B tools/airgroup/layout_stage.py --check [OUT]  the overlay parses as one table, has every widget, boxes on screen at 4:3 .. 21:9
# Places: SCREEN units of the game's layouts (x 0..1 over the 4:3 width, y 0..1 top down; a widget's Pos is relative to the screen's Pos),
# as tools in MOD agents/sub/wave_2012/hud_stage/make.py work them out. The screen is "WideScreenAlign Left": wider screens add room right.
import os, re, sys
REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
GAME = r'C:\BSP\BSP_Source\out\game'
FILE = os.path.join('interface', 'gui_support_full.lua')
MARK = '-- ultra mod 2026-12-22 air group panel'
LINES = 10
X0, Y0, W, PITCH, H = 0.525, 0.640, 0.465, 0.0255, 0.0195              # first line's left edge and middle, width, line pitch, line box height
NAMES = ['airgroup_Text'] + ['airgroup_%d_Text' % i for i in range(1, LINES)]

def screen_pos(text):
    m = re.search(r'GuiScreen\["Pos"\] = \{ *(-?[\d.]+), *(-?[\d.]+)', text)
    return float(m.group(1)), float(m.group(2))

def widgets(sp):
    sx, sy = sp
    out = ('    GuiScreen["airgroup_back_Icon"] = { %s: dark glass behind the lines, shown by airgroup_panel.cpp\r\n'
           '\t    ["Pos"] = { %.6f, %.6f, -3.000000 },\r\n'
           '\t    ["Size"] = { %.6f, %.6f },\r\n'
           '\t    ["Pivot"] = { 0.000000, 0.000000 },\r\n'
           '\t    ["Color"] = { 1.000000, 1.000000, 1.000000, 0.000000 },\r\n'
           '\t    ["geOrder"] = 0,\r\n'
           '\t    ["States"] = {\r\n'
           '\t\t    [1] = {\r\n'
           '\t\t\t    ["Texture"] = "gui/elements/counter_mid.tga",\r\n'
           '\t\t\t},\r\n'
           '        }\r\n'
           '\t}\r\n') % (MARK, X0 - 0.012 - sx, Y0 - PITCH * 0.7 - sy, W + 0.020, PITCH * (LINES + 0.4))
    for i, name in enumerate(NAMES):
        out += ('    GuiScreen["%s"] = { %s: text set by airgroup_panel.cpp\r\n'
                '\t    ["Pos"] = { %.6f, %.6f, -17.000000 },\r\n'
                '\t    ["Size"] = { %.6f, %.6f },\r\n'
                '\t    ["Pivot"] = { 0.000000, 0.500000 },\r\n'
                '\t    ["Color"] = { 1.000000, 1.000000, 1.000000, 1.000000 },\r\n'
                '\t    ["geOrder"] = 1,\r\n'
                '\t    ["Font"] = "Arial15",\r\n'
                '\t    ["Align"] = "Left",\r\n'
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

def check(out):
    p = os.path.join(out, 'overlay', FILE)
    text = open(p, 'rb').read().decode('latin-1')
    wrong = ['missing %s' % n for n in NAMES + ['airgroup_back_Icon'] if 'GuiScreen["%s"]' % n not in text]
    depth = 0
    for ch in re.sub(r'"(?:\\.|[^"\\])*"|--[^\n]*', '', text):
        depth += ch == '{'
        depth -= ch == '}'
        if depth < 0: wrong.append('a } too many'); break
    if depth: wrong.append('braces do not close (%d open)' % depth)
    for aspect in (4 / 3, 16 / 10, 16 / 9, 21 / 9):                         # Left aligned: the 4:3 box is the left part of a wider screen
        if X0 < 0 or X0 + W > 1.0 + (aspect / (4 / 3) - 1.0) or Y0 - PITCH < 0 or Y0 + PITCH * LINES > 1.0: wrong.append('off screen at %.2f' % aspect)
    if wrong: print('FAIL layout_stage: ' + '; '.join(wrong)); return 1
    print('layout_stage: %s parses, %d widgets, on screen at 4:3 .. 21:9' % (p, len(NAMES) + 1)); return 0

def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    if '--check' in sys.argv: return check(args[0] if args else os.path.join(REPO, 'out', 'airgroup_stage'))
    make(args[0] if args else GAME, args[1] if len(args) > 1 else os.path.join(REPO, 'out', 'airgroup_stage'))
    return check(args[1] if len(args) > 1 else os.path.join(REPO, 'out', 'airgroup_stage'))

if __name__ == '__main__':
    sys.exit(main())
