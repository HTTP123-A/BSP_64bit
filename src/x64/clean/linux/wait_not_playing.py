"""wait_not_playing.py: blocks while the owner plays on the main PC (the snap watcher runs there). Reuses the fault-sim gate's
playing_wait.py (tools/faultsim/gate/, this tree or the faultsim worktree): wait_not_playing() asks
C:\\BSP\\BSP_Source\\tools\\build\\playing.py (exit 1 = not playing; 0, 2 or anything else = wait) once a minute."""
import importlib.util, os, sys
here = os.path.dirname(os.path.abspath(__file__))
for tree in (os.path.join(here, '..', '..', '..', '..'), os.environ.get('FAULTSIM_TREE', r'C:\BSP\faultsim_wt')):
    path = os.path.join(tree, 'tools', 'faultsim', 'gate', 'playing_wait.py')
    if os.path.exists(path):
        spec = importlib.util.spec_from_file_location('playing_wait', path); m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
        m.idle_priority(); m.wait_not_playing(' '.join(sys.argv[1:])); sys.exit(0)
print('wait_not_playing: no tools/faultsim/gate/playing_wait.py found'); sys.exit(2)
