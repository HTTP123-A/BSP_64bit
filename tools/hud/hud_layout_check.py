# hud_layout_check.py - offline check of the HUD readout plates (hud_stage make.py, 23.12; code own/menu/hud_readouts.cpp plate()).
# For every screen size below (4:3, 16:10, 16:9; 720p .. 4K), with the placement of hud_layout.py (calibrated on real frames):
#   P1 every readout (text at its longest line, digit, glyph) lies inside the glass of its plate, and a text never wraps (wider than its box)
#   P2 the readouts of one plate do not overlap each other
#   P3 every plate is on the screen
#   P4 no plate covers a part of the game's HUD (dials, gauges, the unit bar, damage buttons) or another plate; the speed tab may lie on the
#      plane frame's bottom rim only (it hangs under the speed window)
#   P5 every plate has its three parts (counter_end / counter_mid / counter_end turned) and they meet
#   P3/P4 also on 16:10 (the 16:9 frame centred or at the top: the code does not say which)
#   python -B tools/hud/hud_layout_check.py [--overlay HUD_STAGE_OVERLAY] [--game GAME] [--plant]   exit 0 = all hold; --plant: every plant must fail
import argparse, copy, math, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import hud_layout as L

GAME = r'C:\BSP\BSP_Source\out\game'
OVERLAY = r'C:\BSP\Battlestation Pacifics\MOD\agents\sub\wave_2012\hud_stage\overlay'
REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
# 4:3, 16:10, 16:9 from 720p to 4K. 21:9 is left out: the game lays a wide screen out as 16:9 fitted to the width (setFlatProjection),
# so on 21:9 its own HUD (dial, unit bar) already runs below the screen
SIZES = [(1024, 768), (1600, 1200), (1280, 800), (1680, 1050), (1920, 1200), (1280, 720), (1920, 1080), (2560, 1440), (3840, 2160)]
STORE = ['100%', '5%', '--']
TIME = ['+9:59:59', '9:59:59', '--:--', '']
# plate -> [(widget, longest lines or None for an icon)]; hud_stage make.py VARIANT column (owner's pick 23.12; tags / plates: --overlay)
PLATES = {
    'sub_depth_plate': [('sub_depth_glyph_Icon', None), ('sub_depth_Text', ['180 m', '20 m']), ('sub_depth_B_Text', ['> 200', ''])],
    'sub_store_plate': [('sub_battery_glyph_Icon', None), ('sub_air_glyph_Icon', None), ('sub_battery_Text', STORE), ('sub_battery_B_Text', TIME)],
    'sub_o2_plate': [('sub_o2_glyph_Icon', None), ('sub_o2_Text', STORE), ('sub_o2_B_Text', TIME)],
    'plane_alt_plate': [('plane_alt_num%d_Icon' % i, None) for i in range(1, 5)] + [('plane_alt_unit_Text', ['m'])],
    'plane_vs_plate': [('plane_climb_Text', ['+120 m/s', '-120 m/s'])],
    'plane_speed_plate': [('plane_speed_unit_Text', ['km/h', 'mph', 'STALL'])],
    'ship_info_plate': [('ship_shell_Text', ['APHE', 'SAP', 'AP', 'HE']), ('ship_range_Text', ['12.4 km', '99 km', '99 nm', '9.9 nm', '/\\ 45 s', '/\\ 118 s'])],
}
# parts of the game's HUD a plate must not cover: (file, widget)
GAME_PARTS = [('gui_unit.lua', 'unit_frame_Icon'), ('gui_unit.lua', 'unit_command_Icon'), ('gui_ship.lua', 'ship_frame_Icon'), ('gui_ship.lua', 'ship_relation_Icon'),
              ('gui_sub.lua', 'sub_depth_Icon'), ('gui_sub.lua', 'sub_air_Icon'), ('gui_sub.lua', 'sub_o2_Icon'), ('gui_plane.lua', 'plane_frame_Icon'),
              ('gui_plane.lua', 'plane_turbo_Icon'), ('gui_ship_damage.lua', '*')]
# the screens the game shows together (a plane's HUD never with the ship's; a submarine has the ship's dial and its own screen)
SHOWN_WITH = {'gui_plane.lua': ('gui_plane.lua', 'gui_unit.lua'),
              'gui_ship.lua': ('gui_ship.lua', 'gui_sub.lua', 'gui_unit.lua', 'gui_ship_damage.lua'),
              'gui_sub.lua': ('gui_ship.lua', 'gui_sub.lua', 'gui_unit.lua', 'gui_ship_damage.lua')}
INK = (7.0 / 26.0, 24.0 / 26.0)                                            # arial18.tga: ink rows 7..23 of the 26-row cell (descenders too)
# (plate, game part): allowed to overlap up to this share of the plate's height (the tab under the plane's speed window lies on the frame's rim)
RIM = {('plane_speed_plate', 'plane_frame_Icon'): 0.7}


def shell_widget():
    src = open(os.path.join(REPO, 'tools', 'scale_release_stage', 'shellkind_layer.py'), encoding='utf-8').read()
    i = src.index('WIDGET = """') + len('WIDGET = """'); return src[i:src.index('"""', i)]


def load(overlay, game, tmp):
    out = {}
    for n in ('gui_sub.lua', 'gui_plane.lua', 'gui_ship.lua'):
        p = os.path.join(overlay, 'interface', n)
        if n == 'gui_ship.lua':                                               # + layer 16's shell widget, as build_release stacks them
            b = open(p, 'rb').read().decode('latin-1') + shell_widget()
            p = os.path.join(tmp, 'gui_ship_with_shell.lua'); open(p, 'wb').write(b.encode('latin-1'))
        out[n] = L.screen_of(p)
    for n in ('gui_unit.lua', 'gui_ship_damage.lua'): out[n] = L.screen_of(os.path.join(game, 'interface', n))
    return out


def turned(box, scr, w, sc):
    """the box of an icon turned by its Rotate round its pivot"""
    if not w.get('rotate'): return box
    px, py = sc.point(scr, w, w['pos'][0], w['pos'][1])
    c, s = math.cos(w['rotate']), math.sin(w['rotate'])
    pts = [(px + (x - px) * c - (y - py) * s, py + (x - px) * s + (y - py) * c) for x in (box[0], box[2]) for y in (box[1], box[3])]
    return (min(p[0] for p in pts), min(p[1] for p in pts), max(p[0] for p in pts), max(p[1] for p in pts))


def overlap(a, b, eps=0.5):
    return min(a[2], b[2]) - max(a[0], b[0]) > eps and min(a[3], b[3]) - max(a[1], b[1]) > eps


def check(screens, atlas, font, sizes=SIZES):
    bad = []
    where = {}
    for f, scr in screens.items():
        for n in scr['widgets']: where.setdefault(n, f)
    for W, H, anchor in [(w, h, a) for w, h in sizes for a in (('center', 'top') if w * 9 != h * 16 and w * 3 != h * 4 else ('center',))]:
        sc = L.Screen(W, H, anchor)
        tag = '%dx%d%s' % (W, H, '' if anchor == 'center' else '/top')
        plates = {}
        for p, contents in PLATES.items():
            parts = [p + s for s in ('_L_Icon', '_M_Icon', '_R_Icon')]
            if any(x not in where for x in parts): bad.append('P5 %s: %s lacks a part' % (tag, p)); continue
            f = where[parts[0]]; scr = screens[f]
            boxes = [turned(L.widget_box(scr, scr['widgets'][x], sc, atlas), scr, scr['widgets'][x], sc) for x in parts]
            tex = [scr['widgets'][x]['textures'][:1] for x in parts]
            if tex != [['gui/elements/counter_end.tga'], ['gui/elements/counter_mid.tga'], ['gui/elements/counter_end.tga']] or abs(scr['widgets'][parts[2]]['rotate'] - math.pi) > 1e-3:
                bad.append('P5 %s: %s parts are not end / mid / end turned' % (tag, p))
            if abs(boxes[0][2] - boxes[1][0]) > 1.0 or abs(boxes[1][2] - boxes[2][0]) > 1.0: bad.append('P5 %s: %s parts do not meet' % (tag, p))
            x0, y0, x1, y1 = min(b[0] for b in boxes), min(b[1] for b in boxes), max(b[2] for b in boxes), max(b[3] for b in boxes)
            plates[p] = (x0, y0, x1, y1)
            cap = boxes[0][2] - boxes[0][0]
            glass = (x0 + 0.3 * cap, y0 + 0.09 * (y1 - y0), x1 - 0.3 * cap, y1 - 0.09 * (y1 - y0))   # counter_mid: silver rim 4 of 41 rows
            # P3 on the screen
            if x0 < 0 or y0 < 0 or x1 > W or y1 > H: bad.append('P3 %s: %s off the screen (%.0f,%.0f)-(%.0f,%.0f)' % (tag, p, x0, y0, x1, y1))
            # P1 / P2
            inside = []
            for n, lines in contents:
                if n not in screens[f]['widgets']: bad.append('P1 %s: %s not in %s' % (tag, n, f)); continue
                w = screens[f]['widgets'][n]
                if lines is None:
                    bx = L.widget_box(screens[f], w, sc, atlas)
                    if bx is None: bad.append('P1 %s: %s has no picture' % (tag, n)); continue
                    group = [bx]
                else:
                    group = []
                    for t in [x for x in lines if x]:
                        font.scale = L.FONT_SCALE.get(w['font'], 5.0 / 6.0)
                        if font.width(t, sc.px) > w['size'][0] * sc.unit + 0.5: bad.append('P1 %s: %s "%s" wraps (%.0f > %.0f px)' % (tag, n, t, font.width(t, sc.px), w['size'][0] * sc.unit))
                        tx0, ty0, tx1, ty1 = L.widget_box(screens[f], w, sc, atlas, font, t)
                        group.append((tx0, ty0 + INK[0] * (ty1 - ty0), tx1, ty0 + INK[1] * (ty1 - ty0)))
                for bx in group:
                    if bx[0] < glass[0] - 0.5 or bx[1] < glass[1] - 0.5 or bx[2] > glass[2] + 0.5 or bx[3] > glass[3] + 0.5:
                        bad.append('P1 %s: %s (%.0f,%.0f)-(%.0f,%.0f) outside the glass of %s (%.0f,%.0f)-(%.0f,%.0f)' % ((tag, n) + tuple(bx) + (p,) + tuple(glass)))
                        break
                inside.append((n, (min(b[0] for b in group), min(b[1] for b in group), max(b[2] for b in group), max(b[3] for b in group))))
            for i in range(len(inside)):
                for j in range(i + 1, len(inside)):
                    a, b = inside[i], inside[j]
                    if 'glyph' in a[0] and 'glyph' in b[0]: continue                # two glyphs of line 1 share a place: one shows at a time
                    if overlap(a[1], b[1], 1.0): bad.append('P2 %s: %s overlaps %s in %s' % (tag, a[0], b[0], p))
        # P4 the game's HUD and the other plates
        for p, r in plates.items():
            for f, n in GAME_PARTS:
                if f not in SHOWN_WITH[where[p + '_L_Icon']]: continue
                scr = screens[f]
                for name in ([n] if n != '*' else list(scr['widgets'])):
                    w = scr['widgets'].get(name)
                    if not w or w['font'] or not w['textures']: continue
                    bx = L.widget_box(scr, w, sc, atlas)
                    if bx is None: continue
                    bx = turned(bx, scr, w, sc)
                    if not overlap(r, bx): continue
                    share = (min(r[3], bx[3]) - max(r[1], bx[1])) / (r[3] - r[1])
                    if share <= RIM.get((p, name), 0.0) + 1e-6: continue
                    bad.append('P4 %s: %s covers %s:%s' % (tag, p, f, name))
            for q, s in plates.items():
                if p < q and where[q + '_L_Icon'] in SHOWN_WITH[where[p + '_L_Icon']] and overlap(r, s): bad.append('P4 %s: %s overlaps %s' % (tag, p, q))
    return bad


def plants(screens):
    """each breaks one rule on purpose: the check must fail"""
    def moved(name, dx=0.0, dy=0.0):
        s = copy.deepcopy(screens)
        for scr in s.values():
            if name in scr['widgets']:
                w = scr['widgets'][name]; w['pos'] = (w['pos'][0] + dx, w['pos'][1] + dy, w['pos'][2])
        return s
    def plate_moved(p, dx, dy):
        s = screens
        for part in ['_L_Icon', '_M_Icon', '_R_Icon']: s = moved_in(s, p + part, dx, dy)
        for n, _ in PLATES[p]: s = moved_in(s, n, dx, dy)                   # with its readouts: P3 / P4 must see it
        return s
    def moved_in(s0, name, dx, dy):
        s = copy.deepcopy(s0)
        for scr in s.values():
            if name in scr['widgets']:
                w = scr['widgets'][name]; w['pos'] = (w['pos'][0] + dx, w['pos'][1] + dy, w['pos'][2])
        return s
    def narrowed(name, k):
        s = copy.deepcopy(screens)
        for scr in s.values():
            if name in scr['widgets']:
                w = scr['widgets'][name]; w['size'] = (w['size'][0] * k, w['size'][1])
        return s
    def no_part(name):
        s = copy.deepcopy(screens)
        for scr in s.values(): scr['widgets'].pop(name, None)
        return s
    return [('offset: the battery value 0.15 right, out of its plate', moved('sub_battery_Text', 0.15)),
            ('offset: the altitude digit 4 0.03 up', moved('plane_alt_num4_Icon', 0.0, -0.03)),
            ('offset: the range 0.06 left onto the shell kind', moved('ship_range_Text', -0.06)),
            ('the store plate on the O2 gauge', plate_moved('sub_store_plate', 0.03, 0.0)),
            ('the alt plate on the unit bar', plate_moved('plane_alt_plate', 0.0, 0.05)),
            ('the speed tab down over the unit bar', plate_moved('plane_speed_plate', 0.0, 0.02)),
            ('the ship plate off the right edge', plate_moved('ship_info_plate', 0.12, 0.0)),
            ('the depth text box too narrow: wraps', narrowed('sub_depth_Text', 0.5)),
            ('a plate without its right cap', no_part('sub_depth_plate_R_Icon'))]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--overlay', default=OVERLAY); ap.add_argument('--game', default=GAME); ap.add_argument('--plant', action='store_true')
    a = ap.parse_args()
    if not os.path.isdir(a.overlay) or not os.path.isdir(os.path.join(a.game, 'interface')):   # a machine without the MOD stage / game: nothing to check
        print('hud_layout_check: SKIP (no %s or no game %s)' % (a.overlay, a.game)); return 0
    tmp = os.path.join(REPO, 'out', 'hud_layout_check'); os.makedirs(tmp, exist_ok=True)
    screens = load(a.overlay, a.game, tmp)
    atlas, font = L.Atlas(a.game, a.overlay), L.Font(a.game)
    bad = check(screens, atlas, font)
    for b in bad[:40]: print('FAIL ' + b)
    if bad: print('hud_layout_check: %d FAILED' % len(bad)); return 1
    print('hud_layout_check: P1-P5 hold for %d plates at %d sizes (%s; 16:10 with the 16:9 frame centred and at the top)' % (len(PLATES), len(SIZES), ' '.join('%dx%d' % s for s in SIZES)))
    if not a.plant: return 0
    missed = 0
    for what, s in plants(screens):
        got = check(s, atlas, font)
        want = 'P2' if ' onto ' in what else 'P4' if ' on the ' in what or ' over ' in what else ('P3' if 'off the' in what else ('P5' if 'cap' in what else 'P1'))
        hit = [g for g in got if g.startswith(want)]
        print('plant %-45s -> %s' % (what, ('caught (%s)' % hit[0][:78]) if hit else 'NOT CAUGHT by %s' % want))
        missed += not hit
    if missed: print('FAIL: %d plants not caught' % missed); return 1
    print('hud_layout_check: %d plants caught' % len(plants(screens))); return 0


if __name__ == '__main__':
    sys.exit(main())
