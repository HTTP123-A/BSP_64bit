"""Compile tracked tools and check references to the agent state root."""
import ast, subprocess, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]

def check(name, source):
    try:
        compile(source, name, 'exec')
    except SyntaxError as e:
        return str(e)
    if b'_OPS' not in source: return
    tree = ast.parse(source, name)
    if any(isinstance(n, ast.Name) and n.id == '_OPS' and isinstance(n.ctx, ast.Load) for n in ast.walk(tree)):
        if not any(isinstance(n, ast.Assign) and any(isinstance(t, ast.Name) and t.id == '_OPS' for t in n.targets) for n in tree.body):
            return name + ': _OPS used without module assignment'

def main():
    files = subprocess.check_output(['git', 'ls-files', '-z', 'tools/*.py'], cwd=ROOT).decode().split('\0')[:-1]
    errors = []
    for f in files:
        error = check(f, (ROOT / f).read_bytes())
        if error: errors.append(error)
    if errors: sys.exit('\n'.join(errors))
    print('ops_check ok: %d tools' % len(files))

if __name__ == '__main__': main()
