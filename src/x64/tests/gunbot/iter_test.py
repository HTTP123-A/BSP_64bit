# iter_test.py : the exe's checked iterator deref 0x9F5860 (gunbot score accept path, 0x9F5CF9) run in Unicorn on the iterator the C++ hands it.
# B10.13 crash (usn_15, 585 s): the x64 port built { uint8_t* st; uint8_t* entry; } = 16 bytes; the exe reads [it+4] (high half of st = 0)
# as the element, 0x9F5860 returns 0 and gunbot reads byte [0]. Fix: clean\subst_gunbot.py makes it { uint32_t st, entry; }.
# python tests\gunbot\iter_test.py [bsp_guest.exe] [gen_src gunbot.cpp]    exit 0 = pass
import sys, struct, re
from unicorn import Uc, UC_ARCH_X86, UC_MODE_32
from unicorn.x86_const import UC_X86_REG_ESP, UC_X86_REG_ECX, UC_X86_REG_EAX
EXE = sys.argv[1] if len(sys.argv) > 1 else r'C:\BSP\BSP_Source\out\game\bin\bsp_guest.exe'
GEN = sys.argv[2] if len(sys.argv) > 2 else None
f = open(EXE, 'rb').read(); o = struct.unpack_from('<I', f, 0x3C)[0]; ib = struct.unpack_from('<I', f, o + 52)[0]
nsec = struct.unpack_from('<H', f, o + 6)[0]; opt = struct.unpack_from('<H', f, o + 20)[0]
def raw(va, n):
    for i in range(nsec):
        s = o + 24 + opt + 40 * i; vs, rva, rs, rp = struct.unpack_from('<IIII', f, s + 8)
        if rva <= va - ib < rva + max(vs, rs): return f[rp + va - ib - rva: rp + va - ib - rva + n]
FN, BAD = 0x9F5860, 0xBF6713
code = raw(FN, 0x25)
assert code[:3] == bytes.fromhex('568bf1'), 'not the exe this test knows (0x9F5860 push esi; mov esi, ecx)'
def deref(it_bytes, st, b, e):
    u = Uc(UC_ARCH_X86, UC_MODE_32)
    u.mem_map(0x9F5000, 0x1000); u.mem_write(FN, code)
    u.mem_map(0xBF6000, 0x1000); u.mem_write(BAD, b'\xC3')            # _invalid_parameter: counted, returns
    hits = []; u.hook_add(1 << 2, lambda uc, a, s, d: hits.append(a), begin=BAD, end=BAD)   # UC_HOOK_CODE
    u.mem_map(0x100000, 0x10000); u.mem_map(0x200000, 0x10000)
    u.mem_write(st, b'\0' * 0x24); u.mem_write(st + 4, struct.pack('<II', b, e))   # gunbot state: +4 begin, +8 end of the priority vector
    it = 0x208000; u.mem_write(it, it_bytes)
    sp = 0x20F000; u.mem_write(sp, struct.pack('<I', 0xDEAD0))          # return address: stop there
    u.reg_write(UC_X86_REG_ESP, sp); u.reg_write(UC_X86_REG_ECX, it)
    u.emu_start(FN, 0xDEAD0)
    return u.reg_read(UC_X86_REG_EAX), len(hits)
st, b = 0x100100, 0x100400; e = b + 8 * 3; entry = b + 8 * 2      # 3 priority entries, the gun matched entry 2
fails = []
r, nb = deref(struct.pack('<II', st, entry), st, b, e)              # the layout of the fix
if (r, nb) != (entry, 0): fails.append('fixed layout: EAX %08X invalid_parameter %d, want %08X 0' % (r, nb, entry))
r, nb = deref(struct.pack('<QQ', st, entry), st, b, e)              # the B10.13 layout: must reproduce the crash input (EAX 0)
if r != 0: fails.append('old 64-bit layout no longer returns 0 (EAX %08X): the test does not model the crash' % r)
if GEN:                                                              # the generated source must hand 4-byte fields
    s = open(GEN, encoding='latin1').read(); m = re.search(r'struct \{([^}]*)\} it\{', s)
    if not m or '*' in m[1] or 'uint32_t' not in m[1]: fails.append('gen_src gunbot.cpp iterator: %r' % (m[1] if m else None))
print('\n'.join(fails) or 'gunbot iter_test: PASS (0x9F5860 returns the element on {u32 st, u32 entry}; old {ptr, ptr} returns 0)')
sys.exit(1 if fails else 0)
