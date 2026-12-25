#!/usr/bin/env python3
"""own_includes.py [--plant]: no #include "../.." of our units leaves src/x64.
The Windows player is built from a copy of src/x64 (clean, renderer, d3d9 ..): a path like ../../../../../shared/x.h finds src/shared here and on Linux, and nothing there
(train 6: own/menu/aids/aa_aids.cpp built on Linux, failed on Windows). Shared headers come by "gen_src/shared/..." or through own/shared/. Exit 0 = none."""
import os, posixpath, re, subprocess, sys
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); C = 'src/x64/clean/'
INC = re.compile(r'^\s*#\s*include\s*"((?:\.\./)[^"]*)"', re.M)
def leaving(rel, text): return ['%s: "%s" leaves src/x64: the Windows build has no such file' % (rel, i) for i in INC.findall(text) if not posixpath.normpath(posixpath.join(posixpath.dirname(rel), i)).startswith('src/x64/') and '__has_include' not in text]
def main():
    # tests/, linux/ and native64 tools are built in the tree itself; own/ and parts/ and runtime/ go into the Windows copy
    files = [f for f in subprocess.check_output(['git', '-C', R, 'ls-files', C + 'own', C + 'parts'], text=True).split('\n') if re.search(r'\.(cpp|h|inl|inc|c)$', f)]
    bad = [b for f in files if os.path.exists(R + '/' + f) for b in leaving(f, open(R + '/' + f, encoding='utf-8', errors='replace').read())]
    for b in bad: print('OWN_INCLUDES ' + b)
    if '--plant' in sys.argv:
        ok = len(leaving(C + 'own/menu/aids/x.cpp', '#include "../../../../../shared/player_text.h"\n#include "../../shared/player_text.h"\n')) == 1
        print('OWN_INCLUDES PLANT ' + ('caught' if ok else 'NOT CAUGHT')); bad += [] if ok else ['plant']
    print('OWN_INCLUDES %s: %d files, %d faults' % ('FAIL' if bad else 'PASS', len(files), len(bad))); return 1 if bad else 0
if __name__ == '__main__': sys.exit(main())
