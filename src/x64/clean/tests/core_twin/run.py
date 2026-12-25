"""run.py - offline twin tests of the hand-written core functions (matrices, streams, the game's allocator): the frozen translation against our C++.
  python -B src/x64/clean/tests/core_twin/run.py [GROUP ...] [--plant] [--rounds N] [--seed N] [--only TEST]
The runner, the store of the translation and twin.h are those of tests/effects_twin (its run.py says what a cases_GROUP.cpp and a plants_GROUP.tsv hold);
only the groups are here. Works with cl (Windows) and g++ (Linux)."""
import importlib.util, os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
spec = importlib.util.spec_from_file_location('effects_run', os.path.join(os.path.dirname(HERE), 'effects_twin', 'run.py')); T = importlib.util.module_from_spec(spec); spec.loader.exec_module(T)
T.HERE = HERE; T.OUT = os.path.join(T.REPO, 'out', 't', 'core_twin'); T.NAME = 'CORE'
if __name__ == '__main__': sys.exit(T.main())
