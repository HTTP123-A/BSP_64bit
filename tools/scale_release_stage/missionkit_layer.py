"""missionkit_layer.py - layer 37 of scale_release_stage (branch missionkit, 24.12): missions rebuilt with tools/missionkit (first: IJN20 Fiji).
STAGED only: no install. The code is tools/missionkit/mk_stage.py of the tree (BSP_REPO), as newmis_stage_layer.py does for tools/newmis.
Place in build_release.py STEPS: after carrierfix (the last layer that writes ship / plane data of the scenes), before unitsel (it reads the
fleet rows this layer writes) and before loc (it takes <stage>/missionkit_loc_rows). earlier(): context for the checks of the layers before
this one (they compare the overlay with their own output; a rebuilt mission is no longer that).
  BSP_STAGE_OUT=<dir> python -B missionkit_layer.py [--check] [--plant] [--revert]
"""
import os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
STAGE = os.environ.get('BSP_STAGE_OUT') or HERE
_here_repo = os.path.dirname(os.path.dirname(HERE))
REPO = next(p for p in (os.environ.get('BSP_MISSIONKIT_REPO'), os.environ.get('BSP_REPO'), _here_repo, r'C:\BSP\w\missionkit')
            if p and os.path.isfile(os.path.join(p, 'tools', 'missionkit', 'mk_stage.py')))
sys.path.insert(0, os.path.join(REPO, 'tools', 'missionkit'))
import mk_stage


def apply(): mk_stage.apply(STAGE)
def run_checks(plant): return mk_stage.run_checks(STAGE, plant)
def earlier(): return mk_stage.earlier(STAGE)


if __name__ == '__main__':
    if '--revert' in sys.argv: mk_stage.revert(STAGE); sys.exit(0)
    if '--check' not in sys.argv: apply()
    sys.exit(run_checks('--plant' in sys.argv))
