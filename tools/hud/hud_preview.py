# hud_preview.py - offline pictures of the vehicle HUD (ship / submarine / plane) with sample readouts, drawn from the layouts + the game's
# atlases and font (hud_layout.py, placement calibrated on real frames to the pixel). For before/after crops of a layout change.
#   python -B tools/hud/hud_preview.py OUT_DIR [--before HUD_STAGE_OVERLAY] [--after HUD_STAGE_OVERLAY] [--sizes 1280x720,1920x1080,...]
# Writes OUT_DIR/{before,after}_{ship,sub,plane}_{W}x{H}.png = the bottom-right corner (the dial and its readouts), and *_full_*.png.
import argparse, os, sys
from PIL import Image
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import hud_layout as L

GAME = r'C:\BSP\BSP_Source\out\game'
STAGE = r'C:\BSP\Battlestation Pacifics\MOD\agents\sub\wave_2012\hud_stage'
REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

OLD_SHELL = '''
    GuiScreen["ship_shell_Text"] = {
        ["Pos"] = { 1.230000, 0.707000, -12.000000 },
        ["Size"] = { 0.080000, 0.035000 },
        ["geOrder"] = 1,
        ["Font"] = "Arial15",
        ["Align"] = "Center",
        ["VerticalAlign"] = "Top",
        ["DefaultShadow"] = 1,
    }
'''


def shell_widget(new):
    if not new: return OLD_SHELL
    sys.path.insert(0, os.path.join(REPO, 'tools', 'scale_release_stage'))
    src = open(os.path.join(REPO, 'tools', 'scale_release_stage', 'shellkind_layer.py'), encoding='utf-8').read()
    i = src.index('WIDGET = """') + len('WIDGET = """'); return src[i:src.index('"""', i)]


def screens(overlay, new, tmp):
    """the three screens of the HUD + the unit bar; gui_ship gets layer 16's shell widget (old or new place)"""
    out = {}
    for n in ('gui_ship.lua', 'gui_sub.lua', 'gui_plane.lua'):
        p = os.path.join(overlay, 'interface', n)
        if n == 'gui_ship.lua':
            b = open(p, 'rb').read().decode('latin-1') + shell_widget(new)
            p = os.path.join(tmp, ('new_' if new else 'old_') + n); open(p, 'wb').write(b.encode('latin-1'))
        out[n] = L.screen_of(p)
    out['gui_unit.lua'] = L.screen_of(os.path.join(GAME, 'interface', 'gui_unit.lua'))
    return out


def values(kind, new):
    on = ('alpha', 1.0)
    v = {'ship_speed_num1_Icon': 1, 'ship_speed_num2_Icon': 2, 'ship_speed_unit_Text': 'kn', 'ship_recon_num1_Icon': 0, 'ship_recon_num2_Icon': 2,
         'ship_torpedo_num1_Icon': 1, 'ship_torpedo_num2_Icon': 6}
    if kind == 'ship':
        v.update({'ship_shell_Text': 'HE', 'ship_range_Text': '8.4 km', 'ship_info_plate_L_Icon': on, 'ship_info_plate_M_Icon': on, 'ship_info_plate_R_Icon': on})
    if kind == 'sub':
        v.update({'ship_speed_num1_Icon': 0, 'ship_speed_num2_Icon': 6, 'ship_shell_Text': '', 'sub_depth_Text': '18 m > 40', 'sub_air_Icon#frame': 1,
                  'sub_o2_Icon': on, 'sub_o2_arrow_Icon': on, 'sub_battery_glyph_Icon': on, 'sub_o2_glyph_Icon': on, 'sub_depth_glyph_Icon': on,
                  'sub_battery_Text': '62% 14:30' if new else 'BATT 62% 14:30', 'sub_o2_Text': '90% 33:08' if new else 'O2 90% 33:08'})
        if new:
            v.update({'sub_depth_Text': '18 m', 'sub_depth_B_Text': '> 40', 'sub_battery_Text': '62%', 'sub_battery_B_Text': '14:30', 'sub_o2_Text': '90%', 'sub_o2_B_Text': '33:08'})
        for p in ('sub_depth_plate', 'sub_store_plate', 'sub_o2_plate'):
            for s in ('_L_Icon', '_M_Icon', '_R_Icon'): v[p + s] = on
    if kind == 'plane':
        v = {'ship_speed_num1_Icon': 2, 'ship_speed_num2_Icon': 4, 'ship_speed_num3_Icon': 5, 'plane_alt_num1_Icon': 1, 'plane_alt_num2_Icon': 3,
             'plane_alt_num3_Icon': 8, 'plane_alt_num4_Icon': 5, 'plane_speed_unit_Text': 'km/h', 'plane_alt_unit_Text': 'm', 'plane_climb_Text': '+12 m/s'}
        for s in ('_L_Icon', '_M_Icon', '_R_Icon'): v['plane_speed_plate' + s] = on; v['plane_vs_plate' + s] = on
    return v


def draw(kind, scr, W, H, new, bg):
    img = bg.resize((W, H), Image.LANCZOS).convert('RGBA')
    sc = L.Screen(W, H)
    atlas = L.Atlas(GAME, os.path.join(STAGE, 'overlay'))
    font = L.Font(GAME)
    v = values(kind, new)
    hide = {'sub_air_warning_Icon', 'plane_turbo_warning_Icon', 'plane_warning_Icon', 'unit_command_Icon', 'FlagUS_Icon',
            'Pos', 'muhorizont_hl_Icon', 'plane_glass_Icon', 'plane_arrow_red_Icon'}       # glows / glass the game draws over its 3D ball
    if kind == 'plane': order = ['gui_plane.lua']
    elif kind == 'sub': order = ['gui_ship.lua', 'gui_sub.lua']
    else: order = ['gui_ship.lua']
    for n in order + ['gui_unit.lua']:
        L.render(img, scr[n], sc, atlas, font, v, hidden=hide)
    return img


def sea():
    """a plain sea: dark blue, a little noise (the HUD is what matters)"""
    import random
    random.seed(7)
    im = Image.new('RGB', (480, 270))
    px = im.load()
    for y in range(270):
        for x in range(480):
            n = random.randint(-6, 6)
            px[x, y] = (18 + n + y // 30, 38 + n + y // 18, 58 + n + y // 12)
    return im


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('out'); ap.add_argument('--before', default=os.path.join(STAGE, '_pre_plates_1223', 'overlay'))
    ap.add_argument('--after', default=os.path.join(STAGE, 'overlay')); ap.add_argument('--sizes', default='1280x720,1920x1080,1680x1050,1024x768')
    ap.add_argument('--variants', default='', help='name=overlay,...: after pictures of each layout variant (split value / time columns)')
    ap.add_argument('--bg', default=r'C:\BSP\g2d_wt\out\a40\B10105d_usn10_a40\shots\frame_2117_clock702.png')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    bg = sea()
    runs = [('before', a.before, False), ('after', a.after, True)]
    if a.variants: runs = [('before', a.before, False)] + [(n, o, 'split') for n, o in (x.split('=', 1) for x in a.variants.split(','))]
    for tag, overlay, new in runs:
        scr = screens(overlay, new, a.out)
        for size in a.sizes.split(','):
            W, H = (int(x) for x in size.split('x'))
            for kind in ('ship', 'sub', 'plane'):
                img = draw(kind, scr, W, H, new, bg)
                cw, ch = int(H * 0.95), int(H * 0.46)
                img.crop((W - cw, H - ch, W, H)).convert('RGB').save(os.path.join(a.out, '%s_%s_%dx%d.png' % (tag, kind, W, H)))
    print('pictures in', a.out)


if __name__ == '__main__':
    main()
