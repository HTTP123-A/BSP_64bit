# test_player_fail.py - a build with a FAILED module unit must end with a non-zero exit (17/12: B10.41 had 4 FAILED units and player.py said exit 0).
#   python -B tools/build/test_player_fail.py        exit 0 = player.modules() stops the build on a failed unit and goes on when all pass
import os, sys, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.argv = ['player.py', 'modules']
import player
player.start_helpers = lambda port: None        # no helper PCs in this test
player.OUT = tempfile.mkdtemp(); player.log = lambda *a: None
class Port:                                                    # the part of port.py that modules() uses
    C = player.OUT; CL = 'cl.exe'; env = {}
    def __init__(s, fail): s.INSTRUMENTS = []; s.MOD = {'good': {}, 'bad': {}} if fail else {'good': {}}
    def build(s, name): return name, 1, ('error C3861: made up' if name == 'bad' else '')
    def extra(s, f): return f, 0, ''
def run(fail):
    try: player.modules(Port(fail)); return 0
    except SystemExit as e: return e.code or 0
a, b = run(True), run(False)
print('failed unit -> exit %r, all good -> exit %r' % (a, b))
sys.exit(0 if a not in (0, None) and b == 0 else 1)
