#!/usr/bin/env python3
# msl_once_check.py [--plant] - train 3 (24.12): no inline function of src/shared/msl_*.h may be defined twice in one header.
# t3prep and dlss_linux had each put msl::StepDiffAny back at another line of msl_dryhost.h; git joined both without a conflict, and the Linux host
# (msl_step/step_diff.cpp) and src/game/features/msl_step.cpp did not compile. Overloads (other parameters) are fine.
# Run by msl_step_check.py (lane_build.sh, first minute). --plant: StepDiffAny put there a second time must be named ("MSL ONCE PLANT CAUGHT").
import glob, os, re, sys
ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', '..'))
FN = re.compile(r'^(?:static\s+)?inline\s+[\w:<>,&*\s]+?\b(\w+)\s*(\([^{;]*\))[^{;()]*\{', re.M)

def twice(headers):
    """[(header, function)] defined more than once with the same parameters"""
    out = []
    for h, text in headers:
        seen = set()
        for m in FN.finditer(text):
            k = m.group(1) + re.sub(r'\s+', '', m.group(2))
            if k in seen: out.append((h, m.group(1)))
            seen.add(k)
    return out

def main():
    each = [(os.path.basename(h), open(h, encoding='utf-8', errors='replace').read()) for h in sorted(glob.glob(ROOT + '/src/shared/msl_*.h'))]
    if '--plant' in sys.argv:
        got = twice([(h, re.sub(r'(.*\bbool StepDiffAny\b.*\n)', r'\1\n\1', t)) for h, t in each])
        ok = [n for _, n in got] == ['StepDiffAny']; print('MSL ONCE PLANT %s' % ('CAUGHT' if ok else 'MISSED')); return 0 if ok else 1
    got = twice(each); n = sum(len(FN.findall(t)) for _, t in each)
    print('MSL ONCE FAIL: defined twice: %s' % ', '.join('%s in %s' % (f, h) for h, f in got) if got else 'MSL ONCE OK %d functions of %d headers' % (n, len(each)))
    return 1 if got else 0

if __name__ == '__main__': sys.exit(main())
