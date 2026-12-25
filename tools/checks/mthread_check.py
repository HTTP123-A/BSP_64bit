"""mthread_check.py - code that runs on worker threads (jobs helpers) calls no Lua and touches no unguarded shared state (mthread, 23.12).

  python -B tools/checks/mthread_check.py           exit 0 = every rule holds
  python -B tools/checks/mthread_check.py --plant   then each plant (a bad line put into the code, in memory) must be caught

Job bodies are marked in the source with `// MT_JOB_BEGIN <id>` ... `// MT_JOB_END <id>`. For each region the check reads the region and, transitively,
the bodies of the functions it calls that are defined in the same file or in the region's companion files (depth 4). In all of that text:
  J1 no Lua: lua_*, luaL_*, Lua*, ScriptGlobals, effectKind (B20.11: two jobs read the one Lua state; fix2010_check L1/L2)
  J2 no guest / game-state calls: x32::, callVirtual, call(, global<, m32(, gstop, the game allocator (game::take / put), operator new / malloc
  J3 no logging or random numbers from a helper: glog, ultra::Log, printf, rand(, the game RNG
  J4 no mutable shared variable: `static` that is not const/constexpr/inline function, writes to g_* globals, std::mutex locking (one owner per output)
Also:
  R1 every listed region exists, BEGIN/END pair up (a region that loses its END would make the scan read nothing or too much)
  T1 the Linux GetCurrentThreadId shims cache the thread id (a gettid system call on every D3D9 facade call was 25-38 % of the game thread)
"""
import os, re, sys

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
C = 'src/x64/clean/'

# region id -> (file, companion files whose functions the region may call)
REGIONS = {
    'sprite_prepare': (C + 'own/effects/sprite_jobs.h', []),
    'sprite_commit': (C + 'own/effects/sprite_jobs.h', []),
    'contact_jobs_find': (C + 'own/physics/contact_jobs.h', []),
    'contact_jobs_run': (C + 'own/physics/contact_jobs.h', []),
    'physics_contacts_walk': (C + 'own/physics/collide.cpp', [C + 'own/physics/contact_jobs.h']),
    'physics_contacts_test': (C + 'own/physics/collide.cpp', [C + 'own/physics/contact_jobs.h']),
}

BAD = [
    ('J1', r'\blua[L_]\w*|\bLua\w*|\bScriptGlobals\b|\beffectKind\b|\binFrameJob\b'),
    ('J2', r'\bx32::|\bcallVirtual\b|(?<![\w.>:])call\s*\(|\bglobal<|\bm32\s*\(|\bgstop\b|\bgame::take\b|\bgame::put\b|\bnew\s+\w|\bmalloc\s*\('),
    ('J3', r'\bglog\b|\bultra::Log\b|\bprintf\b|(?<![\w.])rand\s*\(|\bgameRandom\w*|\bRandom_\w+'),
    ('J4', r'(?m)^\s*static\s+(?!const\b|constexpr\b|inline\b|void\b|bool\b\s+\w+\s*\(|int\b\s+\w+\s*\()\w|\bg_\w+(?:(?:\.|->)\w+|\[[^\]]*\])*\s*(?:[-+*/|&^]?=(?!=)|\+\+|--)|(?:\+\+|--)\s*g_\w+|\block_guard\b|\bunique_lock\b|\.lock\s*\(\)'),
]

T1 = [(C + 'linux/boot/inc/windows.h', 'static_cast<DWORD>(syscall(SYS_gettid))'),
      (C + 'linux/native/inc/windows.h', 'static_cast<DWORD>(syscall(SYS_gettid))'),
      ('src/x64/d3d9/linux/d3d9_posix.h', 'static_cast<DWORD>(syscall(SYS_gettid))')]
T1_MUST = r'inline DWORD& tidCache\(\) \{ thread_local DWORD t = 0; return t; \}\s*inline DWORD GetCurrentThreadId\(\) \{\s*static const bool forkReset = \(pthread_atfork\(nullptr, nullptr, \[\] \{ tidCache\(\) = 0; \}\), true\);[^\n]*\n\s*DWORD& t = tidCache\(\); if \(!t\) t = '
T1_NOT = r'inline DWORD GetCurrentThreadId\(\) \{ return [^}]*syscall\(SYS_gettid\)'

KEYWORDS = set('if for while switch return sizeof static_cast reinterpret_cast const_cast decltype alignof catch'.split())


def read(path, texts):
    if path not in texts:
        with open(os.path.join(REPO, path), encoding='utf-8', errors='replace') as f: texts[path] = f.read()
    return texts[path]


def strip_comments(s):
    s = re.sub(r'/\*.*?\*/', ' ', s, flags=re.S)
    return re.sub(r'//[^\n]*', '', s)


def region(text, rid):
    b = [m.end() for m in re.finditer(r'//\s*MT_JOB_BEGIN\s+%s\b[^\n]*\n' % re.escape(rid), text)]
    e = [m.start() for m in re.finditer(r'//\s*MT_JOB_END\s+%s\b' % re.escape(rid), text)]
    if len(b) != 1 or len(e) != 1 or e[0] < b[0]: return None
    return text[b[0]:e[0]]


def body_of(text, name):
    """bodies of functions/lambdas named `name` defined in text (definition = name(...) followed by { at depth 0 of the signature)"""
    out = []
    for m in re.finditer(r'\b%s\s*\(' % re.escape(name), text):
        i, depth = m.end() - 1, 0
        while i < len(text):
            if text[i] == '(': depth += 1
            elif text[i] == ')':
                depth -= 1
                if depth == 0: break
            i += 1
        j = i + 1
        tail = re.match(r'\s*(?:const\s*)?(?:noexcept\s*)?(?:->\s*[\w:<>&*\s]+)?\s*\{', text[j:])
        if not tail: continue
        k, depth = j + tail.end() - 1, 0
        start = k
        while k < len(text):
            if text[k] == '{': depth += 1
            elif text[k] == '}':
                depth -= 1
                if depth == 0: break
            k += 1
        out.append(text[start:k + 1])
    return out


def scan_text(rid, texts):
    path, companions = REGIONS[rid]
    files = [path] + companions
    code = [strip_comments(read(f, texts)) for f in files]
    r = region(read(path, texts), rid)
    if r is None: return None
    seen, todo, parts = set(), [strip_comments(r)], []
    for _ in range(5):
        nxt = []
        for t in todo:
            parts.append(t)
            for name in set(re.findall(r'\b([A-Za-z_]\w*)\s*\(', t)) - KEYWORDS - seen:
                seen.add(name)
                for c in code: nxt += body_of(c, name)
        todo = nxt
        if not todo: break
    return '\n'.join(parts)


def judge(texts):
    bad = []
    for rid in REGIONS:
        t = scan_text(rid, texts)
        if t is None: bad.append(('R1', rid, 'region missing or BEGIN/END do not pair')); continue
        for code, rx in BAD:
            m = re.search(rx, t)
            if m: bad.append((code, rid, 'uses %r' % m.group(0)[:60]))
    for path, _ in T1:
        s = read(path, texts)
        if not re.search(T1_MUST, s) or re.search(T1_NOT, s): bad.append(('T1', path, 'GetCurrentThreadId is not the per-thread cache'))
    return bad


# plants: (name, file, old, new); each must make judge() report something new
SPRITE, CONTACT, COLLIDE = C + 'own/effects/sprite_jobs.h', C + 'own/physics/contact_jobs.h', C + 'own/physics/collide.cpp'
PLANTS = [
    ('lua_in_prepare', SPRITE, '    q.picturesMove = 0;\n', '    q.picturesMove = 0;\n    lua_gettop(L);\n'),
    ('effectKind_in_commit', SPRITE, '    Particle& p = s.at(i);\n    p.place = q.place;', '    Particle& p = s.at(i);\n    effectKind(7);\n    p.place = q.place;'),
    ('guest_call_in_prepare', SPRITE, '    q.helped = !t_caller;\n', '    q.helped = !t_caller;\n    callVirtual(p.kind.get(), 10, {});\n'),
    ('log_in_commit', SPRITE, '    if (q.picturesMove) {', '    glog("commit %d", i);\n    if (q.picturesMove) {'),
    ('static_counter_in_find', CONTACT, '    f.overflow = false;\n', '    f.overflow = false;\n    static int s_seen; ++s_seen;\n'),
    ('global_write_in_run', CONTACT, '        for (int i = from; i < to; ++i) findOne(', '        g_cost.pairs += 1;\n        for (int i = from; i < to; ++i) findOne('),
    ('lock_in_walk', COLLIDE, '        const Pair& pair = *system.pairs[i].get();\n        Body *a = pair.a->body.get(), *b = pair.b->body.get();\n        for (Shape* shapeA = a->firstShape.get(); shapeA; shapeA = shapeA->next.get())\n            for (Shape* shapeB = b->firstShape.get(); shapeB; shapeB = shapeB->next.get())\n                if (!visit',
     '        const std::lock_guard<std::mutex> hold(g_lock);\n        const Pair& pair = *system.pairs[i].get();\n        Body *a = pair.a->body.get(), *b = pair.b->body.get();\n        for (Shape* shapeA = a->firstShape.get(); shapeA; shapeA = shapeA->next.get())\n            for (Shape* shapeB = b->firstShape.get(); shapeB; shapeB = shapeB->next.get())\n                if (!visit'),
    ('lua_in_callee_of_test', COLLIDE, None, None),   # filled below: a Lua call inside testShapes (reached through the region, not written in it)
    ('region_end_lost', SPRITE, '// MT_JOB_END sprite_commit\n', '\n'),
    ('gettid_syscall_back', 'src/x64/d3d9/linux/d3d9_posix.h', None, 'inline DWORD GetCurrentThreadId() { return (DWORD)syscall(SYS_gettid); }'),
]


def plant_text(name, path, old, new, texts):
    s = read(path, texts)
    if name == 'lua_in_callee_of_test':
        m = re.search(r'\btestShapes\s*\([^)]*\)\s*\{', s)
        if not m: return None
        return s[:m.end()] + '\n    lua_pushnil(L);' + s[m.end():]
    if name == 'gettid_syscall_back':
        m = re.search(r'inline DWORD& tidCache\(\).*?\n\}', s, re.S)
        if not m: return None
        return s[:m.start()] + new + s[m.end():]
    if old not in s: return None
    return s.replace(old, new, 1)


def main():
    texts = {}
    bad = judge(texts)
    for rid in REGIONS:
        mine = [b for b in bad if b[1] == rid]
        print('%s %s (%s)%s' % ('PASS' if not mine else 'FAIL', rid, REGIONS[rid][0], '' if not mine else ': ' + '; '.join('%s %s' % (b[0], b[2]) for b in mine)))
    for path, _ in T1:
        mine = [b for b in bad if b[1] == path]
        print('%s T1 %s%s' % ('PASS' if not mine else 'FAIL', path, '' if not mine else ': ' + mine[0][2]))
    fails = len(bad)
    if '--plant' in sys.argv:
        base = set(bad); missed = 0
        for name, path, old, new in PLANTS:
            t = plant_text(name, path, old, new, texts)
            if t is None: print('PLANT %s: text to plant not found in %s (plant out of date)' % (name, path)); missed += 1; continue
            planted = dict(texts); planted[path] = t
            caught = [b for b in judge(planted) if b not in base]
            print('plant %s -> %s' % (name, 'CAUGHT ' + ', '.join(sorted({b[0] for b in caught})) if caught else 'NOT CAUGHT')); missed += not caught
        print('mthread: %d regions, %d plants caught of %d' % (len(REGIONS), len(PLANTS) - missed, len(PLANTS)))
        fails += missed
    print('mthread_check: %s' % ('OK' if not fails else '%d FAILED' % fails))
    return 1 if fails else 0


if __name__ == '__main__':
    sys.exit(main())
