# lua_handles.py - check (step 2b, Lua handles): the handle table and the scan of the Lua heap for bare object addresses, run on the shipped Lua without the game.
#   python -B tools/checks/lua_handles.py              builds and runs src/x64/clean/tests/lua_handles; exit 1 = a fault
#   python -B tools/checks/lua_handles.py --selftest   the test, then each plant (one fault in a copy of one header): every plant must FAIL with its own text
# Then effect_rows_test.cpp: the rows StopEffect and DestroyEffect with the game's LuaObject (lua_values.cpp) on the same Lua, with plants of their own.
# The Lua part (lua_host.cpp = own/lua64.cpp + a stand-in for the game) is compiled once; a plant compiles the test alone. Needs cl.exe; at most 3 side by side.
import concurrent.futures, os, re, shutil, subprocess, sys
R = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..')).replace('\\', '/')
CLEAN = R + '/src/x64/clean'; TEST = CLEAN + '/tests/lua_handles'; WORK = R + '/out/lua_handles'
sys.path.insert(0, R + '/tools/build')
PRE = CLEAN + '/pre_x64.h'
FLAGS = ['/nologo', '/c', '/O2', '/GS-', '/EHs', '/std:c++20', '/bigobj', '/fp:precise', '/w', '/we4311', '/we4302', '/FI' + PRE, '/DBSP_LIFT_PLAIN_COUNTER=1',
         '/DDCALL_ENABLE=0', '/DX64_PORT=1', '/D_CRT_SECURE_NO_WARNINGS', '/I' + CLEAN, '/I' + CLEAN + '/own', '/I' + CLEAN + '/own/script']
LUA = ['tests/lua_handles/lua_host.cpp', 'own/crt/crt2008_math.c']
LOW = 0x4000 | 0x08000000                                                     # below normal priority, no window

# name: (file, old text, new text, text the failing test must print)
T, S, X = 'handle_table.h', 'heap_scan.h', 'heap_exchange.h'                      # in own/script
PLANTS = {
    'slot 0 is given': (T, '    HandleTable() { slots_.emplace_back(); }\n', '', 'a small word is no handle'),
    'generation stays at the end': (T, '            ++slots_[slot].generation;\n', '', 'an old handle does not find the next life'),
    'generation is not looked at': (T, ' || slots_[slot].generation != (handle & kMostLives)', '', 'an old handle does not find the next life'),
    'object stays after its end': (T, '        slots_[slot].object = nullptr;\n', '', 'no handle of the used-up slot finds anything'),
    'effects are not marked': (T, 'slots_[found->second].isEffect = true;', 'slots_[found->second].isEffect = false;', 'an effect is told from a unit'),
    'the mark of an effect stays': (T, '        slots_[slot].isEffect = false;\n', '', 'a unit in the slot of an effect is a unit'),
    'retire does nothing': (T, '        const auto found = byObject_.find(object);\n        if (found == byObject_.end()) return false;', '        const auto found = byObject_.find(object);\n        return found != byObject_.end();', 'GetPosition after Kill gives nil'),
    'address is kept after its end': (T, '        byObject_.erase(found);\n', '', 'an object ends once'),
    'a new handle each time': (T, '        if (found != byObject_.end()) return pack(found->second);\n', '        if (found != byObject_.end()) { ++slots_[found->second].generation; free_.push_back(found->second); byObject_.erase(found); }\n', 'one object keeps one handle'),
    'object cut to 32 bits': (T, '        slots_[slot].object = object;\n', '        slots_[slot].object = reinterpret_cast<const void*>(reinterpret_cast<std::uintptr_t>(object) & 0xFFFFFFFFu);\n', 'above 4 GB too'),
    'generations wrap': (T, 'if (slots_[slot].generation < kMostLives) {', 'if ((slots_[slot].generation &= kMostLives - 1) < kMostLives) {', 'a slot has 4095 lives'),
    'used-up slot goes on': (T, 'if (slots_[slot].generation < kMostLives) {', 'if (slots_[slot].generation < kMostLives || (slots_[slot].generation = 0, true)) {', 'a used-up slot is not used again'),
    'last free slot goes first': (T, 'free_.front();\n            free_.pop_front();', 'free_.back();\n            free_.pop_back();', 'free slots go out oldest first'),
    'a full table goes on': (T, 'slots_.size() == kMostSlots', 'slots_.size() == kMostSlots + 1', 'a full table stops the program'),
    'any low word was given': (T, 'if (slot >= slots_.size() || generation == 0) return false;', 'if (slot >= slots_.size()) return true;', 'words that were never given'),
    'a handle as high as an address': (T, 'return slot << kGenerationBits | slots_[slot].generation;', 'return (slot << kGenerationBits | slots_[slot].generation) ^ 0x80000000u;', 'a handle lies below the guest heap'),
    'scan skips fields by name': (S, '            value(node + offsetof(Legacy32_Node, value),', '            if (false) value(node + offsetof(Legacy32_Node, value),', 'a raw address in a global'),
    'scan skips lists': (S, 'i < table->arraySize;', 'i < 0;', 'a raw address in a list'),
    'scan skips keys': (S, '            value(node + offsetof(Legacy32_Node, key),', '            if (false) value(node + offsetof(Legacy32_Node, key),', 'a raw address as a key'),
    'scan skips up-values': (S, '            value(upValue->place,', '            if (false) value(upValue->place,', 'a raw address in an up-value'),
    'scan skips C functions': (S, 'if (function->flags)', 'if (false)', 'a raw address in a C function'),
    'scan skips full userdata': (S, 'i + 4 <= block->bytes;', 'i + 8 <= block->bytes;', 'a raw address in full userdata'),
    'scan skips stacks': (S, 'place < thread->top;', 'place < thread->stack;', 'a raw address on the stack of a coroutine'),
    'scan skips numbers': (S, 'if (number >= 1 && ', 'if (number < 0 && ', 'a raw address as a number'),
    'scan takes unknown words': (S, '        else fault(Find::kUnknown, word, place());', '        else ++report_.stale;', 'a word nobody gave out'),
    'scan sees one object': (S, 'at = view<Legacy32_Object>(at)->next) {\n            ++report_.objects;', 'at = 0) {\n            ++report_.objects;', 'the scan looks at the heap'),
    'scan does not name the unit': (S, 'fault.place += holderOf(first, table);', 'fault.place += "";', 'a unit pushed by address is named'),
    'stale counts as live': (S, 'else if (handles_.wasGiven(word)) ++report_.stale;', 'else if (handles_.wasGiven(word)) ++report_.handles;', 'live and ended handles are counted'),
    'the mark of require is a fault': (S, '::rdata_D7983C;', '::rdata_D7983C + 4;', 'the mark of package.require is no fault'),
    'judge: a bare address passes': (X, '        return ~word;', '        return word;', 'an address written without the table is a difference'),
    'judge: the next object is the same': (X, 'handles_.find(word)) return', 'handles_.find(word + (1u << 12)) ? handles_.find(word + (1u << 12)) : handles_.find(word)) return', 'another object is a difference'),
    'judge: an ended object is lost': (X, '            if (one.handle == word) return one.word;', '            if (false) return one.word;', 'after our run the heap has the exe'),
    'judge: fields are not taken in': (X, '                if (table->sizePower < 24) values', '                if (false) values', 'our run sees handles'),
    'judge: lists are not taken in': (X, 'table->arraySize > 0 ? table->arraySize : 0', '0', 'our run sees handles'),
    'judge: up-values are not taken in': (X, '->place == own) values', '->place != own) values', 'no address is left in the heap for our run'),
    'judge: stacks are not taken in': (X, 'view<Legacy32_State>(at)->stack <= view<Legacy32_State>(at)->stackLast)', 'false)', 'no address is left in the heap for our run'),
    'judge: C functions are not taken in': (X, 'view<Legacy32_Function>(at)->flags) values', 'false) values', 'no address is left in the heap for our run'),
    'judge: the mark of require is exchanged': (X, ' && !isRequireMark(value->word)', '', 'our run sees handles'),
    'judge: given back memory keeps handles': (X, 'value->word == one.handle) value->word = one.word;', 'value->word == one.handle) {}', 'no handle stays in memory that our run gave back'),
    'judge: a place that became nil keeps a handle': (X, 'if (!isNil || isHandle(word)) word', 'if (!isNil) word', 'no handle stays in a place that became nil'),
    'judge: a place is given back twice': (X, 'if (done.contains(one.place) || ', 'if (', 'a place is given back once'),
    'judge: an old true is taken for a handle': (T, '    HandleTable() { slots_.emplace_back(); }\n', '', 'the word of an old true is no handle'),   # word 1 is no handle since slot 0 is never given
    'judge: take keeps no note': (X, '            taken_.push_back({place, word, handle});\n', '', 'after our run the heap has the exe'),
    'a unit pushed by its address': ('lua_handles_test.cpp', 'raw ? block : handle', 'block', 'a heap with handles only is clean'),
}

# effect_rows_test.cpp: the game's own sources around it, compiled once; a plant compiles the test and lua_values.cpp with the copy
ROWS = ['own/lua_cpp.cpp', 'own/gui_call.cpp', 'own/shared/strings.cpp', 'own/native64/twin.cpp',
        'own/script/lua_state_owner_release_tracked_object.cpp', 'own/script/lua_slot_patches.cpp', 'own/ships/role_state.cpp']   # role_state: lua_cpp formationOf asks roleOf (U4f)
B, V = 'script_bindings.h', 'lua_values.cpp'
ROW_PLANTS = {
    'rows: an ended effect counts as no argument': (B, 'if (!hasEnded) destroyEffects(effect);', 'destroyEffects(effect);', 'the pointer of an effect that has ended does nothing'),
    'rows: the handle is taken for an address': (V, '== kPointer ? objectOf(game::addressOf(word)) : word;', '== kPointer ? word : word;', 'a fault at address'),
    'rows: the address goes to the script': (V, 'luaPushHandle(L, handleOf(object));', 'luaPushHandle(L, game::addressOf(object));', 'StopEffect with a pointer stops that one'),
    'rows: an old handle finds the next effect': (T, ' || slots_[slot].generation != (handle & kMostLives)', '', 'the old pointer does not reach the new effect'),
    'rows: numbers are used again': (T, 'if (slots_[slot].generation < kMostLives) {', 'if ((slots_[slot].generation &= kMostLives - 1) < kMostLives) {', 'no number is used twice'),
}

# A light userdata is written and read in own/script/lua_values.cpp only. Any other use of Lua's raw functions would take a handle for an address and crash in the game.
# (The judge shows the same fault as a crash at a small address: tools/faultsim, twin type LuaHeap.)
RAW = re.compile(r'A67910|A67BE0|A67950|luaToUserDataCall|script::pushUserdata|lua::topointer|lua_(?:touserdata|pushlightuserdata|topointer)\b|\blua(?:ToUserData|ToPointer|PushHandle)\(', re.I)
RAW_USERS = {                                                                  # file: (count, why it meets no object of the game)
    'src/x64/clean/own/script/replace.h': (6, 'the three calls that lua_values.cpp uses'),
    'src/x64/clean/own/script/lua_values.cpp': (3, 'the one place: pushValue(void*), objectAt; anyPointerOf is asked for functions and tables'),
    'src/x64/clean/own/lua64.cpp': (10, 'the Lua library itself: its rows'),
    'src/x64/clean/own/auto_lanef/lua.cpp': (3, 'debug.sethook (a fixed key and the lua_State) and io.lines (a file of Lua)'),
    'src/x64/clean/own/generated_mixed/xsharedc2f870e_01.cpp': (3, 'package.require: a fixed mark'),
    'src/x64/clean/own/lanec_shared/xshareda64270_01.cpp': (4, 'io library: files of Lua, full userdata'),
    'src/x64/clean/own/lanec_shared/xshareda64270_calls.h': (3, 'the call of the io library'),
    'src/x64/clean/own/shared/k3_direct.h': (2, 'generated list of direct calls'), 'src/x64/clean/own/shared/k3_direct.cpp': (2, 'generated list of direct calls'),
    'src/game/dll/features/lua_binding_install.cpp': (1, 'old 32-bit DLL, in no module'), 'src/game/lua_bindhot/adapter32/lua_bind_hot_feature.cpp': (1, 'old 32-bit DLL, in no module'),
}
RAW_OUT = ('src/game/exe/', 'src/x64/clean/own/exe/', 'src/x64/clean/own/lua64/', 'src/x64/clean/tests/', 'src/x64/tests/', 'src/x64/test/', 'src/x64/k3/')
def raw_users(read=None, extra=()):
    """-> faults: files that use a raw function and are not listed, or whose count changed"""
    names = subprocess.run(['git', 'grep', '--untracked', '-lIiE', 'A67910|A67BE0|A67950|luaToUserDataCall|pushUserdata|topointer|touserdata|lightuserdata|luaPushHandle', '--', 'src/game', 'src/shared', 'src/entry_x64', 'src/x64'],
                           cwd=R, capture_output=True, text=True, check=True).stdout.split('\n')
    read = read or (lambda n: open(R + '/' + n, encoding='utf-8', errors='replace').read()); found = {}
    for n in [n for n in names if n.endswith(('.cpp', '.h', '.inl', '.inc', '.c')) and not n.startswith(RAW_OUT)] + list(extra):
        text = read(n)
        hits = len(RAW.findall(re.sub(r'//[^\n]*', '', text)))
        if hits: found[n] = hits
    if not found: return ['no file read: nothing was checked']
    return ['%s: %d raw use(s) of a light userdata, %s: go through own/script/lua_handles.h' % (n, c, 'listed %d' % RAW_USERS[n][0] if n in RAW_USERS else 'not listed')
            for n, c in sorted(found.items()) if c != RAW_USERS.get(n, (0,))[0]] + ['%s: listed, but has no raw use any more' % n for n in RAW_USERS if n not in found]

def run(cmd, d, seconds=600):
    import toolchain
    r = subprocess.run(cmd, env=toolchain.env(), cwd=d, capture_output=True, text=True, errors='replace', timeout=seconds, creationflags=LOW)
    return r.returncode, r.stdout + r.stderr

def compile_one(source, out, d, before=()):
    import toolchain
    flags = [f for f in FLAGS if not f.startswith(('/FI', '/std'))] if source.endswith('.c') else FLAGS + ['/Yu' + PRE, '/Fp' + WORK + '/pre.pch']      # C: without the C++ first include
    code, text = run([toolchain.tool('cl.exe')] + ['/I' + i for i in before] + flags + ['/I' + TEST, '/Fo' + out, source], d)
    return '' if code == 0 else 'does not compile: %s\n%s' % (source, text[-2500:])

def build_run(tag, plant=None):
    """-> (exit code of the test, output); 2 = not built"""
    import toolchain
    d = '%s/%s' % (WORK, ''.join(c if c.isalnum() else '_' for c in tag)); shutil.rmtree(d, ignore_errors=True); os.makedirs(d)
    for f in (T, S, X): shutil.copy(CLEAN + '/own/script/' + f, d)
    for f in ('lua_host.h', 'lua_handles_test.cpp'): shutil.copy(TEST + '/' + f, d)
    if plant:
        f, old, new, _ = plant; s = open(d + '/' + f, encoding='utf-8').read()
        if s.count(old) != 1: return 2, 'the plant fits %d places of %s: update the plant' % (s.count(old), f)
        open(d + '/' + f, 'w', encoding='utf-8', newline='\n').write(s.replace(old, new))
    fault = compile_one(d + '/lua_handles_test.cpp', d + '/test.o', d, [d])
    if fault: return 2, fault
    exe = d + '/lua_handles_test.exe'
    code, text = run([toolchain.tool('link.exe'), '/nologo', '/OUT:' + exe, '/INCREMENTAL:NO', '/DYNAMICBASE', '/HIGHENTROPYVA', d + '/test.o', WORK + '/pre.o'] + ['%s/lua%d.o' % (WORK, i) for i in range(len(LUA))], d)
    if code: return 2, 'does not link\n' + text[-2500:]
    try: return run([exe], d, 120)
    except subprocess.TimeoutExpired: return 2, 'the test hangs'

def build_rows(tag, plant=None):
    """as build_run, for effect_rows_test.cpp"""
    import toolchain
    d = '%s/rows_%s' % (WORK, ''.join(c if c.isalnum() else '_' for c in tag)); shutil.rmtree(d, ignore_errors=True); os.makedirs(d)
    cpp = WORK + '/gen_src/modules/lua_cpp'
    for f in (CLEAN + '/own/script/' + T, CLEAN + '/own/script/lua_handles.h', CLEAN + '/own/script/' + V, cpp + '/' + B, TEST + '/effect_rows_test.cpp'): shutil.copy(f, d)
    if plant:
        f, old, new, _ = plant; s = open(d + '/' + f, encoding='utf-8').read()
        if s.count(old) != 1: return 2, 'the plant fits %d places of %s: update the plant' % (s.count(old), f)
        open(d + '/' + f, 'w', encoding='utf-8', newline='\n').write(s.replace(old, new))
    for s in ('effect_rows_test.cpp', V):
        fault = compile_one(d + '/' + s, d + '/' + s + '.o', d, [d, cpp])
        if fault: return 2, fault
    exe = d + '/effect_rows_test.exe'                                          # image and stack below 4 GB: the rows hand places of both to the game as 32 bits
    code, text = run([toolchain.tool('link.exe'), '/nologo', '/OUT:' + exe, '/INCREMENTAL:NO', '/DYNAMICBASE:NO', '/HIGHENTROPYVA:NO', '/BASE:0x40000000', WORK + '/pre.o', d + '/effect_rows_test.cpp.o', d + '/' + V + '.o']
                     + ['%s/lua%d.o' % (WORK, i) for i in range(len(LUA) + len(ROWS))], d)
    if code: return 2, 'does not link\n' + text[-2500:]
    try: return run([exe], d, 120)
    except subprocess.TimeoutExpired: return 2, 'the test hangs'

def game_sources():
    """own/lua_cpp.cpp includes gen_src/modules/... (found through /I WORK): the same files under their module names, as port.py lays them"""
    shutil.rmtree(WORK + '/gen_src', ignore_errors=True); os.makedirs(WORK + '/own', exist_ok=True)
    for line in open(R + '/src/game/vendor_map.tsv', encoding='utf-8'):
        if not line.startswith(('modules/lua_cpp/', 'modules/gui/')): continue
        name, source = line.rstrip('\n').split('\t')[:2]; to = WORK + '/gen_src/' + name
        os.makedirs(os.path.dirname(to), exist_ok=True); shutil.copy(R + '/' + source, to)
        if name == 'modules/gui/gui_abi.h':                                    # subst_gui.py: an error of Lua passes through this call
            text = open(to, encoding='utf-8').read(); assert text.count('extern "C" uint64_t gui_game_call(') == 1, 'gui_abi.h: the declaration of gui_game_call changed'
            open(to, 'w', encoding='utf-8', newline='\n').write(text.replace('extern "C" uint64_t gui_game_call(', 'uint64_t gui_game_call('))

def main(a):
    if a not in ([], ['--selftest']): print(open(__file__, encoding='utf-8').read().split('import')[0]); return 2
    if os.name != 'nt': print('lua_handles: needs Windows (memory at the addresses of the game)'); return 2
    raw = raw_users()
    if raw: print('lua_handles: FAILED\n' + '\n'.join(raw)); return 1
    if a:                                                                     # plants: a reader beside the table, in own and in src/game
        for planted in ('src/x64/clean/own/script/planted.cpp', 'src/game/script/planted.h'):
            for text in ('unit = fastcall<Unit*, ::game::exe::fn::script::luaToUserDataCall>(L, 1);', 'unit = e.call(0xa67910u, ecx);', 'luaPushHandle(L, addressOf(unit));'):
                wrong = raw_users(lambda n: text if n == planted else open(R + '/' + n, encoding='utf-8', errors='replace').read(), (planted,))
                if len(wrong) != 1 or planted not in wrong[0]: print('lua_handles plant "%s" in %s NOT CAUGHT: %s' % (text, planted, wrong)); return 1
        print('lua_handles plant raw readers and writers beside the table: 6 caught')
    os.makedirs(WORK, exist_ok=True)
    import toolchain
    open(WORK + '/pre.cpp', 'w').write('// pre_x64.h is forced in.\n')          # the headers of the port once for all builds
    code, out = run([toolchain.tool('cl.exe')] + FLAGS + ['/Yc' + PRE, '/Fp' + WORK + '/pre.pch', '/Fo' + WORK + '/pre.o', WORK + '/pre.cpp'], WORK)
    if code: print('lua_handles: cannot build pre_x64.h\n' + out[-2500:]); return 1
    game_sources()
    for i, s in enumerate(LUA + ROWS):
        fault = compile_one(CLEAN + '/' + s, '%s/lua%d.o' % (WORK, i), WORK, [WORK, WORK + '/gen_src/modules/lua_cpp'] if s in ROWS else [])
        if fault: print('lua_handles: ' + fault); return 1
    code, out = build_run('clean')
    if code == 0: code, more = build_rows('clean'); out += more
    print(out.strip() if code == 0 else 'lua_handles: FAILED (exit %d)\n%s' % (code, out))
    if code or not a: return 1 if code else 0
    wrong = 0
    with concurrent.futures.ThreadPoolExecutor(max(1, min(3, int(os.getenv('BSP_CHECK_JOBS', '3'))))) as ex:
        every = [(build_run, p) for p in PLANTS.items()] + [(build_rows, p) for p in ROW_PLANTS.items()]
        for (_, (name, plant)), (code, out) in zip(every, ex.map(lambda one: one[0]('plant ' + one[1][0], one[1][1]), every)):
            caught = code == 1 and 'FAIL ' in out and plant[3] in out           # 1 = the test ran and found it; a build error (2) proves nothing
            wrong += not caught
            print('lua_handles plant %-32s %s' % (name + ':', 'caught: ' + next(l for l in out.splitlines() if plant[3] in l) if caught else 'NOT CAUGHT (exit %d)\n%s' % (code, out[-1500:])))
    print('lua_handles selftest: ' + ('%d plant(s) not caught' % wrong if wrong else 'ok, %d plants' % (len(PLANTS) + len(ROW_PLANTS))))
    return 1 if wrong else 0

if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
