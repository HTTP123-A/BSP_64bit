"""Keep standalone converter imports (including _str) on the shared MMOD implementation."""
from importlib.util import spec_from_file_location
from pathlib import Path
import sys

_source = Path(__file__).resolve().parents[2] / "mod" / "validate" / "mmodio.py"
spec_from_file_location(__name__, _source).loader.exec_module(sys.modules[__name__])
