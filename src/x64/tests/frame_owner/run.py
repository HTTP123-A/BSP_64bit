# run.py - whose time a long frame was (runtime/frame_scope.h, frame_owner.h, hitch_line.h, import_parts.h): the accounting behind the "hitch:" line, on this system.
#   python -B src/x64/tests/frame_owner/run.py [--case word] [--no-plants] [--out dir]      exit 0 = all hold. One minute, more where the compiler has to wait.
# nest: scopes in scopes, every part gets its own time only, the sum is the frame; a throw leaves them right.   thread: other threads leave no trace; a picture shown by one.
# phases: the step of a loading frame is loading.   match: a game and a renderer thread, 0, 1 and 2 frames ahead: the late picture names the file, the script, the renderer.
# overflow: a record written over is refused, never mixed.   budget: lines a session may have, the summary adds up.   shims: file names, the caller of a wait, sound, window.
# reset (Windows): the record is not among the renderer's variables that a reset puts back.
# plant: G64_HITCH_PLANT=<part>:60:10 for every part, as in the game: the line names that part.   pages: page faults.   cost: limits in ns.
# Plants: copies of the headers with one fault each (PLANTS); one that is missed = exit 1.
import os, re, shutil, subprocess, sys, tempfile, time
HERE = os.path.dirname(os.path.abspath(__file__)); X = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(X)); WIN = os.name == 'nt'; RT = os.path.join(X, 'runtime')
arg = lambda n, d=None: sys.argv[sys.argv.index(n) + 1] if n in sys.argv else d
ONLY = arg('--case'); FILES = ('frame_scope.h', 'frame_owner.h', 'hitch_line.h', 'import_parts.h')
PARTS = 'step script draw load sound log file sleep threads locks jobs renderer window'.split()
CASES = [('nest',), ('thread',), ('phases',), ('match', '0'), ('match', '1'), ('match', '2'), ('overflow',), ('budget',), ('shims',), ('pages',), ('cost',)] + [('plant', p) for p in PARTS]
# name -> (case that must fail, file, text there, planted text)
PLANTS = {
    'the end of a scope forgets where it came from': ('nest', 'frame_scope.h', 'if (m_) change(*m_, was_); }', 'if (m_) change(*m_, Rest); }'),
    'the inner time is counted in the outer part too': ('nest', 'frame_scope.h', 'm.tick[was] += t - m.since; m.since = t; }', 'm.tick[was] += t - m.since; if (next < was) m.since = t; }'),
    'every thread counts': ('thread', 'frame_scope.h', 'inline thread_local Meter* t_meter', 'inline Meter* t_meter'),
    'the loading of a mission is called game step': ('phases', 'frame_owner.h', 'if (phase == Loading || m.phase == Loading) {', 'if (false) {'),
    'the record of the next frame': ('match 1', 'hitch_line.h', 'inline Blame blame(const Picture& p, const Record* r) {', 'inline Blame blame(const Picture& p, const Record* r) { static Record n; if (r && record_of(r->frame + 1, n)) r = &n; else if (r && record_of(r->frame - 1, n)) r = &n;'),
    'the time the renderer works counts as waiting for the game': ('match 1', 'frame_owner.h', '~InRenderer() { g.left_us.store(clock_us(), std::memory_order_relaxed); }', '~InRenderer() { if (!g.left_us.load()) g.left_us.store(clock_us()); }'),
    'a record that is being written is given': ('overflow', 'frame_owner.h', 'if (p.seq.load(std::memory_order_acquire) != frame + 1) return false;', ''),
    'a record that is written over while it is read is given': ('overflow', 'frame_owner.h', 'return p.seq.load(std::memory_order_relaxed) == frame + 1;', 'return true;'),
    'the lines of a session end for ever': ('budget', 'hitch_line.h', 'have += static_cast<double>(now_us - last) / 5e6;', ''),
    'no limit for the lines': ('budget', 'hitch_line.h', 'have -= 1; return true;', 'return true;'),
    'the longest read of the frame before': ('shims', 'frame_owner.h', 'm.bytes = m.read = m.wait = 0;', 'm.bytes = m.wait = 0;'),
    'a closed file keeps its name': ('shims', 'import_parts.h', 'case CloseCall: file_gone(m32(c.esp + 4)); break;', 'case CloseCall: break;'),
    'a scope takes ten times as long': ('cost', 'frame_scope.h', 'inline uint64_t stamp() { return __rdtsc(); }', 'inline uint64_t stamp() { uint64_t t = __rdtsc(); for (int i = 0; i < 40; ++i) { const uint64_t n = __rdtsc(); if (n > t) t = n; } return t; }'),
}
def build(out, name, folder):
    exe = os.path.join(out, name + ('.exe' if WIN else '')); src = os.path.join(HERE, 'frame_owner_test.cpp'); d = '-DOWNER_DIR=' + folder.replace('\\', '/')
    if WIN:
        sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import locks, toolchain
        with locks.compiler_slot(): r = subprocess.run([toolchain.tool('cl.exe'), '/nologo', '/O2', '/EHsc', '/MT', '/W3', '/D_CRT_SECURE_NO_WARNINGS', '/std:c++20', d, '/I' + RT, src, '/Fo' + exe[:-4] + '.obj', '/Fe' + exe], env=toolchain.env(), capture_output=True, cwd=out, creationflags=0x08004000)
    else:
        L = os.path.join(X, 'clean', 'linux')
        r = subprocess.run(['nice', '-n', '10', 'g++', '-std=c++20', '-O2', '-g1', '-Wall', '-pthread', '-fwrapv', '-fno-strict-aliasing', '-include', L + '/native/compat_gcc.h', '-I' + L + '/boot/inc', '-I' + RT, d, src, '-o', exe], capture_output=True)
    said = (r.stdout + r.stderr).decode('utf-8', 'replace')
    if r.returncode: sys.exit('FRAME_OWNER FAIL: %s does not compile\n%s' % (name, said[-3000:]))
    for l in said.split('\n'):
        if 'warning' in l and any(f in l for f in FILES): print('compiler (%s): %s' % (name, l.strip()[:300]))
    return exe
def reset(out, name, folder):
    """Windows: r4core.cpp puts its own variables (.r4b, .r4d) back at a renderer reset; the record of the game's thread is not one of them. '' = holds"""
    import locks, toolchain
    src = os.path.join(out, name + '.cpp'); open(src, 'w').write('static int g_mine;\n#include "%s/hitch_line.h"\nstatic int g_after; int* use(int i) { x32::whose::frame_done(1, 0); return i ? &g_mine : &g_after; }\n' % folder.replace('\\', '/'))
    with locks.compiler_slot(): c = subprocess.run([toolchain.tool('cl.exe'), '/nologo', '/c', '/O2', '/EHsc', '/MT', '/D_CRT_SECURE_NO_WARNINGS', '/std:c++17', '/FI' + os.path.join(X, 'renderer', 'r4session.h'), src, '/Fo' + src[:-4] + '.obj'], env=toolchain.env(), capture_output=True, cwd=out, creationflags=0x08004000)
    if c.returncode: return 'does not compile: ' + c.stdout.decode('utf-8', 'replace')[-600:]
    d = subprocess.run([toolchain.tool('dumpbin.exe'), '/nologo', '/headers', '/symbols', src[:-4] + '.obj'], env=toolchain.env(), capture_output=True, creationflags=0x08004000).stdout.decode('utf-8', 'replace')
    names = dict(re.findall(r'SECTION HEADER #([0-9A-F]+)\s+(\S+) name', d)); at = {v: names.get(k.lstrip('0'), '') for k, v in re.findall(r'SECT([0-9A-F]+)\s.*?\|\s(\S+)', d)}
    if not any('g_mem@whose' in v for v in at): return 'g_mem is not in the object'
    if not any('g_mine' in v and k == '.r4b' for v, k in at.items()): return "the renderer's own variables are not in .r4b any more"
    return ', '.join('%s in %s' % x for x in at.items() if '@whose@x32@@3' in x[0] and x[1].startswith('.r4'))
def case(exe, words, tries=3):
    """'' = holds. The times are real: what another program takes away makes one try fail, a fault makes all of them fail"""
    env = dict(os.environ); env.pop('G64_HITCH_PLANT', None)
    if words[0] == 'plant': env['G64_HITCH_PLANT'] = words[1] + ':60:10'
    if words[0] == 'pages': env['G64_HITCH_PLANT'] = 'pages:5000:10'
    for _ in range(tries):
        try: p = subprocess.run([exe, *words], capture_output=True, env=env, timeout=60, creationflags=0x08000000 if WIN else 0); said = p.stdout.decode('utf-8', 'replace').strip(); rc = p.returncode
        except subprocess.TimeoutExpired: said, rc = 'no end within 60 s', 1
        if rc == 0: return '', said
    return 'exit %s: %s' % (rc, ' / '.join(l for l in said.split('\n') if l.startswith('NOT') or 'no end' in l)[:600]), said
def main():
    t0 = time.time(); out = os.path.abspath(arg('--out')) if arg('--out') else tempfile.mkdtemp(prefix='frame_owner_'); os.makedirs(out, exist_ok=True); bad = 0
    exe = build(out, 'frame_owner', RT)
    for words in CASES:
        if ONLY and ONLY != words[0]: continue
        why, said = case(exe, words); bad += bool(why); print('%-15s %s  %s' % (' '.join(words), 'FAIL ' + why if why else 'ok', said.split('\n')[-1][:900] if said else ''), flush=True)
    if WIN and ONLY in (None, 'reset'):
        why = reset(out, 'reset', RT); bad += bool(why); print('%-15s %s' % ('reset', 'FAIL ' + why if why else 'ok'), flush=True)
        d = os.path.join(out, 'reset_plant'); shutil.copytree(RT, d, dirs_exist_ok=True, ignore=lambda _, n: [x for x in n if not x.endswith('.h')]); h = os.path.join(d, 'frame_owner.h'); text = open(h, encoding='utf-8').read(); there = '#pragma bss_seg(push, whose, ".bss")'
        open(h, 'w', encoding='utf-8', newline='\n').write(text.replace(there, '#pragma bss_seg(push, whose)')); why = reset(out, 'reset_planted', d) if there in text else ''
        print("plant the game's record lies in the renderer's sections: %s" % ('CAUGHT, ' + why[:160] if '.r4b' in why else 'MISSED ' + why), flush=True); bad += '.r4b' not in why
    if '--no-plants' not in sys.argv:
        for k, (what, (words, file, old, new)) in enumerate(PLANTS.items()):
            if ONLY and ONLY != words.split()[0]: continue
            d = os.path.join(out, 'p%d' % k); os.makedirs(d, exist_ok=True)
            for f in FILES: shutil.copy(os.path.join(RT, f), d)
            text = open(os.path.join(d, file), encoding='utf-8').read()
            if text.count(old) != 1: print('plant %s: the text is not in %s any more' % (what, file)); bad += 1; continue
            open(os.path.join(d, file), 'w', encoding='utf-8', newline='\n').write(text.replace(old, new))
            why, _ = case(build(out, 'plant%d' % k, d), words.split(), 2); print('plant %s: %s' % (what, 'CAUGHT, ' + why[:160] if why else 'MISSED'), flush=True); bad += not why
    if not arg('--out'): shutil.rmtree(out, ignore_errors=True)
    print('FRAME_OWNER %s: %d cases, %d plants, %.0f s' % ('FAIL' if bad else 'PASS', len(CASES), 0 if '--no-plants' in sys.argv else len(PLANTS), time.time() - t0)); return 1 if bad else 0
if __name__ == '__main__': sys.exit(main())
