#!/usr/bin/env python3
# msl_step_check.py [--plant] - L20.11: the Linux host's MSL step test (linux_sim.sh: msl_step/step_diff.cpp, built against src/shared/msl_*.h)
# must name only what those headers have. The step test used to come from the MOD folder (native/test/msl/step) and drifted from the tree's
# headers: tidy 0fe543774 removed msl::StepDiffAny as unused, the MOD copy still called it, and every lane build stopped in linux_sim.sh.
# Every msl::NAME of step_diff.cpp must be defined (function, type, constant, alias) in a src/shared/msl_*.h header.
# Every header that these headers include by name must be in the list of src/shared files linux_sim.sh copies for that test (24.12: msl_aam.h took
# player_text.h in, the list did not: train 3's lane stopped 35 min after its start, in linux_sim.sh). Checked here = in the lane's first minute.
# --plant: the same check with StepDiffAny taken out of the headers' text must fail ("MSL STEP PLANT CAUGHT").
# Last line: "MSL STEP OK n names" / "MSL STEP FAIL ..." (exit 1).
import fnmatch, os, re, sys, glob
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..', '..', '..'))
STEP = os.path.join(HERE, 'msl_step', 'step_diff.cpp')
STAGE = os.path.join(HERE, 'linux_sim.sh')

def defined(headers_text, name):
    n = re.escape(name)
    pats = [r'\b(?:struct|class|enum(?:\s+class)?|using|namespace)\s+%s\b' % n,      # types, aliases
            r'\b%s\s*\(' % n,                                                          # functions (declared or defined)
            r'\b%s\s*(?:\[[^\]]*\])?\s*(?:=|\{|;)' % n,                               # constants and tables
            r'#define\s+%s\b' % n,
            r'(?:^|[{,])\s*%s\s*(?:=[^,}\n]*)?\s*(?:,|}|//|$)' % n]                    # enum members ("kCmdLog," / "kCmdTurn = 1,")
    return any(re.search(p, headers_text, re.M) for p in pats)

def check(headers_text):
    used = sorted(set(re.findall(r'\bmsl::([A-Za-z_]\w*)', open(STEP, encoding='utf-8', errors='replace').read())))
    return used, [u for u in used if not defined(headers_text, u)]

WHOLE, SHORT = '"$R"/src/shared/*.h', '"$R"/src/shared/msl_*.h'   # what linux_sim.sh copies; the plant: the list as it was in train 3's run 2

def not_staged(headers_text, script):
    """-> the headers of src/shared the msl_*.h include that linux_sim.sh does not copy beside them"""
    lines = [l for l in script.split('\n') if l.lstrip().startswith('cp ')]
    copied = [h for l in lines for h in re.findall(r'"\$R"/src/shared/([\w*]+\.h)', l)]
    return sorted(h for h in set(re.findall(r'^\s*#include "([^"/]+)"', headers_text, re.M))
                  if os.path.isfile(os.path.join(ROOT, 'src', 'shared', h)) and not any(fnmatch.fnmatchcase(h, c) for c in copied))

def main():
    hs = sorted(glob.glob(os.path.join(ROOT, 'src', 'shared', 'msl_*.h')))
    text = '\n'.join(open(h, encoding='utf-8', errors='replace').read() for h in hs)
    if '--plant' in sys.argv:
        planted = re.sub(r'.*\bStepDiffAny\b.*\n', '', text)
        _, missing = check(planted); script = open(STAGE, encoding='utf-8').read(); short = script.replace(WHOLE, SHORT)
        ok = 'StepDiffAny' in missing and short != script and not_staged(text, short) == ['player_text.h']
        print('MSL STEP PLANT %s' % ('CAUGHT' if ok else 'MISSED')); return 0 if ok else 1
    used, missing = check(text)
    if missing:
        print('MSL STEP FAIL: msl_step/step_diff.cpp names %s, which src/shared/msl_*.h (%d headers) do not define' % (', '.join(missing), len(hs))); return 1
    left = not_staged(text, open(STAGE, encoding='utf-8').read())
    if left: print('MSL STEP FAIL: linux_sim.sh does not copy %s, which src/shared/msl_*.h include' % ', '.join(left)); return 1
    print('MSL STEP OK %d names (msl_step/step_diff.cpp against %d src/shared/msl_*.h)' % (len(used), len(hs))); return 0

if __name__ == '__main__':
    import msl_once_check   # a function defined twice in one header (own file, own plant)
    sys.exit(msl_once_check.main() or main())
