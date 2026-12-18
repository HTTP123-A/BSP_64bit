# swap_path.py - the readable-file path of a swap.py spec, in one form (18/12: the worker passed own/ai/x.cpp style paths and modules.json got a wrong entry).
# normalize(path, root) accepts: menu/x.cpp, own/menu/x.cpp, src/x64/clean/own/menu/x.cpp, an absolute path inside <root>/src/x64/clean/own, either slash,
# and returns the path relative to own/ ("menu/x.cpp"). Raises ValueError when the file does not exist under own/ (or lies outside it).
import os

def normalize(path, root):
    own = os.path.normpath(os.path.join(root, 'src', 'x64', 'clean', 'own'))
    p = path.strip().strip('"').replace('\\', '/')
    if os.path.isabs(p) or (len(p) > 1 and p[1] == ':'):
        full = os.path.normpath(p)
        rel = os.path.relpath(full, own).replace('\\', '/')
        if rel.startswith('..'): raise ValueError('swap: %s is outside %s' % (path, own))
    else:
        rel = p
        for pre in ('src/x64/clean/', 'own/'):      # repo-relative, then own/-prefixed (one prefix each, in this order)
            if rel.startswith(pre): rel = rel[len(pre):]
        rel = os.path.normpath(rel).replace('\\', '/')
        if rel.startswith('..'): raise ValueError('swap: %s is outside own/' % path)
    if not os.path.isfile(os.path.join(own, rel)): raise ValueError('swap: no such file %s under %s' % (rel, own))
    return rel
