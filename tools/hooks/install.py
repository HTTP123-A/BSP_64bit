"""Enable the tracked hooks: git config core.hooksPath tools/hooks (relative, so every worktree of this repo uses its own checked-out copy).
  python tools/hooks/install.py          enable
  python tools/hooks/install.py --off    disable (unset)"""
import os, subprocess, sys
repo = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
if '--off' in sys.argv: subprocess.run(['git', 'config', '--unset', 'core.hooksPath'], cwd=repo); print('hooks off'); sys.exit(0)
subprocess.check_call(['git', 'config', 'core.hooksPath', 'tools/hooks'], cwd=repo)
try: os.chmod(os.path.join(repo, 'tools/hooks/pre-commit'), 0o755)
except OSError: pass
print('hooks on: core.hooksPath=tools/hooks (pre-commit = privacy check on staged lines)')
