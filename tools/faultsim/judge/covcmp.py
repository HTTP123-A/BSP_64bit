"""covcmp.py DIR : compare-guided boundary cases (16.12). Instruments the exe-side coverage copies (builds/<g>/cov/*.cpp, made by cov_build.sh) so that every
compare / sub / test with a MEMORY operand reports (address, value there, the other operand, size) to the judge: fs_cmp(). The judge (heapguard
replay_part.cpp, ORA_CMP_EDGE) then makes every 4th case from the previous case's state with ONE such memory word set to the other operand, +1 or -1:
the only states where `<` and `<=` differ (offby1), where a guard is taken (dropcheck), where a count is exactly a limit.
Only blocks of the form  { uN a_ = (uN)(A), b_ = (uN)(B);  are touched (the translator's cmp/sub/test); A or B = m8/m16/m32(EXPR) -> its address; else (a register) address 0 and the judge looks for the value in the start state."""
import os, re, sys, glob
D = sys.argv[1]; n_files = n_sites = 0
HEAD = 'extern "C" void fs_cmp(unsigned addr, unsigned value, unsigned other, int bytes);\n'
def paren(s, i):                      # s[i] == '(' -> index after the matching ')'
    d = 0
    for j in range(i, len(s)):
        if s[j] == '(': d += 1
        elif s[j] == ')':
            d -= 1
            if d == 0: return j + 1
    return -1
rx = re.compile(r'\{ (u8|u16|u32) a_ = \(\1\)')
for f in sorted(glob.glob(os.path.join(D, '*.cpp'))):
    s = open(f, encoding='utf-8', errors='replace').read()
    if 'fs_cmp(' in s: continue
    out = []; pos = 0; sites = 0
    for m in rx.finditer(s):
        t = m.group(1); i = m.end()
        if i >= len(s) or s[i] != '(': continue
        j = paren(s, i); A = s[i + 1:j - 1]
        if not s.startswith(', b_ = (%s)(' % t, j): continue
        k = j + len(', b_ = (%s)' % t); l = paren(s, k); B = s[k + 1:l - 1]
        if l < 0 or not s.startswith(';', l): continue
        call = None
        for X, other in ((A, 'b_'), (B, 'a_')):
            mm = re.fullmatch(r'm(8|16|32)\((.*)\)', X.strip())
            if mm and paren(X.strip(), len('m' + mm[1])) == len(X.strip()):
                call = ' fs_cmp((unsigned)(%s), (unsigned)%s, (unsigned)%s, %d);' % (mm[2], 'a_' if other == 'b_' else 'b_', other, int(mm[1]) // 8); break
        if not call and not re.fullmatch(r'-?(0x[0-9A-Fa-f]+|\d+)u?', A.strip()):   # 16.12 evening: a register (its value came from memory earlier): addr 0, the judge matches it by value
            call = ' fs_cmp(0u, (unsigned)a_, %s, %d);' % ('0u' if A.strip() == B.strip() else '(unsigned)b_', int(t[1:]) // 8)   # test r, r: the edge is 0
        if not call: continue
        out.append(s[pos:l + 1]); out.append(call); pos = l + 1; sites += 1
    s1 = ''.join(out) + s[pos:]
    # 16.12 evening: test r, r / test m, m (the null and zero guards) come as  { uN r_ = (uN)(X); zf = r_ == 0;  (~30,000 sites in g_0dad3932e):
    # X = mN(EXPR) -> its address; X a register -> address 0 (the judge matches it by value); masks (test r, imm: X has '&') are left alone.
    out = []; pos = 0
    for m in re.finditer(r'\{ (u8|u16|u32) r_ = \(\1\)\(', s1):
        t = m.group(1); i = m.end() - 1; j = paren(s1, i)
        if j < 0 or not s1.startswith('; zf = r_ == 0;', j): continue
        X = s1[i + 1:j - 1].strip(); mm = re.fullmatch(r'm(8|16|32)\((.*)\)', X)
        if mm and paren(X, len('m' + mm[1])) == len(X): call = ' fs_cmp((unsigned)(%s), (unsigned)r_, 0u, %d);' % (mm[2], int(mm[1]) // 8)
        elif re.fullmatch(r'[a-d]l|[a-d]h|[a-d]x|e[a-d]x|e[sd]i|ebp|[sd]i', X): call = ' fs_cmp(0u, (unsigned)r_, 0u, %d);' % (int(t[1:]) // 8)
        else: continue
        e = j + len('; zf = r_ == 0;'); out.append(s1[pos:e]); out.append(call); pos = e; sites += 1
    s1 = ''.join(out) + s1[pos:]; out = []; pos = 0
    # 16.12 evening: SSE float compares (comiss / ucomiss)  { float a_ = X, b_ = Y;  -> both operands by value (bit patterns): the judge finds the start
    # word holding one and sets it to the other's bits, -1 or +1 ulp (`x > 0.0f` vs `>=` differ only at x == 0)
    for m in re.finditer(r'\{ float a_ = ([^,;{}]+), b_ = ([^,;{}]+);', s1):
        e = m.end(); out.append(s1[pos:e]); pos = e; sites += 1
        out.append(' { unsigned ua_, ub_; __builtin_memcpy(&ua_, &a_, 4); __builtin_memcpy(&ub_, &b_, 4); fs_cmp(0u, ua_, ub_, 4); fs_cmp(0u, ub_, ua_, 4); }')
    if sites:
        s2 = ''.join(out) + s1[pos:]
        inc = s2.find('\n', s2.find('#include')) + 1 if '#include' in s2 else 0
        open(f, 'w', encoding='utf-8').write(s2[:inc] + HEAD + s2[inc:]); n_files += 1; n_sites += sites
print('covcmp: %d compare / test sites in %d files' % (n_sites, n_files))
