# split_generated.py - a machine-made function of thousands of lines (autocpp/gen.py output in src/x64/clean/own) compiles for minutes in ONE cl run
# (16/12: xplanes7e2a20p_01.cpp = one function of 6,471 lines, ~14 min, the whole tail of a full build). This cuts such a function into parts that run
# one after the other, each part in its own .cpp (own module in modules.json), so cl compiles them side by side and each part is small.
#   python -B tools/build/split_generated.py FILE [--lines N]      FILE below src/x64/clean/own; N = about N lines per part (default 700)
# A cut is made only where the meaning cannot change:
#   - between two statements at the function's top level (brace depth 1), never inside a { } block;
#   - no goto jumps across it (gen.py's labels are atNNNNNN: every goto/label pair stays in one part);
#   - the flag locals carry / zero are written again after it before they are read (they do not live across the cut);
#   - every part but the last has no 'return';
#   - the function's locals are only the register references / fpu / flags at its head (any other top-level local: no split).
# The registers live in Cpu& c (the locals are references to c), so part k(c) continues exactly where part k-1 stopped.
# Part k is  void <function>_part<k>(Cpu& c)  in the file's namespace (not the anonymous one: the head part calls it from another object file),
# in FILE minus .cpp + _p<k>.cpp, with the head of FILE (comments + #include lines); FILE's function = its first part + calls of the others.
import json, os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))).replace('\\', '/'); CLEAN = ROOT + '/src/x64/clean'
HEAD_DECL = re.compile(r'^    (using namespace \w+;|u32 &|u32& |x32::Xmm &|const Fpu |bool carry|bool zero|bool sign|bool overflow)')
FLAGS = ('carry', 'zero', 'sign', 'overflow')

def split(path, per):
    rel = os.path.relpath(path, CLEAN + '/own').replace('\\', '/'); text = open(path, encoding='latin1', newline='').read()
    nl = '\r\n' if '\r\n' in text else '\n'; L = text.split(nl)
    ns = re.search(r'^namespace ([\w:]+) \{$', text, re.M)[1]
    starts = [i for i, l in enumerate(L) if re.match(r'^void (enter_[0-9A-F]+)\(Cpu& c\) \{$', l)]
    out = []
    for s in reversed(starts):
        e = next(i for i in range(s + 1, len(L)) if L[i] == '}')
        if e - s < 2 * per: continue
        name = re.match(r'^void (\w+)\(', L[s])[1]
        h = s + 1
        while HEAD_DECL.match(L[h]): h += 1
        head = L[s + 1:h]; body = L[h:e]
        # where may we cut (before body line k)?
        depth = 0; ok = []
        for k, l in enumerate(body):
            ok.append(depth == 0)
            depth += l.count('{') - l.count('}')       # gen.py writes no braces in strings / comments of these bodies (checked below)
        assert depth == 0, (path, name, 'unbalanced braces')
        if any(re.match(r'^    (?!return\b)(u8|u16|u32|s8|s16|s32|i32|int|float|double|bool|auto|const)\b[^=;(]*\w\s*(=|;)', l) for l in body): print('%s %s: top-level local in the body, not split' % (rel, name)); continue
        label = {m[1]: k for k, l in enumerate(body) for m in [re.match(r'^(at[0-9A-F]+):', l.strip())] if m}
        span = [0] * (len(body) + 1)                    # how many goto/label pairs cross the cut before line k
        for k, l in enumerate(body):
            for t in re.findall(r'\bgoto (\w+);', l):
                a, b = sorted((k, label[t])); span[a + 1] += 1; span[b + 1] -= 1
        run = 0
        for k in range(len(body) + 1): run += span[k]; span[k] = run
        def flags_dead(k):
            seen = set()
            for l in body[k:]:
                for f in FLAGS:
                    if f in seen or not re.search(r'\b%s\b' % f, l): continue
                    if re.search(r'\b%s = ' % f, l) and not re.search(r'\b%s\b' % f, l.split('%s = ' % f)[0]): seen.add(f)
                    else: return False
                if len(seen) == len(FLAGS): break
            return True
        cuts = []; last = 0
        for k in range(1, len(body)):
            if k - last >= per and ok[k] and span[k] == 0 and body[k].startswith('    ') and not body[k].startswith('     ') and flags_dead(k):
                cuts.append(k); last = k
        if len(body) - last < per // 3 and cuts: cuts.pop()
        if not cuts: print('%s %s: no safe cut' % (rel, name)); continue
        parts = [body[a:b] for a, b in zip([0] + cuts, cuts + [len(body)])]
        if any(re.search(r'\breturn\b', l) for p in parts[:-1] for l in p): print('%s %s: return before the last part, not split' % (rel, name)); continue
        pre = [l for l in L[:next(i for i, l in enumerate(L) if l.startswith('namespace '))]]
        decl = ['void %s_part%d(Cpu& c);' % (name, k) for k in range(2, len(parts) + 1)]
        L[s:e + 1] = [L[s]] + head + parts[0] + ['    %s_part%d(c);' % (name, k) for k in range(2, len(parts) + 1)] + ['}']
        # the parts' declarations, in the file's namespace before the anonymous one
        a = next(i for i, l in enumerate(L) if l == 'namespace %s {' % ns)
        L[a + 1:a + 1] = ['// %s is cut into %d parts that compile side by side (tools/build/split_generated.py): %s' % (name, len(parts), ', '.join('%s_part%d' % (name, k) for k in range(2, len(parts) + 1)))] + decl
        for k, p in enumerate(parts[1:], 2):
            f = path[:-4] + '_p%d.cpp' % k
            assert not os.path.exists(f), f
            open(f, 'w', encoding='latin1', newline='').write(nl.join(pre + ['namespace %s {' % ns, '// part %d of %s (tools/build/split_generated.py): runs after part %d' % (k, name, k - 1),
                                                                            'void %s_part%d(Cpu& c) {' % (name, k)] + head + p + ['}', '}', '']))
            out.append(f)
        print('%s %s: %d lines -> %d parts at body lines %s' % (rel, name, len(body), len(parts), cuts))
    open(path, 'w', encoding='latin1', newline='').write(nl.join(L))
    # modules.json: one module per part, right after the file's module
    if out:
        mj = CLEAN + '/modules.json'; t = open(mj, encoding='utf-8', newline='').read()
        mod = next(n for n, m in json.loads(t).items() if m.get('own') == rel)
        line = next(l for l in t.split('\n') if l.startswith(' "%s": ' % mod))
        add = [' "%s": {"own": "%s", "inc": []},' % (os.path.basename(f)[:-4], os.path.relpath(f, CLEAN + '/own').replace('\\', '/')) for f in sorted(out)]
        t = t.replace(line + '\n', line + '\n' + '\n'.join(add) + '\n', 1); open(mj, 'w', encoding='utf-8', newline='').write(t); json.loads(t)
    return out

if __name__ == '__main__':
    a = sys.argv[1:]; per = int(a[a.index('--lines') + 1]) if '--lines' in a else 700
    for f in [x for x in a if x.endswith('.cpp')]: split(os.path.abspath(f).replace('\\', '/'), per)
