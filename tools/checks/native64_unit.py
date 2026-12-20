# native64_unit.py - check (Step 2a S3a, 20.12): the marshal rules and the life of the native objects, built and run without the game.
#   python -B tools/checks/native64_unit.py              src/x64/clean/tests/native64/native64_test.cpp + the units it tests; exit 1 = a fault
#   python -B tools/checks/native64_unit.py --selftest   the test, then each plant (one fault in a copy of one file): every plant must FAIL with its own text
#   (tools/build/player.py runs "--selftest" in its names step.) MSVC on Windows, g++ where there is no cl. Builds run side by side, at most 3.
import concurrent.futures, os, shutil, subprocess, sys
R = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..')).replace('\\', '/')
CLEAN = R + '/src/x64/clean'; TEST = CLEAN + '/tests/native64'; WORK = R + '/out/native64_unit'
UNITS = ['own/native64/twin.cpp', 'own/ocean/field_life.cpp', 'own/ocean/field_life_bridge.cpp', 'own/effects/cloud_puffs.cpp', 'own/effects/curve_pool.cpp', 'own/crt/crt2008_shim.cpp']
sys.path.insert(0, R + '/tools/native64'); sys.path.insert(0, R + '/tools/build')
import marshal_gen

# name: (file, old text, new text, text the failing test must print)
PLANTS = {
    'swapped floats in the table': ('tests/native64/types/RuleProbe.tsv', 'left\tleft\tcopy', 'left\tright\tcopy', 'copy: each float in its own member'),
    'handle only looked up, not adopted': ('own/native64/marshal.h', '    N* made = owners.make(address); ', '    return check.fail(field, address, "is no live object"); N* made = owners.make(address); ', 'is no live object'),
    'only this exported': ('own/native64/twin.cpp', 'i < exporterCount', 'i < 1', 'a change of the OTHER owner goes back'),
    'settings written back unasked': ('own/native64/marshal.h', 'if (taken) M::exportFixed(', 'M::exportFixed(', 'settings that were not taken in leave'),
    'destruct keeps the owner': ('own/ocean/field_life_bridge.cpp', '    seas().drop(shellAddress(self));\n', '', 'destruct: the owner is gone'),
    'destruct forgets the picture': ('own/ocean/field_life.cpp', '    endUse(shadow);\n', '', 'destruct lets go of grid, picture and targets'),
    'taken over but left in the shell': ('own/ocean/field_life_bridge.cpp', '        OceanLifeMarshal::emptyPointers(*shell);\n', '', 'one holder only'),
    'room grows by one, not twice': ('own/effects/cloud_puffs.cpp', 'room = std::max(static_cast<s32>(2u * static_cast<u32>(room)), 1);', 'room = room + 1;', 'the room of the list grows as the game'),
    'larger of two as std::max': ('own/effects/cloud_puffs.cpp', 'shell->radius = higherOf(shell->radius, length(place) + size);', 'shell->radius = std::max(shell->radius, length(place) + size);', 'the exe\'s order of larger of two'),
    'std::sort in place of the game qsort': ('own/effects/cloud_puffs.cpp', 'crt2008::qsort_ctx(puffs.data(), puffs.size(), sizeof(Puff*), &fartherFirst, nullptr);', 'std::sort(puffs.begin(), puffs.end(), [](const Puff* a, const Puff* b) { return a->distance > b->distance; });', 'equal ones in the order of the game'),
    'kind taken over but its list left in the shell': ('own/effects/cloud_puffs.cpp', '        native64::CloudPuffsMarshal::emptyPointers(*shell);\n', '', 'a kind made before its owner: one holder only'),
    'end forgets a puff': ('own/effects/cloud_puffs.cpp', 'if (puff) bridge::letGoPuff(puff);', 'if (puff && puff != puffs[0]) bridge::letGoPuff(puff);', 'ending lets go of every puff, once'),
    'array exported without its room': ('own/native64/marshal_cloud_puffs.h', 'list.capacity == from.room;', 'true;', 'the room alone is given back'),
    'a puff that lies nowhere is taken': ('own/native64/marshal_cloud_puffs.h', '                if (!check.pointer(at, sizeof(effects::Puff), "puffs +1C item")) return false;\n', '', 'a puff that lies in no block is refused'),
    'size of a list in 32 bits': ('own/native64/marshal.h', 'static_cast<std::uint64_t>(count) * each', 'static_cast<std::uint32_t>(count) * each', 'a count of 2^30 pointers is a block of 4 GB'),
    'drawing gets the empty words': ('own/ocean/field_life_bridge.cpp', 'return {shellAddress(life.shadow), shellAddress(life.shadowCamera), shellAddress(life.shadowTargets)};', 'return {life.shell->shadow.address, life.shell->shadowCamera.address, life.shell->shadowTargets.address};', 'the drawing of the sea gets the shadow parts'),
    'an empty place is taken': ('own/native64/marshal_cloud_puffs.h', '                if (at == 0 && check.known) return check.fail("puffs +1C item", 0, "is an empty place in the list: nothing to read (the judge refuses it, the game takes what it has)");\n', '', 'an empty place in the list is refused'),
    'stale handle finds nothing': ('own/effects/curve_pool.cpp', '    slab.life[index] = nextFree(slab.life[index]);\n', '', 'stale handle finds nothing'),
    'stale weak handle finds nothing': ('own/effects/curve_pool.cpp', '    slab.life[index] = nextFree(slab.life[index]);\n', '    if (std::strcmp(source_.name, "weak handle pool")) slab.life[index] = nextFree(slab.life[index]);\n', 'stale weak handle finds nothing'),
    'a place given back twice': ('own/effects/curve_pool.cpp', '    if (!(slab.life[index] & 1u)) return refuse("this place is free already");', '', 'a place given back twice is refused'),
    'places out of the stack bottom': ('own/effects/curve_pool.cpp', 'slab.freeStack[--slab.freeCount];', 'slab.freeStack[(slab.freeCount = static_cast<std::uint16_t>(slab.freeCount - 1), 0)];', 'places come out in the exe\'s order'),
    'the room of blocks grows by one': ('own/effects/curve_pool.cpp', '2u * static_cast<std::uint32_t>(room) + 2u', 'static_cast<std::uint32_t>(room) + 1u', 'the 33rd block grows the room to twice plus two'),
    'settings not taken': ('own/ocean/field_life.cpp', '    bridge::takeSettings();\n', '', 'a sea takes the word of the exe'),
}

def tool():
    if os.name == 'nt':
        import toolchain
        env = dict(os.environ); env.update(toolchain.env()); return 'cl', env, toolchain.tool('cl.exe'), toolchain.tool('link.exe')
    return 'g++', dict(os.environ), shutil.which('g++'), None

def build_run(tag, plant=None):
    """-> (exit code, output)"""
    kind, env, cc, link = tool()
    if not cc: return 2, 'no compiler (cl or g++) here'
    d = '%s/%s' % (WORK, ''.join(c if c.isalnum() else '_' for c in tag)); shutil.rmtree(d, ignore_errors=True); os.makedirs(d)
    sources = {u: CLEAN + '/' + u for u in UNITS}; types = TEST + '/types'; inc = [d]
    if plant:
        f, old, new, _ = plant; s = open(CLEAN + '/' + f, encoding='utf-8').read()
        if s.count(old) != 1: return 3, 'the plant fits %d places of %s: update the plant' % (s.count(old), f)
        p = d + '/' + (f if f.startswith('own/') else 'types/' + os.path.basename(f)); os.makedirs(os.path.dirname(p), exist_ok=True)
        if not f.startswith('own/'): shutil.copytree(types, d + '/types', dirs_exist_ok=True); types = d + '/types'
        open(p, 'w', encoding='utf-8', newline='\n').write(s.replace(old, new))
        if f in sources: sources[f] = p
    try: marshal_gen.gen_to(types, d)
    except marshal_gen.TableError as e: return 2, 'marshal_gen: %s' % e
    inc += [CLEAN + '/own/ocean', CLEAN + '/own/effects', CLEAN + '/own/native64', CLEAN]                # a planted .cpp lies elsewhere: its "ocean_life.h" is found here
    objects = []
    for s in [TEST + '/native64_test.cpp'] + list(sources.values()):
        o = '%s/%d.o' % (d, len(objects)); objects.append(o)
        if kind == 'cl': cmd = [cc, '/nologo', '/c', '/O1', '/EHs', '/std:c++20', '/bigobj', '/fp:precise', '/w', '/FI' + CLEAN + '/pre_x64.h', '/DBSP_LIFT_PLAIN_COUNTER=1', '/DDCALL_ENABLE=0', '/DX64_PORT=1', '/D_CRT_SECURE_NO_WARNINGS'] + ['/I' + i for i in inc] + ['/Fo' + o, s]
        else: cmd = [cc, '-std=c++20', '-O1', '-w', '-fpermissive', '-fno-pie', '-include', CLEAN + '/linux/native/compat_gcc.h', '-include', CLEAN + '/pre_x64.h', '-I' + CLEAN + '/linux/native/inc'] + ['-I' + i for i in inc] + ['-c', '-o', o, s]
        r = subprocess.run(cmd, env=env, cwd=d, capture_output=True, text=True, errors='replace')
        if r.returncode: return 2, 'does not compile: ' + s + '\n' + (r.stdout + r.stderr)[-2500:]
    exe = d + '/t.exe'
    cmd = [link, '/nologo', '/OUT:' + exe, '/INCREMENTAL:NO', '/MAP:' + d + '/t.map'] + objects if kind == 'cl' else [cc, '-no-pie', '-o', exe] + objects + ['-lpthread']
    r = subprocess.run(cmd, env=env, cwd=d, capture_output=True, text=True, errors='replace')
    if r.returncode: return 2, 'does not link\n' + (r.stdout + r.stderr)[-2500:]
    try: r = subprocess.run([exe], cwd=d, capture_output=True, text=True, errors='replace', timeout=120)
    except subprocess.TimeoutExpired: return 2, 'the test hangs'
    return r.returncode, r.stdout + r.stderr

def main(a):
    if a not in ([], ['--selftest']): print(__doc__ or open(__file__, encoding='utf-8').read().split('import')[0]); return 2
    code, out = build_run('clean')
    print('native64_unit: ' + (out.strip().splitlines()[-1] if code == 0 and out.strip() else 'FAILED (exit %d)\n%s' % (code, out)))
    if code or not a: return 1 if code else 0
    wrong = 0
    with concurrent.futures.ThreadPoolExecutor(3) as ex:
        for (name, plant), (code, out) in zip(PLANTS.items(), ex.map(lambda p: build_run('plant ' + p[0], p[1]), PLANTS.items())):
            caught = code == 1 and plant[3] in out                            # 1 = the test ran and found it; a build error (2) proves nothing
            wrong += not caught
            print('native64_unit plant %-38s %s' % (name + ':', 'caught: ' + next((l for l in out.splitlines() if plant[3] in l), '') if caught else 'NOT CAUGHT (exit %d)\n%s' % (code, out[-1500:])))
    print('native64_unit selftest: ' + ('%d plant(s) not caught' % wrong if wrong else 'ok'))
    return 1 if wrong else 0

if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
