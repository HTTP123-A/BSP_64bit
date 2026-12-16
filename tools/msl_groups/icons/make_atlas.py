# make_atlas.py - the missile icons approved 17/12 (icon_mock/mock_sheet.png: thick = anti-ship / land attack, slim = SAM / AAM) as one small
# atlas of the game: common_msl_icons.ats + .dds (DXT5, 128x128). A file common_*.ats is a part of common.ats (scene/texture_atlas.cpp
# belongsTo), so the game loads it with its own common atlases, in the menus and in battle. The names are those of the table in
# src/game/ui/gui/mainmenu_map/missile_icons.h (check_icons.py proves both agree and that nothing collides with the stock atlases).
#   python -B tools/msl_groups/icons/make_atlas.py [assets dir]   -> <assets>/interface/textures/common_msl_icons.ats,
#                                                                    <assets>/textures/interface/textures/common_msl_icons.dds, rows in layout.tsv
import os, sys
from PIL import Image
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'icon_mock'))
import make_mock as mock
ASSETS = sys.argv[1] if len(sys.argv) > 1 else r'C:\BSP\BSP_Source\assets'
NAME = 'common_msl_icons'
SIZE = 128
PREFIX = 'interface/textures/common/icons/'
# (name, picture, left, top): cells start on 4-pixel blocks of DXT5 and keep 2 clear pixels between them
def items():
    asm_l, sam_l = mock.side_view(True), mock.side_view(False)
    return [
        ('payload/missile_asm_l.tga', asm_l, 0, 0),
        ('payload/missile_sam_l.tga', sam_l, 56, 0),
        ('payload/missile_asm_s.tga', asm_l.resize((40, 40), Image.LANCZOS), 0, 56),
        ('payload/missile_sam_s.tga', sam_l.resize((40, 40), Image.LANCZOS), 44, 56),
        ('class/missile_asm_s.tga', mock.map_symbol(True), 88, 56),
        ('class/missile_sam_s.tga', mock.map_symbol(False), 88, 92),
    ]

def main():
    sheet = Image.new('RGBA', (SIZE, SIZE), (0, 0, 0, 0))
    lines = ['TextureAtlas %s.dds' % NAME, '{']
    for name, img, x, y in items():
        assert x % 4 == 0 and y % 4 == 0 and x + img.size[0] <= SIZE and y + img.size[1] <= SIZE, name
        sheet.alpha_composite(img, (x, y))
        u1, v1, u2, v2 = x / SIZE, y / SIZE, (x + img.size[0]) / SIZE, (y + img.size[1]) / SIZE
        lines += ['\tTextureItem %s%s' % (PREFIX, name), '\t{'] + ['\t\tParam %s %.7g' % (k, v) for k, v in (('U1', u1), ('V1', v1), ('U2', u2), ('V2', v2))] + ['\t}']
    lines.append('}')
    ats = os.path.join(ASSETS, 'interface', 'textures', NAME + '.ats')
    dds = os.path.join(ASSETS, 'textures', 'interface', 'textures', NAME + '.dds')
    open(ats, 'w', newline='\r\n').write('\n'.join(lines) + '\n')
    sheet.save(dds, 'DDS', pixel_format='DXT5')
    sheet.save(os.path.join(HERE, NAME + '.png'))                       # to look at
    layout = os.path.join(ASSETS, 'layout.tsv')                          # as assets.py writes it: CRLF, a head line, rows by the assets path
    head, *rows = open(layout, encoding='utf-8').read().splitlines()
    want = {'interface\\textures\\%s.ats' % NAME: 'interface\\textures\\%s.ats' % NAME, 'textures\\interface\\textures\\%s.dds' % NAME: 'interface\\textures\\%s.dds' % NAME}
    rows = [r for r in rows if r.split('\t')[0] not in want]
    rows += ['%s\t%s\t%d' % (a, g, os.path.getsize(os.path.join(ASSETS, a))) for a, g in want.items()]
    rows.sort(key=lambda r: r.split('\t')[0].lower())
    open(layout, 'w', encoding='utf-8', newline='\r\n').write('\n'.join([head] + rows) + '\n')
    print('wrote', ats, dds, 'and 2 rows of', layout)

if __name__ == '__main__':
    main()
