"""fmt_bounds_check.py [--plant] - fault class of 21.12 (renderer lane): MSVC's sprintf_s / strcpy_s into a fixed buffer end the process
(fail-fast 0xC0000409, nothing in the log) when the text does not fit. replay.exe died that way in the first dump frame after a capture:
the draw line with 12 texture descriptions was longer than char b[640]. Rule for renderer/src/host_dx11: a sprintf_s / swprintf_s /
strcpy_s / strncpy_s (without _TRUNCATE) call may not take text of unbounded length: an argument with .c_str(), .data(), or a strcpy_s
source that is not a string literal. Use snprintf (truncates) or std::string. --plant checks a planted line (must be CAUGHT)."""
import re, sys, os, glob
H = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'src', 'host_dx11')
call = re.compile(r'\b(sprintf_s|swprintf_s|strcpy_s|strncpy_s)\s*\(')
def bad(line):
    out = []
    for m in call.finditer(line):
        depth, i = 0, m.end() - 1   # the call's argument text, to its closing parenthesis
        for j in range(i, len(line)):
            depth += line[j] == '('; depth -= line[j] == ')'
            if depth == 0: break
        a = line[i + 1:j]
        if m[1] == 'strncpy_s' and '_TRUNCATE' in a: continue
        args, d, cur = [], 0, ''   # top-level arguments (text inside a nested call, e.g. fnv(k.data(), ...), is not copied)
        for ch in a:
            if ch == ',' and d == 0: args.append(cur); cur = ''; continue
            d += ch in '(['; d -= ch in ')]'; cur += ch
        args.append(cur)
        fmt = next((x for x in args if x.strip().startswith('"')), '')
        if fmt and '%s' not in fmt.replace('%%', ''): continue   # every %s has a precision (%.40s): bounded
        if any(re.search(r'\.(c_str|data)\(\)\s*$', x.strip()) or ('?' in x and '.c_str()' in x) for x in args[1:]): out.append(m[1] + ' with unbounded text')
        elif m[1] == 'strcpy_s':
            src = a.split(',')[-1].strip()
            if not src.startswith('"'): out.append('strcpy_s from ' + src)
    return out
found = []
lines = [(f, n, l) for f in sorted(glob.glob(H + '/*.cpp') + glob.glob(H + '/*.inl') + glob.glob(H + '/*.h')) for n, l in enumerate(open(f, encoding='utf-8', errors='replace'), 1)]
if '--plant' in sys.argv: lines.append(('PLANT', 1, '{ char b[640]; sprintf_s(b, "draw %u textures%s", n, tx.c_str()); }'))
for f, n, l in lines:
    for why in bad(l): found.append('%s:%d: %s' % (os.path.basename(f), n, why))
for x in found: print(x)
print('FMT BOUNDS %s (%d)' % ('FAIL' if found else 'PASS', len(found)))
if '--plant' in sys.argv: print('PLANT CAUGHT' if any(x.startswith('PLANT') for x in found) else 'PLANT MISSED'); sys.exit(0 if any(x.startswith('PLANT') for x in found) else 1)
sys.exit(1 if found else 0)
