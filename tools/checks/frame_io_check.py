"""frame_io_check.py - no file write, flush or open is reached from the functions that run in a frame (ng2_asynclog, 25.12.2026).
Why: one frame of 329 ms was a 312 ms write + flush of one log line on the renderer's thread. Lines go through runtime/async_log.h; its writer thread writes.
How: the C++ of the renderer, d3d9, runtime and the logs is cut into functions, a call is followed by its name (scopes, classes and function values as C++ would
look them up), from ROOTS to every fopen / fprintf / fflush / WriteFile ..; the fault shows the way there. ALLOW: the calls that no frame of a player makes, each
with its reason; an entry that fits nothing any more is a fault. clean/own and imports are called by the game through addresses: every place there is in PLACES.
What it cannot see: a call through a pointer that is not set by its name, and what Windows, the driver or the game itself do.
  frame_io_check.py                 the sources, 7 plants      frame_io_check.py log FILE...   the line "log writer: .." of a guest64.log: nothing dropped or broken"""
import os, re, sys, time
from collections import deque
from concurrent.futures import ThreadPoolExecutor
from functools import cached_property
from pathlib import Path
NOT = re.compile(r'test|replay|rt_flicker')                                    # programs of their own, not in the player
X = Path(__file__).resolve().parents[2] / 'src/x64'
HOST = 'renderer/src/host_dx11/'
CORE = ('renderer/*.cpp', 'renderer/*.h', HOST + '**/*', 'renderer/src/shared/*', 'd3d9/**/*', 'runtime/*', 'boot/engine_log.cpp', 'clean/ultra_x64.cpp', 'clean/jobs.*', 'renderer/linux/*',
        'renderer/rt_vk/rt_*.*', '../game/features/frame_packet_core.*', '../game/render/short_path*', '../game/fast_scene/src/*', '../game/effects/ocean/src/*')   # the last four: what d3d9 and the renderer call outside src/x64

# ---- the sources: comments and strings out, functions by their braces
SKIP = re.compile(r'//[^\n]*|/\*.*?\*/|R"(\w*)\(.*?\)\1"|"(?:\\.|[^"\\\n])*"|(?:(?<![0-9A-Fa-f])|(?<=u8))\'(?:\\.|[^\'\\\n])+\'', re.S)
LINE = re.compile(r'^[ \t]*#[ \t]*(\w+)([^\n]*(?:\\\n[^\n]*)*)', re.M)
TOK = re.compile(r'[{};]|^[ \t]*#[ \t]*(?:if|ifdef|ifndef|else|elif|endif)\b', re.M)
KEY = set('if for while switch return sizeof catch alignof decltype static_assert defined new delete throw noexcept alignas typeid __declspec __attribute__ co_return requires operator asm'.split())
CALL = re.compile(r'(\.|->)?\s*((?:\b[A-Za-z_]\w*\s*::\s*)*)(~?\b[A-Za-z_]\w*)\s*(?:<[^<>;(){}]{0,80}>\s*)?\(')
VALUE = re.compile(r'(?<=[(,])\s*&?([A-Za-z_]\w*)\s*(?=[,)])')
THREAD = re.compile(r'\bCreateThread\s*\(|\b_beginthread(?:ex)?\s*\(|\bthread\b|\bpthread_create\s*\(')
IO = '_w?open _write _commit fdatasync pwrite64 pwrite writev openat64 openat fflush v?fprintf v?printf fputs? fputc putc puts putchar fwrite _?w?fopen(?:_s)? _w?fsopen freopen(?:_s)? fsync WriteFile(?:Ex)? FlushFileBuffers CreateFile[AW2] WritePrivateProfile\\w+ InitializeFromFilename D3DWriteBlobToFile'
SINK = re.compile(r'(?<![\w:])(?:std\s*::\s*|::\s*)?\b(%s)\s*\(|\b(ofstream)\b|(?<![\w:.>])(?:::\s*)?(write|open)\s*\(' % '|'.join(IO.split()))
# functions of our own that are named as the ones of POSIX: a bare write( / open( in these files is theirs, ::write( still counts
LOCAL = {'jobs.cpp': ('open',), 'dd_shore.h': ('write',), 'airgroup_panel.cpp': ('write',), 'hud_readouts.cpp': ('write',), 'archive.h': ('write',), 'archive_text.cpp': ('open', 'write'),
         'under_water.cpp': ('write',), 'films32.cpp': ('open',), 'x11_desk.h': ('open',), 'loadout_line.cpp': ('write',)}
class Fn:
    @cached_property
    def raw(s):
        """what the body names: file operations, calls, functions handed over as values, words"""
        at = lambda m: s.line + s.body.count('\n', 0, m.start()); calls = {}
        for m in CALL.finditer(s.body):
            if m[3] not in KEY and (m[3] in ('write', 'open') or not SINK.match(m[3] + '(')): calls.setdefault((m[1], tuple(re.findall(r'\w+', m[2])), m[3]), at(m))
        value = [(m[1], at(m)) for m in VALUE.finditer(s.body) if not THREAD.search(s.body[s.body.rfind(';', 0, m.start()) + 1:m.start() + 1])]   # a new thread is not the frame
        return [(m[1] or m[2] or m[3], at(m)) for m in SINK.finditer(s.body) if m[3] not in LOCAL.get(base(s), ()) or '::' in m[0]], [(*k, l) for k, l in calls.items()], value, set(re.findall(r'\b[A-Za-z_]\w*', s.body))
    def __init__(s, file, line, scope, name, body, static, cls=''):   # cls: its class ('' = a free function); static None = a macro
        s.file, s.line, s.scope, s.name, s.body, s.static, s.cls = file, line, scope, name, body, static, cls; s.tu = 'renderer' if file.startswith(HOST) or file == 'renderer/r4core.cpp' else file if file.endswith('.cpp') else ''
    def __str__(s): return '::'.join(s.scope + (s.name,)) + ' (%s:%d)' % (s.file.replace(HOST, ''), s.line)
def bare(t): return SKIP.sub(lambda m: ('' if m[0][0] == '/' else '""') + '\n' * m[0].count('\n') or ' ', t)
def head(h):
    """what the text before a '{' opens: ('scope', name) | ('fn', name) | None (an initialiser)"""
    h = LINE.sub('', h).strip()
    while h.startswith('template'):
        i = h.find('<'); d = 0
        for j in range(max(i, 0), len(h)):
            d += (h[j] == '<') - (h[j] == '>')
            if not d: break
        h = h[j + 1:].strip()
    while m := re.search(r'\b(?:alignas|__declspec|__attribute__)\s*\(', h):
        i = m.end(); d = 1
        while d and i < len(h): d += (h[i] == '(') - (h[i] == ')'); i += 1
        h = (h[:m.start()] + h[i:]).strip()
    h = re.sub(r'\[\[.*?\]\]', '', h).strip()
    if re.match(r'(?:inline\s+)?namespace\b', h): return 'scope', (re.findall(r'[\w:]+$', h) or [''])[0].replace('namespace', '').replace('inline', '')
    if h.startswith('extern') and '(' not in h: return 'scope', ''
    m = re.match(r'(?:typedef\s+|static\s+|inline\s+)*(?:struct|class|union)\b\s*(\w*)', h)
    if m and '(' not in h.split(':')[0]: return 'class', m[1]
    e = re.search(r'(?<![=!<>])=(?!=)', h.split('(')[0]) if 'operator' not in h.split('(')[0] else None
    if e: n = re.findall(r'(\w+)\s*(?:\[[^\]]*\]\s*)?$', h[:e.start()]); return ('fn', n[0]) if n and '[' in h[e.end():] else None
    for m in re.finditer(r'((?:\w+\s*(?:<[^<>()]*>)?\s*::\s*)*~?\w+)\s*\(', h):
        if re.split(r'\W+', m[1])[-1] not in KEY: return 'fn', re.sub(r'\s|<[^<>]*>', '', m[1])
    return ('fn', 'operator') if 'operator' in h and '(' in h else None
def functions(file, text):
    """(functions and macros, names that point to functions, names after using, words that may be classes) of one source"""
    t = bare(text); out, alias = [], {}
    for m in LINE.finditer(t):
        d = m[1] == 'define' and re.match(r'\s+(\w+)(\([^)]*\))?\s*(.*)', m[2], re.S)
        if d and (d[2] and '(' in d[3] or re.fullmatch(r'[\w:]+\s*', d[3])): out.append(Fn(file, t.count('\n', 0, m.start()) + 1, (), d[1], d[3] if d[2] else d[3].strip() + '()', None))
    for m in re.finditer(r'\b(\w+)\s*=\s*&?\s*((?:\w+::)*\w+)\s*[;,)]', t): alias.setdefault(m[1], set()).add(m[2].split('::')[-1])
    t = re.sub(r'^[ \t]*#[ \t]*if 0\b.*?^[ \t]*#[ \t]*(?:else|endif)[^\n]*', lambda m: '\n' * m[0].count('\n'), t, flags=re.M | re.S) if re.search(r'#[ \t]*if 0\b', t) else t
    t = LINE.sub(lambda m: m[0] if re.match(r'if|el|endif', m[1]) else '\n' * m[0].count('\n'), t)
    stack, ifs, last, body, line, at = [], [], 0, None, 1, 0   # stack: (kind, name)
    for m in TOK.finditer(t):
        c = m[0]
        if '#' in c:
            w = c.split('#')[1].strip()
            if w.startswith('if'): ifs.append((list(stack), body))
            elif w == 'endif': ifs and ifs.pop()
            elif ifs and body is not None and ifs[-1][1] == body or ifs and body is None and ifs[-1][1] is None: stack = list(ifs[-1][0])   # the other branch starts from the same braces
            continue
        if c == ';':
            if body is None and (not stack or stack[-1][0] in ('scope', 'class')): last = m.end()
            continue
        if c == '{':
            if body is not None or stack and stack[-1][0] == 'init': stack.append(('', '')); continue
            h = t[last:m.start()]
            if h.count('(') != h.count(')'): stack.append(('init', '')); continue
            k = head(h)
            if k and k[0] == 'fn' and re.search(r'\)[^()]*:', h) and re.search(r'[\w>]\s*$', h) and not re.search(r'\b(?:const|override|noexcept|final|mutable)\s*$', h) and re.search(r':(?!:)', re.sub(r'::', '', h[h.find(')'):])): stack.append(('init', '')); continue   # Foo() : a{1}
            if not k: stack.append(('init', '')); continue
            if k[0] in ('scope', 'class'): stack.append(k); last = m.end(); continue
            stack.append(k); body = (m.end(), h, len(stack)); continue
        if not stack: last = m.end(); continue
        k = stack.pop()
        if body is not None:
            if len(stack) < body[2]:
                scope = tuple(x for s in stack if s[0] in ('scope', 'class') for x in s[1].split('::') if x); q = k[1].split('::'); a = last + len(body[1]) - len(body[1].lstrip()); line += t.count('\n', at, a); at = a
                out.append(Fn(file, line, scope + tuple(x for x in q[:-1] if x), q[-1], body[1][body[1].find('('):] + t[body[0]:m.start()], bool(re.search(r'\bstatic\b', body[1])) and stack[-1:] != [] and stack[-1][0] != 'class' or not stack and bool(re.search(r'\bstatic\b', body[1])), stack[-1][1] if stack and stack[-1][0] == 'class' else q[-2] if len(q) > 1 else ''))
                body = None; last = m.end()
        elif k[0] in ('scope', 'class'): last = m.end()
    return out, alias, set(re.findall(r'\busing\s+(?:namespace\s+)?((?:\w+::)*\w+)\s*;', t)), set(re.findall(r'\b[A-Z]\w*', t))

# ---- who calls whom, by name
STD = {'std', 'fs', 'chrono', 'this_thread', 'DirectX', 'ImGui', 'filesystem'}
class Graph:
    def __init__(s, parsed):
        s.fns, s.by, s.alias, s.cls, s.use, s.words = [], {}, {}, {}, {}, {}
        for n, (f, a, u, w) in parsed.items():
            s.fns += f; tu = Fn(n, 0, (), '', '', None).tu; s.use.setdefault(tu, set()).update(x.split('::')[-1] for x in u); s.words.setdefault(tu, set()).update(w)
            for k, v in a.items(): s.alias.setdefault(k, set()).update(v)
        for f in s.fns:
            s.by.setdefault(f.name, []).append(f)
            if f.cls and f.name.lstrip('~') == f.cls: s.cls.setdefault(f.cls, []).append(f)   # a constructor or destructor runs where its class is named
        s.memo = {}
    def find(s, f, member, qual, name):
        c = [g for g in s.by.get(name, ()) if g is not f and (g.tu == f.tu or not g.tu or not g.static)]
        if member: return [g for g in c if g.cls and (g.tu in ('', f.tu) or g.cls in s.words[f.tu])]   # a class this unit knows
        if qual:
            if qual[0] in STD: return []
            m = [g for g in c if g.scope[-len(qual):] == qual]
            return m or [g for g in c if g.scope[-1:] == qual[-1:]]
        near = [(len(g.scope), g) for g in c if g.scope == f.scope[:len(g.scope)]]   # as C++ looks: the innermost scope round the caller first
        if near: return [g for n, g in near if n == max(near, key=lambda x: x[0])[0]]
        return [g for g in c if f.static is None or g.scope and (g.name in s.use[f.tu] or g.scope[-1] in s.use[f.tu]) and not g.cls]
    def edges(s, f):
        """[(name of the callee or sink, function | None for a sink, line)]"""
        if id(f) in s.memo: return s.memo[id(f)]
        out = [(n, None, l) for n, l in f.raw[0]]
        for dot, qual, n, l in f.raw[1]:
            for x in (n, *s.alias.get(n, ())): out += [(g.name, g, l) for g in s.find(f, dot and x == n, qual if x == n else (), x)]
        for n, l in f.raw[2]:
            if n in s.by: out += [(g.name, g, l) for g in s.find(f, None, (), n) if g.static is not None and not g.cls]
        for w in f.raw[3] & s.cls.keys(): out += [(g.name, g, f.line) for g in s.cls[w] if g is not f and (g.tu == f.tu or not g.tu)]
        s.memo[id(f)] = out; return out
def base(f): return f.file.rsplit('/', 1)[-1]
def walk(g, roots, allow):
    """(faults with their call paths, ALLOW entries used, functions reached)"""
    seen, todo, out, used = {}, deque(), [], set()
    for file, name in roots:
        r = [f for f in (g.fns if name == '*' else g.by.get(name, ())) if f.file == file and f.static is not None]
        if not r: out.append('ROOTS: %s in %s is gone: name the function that took its place' % (name, file))
        for f in r: seen[id(f)] = None; todo.append(f)
    while todo:
        f = todo.popleft()
        for name, to, line in g.edges(f):
            k = [k for k in ((base(f), f.name, name), ('*', '*', name)) if k in allow]
            if k: used.add(k[0]); continue
            if to is None:
                p, x = [], f
                while x is not None: p.append(str(x)); x = seen[id(x)]
                out.append('%s:%d: %s | %s' % (f.file.replace(HOST, ''), line, name, ' <- '.join(p)))
            elif id(to) not in seen: seen[id(to)] = f; todo.append(to)
    return out + ['ALLOW names %s, %s -> %s, which is gone or not reached' % k for k in allow if k not in used], len(seen)

# ---- where a frame begins; '*' = every function of the file (the game calls them for each draw)
ROOTS = [(HOST + 'bsp_r4host.cpp', n) for n in ('presentFrame', 'routeRec', 'onHeightGen', 'Log')] + [(HOST + 'lib/bsp_r4lib_impl.inl', n) for n in ('Submit', 'Pump')] + \
        [('d3d9/ring.cpp', n) for n in ('begin', 'frame_end', 'pace', 'render_loop', 'upload_tex', 'upload_buf')] + [('d3d9/%s.cpp' % n, '*') for n in ('device', 'short', 'packet', 'objects', 'less_draws', 'facade', 'cascade_walk')] + \
        [('runtime/rt.cpp', 'glog'), ('boot/engine_log.cpp', 'log_'), ('boot/engine_log.cpp', 'puts_'), ('clean/ultra_x64.cpp', 'Log')]
R4 = 'bsp_r4host.cpp'; NOTE = 'only after a note of a flight tool or a [diag] / d3d9.ini key that the player package does not set'
ALLOW = {   # (file, function, what it calls): why no frame of a player waits there
    ('*', '*', 'gstop'): 'STOP: the program ends, the log must be on the disk',
    ('rt.cpp', 'glog', '_fsopen'): 'the first line of the program opens the file (static), before any frame',
    ('engine_log.cpp', 'line', 'fopen'): 'Linux: the first line opens the file (static), at the start of the game',
    ('async_log.h', 'thread', 'fprintf'): 'the system refused the writer thread: said once, where a file is opened',
    ('async_log.h', 'add_file', 'fprintf'): 'more than 16 log files: said where a file is opened',
    ('async_log.h', 'add_file', 'fflush'): 'called where a file is opened: glog, console and engine_log once (static), the others in the places below',
    ('device.cpp', 'create_device', 'start'): 'the renderer starts: no frame yet',
    ('device.cpp', 'reset', 'restart'): 'the graphics device was lost: everything is loaded again',
    ('ring.cpp', 'begin', 'trace'): 'g_trace: d3d9.ini trace=, a recording for tests',
    ('ring.cpp', 'frame_end', 'trace'): 'the same recording',
    ('ring.cpp', 'shots', 'trace'): 'the same recording',
    ('ring.cpp', 'frame_end', 'ops_watch'): 'd3d9.ini ops_file=, a test: one file in a run',
    ('ring.cpp', 'shots', 'r4_savepng'): 'd3d9.ini shots= / shot_every= / burst_clock=: pictures of a flight tool',
    ('ring.cpp', 'render_loop', 'r4_savepng'): 'the same pictures, on the thread of the renderer',
    (R4, 'presentFrame', 'savePNG'): NOTE + ' ("capture"), or S in the mirror window, which the game does not have',
    (R4, 'begin', 'savePNG'): 'BSP_SHOT_REF=1, a proof run of the screenshot key; the key itself writes on a thread of its own (shot::worker)',
    ('overlay_lib.inl', 'beforePresent', 'savePNG'): 'g_testShot: a test of the performance line',
    ('perf_overlay.h', 'Init', 'threadMain'): 'the thread of the performance panel: it reads /proc there',
    (R4, 'dispatch', 'snapshotTarget'): NOTE + ' ("snaptex", "snaprt", "capture")',
    (R4, 'dispatch', 'traceBegin'): NOTE + ' ("trace on")',
    (R4, 'dispatch', 'traceEnd'): NOTE + ' ("trace on")',
    ('*', '*', 'traceAppend'): 'called with g_traceRec only: ' + NOTE + ' ("trace on")',
    (R4, 'dispatch', 'open'): NOTE + ' ("audit": [diag] frame_audit); its lines go through the ring',
    (R4, 'dispatch', 'gpuOpen'): NOTE + ' ("gpuprof"); its lines go through the ring',
    (R4, 'dispatch', 'gpuFlush'): NOTE + ' ("gpuprof end")',
    (R4, 'routeRec', 'scOpen'): '[v] r7_synth_check=2, a comparison of recordings',
    ('*', '*', 'scAppend'): '[v] r7_synth_check=2, a comparison of recordings',
    (R4, 'dispatch', 'ofstream'): 'a shader that is not in shaders.bin, once when the game makes it (loading); none in the flight of the owner of 25.12',
    (R4, 'uploadTex', 'onUpload'): '[v] texhd=1, never shipped: reads its picture when the game uploads the texture',
    (R4, 'compileByText', 'bspWriteBlob'): 'a shader the package has no blob for, once on a machine: it was compiled just before (tools/shader_cache/package_blobs.py keeps the package whole)',
    ('shader_cache.inl', 'bspCompile', 'bspWriteBlob'): 'BSP_SHADER_CACHE=dump, a developer run',
    ('shader_cache.inl', 'bspCompile', 'ofstream'): 'BSP_SHADER_CACHE=dump, a developer run',
    ('shader_cache.inl', 'lookup', 'fprintf'): 'Linux: a shader is missing in the cache, once for each; pack.py asks for every shader first and refuses such a package',
    ('bsp_r4host_wrg.inl', 'onPresent', 'event'): 'white-rectangle guard: a test tool, off in the player settings (white_guard=0)',
    ('bsp_r4host_wrg.inl', 'onPresent', 'texReport'): 'white-rectangle guard, as above',
    ('bsp_r4host_rt.inl', 'trace', 'check'): '[v] rt_check=N, a test: the pictures of frame N',
    ('rt_vk.cpp', 'say', 'fprintf'): 'the renderer gives its Log to rtvk::init; stderr only in the test programs',
    ('rt_dxr.cpp', 'say', 'fprintf'): 'the renderer gives its Log to rtvk::init; stderr only in the test programs',
    ('win_shim.h', 'absent', 'fprintf'): 'Linux: one line for each Windows function that is missing there, the first time',
    **{('async_log.h', 'start', n): 'handed to the system there: runs when the program ends or crashes' for n in ('at_exit', 'on_unhandled', 'on_abort')},
}
# clean/own and imports: the game calls them through its table of addresses, which no graph of names can follow. So every function there that opens or
# writes a file itself has its reason here; a new one is a fault until somebody has looked when it runs.
SAVE = 'saves what the player just chose; the game needs to know whether it worked'
FLUSH = 'the game closes a profile or a save: it is on the disk before it replaces the old one, and the thread that closes it waits (no log; a save during play can cost a frame)'
PLACES = {('flags.cpp', 'readConfig'): 'reads replace.ini once (static)', ('ship_wake.cpp', 'readSwitch'): 'reads replace.ini once (static)', ('water_rounds.cpp', 'readBubbleEffect'): 'reads replace.ini once (static)',
    ('hydro.cpp', 'replaceIniInt'): 'reads replace.ini once (static)', ('gui_rows.h', 'gui_pops'): 'GUI_POPS, a check run', ('hot.h', 'addressAbove4GB'): 'BSP_CHECK_ADDRESSES, a test build; it stops there',
    ('luaconf.h', 'lua_popen'): 'io.popen, no script of the game calls it', ('luaconf.h', 'fputs'): 'the prompt of lua.exe, not in the game',
    ('table_cache.h', 'readTableChunk'): 'a script file is loaded', ('table_cache.h', 'saveTableChunk'): 'a script file is loaded for the first time',
    ('perf_overlay_option.cpp', 'writeBootIni'): SAVE, ('perf_overlay_option.cpp', 'flip'): SAVE, ('video_page.cpp', 'readFile'): 'the options page is opened', ('video_page.cpp', 'save'): SAVE,
    ('airgroup.cpp', 'saveProfile'): SAVE, ('airgroup.cpp', 'profile'): 'read once, at the first use', ('lua_scan.cpp', 'scanNow'): 'a test instrument, not in a release (modules.json)',
    ('handles.h', 'ownerSay'): 'stderr only in tests: boot/main sets the sink to glog', **{('retired_watch.cpp', n): 'BSP_WATCH_RETIRED / BSP_RETIRED_STOP, test runs' for n in ('note', 'onException', 'start', 'onSegv', 'retiredStopNow')},
    ('aa_mix.h', 'CadencePeak'): 'AA_DEBUG, a tool', ('media_os.h', 'open_wb'): 'recordings of the sound tests', ('media_os.h', 'open_film'): 'a film starts', ('media_os.h', 'read_real'): 'a sound bank is loaded', ('bik_file.h', 'file_open'): 'a film starts',
    ('imp_fmod.cpp', 'mix_wav'): 'G64_SOUND_LOG=2, on the mixing thread', ('imp_fmod.cpp', 'tick'): 'sound=3, tests', ('imp_live.cpp', 'live'): 'reads live.ini once (static)', ('imp_system.cpp', 'save_registry'): SAVE,
    ('imp_xlive.cpp', 'ReadGameFile'): 'reads a file of the game when the profile starts', **{('imp_kernel32_file.cpp', n): 'the files the game itself opens and writes (saves, profile, data): it waits for their result' for n in ('create_save', 'create_file', 'IMP')},
    **{('file_posix.cpp', n): 'Linux: the same files of the game' for n in ('openFile', 'writeAll', 'writeAt', 'flush', 'copyFile')}, ('imp_kernel32_file.cpp', 'close_save'): FLUSH, ('file_posix.cpp', 'flushSave'): FLUSH, **{('picker.cpp', n): 'the profile screen, before the game' for n in ('readAll', 'writeAll')}}
WORDS = tuple(w.encode() for w in 'fflush printf fputs fputc putc puts putchar fwrite open sync WriteFile FlushFile CreateFile WritePrivate ofstream InitializeFromFilename D3DWriteBlob write commit'.split())
def places(parsed, known):
    out, used = [], set()
    for n, (fns, *_) in parsed.items():
        for f in fns:
            if not f.raw[0]: continue
            if (base(f), f.name) in known: used.add((base(f), f.name))
            else: out.append('%s:%d: %s in %s: when does it run? (PLACES)' % (f.file, f.raw[0][0][1], f.raw[0][0][0], f.name))
    return out + ['PLACES names %s, %s, which is gone' % k for k in known if k not in used]

# ---- the code of 24.12.2026, before the ring
OLD_GLOG = r"""void glog(const char* fmt, ...) {
    char b[4096]; va_list a; va_start(a, fmt); vsnprintf(b, sizeof b, fmt, a); va_end(a);
    LARGE_INTEGER t; QueryPerformanceCounter(&t); std::lock_guard l(g_mx);
    if (!g_log) { g_log = _fsopen("guest64.log", "w", 0x20); QueryPerformanceFrequency(&g_tf); g_t0 = t; }
    for (FILE* f : {g_log, stdout}) if (f) { fprintf(f, "[%9.3f t%u] %s\n", double(t.QuadPart - g_t0.QuadPart) / g_tf.QuadPart, (unsigned)GetCurrentThreadId(), b); fflush(f); }
}"""
OLD_LOG = r"""static void Log(const char* f, ...) {
    char b[2048]; va_list a; va_start(a, f); vsnprintf(b, sizeof b, f, a); va_end(a);
    SYSTEMTIME t; GetLocalTime(&t);
    printf("[%02d:%02d:%02d.%03d] %s\n", t.wHour, t.wMinute, t.wSecond, t.wMilliseconds, b);
    if (g_logf) { fprintf(g_logf, "[%02d:%02d:%02d.%03d] %s\r\n", t.wHour, t.wMinute, t.wSecond, t.wMilliseconds, b); fflush(g_logf); }
}"""
OLD_LINE = r"""static void line(const char* tag, std::string s) {
    while (!s.empty() && (u8)s.back() < ' ') s.pop_back();
#ifdef _WIN32
    SYSTEMTIME t; GetLocalTime(&t); AcquireSRWLockExclusive(&g_l);
    if (g_f) { fprintf(g_f, "%04d-%02d-%02d %02d:%02d:%02d,%03d INFO [%s] %s\n", t.wYear, t.wMonth, t.wDay, t.wHour, t.wMinute, t.wSecond, t.wMilliseconds, tag, s.c_str()); fflush(g_f); } ReleaseSRWLockExclusive(&g_l);
#else
    static FILE* file = std::fopen("engine.log", "w");
    if (file) { std::fprintf(file, "INFO [%s] %s\n", tag, s.c_str()); std::fflush(file); }
#endif
}"""
def body(start): return re.compile(re.escape(start) + r'.*?\n\}', re.S)
PLANTS = [('bare POSIX write', HOST + R4, re.compile(r'(?<=\n)void line\(const char\* tag[^\n]*\{'), lambda m: m[0] + ' write(fd, buf, n);', r'write \| ftime::line '),
          ('Windows CRT open', HOST + R4, re.compile(r'(?<=\n)void line\(const char\* tag[^\n]*\{'), lambda m: m[0] + ' _wopen(path, flags);', r'_wopen \| ftime::line '),
          ('the old glog', 'runtime/rt.cpp', body('void glog(const char* fmt, ...) {'), lambda m: OLD_GLOG, r'rt\.cpp:\d+: fflush \| x32::glog '),
          ('the old Log of the renderer', HOST + R4, body('static void Log(const char* f, ...) {'), lambda m: OLD_LOG, r'bsp_r4host\.cpp:\d+: fflush \| Log '),
          ('the old line of engine.log', 'boot/engine_log.cpp', body('static void line(const char* tag, std::string s) {'), lambda m: OLD_LINE, r'engine_log\.cpp:\d+: fflush \| x32::line .* <- x32::log_ '),
          ('fflush two calls below presentFrame', HOST + R4, re.compile(r'(?<=\n)void line\(const char\* tag[^\n]*\{'), lambda m: m[0] + ' fflush(g_logf);', r'fflush \| ftime::line \S+ <- ftime::tick \S+ <- presentFrame ')]
def check_log(text):
    """'' = good, else what is wrong with the line of alog::summary"""
    m = re.findall(r'log writer: (\d+) lines, (\d+) dropped, (\d+) broken, ring at most (\d+).*?longest write ([\d.]+) ms', text)
    if not m: return 'no line "log writer: ...": the program did not end through quit_all'
    return ('%s lines dropped, %s broken' % (m[-1][1], m[-1][2]) if m[-1][1] != '0' or m[-1][2] != '0' else '')
def main():
    if sys.argv[1:2] == ['log']:
        bad = 0
        for p in sys.argv[2:]:
            text = Path(p).read_text(encoding='utf-8', errors='replace'); why = check_log(text); bad += bool(why)
            print('%s: %s %s' % (p, 'FAIL ' + why if why else 'ok', (re.findall(r'log writer: .*', text) or [''])[-1]))
        print('FRAME IO LOG ' + ('FAIL' if bad or not sys.argv[2:] else 'PASS')); return 1 if bad or not sys.argv[2:] else 0
    t0 = time.time(); text, own = {}, {}
    for g in CORE:
        for p in sorted(X.glob(g)):
            n = p.relative_to(X).as_posix() if X in p.resolve().parents else '../' + p.resolve().relative_to(X.parent).as_posix()
            if p.suffix in ('.cpp', '.h', '.inl') and not NOT.search(n): text[n] = p.read_text(encoding='latin-1')
    if len(text) < 100: print('FRAME IO FAIL: the sources are not here'); return 1
    names = [os.path.join(d, f).replace(os.sep, '/') for r in ('clean/own', 'imports') for d, _, fs in os.walk(X / r) for f in fs if f.endswith(('.cpp', '.h', '.inl')) and f not in ('addresses.h', 'miniaudio.h')]
    def read(p):
        with open(p, 'rb') as f: return p, f.read()
    with ThreadPoolExecutor(8) as pool:                                     # 9000 small files: the disk is what takes the time
        for p, b in pool.map(read, names):
            n = p[len(X.as_posix()) + 1:]
            if any(w in b for w in WORDS) and '/ffmpeg/' not in n and not NOT.search(n) and SINK.search(s := b.decode('latin-1')): own[n] = functions(n, s)
    if len(names) < 5000: print('FRAME IO FAIL: the sources of clean/own are not here'); return 1
    parsed = {n: functions(n, t) for n, t in text.items()}
    bad, reached = walk(Graph(parsed), ROOTS, ALLOW); bad += places(own, PLACES); miss = 0
    for b in bad: print('  ' + b)
    def plant(what, ok): nonlocal miss; print('plant %s: %s' % (what, 'CAUGHT' if ok else 'MISSED')); miss += not ok
    for what, file, old, new, want in PLANTS:
        t, n = old.subn(new, text[file], 1); plant(what, n == 1 and any(re.search(want, b) for b in walk(Graph({**parsed, file: functions(file, t)}), ROOTS, ALLOW)[0] if b not in bad))
    plant('an ALLOW entry that nothing uses', any('noSuch' in b for b in walk(Graph(parsed), ROOTS, {**ALLOW, (R4, 'presentFrame', 'noSuch'): ''})[0]))
    plant('a new file write in clean/own', len(places({**own, 'x': functions('clean/own/x.cpp', 'void f() { std::ofstream o("a"); }')}, PLACES)) > len(places(own, PLACES)))
    s = 'log writer: 9 lines, %d dropped, %d broken, ring at most 3 of 16384 slots, longest write 0.1 ms (9 bytes, x), 0 writes over 50 ms'
    plant('a guest64.log without the line, with dropped, with broken lines', check_log('x') and check_log(s % (1, 0)) and check_log(s % (0, 1)) and not check_log(s % (0, 0)))
    print('FRAME IO %s: %d functions reached from %d roots, %d allowed places, %.0f s' % ('FAIL' if bad or miss else 'PASS', reached, len(ROOTS), len(ALLOW) + len(PLACES), time.time() - t0)); return 1 if bad or miss else 0
if __name__ == '__main__': sys.exit(main())
