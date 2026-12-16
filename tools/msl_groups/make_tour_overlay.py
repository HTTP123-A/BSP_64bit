# make_tour_overlay.py ASSETS OUT - TEST ONLY: OUT\scripts\missions\traininggrounds\community_allied.lua = the asset file + tour_hook.lua.
#   python -B tools/msl_groups/make_tour_overlay.py C:\BSP\BSP_Source\assets <package>\BSP64\user      (the package overlay, never assets)
import os, sys
assets, out = sys.argv[1], sys.argv[2]
src = os.path.join(assets, 'scripts', 'missions', 'traininggrounds', 'community_allied.lua')
dst = os.path.join(out, 'scripts', 'missions', 'traininggrounds', 'community_allied.lua')
hook = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'tour_hook.lua'), 'rb').read()
os.makedirs(os.path.dirname(dst), exist_ok=True)
open(dst, 'wb').write(open(src, 'rb').read() + hook.replace(b'\r\n', b'\n').replace(b'\n', b'\r\n'))
print('wrote', dst)
