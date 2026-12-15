"""Run bspx from the source tree: py -3 -B tools/bspx/bspx.py ...  (the same code as dist/bspx.pyz)."""
import os
import sys

sys.dont_write_bytecode = True
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from bspx.cli import main  # noqa: E402

sys.exit(main())
