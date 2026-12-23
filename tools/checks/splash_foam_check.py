# splash_foam_check.py - check: the splash foam seeds (V6 22/12, docs/proposals/visual_realism_1222.md J6) reach the wake foam history with one
# layout on both sides and cost nothing when there is no splash. Static, no game run:
#   - packet (renderer/src/host_dx11/splash_foam_packet.h, included by clean/own/fx/splash_foam.cpp AND by the renderer): Head / Seed fields are
#     4-byte, pack(4), sizes 16 / 16 as the header's static_assert says; kMaxSeeds = splash_foam.h kMostSeedsPerUpdate = SPLASH_MAX of the CS;
#     the op (0x1B4) and the capability bit (256) collide with no other OP_* / kHostCap* of the ring; the sender fills the 4 Head fields;
#   - host cbuffer (bsp_r4host_wake.inl SpCb) = cbSplash of wake_foam_cs.hlsl as fxc reflects it (offsets, sizes), bound at the CS slot the
#     shader declares (b5);
#   - CS_WakeFoam (fxc /O3 as renderer/build.py): the seed count is min(cb5[0].x, kMaxSeeds) (`umin ... l(32)`); every barrier, groupshared
#     access and per-seed cbuffer read sits inside `if_nz <that count>` (the early-out: no seed = no cull, no barrier, no disc loop); the
#     source caps the disc loop by min(gsSpN, ns) and the cull by gi < ns;
#   - the key ocean_v5_splash_foam is parsed (default 1, needs ocean_v5_wake), the capability bit is set by the host AND the in-process lib;
#     the module is in clean/modules.json and replace.cpp calls splash_foam_install().
#   --plant: runs the same check on planted copies (early-out removed x2, loop bound raised, no min, packet field added, key gone, cbuffer
#     slot moved) and fails unless every plant is caught.
#   python -B tools/checks/splash_foam_check.py [--root WT] [--plant]     exit 0 = ok, 1 = violation (or a plant not caught)
import glob, os, re, subprocess, sys, tempfile
ROOT = os.environ.get('BSP_WT') or os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
if '--root' in sys.argv: ROOT = os.path.abspath(sys.argv[sys.argv.index('--root') + 1])
HD = ROOT + '/src/x64/renderer/src/host_dx11'
FILES = {'packet': HD + '/splash_foam_packet.h', 'cs': HD + '/ocean_v5/wake_foam_cs.hlsl', 'inl': HD + '/bsp_r4host_wake.inl', 'host': HD + '/bsp_r4host.cpp',
         'lib': HD + '/lib/bsp_r4lib_impl.inl', 'sender': ROOT + '/src/x64/clean/own/fx/splash_foam.cpp', 'api': ROOT + '/src/x64/clean/own/fx/splash_foam.h',
         'modules': ROOT + '/src/x64/clean/modules.json', 'replace': ROOT + '/src/x64/clean/replace.cpp'}
S2 = HD + '/ocean_v5/wake_s2.hlsli'
OTHER_HEADERS = glob.glob(ROOT + '/src/shared/*.h') + glob.glob(HD + '/*.h') + glob.glob(HD + '/*.inl') + [ROOT + '/src/x64/d3d9/r4_ipc.h']
FXC = (sorted(glob.glob('C:/Program Files (x86)/Windows Kits/10/bin/*/x64/fxc.exe')) or [None])[-1]


def read(p):
    return open(p, encoding='utf-8', errors='replace').read() if os.path.exists(p) else ''


def struct_fields(text, name):   # fixed-width fields of `struct name { ... };` -> [(field, bytes)]
    m = re.search(r'struct\s+%s\s*(?::[^{]*)?\{(.*?)\};' % name, text, re.S)
    if not m: return None
    out = []
    for line in m.group(1).split('\n'):
        code = line.split('//')[0].strip()
        f = re.match(r'(uint32_t|int32_t|float)\s+([^;]+);', code)
        if f: out += [(n.strip(), 4) for n in f.group(2).split(',')]
        elif code: out.append((code, None))   # anything else: not fixed 4-byte
    return out


def compile_cs(cs_text):   # -> (asm, error)
    if not FXC: return None, 'no fxc.exe (Windows Kits 10)'
    with tempfile.TemporaryDirectory(dir=os.environ.get('BSP_TMP')) as d:
        open(os.path.join(d, 'wake_foam_cs.hlsl'), 'w', encoding='utf-8').write(cs_text)
        open(os.path.join(d, 'wake_s2.hlsli'), 'w', encoding='utf-8').write(read(S2))
        asm = os.path.join(d, 'a.asm')
        r = subprocess.run([FXC, '/nologo', '/T', 'cs_5_0', '/O3', '/E', 'CS_WakeFoam', '/Fc', asm, 'wake_foam_cs.hlsl'], capture_output=True, cwd=d)
        if r.returncode or not os.path.exists(asm): return None, (r.stdout + r.stderr).decode('mbcs', 'replace').strip()[-300:]
        return open(asm, errors='replace').read(), None


def check(t, asm_cache=None):
    bad = []
    pk, cs, inl, host, lib, snd, api = t['packet'], t['cs'], t['inl'], t['host'], t['lib'], t['sender'], t['api']
    # ---- packet
    num = lambda pat, s: (lambda m: int(m.group(1), 0) if m else None)(re.search(pat, s))
    kmax, op, cap = num(r'kMaxSeeds\s*=\s*(\d+)', pk), num(r'OP_SPLASH_FOAM\s*=\s*(0x[0-9A-Fa-f]+)', pk), num(r'kHostCapSplashFoam\s*=\s*(\d+)', pk)
    if None in (kmax, op, cap): bad.append('packet: kMaxSeeds / OP_SPLASH_FOAM / kHostCapSplashFoam not found in splash_foam_packet.h'); return bad
    if not re.search(r'#pragma pack\(push,\s*4\)', pk): bad.append('packet: no #pragma pack(push, 4)')
    sizes = {}
    for name in ('Head', 'Seed'):
        f = struct_fields(pk, name)
        if f is None: bad.append('packet: struct %s missing' % name); continue
        odd = [n for n, b in f if b is None]
        if odd: bad.append('packet: %s has a field that is not a 4-byte uint32_t / float: %s' % (name, odd[0][:60]))
        sizes[name] = 4 * len(f)
        print('  packet %s: %s = %d bytes' % (name, ', '.join('%s@%d' % (n, 4 * i) for i, (n, b) in enumerate(f)), sizes[name]))
    sa = re.search(r'static_assert\(sizeof\(Head\)\s*==\s*(\d+)\s*&&\s*sizeof\(Seed\)\s*==\s*(\d+)', pk)
    if not sa: bad.append('packet: static_assert of sizeof(Head) / sizeof(Seed) missing')
    elif sizes.get('Head') != int(sa.group(1)) or sizes.get('Seed') != int(sa.group(2)) or sizes.get('Head') != 16 or sizes.get('Seed') != 16:
        bad.append('packet: layout Head %s / Seed %s bytes, static_assert says %s / %s, both sides expect 16 / 16' % (sizes.get('Head'), sizes.get('Seed'), sa.group(1), sa.group(2)))
    hf = struct_fields(pk, 'Head') or []
    init = re.search(r'splash::Head\s+head\{([^}]*)\}', snd)
    if not init or len([x for x in init.group(1).split(',') if x.strip()]) != len(hf): bad.append('sender: splash::Head head{...} does not fill the %d fields of Head' % len(hf))
    for side, s in (('sender (splash_foam.cpp)', snd), ('renderer (bsp_r4host.cpp)', host)):
        if '"' + ('../../../renderer/src/host_dx11/' if side.startswith('sender') else '') + 'splash_foam_packet.h"' not in s: bad.append('%s does not include splash_foam_packet.h (both sides must use the one header)' % side)
    if 'splash::OP_SPLASH_FOAM' not in snd or 'sizeof(splash::Seed)' not in snd: bad.append('sender: does not write OP_SPLASH_FOAM records of splash::Seed')
    if 'sizeof(splash::Seed)' not in inl or 'splash::kVersion' not in inl: bad.append('renderer: wakeh::onSplash does not read splash::Seed / check splash::kVersion')
    most = num(r'kMostSeedsPerUpdate\s*=\s*(\d+)', api); smax = num(r'#define\s+SPLASH_MAX\s+(\d+)', cs)
    if most != kmax or smax != kmax: bad.append('seed cap differs: splash_foam.h kMostSeedsPerUpdate %s, packet kMaxSeeds %s, CS SPLASH_MAX %s (all must be equal)' % (most, kmax, smax))
    # op / capability collisions
    ops, caps = {}, {}
    for p in OTHER_HEADERS:
        s = read(p).replace(read(FILES['packet']), '') if os.path.samefile(p, FILES['packet']) else read(p)
        for m in re.finditer(r'\b(OP_\w+)\s*=\s*(0x[0-9A-Fa-f]+)', s): ops.setdefault(int(m.group(2), 16), set()).add(m.group(1))
        for m in re.finditer(r'\b(kHostCap\w+)\s*=\s*(\d+)', s): caps.setdefault(int(m.group(2)), set()).add(m.group(1))
    if op in ops and ops[op] - {'OP_SPLASH_FOAM'}: bad.append('op 0x%X is also %s' % (op, ', '.join(sorted(ops[op] - {'OP_SPLASH_FOAM'}))))
    if cap & (cap - 1): bad.append('kHostCapSplashFoam %d is not one bit' % cap)
    taken = {v for v, n in caps.items() if n - {'kHostCapSplashFoam'}}
    if any(cap & v for v in taken): bad.append('capability bit %d collides with %s' % (cap, ', '.join(sorted(set().union(*(caps[v] for v in taken if cap & v))))))
    # ---- host cbuffer vs HLSL cbSplash
    sp = re.search(r'struct\s+SpCb\s*\{\s*float\s+head\[4\];\s*float\s+seed\[splash::kMaxSeeds\]\[4\];\s*\}', inl)
    if not sp: bad.append('renderer: struct SpCb { float head[4]; float seed[splash::kMaxSeeds][4]; } not found in bsp_r4host_wake.inl')
    host_off = {'spHead': (0, 16), 'spSeed': (16, 16 * kmax)}
    slot = re.search(r'CSSetConstantBuffers\((\d+),\s*1,\s*g_spCb\.GetAddressOf\(\)\)', inl)
    for pat, what in ((r'min\(\(uint\)spHead\.x,\s*\(uint\)SPLASH_MAX\)', 'ns = min((uint)spHead.x, (uint)SPLASH_MAX)'), (r'min\(gsSpN,\s*ns\)', 'disc loop bound min(gsSpN, ns)'),
                      (r'\bgi\s*<\s*ns\b', 'cull: thread gi < ns'), (r'float4\s+spSeed\[SPLASH_MAX\]', 'float4 spSeed[SPLASH_MAX]'), (r'groupshared\s+uint\s+gsSpI\[SPLASH_MAX\]', 'gsSpI[SPLASH_MAX]')):
        if not re.search(pat, cs): bad.append('CS source: %s missing' % what)
    if len(re.findall(r'if\s*\(\s*ns\s*>\s*0\s*\)', cs)) != 2: bad.append('CS source: expected the two early-outs `if (ns > 0)` (cull + disc loop), found %d' % len(re.findall(r'if\s*\(\s*ns\s*>\s*0\s*\)', cs)))
    asm, err = compile_cs(cs) if asm_cache is None else asm_cache
    if err or not asm: bad.append('CS_WakeFoam: fxc failed: %s' % err); return bad
    refl = {m.group(1): (int(m.group(2)), int(m.group(3))) for m in re.finditer(r'//\s+float4\s+(sp\w+)(?:\[\d+\])?;\s+// Offset:\s+(\d+) Size:\s+(\d+)', asm)}
    if refl != host_off: bad.append('cbSplash layout: fxc %s, host SpCb %s' % (refl, host_off))
    b = re.search(r'//\s+cbSplash\s+cbuffer\s+NA\s+NA\s+cb(\d+)', asm)
    if not b or not slot or int(b.group(1)) != int(slot.group(1)): bad.append('cbSplash slot: shader cb%s, host CSSetConstantBuffers(%s, g_spCb)' % (b and b.group(1), slot and slot.group(1)))
    body = asm[asm.find('cs_5_0'):].splitlines()
    m = re.search(r'ftou (r\d+\.[xyzw]), cb%s\[0\]\.x\s*\n\s*umin (r\d+\.[xyzw]), \1, l\((\d+)\)' % (b.group(1) if b else '5'), '\n'.join(body))
    if not m or m.group(1) != m.group(2): bad.append('CS asm: the seed count is not min(cbSplash count, N) (no `umin r, r, l(N)` after `ftou r, cb5[0].x`)'); return bad
    if int(m.group(3)) != kmax: bad.append('CS asm: seed count capped at %s, packet / cbuffer hold %d' % (m.group(3), kmax))
    reg = m.group(1); rr, rc = reg.split('.')
    stack, guarded_hits, unguarded, overwritten, pending = [], 0, [], None, None
    started = False
    for i, line in enumerate(body):
        code = line.strip()
        if not started:
            if code.startswith('umin ' + reg): started = True
            continue
        op_ = code.split(' ')[0]
        if op_ in ('if_nz', 'if_z'): stack.append((code.split(' ', 1)[1].strip() if op_ == 'if_nz' else '!', overwritten is None))   # (condition, count register still valid)
        elif op_ == 'endif':
            if stack: stack.pop()
            if pending and not any(c == reg and ok for c, ok in stack): overwritten, pending = pending, None   # left the guard: the register is something else now
        guard = any(c == reg and ok for c, ok in stack)
        sensitive = op_ in ('sync_g_t', 'sync_g', 'sync_t') or re.search(r'\bg\d\b|\bg\d\.', code) or re.search(r'cb%s\[r' % (b.group(1) if b else '5'), code)
        if sensitive:
            if guard: guarded_hits += 1
            else: unguarded.append(code[:80])
        dst = re.match(r'[a-z_0-9]+(?:\([^)]*\))*\s+(r\d+)\.([xyzw]+)', code)
        if dst and dst.group(1) == rr and rc in dst.group(2) and op_ not in ('if_nz', 'if_z', 'breakc_nz', 'breakc_z'):   # the count register is written
            if guard: pending = pending or code[:60]   # inside the guarded block: fine until the block ends
            elif overwritten is None: overwritten = code[:60]
    if unguarded: bad.append('CS asm: %d barrier / groupshared / per-seed cbuffer instruction(s) outside `if_nz %s` (the no-splash early-out), e.g. %s%s'
                             % (len(unguarded), reg, unguarded[0], ' (count register overwritten by `%s`)' % overwritten if overwritten else ''))
    if guarded_hits < 4: bad.append('CS asm: only %d guarded splash instructions (barriers + groupshared + seed reads expected)' % guarded_hits)
    # ---- key, capability, module
    if not re.search(r'g_v\.oceanV5SplashFoam\s*=\s*g_v\.oceanV5Wake\s*&&\s*get\("ocean_v5_splash_foam",\s*1\)', host): bad.append('key: ocean_v5_splash_foam (default 1, needs ocean_v5_wake) not parsed in bsp_r4host.cpp')
    for side, s in (('bsp_r4host.cpp', host), ('lib/bsp_r4lib_impl.inl', lib)):
        if not re.search(r'if \(g_v\.oceanV5SplashFoam\) H->reserved\[r7s::kHostCapsIndex\] \|= splash::kHostCapSplashFoam', s): bad.append('capability: %s does not set kHostCapSplashFoam (with the key)' % side)
    if not re.search(r'r->op == splash::OP_SPLASH_FOAM\)\s*\{[^}]*wakeh::onSplash\(r\)', host): bad.append('renderer: OP_SPLASH_FOAM is not routed to wakeh::onSplash')
    if 'kHostCapSplashFoam' not in snd: bad.append('sender: does not test kHostCapSplashFoam before sending')
    if not re.search(r'"splash_foam":\s*\{"own":\s*"fx/splash_foam\.cpp"', t['modules']): bad.append('module: "splash_foam" (own fx/splash_foam.cpp) not in clean/modules.json')
    if not re.search(r'^\s*splash_foam_install\(\);', t['replace'], re.M): bad.append('module: replace.cpp does not call splash_foam_install() (no per-update flush)')
    return bad


def main():
    t = {k: read(p) for k, p in FILES.items()}
    miss = [p for k, p in FILES.items() if not t[k]]
    if miss: print('splash_foam_check: missing ' + ', '.join(miss)); return 1
    bad = check(t)
    if '--plant' not in sys.argv:
        print('\n'.join(bad) if bad else 'splash_foam_check: ok (packet 16 + 16 x n bytes on both sides, cap %d seeds = CS bound, cbSplash = host SpCb, early-out guards every barrier / groupshared / seed read, key + capability + module)' % 32)
        return 1 if bad else 0
    if bad: print('splash_foam_check --plant: the clean tree already fails:\n' + '\n'.join(bad)); return 1
    plants = (('early-out of the cull removed', 'cs', '[branch] if (ns > 0) {   // early-out', '{   // early-out'),
              ('early-out of the disc loop removed', 'cs', '[branch] if (ns > 0) {   // V6: splash discs', '{   // V6: splash discs'),
              ('loop bound raised (SPLASH_MAX 64)', 'cs', '#define SPLASH_MAX 32', '#define SPLASH_MAX 64'),
              ('seed count not capped', 'cs', 'min((uint)spHead.x, (uint)SPLASH_MAX)', '(uint)spHead.x'),
              ('packet field added to Seed', 'packet', '    float strength;', '    float strength, spare;'),
              ('key gone', 'host', 'get("ocean_v5_splash_foam", 1)', 'get("ocean_v5_splash_foamX", 1)'),
              ('cbSplash bound at another slot', 'inl', 'CSSetConstantBuffers(5, 1, g_spCb.GetAddressOf())', 'CSSetConstantBuffers(6, 1, g_spCb.GetAddressOf())'))
    missed = 0
    for what, key, old, new in plants:
        if t[key].count(old) != 1: print('  plant "%s": text not found once in %s' % (what, FILES[key])); missed += 1; continue
        c = dict(t); c[key] = t[key].replace(old, new)
        got = check(c)
        print('  plant %-40s %s' % (what + ':', 'caught: ' + got[0][:150] if got else 'NOT CAUGHT'))
        missed += not got
    print('splash_foam_check --plant: %s' % ('ok, %d of %d plants caught' % (len(plants), len(plants)) if not missed else '%d plant(s) not caught' % missed))
    return 1 if missed else 0


sys.exit(main())
