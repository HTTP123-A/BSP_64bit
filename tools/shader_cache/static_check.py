"""static_check.py [HOST_DX11_DIR] [--selftest] - every shader the renderer's source can ask the compiler for is asked for by the sweep too (shader_sweep.inl).
1 calls    each bspCompile / compileSrc / compileByText / compileKept / compileCached call of the host: the function it is in, or the name it gives (a text), is named in the
           sweep's "kSwept:" line, and that function / name really occurs in the sweep's code.
2 options  each option or other global (g_..., [v] keys g_v.x) that a text-making function reads is in "kSwept options:" or is known not to change a text (FIXED).
3 refusals each look text compileCached refuses ("left stock" / "not patched") is noted as failed and answered by the stock file: the sweep counts those notes, so a
           refusal that is only logged passed the sweep (look_smoke, 24.12).
4 play     each Create..Shader call of the renderer is in a function that runs before play: with the session (START), in the pool of the shader threads (makeAll) or in
           hh::beforePlay (shader_prewarm.inl). A pass that makes its shader at its first draw stops a picture in the middle of a mission (ng2_hitch, 25.12).
A new call or a new option in such a function fails here, before any package is made: the sweep must ask for its shaders with every value of the option.
--selftest: the check on copies with a new call, a new option, a sweep that lost one, a pass nobody makes before play: all must fail. Last line: SHADER STATIC PASS | FAIL (N) / SELFTEST."""
import os, re, shutil, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__)); HOST = os.path.normpath(os.path.join(HERE, '..', '..', 'src/x64/renderer/src/host_dx11'))
CALL = re.compile(r'\b(bspCompile|compileSrc|compileByText|compileKept|compileCached)\s*\(')
FUNC = re.compile(r'^(?:static |inline |extern )*[\w:<>*& ]+?[\w>*&]\s+\*?(\w+)\s*\(')
MAKERS = ('compileCached', 'vsVariant', 'patchVs', 'patchPs', 'vsFor', 'patchAlphaTest', 'patchAlphaClips')   # functions that make a text from a file
PLUMBING = ('bspCompile', 'compileSrc', 'compileByText', 'compileKept')   # hand a text on
THROUGH = {'makeShader': 'compileCached', 'precompileAll': 'compileCached', 'onDraw': 'vsFor'}   # callers with every file / draw of a swept function
# globals that do not change a text: folders, the device, counters, logs, the caches themselves
FIXED = {'g_analysis', 'g_createQ', 'g_createVariants', 'g_psFailed', 'g_vsFailed', 'g_psPatched', 'g_vsPatched', 'g_placeFailed', 'g_placeVs', 'g_alphaClips', 'g_specPatched', 'g_wakeS2Src', 'g_passByName', 'g_once',
         'g_lookFailMu', 'g_lookFailed',   # lookrender: a refused look text falls back to the stock text, which the sweep asks for too (a refusal fails the sweep)
         'g_fix'}   # a constant's name inside the HLSL text, no C++ global

CREATE = re.compile(r'(?:->|\.)Create(?:Vertex|Pixel|Geometry|Compute|Hull|Domain)Shader\s*\(')
# rule 4: file and function with a Create..Shader call -> (the function that runs before play, what it says there)
H = 'bsp_r4host.cpp'; W = 'shader_prewarm.inl'
PLAY = {(H, 'makeShader'): (W, 'makeAll', 'makeShader('), (H, 'vsVariant'): (W, 'makeAll', 'vsVariant('), ('thin_aa.inl', 'vsFor'): (W, 'makeAll', 'thin::vsFor('),
        (H, 'initFixed'): (H, 'hostInitDevice', 'initFixed()'), ('thin_aa.inl', 'init'): (H, 'hostInitDevice', 'thin::init()'), ('bsp_r4host_flags.inl', 'init'): ('lib/bsp_r4lib_impl.inl', 'Init', 'flagsh::init()'),
        ('bsp_r4host_temporal.inl', 'makeObjects'): ('bsp_r4host_temporal.inl', 'configure', 'makeObjects()'),
        (H, 'latticeInit'): (H, 'init', 'latticeInit()'), (H, 'init'): (W, 'beforePlay', 'v5::init()'), ('bsp_r4host_wake.inl', 'init'): (W, 'beforePlay', 'wakeh::init()'), ('bsp_r4host_wake.inl', 'bufInit'): ('bsp_r4host_wake.inl', 'init', 'bufInit()'),
        ('bsp_r4host_birds.inl', 'init'): (W, 'beforePlay', 'islandh::init()'), ('bsp_r4host_farmarks.inl', 'init'): (W, 'beforePlay', 'farmarksh::init()'), ('bsp_r4host_hulldecal.inl', 'make'): (W, 'beforePlay', 'hdecal::make()'),
        ('bsp_r4host_night.inl', 'ready'): (W, 'beforePlay', 'nightl::ready()'), ('bsp_r4host_post.inl', 'init'): (W, 'beforePlay', 'r7post::init()'), ('bsp_r4host_post.inl', 'compile'): (W, 'beforePlay', 'sunpost::compile("shafts"'),
        ('bsp_r4host_rt.inl', 'init'): (W, 'beforePlay', 'rtg::init()'), ('bsp_r4host_wrg.inl', 'init'): (W, 'beforePlay', 'wrg::init()'), ('ui_layer.inl', 'init'): (W, 'beforePlay', 'r4ui::init()'),
        ('../shared/perf_overlay.h', 'MakeShaders'): (W, 'beforePlay', 'perfov::MakeShaders(')}


def strip(line):   # code without strings and // comments
    line = re.sub(r'"(?:\\.|[^"\\])*"', lambda m: '"' + re.sub(r'[(){}]|//', '_', m[0][1:-1]) + '"', line)
    return line.split('//', 1)[0]


def functions(path):
    """[(name, first line, [code lines])] of the top-level functions (one-line namespaces and inline ones too: enough for this source)"""
    out, cur, depth, raw = [], None, 0, False
    for i, ln in enumerate(open(path, encoding='utf-8', errors='replace'), 1):
        if raw:
            if re.search(r'\)\w*"', ln):
                raw = False
            continue
        if re.search(r'R"\w*\(', ln) and not re.search(r'R"\w*\(.*\)\w*"', ln):
            raw = True; continue
        c = strip(ln)
        if cur is None:
            m = FUNC.match(c) if '(' in c and not c.startswith((' ', '\t', '#', '}')) else None
            if m and not c.rstrip().endswith(';') or m and '{' in c:
                cur, depth, opened = [m[1], i, []], 0, False
        if cur is not None:
            cur[2].append((i, ln)); depth += c.count('{') - c.count('}'); opened = opened or '{' in c
            if opened and depth <= 0:
                out.append(tuple(cur)); cur = None
    return out


def scan(host):
    sweep = open(os.path.join(host, 'shader_sweep.inl'), encoding='utf-8').read()
    names = set((re.search(r'^// kSwept: (.*)$', sweep, re.M) or [0, ''])[1].split()); options = set((re.search(r'^// kSwept options: (.*)$', sweep, re.M) or [0, ''])[1].split())
    code = '\n'.join(ln for ln in sweep.splitlines() if not ln.lstrip().startswith('//'))
    bad = ['kSwept names %s, but the sweep\'s code does not have it' % n for n in sorted(names) if n + '(' not in code and '"' + n not in code]
    bad += ['kSwept options names %s, but the sweep\'s code does not set it' % n for n in sorted(options) if n not in code]
    calls = refusals = 0
    for f in sorted(os.listdir(host)):
        if not f.endswith(('.cpp', '.inl', '.h')) or f == 'shader_sweep.inl':
            continue
        p = os.path.join(host, f)
        total = sum(len(CALL.findall(strip(ln))) for ln in open(p, encoding='utf-8', errors='replace'))
        seen = 0
        for fn, _at, lines in functions(p):
            text = ''.join(ln for _i, ln in lines)
            for i, ln in lines:
                s = strip(ln)
                for m in CALL.finditer(s):
                    if re.match(r'\s*(static|inline)\b.*\b%s\s*\($' % m[1], s[:m.end()]) or fn == m[1]:
                        seen += 1; continue   # its definition
                    seen += 1; calls += 1
                    if fn in PLUMBING or fn in names or THROUGH.get(fn) in names:
                        continue
                    here = ''.join(x for j, x in lines if i <= j <= i + 2)[m.start():]
                    named = set(re.findall(r'"(\w+)"', here)) & names
                    if not named:
                        bad.append('%s:%d %s: a %s call the sweep does not know (add it to shader_sweep.inl and its kSwept line)' % (f, i, fn, m[1]))
            if fn == 'compileCached' and any('source' in ln for _i, ln in lines):
                for m in re.finditer(r'Log\("(\w+): %s (?:left stock|not patched)', text):
                    refusals += 1; after = re.split(r'Log\("', text[m.end():m.end() + 330])[0]
                    if not re.search(r'(?:g_lookFailed\.insert|lookt::failed)\(file\);.*return compileCached\(file, target\);', after, re.S):
                        bad.append('%s compileCached: a refused %s text is only logged (g_lookFailed / lookt::failed, then the stock file): the sweep passes it' % (f, m[1]))
            if fn in MAKERS:
                used = {x for x in re.findall(r'\b((?:\w+::)?g_\w+(?:\.\w+)?)', '\n'.join(strip(ln) for _i, ln in lines))}
                for o in sorted(used):
                    base = o.split('::')[-1]
                    base = base if base.startswith('g_v.') else base.split('.')[0]
                    if base not in FIXED and base not in options and o not in options:
                        bad.append('%s %s reads %s: an option that can change a shader text, not in "kSwept options"' % (f, fn, base))
        if total != seen:
            bad.append('%s: %d compiler calls, %d of them in functions this check can read' % (f, total, seen))
    if refusals != 3:
        bad.append('%d refusals of look texts found in compileCached, 3 expected (look_smoke, look_terrain, sky_clouds): rule 3 does not read the source any more' % refusals)
    if calls < 10:
        bad.append('only %d compiler calls found: this check does not read the source any more' % calls)
    return bad, calls


def play(host):
    bad, bodies, sites, calls = [], {}, set(), 0
    files = [f for f in sorted(os.listdir(host)) if f.endswith(('.cpp', '.inl', '.h'))] + ['lib/bsp_r4lib_impl.inl', '../shared/perf_overlay.h']
    for f in files:
        p = os.path.normpath(os.path.join(host, f)); p = p if os.path.exists(p) else os.path.normpath(os.path.join(HOST, f)); total = sum(len(CREATE.findall(strip(ln))) for ln in open(p, encoding='utf-8', errors='replace')); seen = 0
        for fn, _at, lines in functions(p):
            code = ''.join(strip(ln) for _i, ln in lines); bodies[f, fn] = bodies.get((f, fn), '') + ''.join(ln.split('//', 1)[0] for _i, ln in lines); n = len(CREATE.findall(code)); seen += n; calls += n
            if n:
                sites.add((f, fn))
                if (f, fn) not in PLAY:
                    bad.append('%s %s makes a shader and nothing calls it before play: name it in hh::beforePlay (shader_prewarm.inl) and in PLAY here' % (f, fn))
        if total != seen:
            bad.append('%s: %d Create..Shader calls, %d of them in functions this check can read' % (f, total, seen))
    for site, (f, fn, word) in PLAY.items():
        if site not in sites:
            bad.append('PLAY names %s %s, which makes no shader any more' % site)
        if word not in bodies.get((f, fn), ''):
            bad.append('%s %s is not called before play any more: no "%s" in %s %s' % (*site, word, f, fn))
    return bad, calls


def main(a):
    host = next((x for x in a if not x.startswith('--')), HOST)
    if '--selftest' not in a:
        bad, n = scan(host); worse, made = play(host); bad += worse
        for b in bad:
            print('  ' + b)
        print('SHADER STATIC %s (%d compiler calls)' % ('FAIL (%d)' % len(bad) if bad else 'PASS', n))   # and every one of the Create..Shader calls runs before play
        return 1 if bad else 0
    res = [not scan(host)[0] and not play(host)[0]]; print('%s: the tree as it is' % ('ok' if res[0] else 'FAIL'))
    t = tempfile.mkdtemp(prefix='shstat_')
    try:
        def plant(name, f, change, word):
            d = os.path.join(t, str(len(res))); shutil.copytree(host, d, ignore=lambda _d, n: [x for x in n if os.path.isdir(os.path.join(_d, x))])
            p = os.path.join(d, f); s = open(p, encoding='utf-8', errors='surrogateescape', newline='').read(); s2 = change(s); assert s2 != s, name
            open(p, 'w', encoding='utf-8', errors='surrogateescape', newline='').write(s2)
            bad = scan(d)[0] + play(d)[0]; ok = any(word in b for b in bad); res.append(ok); print('PLANT %s: %s -> %s' % ('CAUGHT' if ok else 'MISSED', name, bad[:1]))
        plant('a new host shader', 'bsp_r4host_flags.inl', lambda s: s + '\nstatic void newFx() {\n    ComPtr<ID3DBlob> b, e; bspCompile(kNew, 10, "new_fx", nullptr, "ps", "ps_5_0", 0, &b, &e);\n}\n', 'newFx')
        plant('a new option in the text of the game shaders', 'bsp_r4host.cpp', lambda s: s.replace('if (ps) source = patchAlphaTest(std::move(source));', 'if (ps) source = patchAlphaTest(std::move(source)); if (g_v.newLook) source += " ";', 1), 'g_v.newLook')
        plant('a refused smoke text only logged', 'bsp_r4host.cpp', lambda s: s.replace('g_lookFailed.insert(file); } return compileCached(file, target); } }', '} } }', 1), 'only logged')
        plant('a pass that makes its shader at its first draw', 'bsp_r4host_night.inl', lambda s: s + '\nstatic void newPass() {\n    if (!g_new) dev->CreatePixelShader(g_psNew, sizeof g_psNew, nullptr, &g_new);\n}\n', 'newPass makes a shader')
        plant('the birds not made before play', 'shader_prewarm.inl', lambda s: s.replace('islandh::init();', ';', 1), 'islandh::init()')
        plant('the sweep lost the GPU flags', 'shader_sweep.inl', lambda s: re.sub(r'(?m)^    one\(flagw.*\n', '', s), 'flags')
    finally:
        shutil.rmtree(t, ignore_errors=True)
    print('SHADER STATIC SELFTEST %s' % ('PASS' if all(res) else 'FAIL'))
    return 0 if all(res) else 1


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
