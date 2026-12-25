r"""scriptnil_layer.py - layer "scriptnil" of scale_release_stage (25.12): mission scripts that go wrong without a word.
Names that nothing sets (SKILL_ROOKIE ..: the enemy had the skill "stunned" on every difficulty) and the end of the only air strike of IJN04. Every fault and its fix
stands in scriptnil_edits.txt; the code is mislogic_layer.py's (the same form of edits, the same mission VM). STAGED only: no install. Run after mislogic (IJN04's edit wants
its text) and ijnwin, before loc:
  python -B scriptnil_layer.py stage OUT OVERLAY .. GAME
  python -B scriptnil_layer.py check OVERLAY .. GAME [--plant] [--only ID,..]     L1 every edit applies, and only once; L2 every case of tools/checks/mission_run/cases_scriptnil
      plays PASS with the layer and (--plant) FAIL without it; L3 every edited script has a case or is in UNPLAYED; L4 tools/checks/mission_faults.py finds nothing with the layer and
      (--plant) finds the undefined names without it
  BSP_STAGE_OUT=<dir> python -B scriptnil_layer.py [--check] [--plant]             a step of build_release.py: in place on the stage; M1, M2 as in mislogic_layer.py"""
import os, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import importlib.util
_s = importlib.util.spec_from_file_location('mislogic_for_scriptnil', os.path.join(HERE, 'mislogic_layer.py')); M = importlib.util.module_from_spec(_s); _s.loader.exec_module(M)      # a copy of its own: the names below must not reach the step mislogic
M.LAYER = 'scriptnil'; M.__doc__ = __doc__
M.EDITS = os.path.join(HERE, 'scriptnil_edits.txt'); M.CASES = os.path.join(M.RUN, 'cases_scriptnil')
M.UNPLAYED = ('JM04', 'JM14', 'MP_Escort14')      # a word that the engine does not read there, the nation of three ships, the ammunition of a plane: not in the mission VM; L4 sees them


def static(layer, dirs, plant):
    bad = []
    for w, over in (('with', [layer]), *((('without', []),) if plant else ())):
        r = subprocess.run([sys.executable, '-B', os.path.join(M.REPO, 'tools', 'checks', 'mission_faults.py'), *over, *dirs], capture_output=True, text=True, encoding='utf-8', errors='replace')
        found = [l for l in r.stdout.split('\n') if l.startswith('FAIL ')]
        if w == 'with' and (r.returncode or 'mission faults: PASS' not in r.stdout): bad.append('L4 mission_faults.py with the layer: ' + r.stdout[-900:] + r.stderr[-300:])
        if w == 'without':
            for rel, (_, old, new) in M.build(dirs).items():
                if rel != 'scripts/missions/ijn/ijn_4_java.lua' and not any(l.startswith('FAIL F11 ' + rel[len('scripts/missions/'):]) for l in found): bad.append('L4 mission_faults.py does not see the fault of ' + rel)
    return bad


M.static = static
apply, run_checks, check, stage, build, main = M.apply, M.run_checks, M.check, M.stage, M.build, M.main
if __name__ == '__main__': main()
