"""mk.py - missionkit command front. README.md: how to build a mission with it.

  python -B mk.py [--from STAGE] <command> ...
    --from STAGE   read scenes, scripts and tables from a data stage (STAGE/overlay, e.g. D:/BSP_work/b2011/data_B2011) before the game folder:
                   missions made by a layer (tools/newmis) are read like stock ones
  extract  <scene-id ...> | --all [--out DIR]                          the mission as it is -> missions/orig/<id>.orig.json
  new      <scene-id> <name> [--data-only]                             start a redesign: missions/<name>.json + lua/<name>.lua
  view     <mission ...> | --all | --list [--out DIR|file.html]        the mission as a page to look at: map, ranges, time line, objectives, findings (VIEW.md)
           <mission.json> --compare new.json | --png [file.png]        before and after, the plain picture (mk_view.py)
  check    <mission ...> | --all | --plants [--quiet MIN] [--json FILE]    plain findings: land, range, path, quiet, reach, load, text, edge
  edit     <mission> | apply FILE [--dry] | list | show | revert <mission> | stage DIR    the page with editing on; its saved file back into the mission
           <mission> = USN01 (menu), usn/usn_1_marshall (scene) or missions/<name>.json
  validate <mission.json> [--lua compiled.lua] [--scn compiled.scn] [--plants]
  diff     old.json new.json [--md]
  script   pack|unpack|check <mission.json>                            mission script <-> git recipe without the game's text
  compile  <mission.json> --out DIR [--src STAGE] | --check            scratch stage with the game files; checks C1-C7 (--check: + planted faults)
  mock     <mission.json> --stage DIR [--plants]                       runs the compiled script offline: win, loss, idle, random
  stage    --stage DIR [--check] [--plant] [--revert] [--only name]    the released missions into a data stage (layer missionkit)
"""
import importlib, inspect, os, runpy, sys
os.environ.setdefault('OPENBLAS_NUM_THREADS', '1')                              # small matrices: more threads only get in each other's way
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
CMDS = {'extract': 'mk_extract', 'new': 'mk_new', 'view': 'mk_map', 'check': 'mk_check', 'edit': 'mk_edit', 'validate': 'mk_validate', 'diff': 'mk_diff', 'compile': 'mk_compile', 'script': 'mk_script',
        'mock': 'mk_mock', 'stage': 'mk_stage'}


def main(argv=None):
    argv = list(sys.argv[1:] if argv is None else argv)
    for f in (sys.stdout, sys.stderr):                                          # a Windows console: Vietnamese must not stop the command
        if hasattr(f, 'reconfigure'): f.reconfigure(encoding='utf-8', errors='replace')
    if len(argv) > 1 and argv[0] == '--from': os.environ['MK_STAGE'] = os.path.abspath(argv[1]); argv = argv[2:]
    if not argv or argv[0] not in CMDS:
        print(__doc__); return 0 if not argv or argv[0] in ('-h', '--help', 'help') else 2
    m = importlib.import_module(CMDS[argv[0]])
    if inspect.signature(m.main).parameters: return m.main(argv[1:]) or 0
    sys.argv = [str(HERE / (CMDS[argv[0]] + '.py'))] + argv[1:]                # a main() without argv: run as a script
    try: runpy.run_path(sys.argv[0], run_name='__main__')
    except SystemExit as x:
        if isinstance(x.code, str): print(x.code, file=sys.stderr)
        return x.code if isinstance(x.code, int) else (0 if x.code is None else 1)
    return 0


if __name__ == '__main__': sys.exit(main())
