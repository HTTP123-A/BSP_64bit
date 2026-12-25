"""Every folder and program outside git that the converter uses, one place. All can be set by environment variable:
  PW_PACK         the unit pack (READ ONLY): <PW_PACK>/game/<unit>/<unit>_LOD{0,1,2}.glb + textures/<unit>_albedo.png
  PW_GAME         stock game data (READ ONLY), the templates + textures; BSP_GAME is used when PW_GAME is not set
  PW_OUT          build root: <PW_OUT>/mmod/<unit>/... (converter), <PW_OUT>/fixed/<unit>/... (fix_models.py), sheets/, tone/
  PW_LOD2_DIR     far LOD GLBs made by lod2_far.py
  PW_PRIVATE_CFG  folder with the cfg files of the private units (not in git: no licence for sharing)
  PW_BEFORE       models as installed before 23.12 (only for the plants of check_final.sh)
  PW_REPO         the tree whose tools/mod + tools/build checks are used (default: this one)
  PW_MMODTOOL     mmodtool.exe         PW_TMP  scratch folder         PW_BLENDER  blender.exe
Shell scripts read the same values with: eval "$(python -B paths.py)". Models, textures and the pack never go into git."""
import os

HERE = os.path.dirname(os.path.abspath(__file__)).replace('\\', '/')


def _dir(v): return v.replace('\\', '/').rstrip('/') + '/'


REPO = _dir(os.environ.get('PW_REPO') or os.path.normpath(HERE + '/../../..'))
PACK = _dir(os.environ.get('PW_PACK') or 'D:/BSP_work/models_1222')
GAME = _dir(os.environ.get('PW_GAME') or os.environ.get('BSP_GAME') or 'C:/BSP/BSP_Source/out/game')
OUT = _dir(os.environ.get('PW_OUT') or 'D:/BSP_work/pw_gear/m')
LOD2 = _dir(os.environ.get('PW_LOD2_DIR') or 'D:/BSP_work/pw_gear/lod2')
TMP = _dir(os.environ.get('PW_TMP') or 'D:/BSP_work/pw_gear/tmp')
BEFORE = _dir(os.environ.get('PW_BEFORE') or 'D:/BSP_work/pw_polish/pwunits_mmod_before_1223')
CFG = HERE + '/cfg/'
PRIVATE_CFG = _dir(os.environ.get('PW_PRIVATE_CFG') or 'D:/BSP_work/pw_polish/m/mmod/cfg')
MMODTOOL = (os.environ.get('PW_MMODTOOL') or 'E:/BSP_cold/Battlestation Pacifics/MOD/migrate/mmod/mmodtool.exe').replace('\\', '/')
BLENDER = (os.environ.get('PW_BLENDER') or 'C:/Program Files/Blender Foundation/Blender 5.3/blender.exe').replace('\\', '/')
PRIVATE = ('t34_85', 'junk_cn')   # tools/postwar_units/units.py private=True


def cfg(unit):
    """cfg file of a unit: cfg/ here, private units in PRIVATE_CFG"""
    return (PRIVATE_CFG if unit in PRIVATE else CFG) + unit + '.json'


def units(kind=None):
    """unit names: cfg/*.json + the private units whose cfg file is there; kind 'plane' | 'ship' (= conv_<kind>.py)"""
    import glob
    us = sorted(os.path.basename(p)[:-5] for p in glob.glob(CFG + '*.json') if not p.endswith('tone.json')) + [u for u in PRIVATE if os.path.exists(cfg(u))]
    return [u for u in us if kind is None or kind == ('plane' if '/planes/' in rel(u) else 'ship')]


def rel(unit):
    """models/.../<unit>.mmod"""
    import json
    return json.load(open(cfg(unit)))['out']


if __name__ == '__main__':   # for the shell scripts
    import sys
    if sys.argv[1:2] == ['units']: print(' '.join('%s:%s' % (u, rel(u)) for u in units(*sys.argv[2:3]))); sys.exit()
    if sys.argv[1:2] == ['cfg']: print(cfg(sys.argv[2])); sys.exit()
    for k in ('REPO', 'PACK', 'GAME', 'OUT', 'LOD2', 'TMP', 'BEFORE', 'CFG', 'PRIVATE_CFG', 'MMODTOOL', 'BLENDER'): print("P_%s='%s'" % (k, globals()[k]))
    print("P_T='%s'" % HERE)
