"""Run the unitsel boundary probes offline, optionally with --plant."""
from pathlib import Path
import subprocess
import sys

here = Path(__file__).resolve().parent
helper = here.parents[4] / 'tools/build/feature_test.py'
if __name__ == '__main__':
    subprocess.run([sys.executable, '-B', helper, here.name, *sys.argv[1:]], check=True)
    subprocess.run([sys.executable, '-B', here / 'rows.py', *sys.argv[1:]], check=True)
