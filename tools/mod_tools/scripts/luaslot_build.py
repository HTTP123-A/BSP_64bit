# 2026-12-05 LUASLOT_C: lift the 50-slot limit of the Lua stack tracker (crash 0xB66EB0 when a script holds more than
# 50 Lua stack values through LuaObject wrappers, e.g. Perry at Palawan).  Hand-encoded (no assembler), checked by capstone.
# Usage: python luaslot_build.py <out.json>     Writes nothing to the exe.
#
# Tracker T (0x4C8 B, mostly a local): +4 lua_State, +0xC base, slots at +0x14 (50 x 0x18: 5 wrapper pointers + count at
# +0x14), +0x4C4 top (highest slot + 1, never lowered).  Wrapper W: [0] T, [8] stack index, [0x10] tracked flag.
# Original: 12 inline "add W to slot base+idx" copies (no bound check: slot 50 overwrites top -> crash) and B66DE0
# (remove W; when the slot empties: lua_remove, shift the slots above down, decrement their wrappers' index).
#
# Patch:
#  - each of the 12 add sites -> push W; push i; push T; call ADD (+ the pops the site interleaves), nops after.
#  - B66DE0 -> jmp REMOVE (same logic as the original, slot storage through GEO).
#  - ADD: slot index >= 50 -> PROMOTE: T gets a block of 340 slots from a pool of 16 in .ultra (bss), the 50 inline slots
#    are copied there; marker in T: [T+0x28] (slot 0 count) = MAGIC, [T+0x14] = block.  A slot already holding 5 wrappers,
#    index >= 340 or no free block: W is left untracked ([W+0x10] = 0) instead of corrupting memory; counted in STAT_FAIL.
#  - the two constructors (B66BD0, B66C00) first call RELEASE: a T built over a promoted dead T frees its block.
#    A pool block whose owner is a dead frame of this thread's stack (below esp, or marker gone) is reused when full.
#  - .ultra VirtualSize 0x1000 -> 0x22000 (globals at 0x1230000, pool 0x1231000..0x1251000), SizeOfImage 0xE30000 -> 0xE51000.
import sys, struct, json, re
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

EXE = r'C:\Program Files (x86)\Steam\steamapps\common\Battlestations Pacific\battlestationspacific.exe'
CODE = 0x122F4A0
G = 0x1230000; LOCK = G; ST_PROMO = G + 4; ST_FAIL = G + 8; ST_EVICT = G + 12; ST_REL = G + 16
POOL = 0x1231000; NB = 16; BLKSZ = 0x2000; NS = (BLKSZ - 0x10) // 0x18   # 340
MAGIC = 0x51A7B10C
GETTOP = 0xA673D0; SETTOP = 0xA673E0; LREMOVE = 0xA67430
REMOVE_ORIG = 0xB66DE0
CTORS = [0xB66BD0, 0xB66C00]
R = {'eax': 0, 'ecx': 1, 'edx': 2, 'ebx': 3, 'esp': 4, 'ebp': 5, 'esi': 6, 'edi': 7}
# add sites: (cmp address, end address, T, i, W, tail bytes re-emitted after the call)
SITES = [(0xB669F1, 0xB66A15, 'ecx', 'eax', 'edx', b''),
         (0xB66A2E, 0xB66A52, 'edx', 'eax', 'ecx', b''),
         (0xB66F5F, 0xB66F81, 'ecx', 'eax', 'esi', b''),
         (0xB66FCE, 0xB66FF2, 'edx', 'ecx', 'eax', b''),
         (0xB67025, 0xB67047, 'edx', 'eax', 'ecx', b''),
         (0xB6711E, 0xB6713F, 'edx', 'ecx', 'edi', b''),
         (0xB67163, 0xB67184, 'edx', 'ecx', 'esi', b''),
         (0xB6723D, 0xB67263, 'edx', 'ecx', 'esi', b'\xbe\x01\x00\x00\x00'),   # keeps "mov esi, 1"
         (0xB67284, 0xB672A5, 'edx', 'ecx', 'edi', b''),
         (0xB676D4, 0xB676F7, 'edx', 'eax', 'esi', b''),
         (0xB6778E, 0xB677B2, 'edx', 'ecx', 'eax', b'\x5f\x5e'),               # pop edi; pop esi
         (0xB678B3, 0xB678D6, 'edx', 'ecx', 'eax', b'\x5f')]                   # pop edi

def d32(v): return struct.pack('<I', v & 0xFFFFFFFF)

class Asm:
    def __init__(s, base): s.base = base; s.items = []
    def b(s, *bs): s.items.append(('b', bytes(bs)))
    def raw(s, by): s.items.append(('b', by))
    def lab(s, n): s.items.append(('l', n))
    def j8(s, op, n): s.items.append(('j8', op, n))
    def j32(s, op, t): s.items.append(('r32', op, t))     # op bytes; t = label name or absolute address
    def build(s):
        lab = {}; pc = s.base
        for it in s.items:
            if it[0] == 'l': lab[it[1]] = pc
            elif it[0] == 'b': pc += len(it[1])
            elif it[0] == 'j8': pc += 2
            else: pc += len(it[1]) + 4
        out = bytearray(); pc = s.base
        for it in s.items:
            if it[0] == 'l': continue
            if it[0] == 'b': out += it[1]; pc += len(it[1])
            elif it[0] == 'j8':
                rel = lab[it[2]] - (pc + 2)
                if not -128 <= rel <= 127: raise SystemExit('short jump out of range ' + it[2])
                out += bytes([it[1], rel & 0xFF]); pc += 2
            else:
                t = lab[it[2]] if isinstance(it[2], str) else it[2]
                n = len(it[1]) + 4; out += it[1] + d32(t - (pc + n)); pc += n
        return bytes(out), lab

JZ, JNZ, JB, JAE, JL, JGE, JLE, JS, JMP = 0x74, 0x75, 0x72, 0x73, 0x7C, 0x7D, 0x7E, 0x78, 0xEB
CALL = b'\xe8'; JMP32 = b'\xe9'

b = open(EXE, 'rb').read()
pe = struct.unpack_from('<I', b, 0x3c)[0]; nsec = struct.unpack_from('<H', b, pe + 6)[0]; opt = struct.unpack_from('<H', b, pe + 20)[0]
base = struct.unpack_from('<I', b, pe + 52)[0]; secs = []
for k in range(nsec):
    o = pe + 24 + opt + 40 * k; vs, va, rs, ra = struct.unpack_from('<IIII', b, o + 8)
    secs.append((b[o:o + 8].rstrip(b'\0').decode(), o, va + base, vs, ra, rs))
def off(v):
    for nm, h, va, vs, ra, rs in secs:
        if va <= v < va + rs: return ra + v - va
    raise SystemExit('bad va %x' % v)
def orig(v, n): o = off(v); return b[o:o + n]

a = Asm(CODE)
# ---------------- GEO: ebx = T -> esi = slot 0, eax = number of slots (only eax, esi change)
a.lab('GEO')
a.raw(b'\x81\x7b\x28' + d32(MAGIC))      # cmp dword [ebx+28h], MAGIC
a.j8(JNZ, 'geo_n')
a.b(0x8B, 0x73, 0x14)                    # mov esi, [ebx+14h]     ; block
a.b(0x83, 0xC6, 0x10)                    # add esi, 10h
a.raw(b'\xb8' + d32(NS))                 # mov eax, NS
a.b(0xC3)
a.lab('geo_n')
a.b(0x8D, 0x73, 0x14)                    # lea esi, [ebx+14h]
a.raw(b'\xb8' + d32(50))                 # mov eax, 50
a.b(0xC3)
# ---------------- RELEASE: ecx = T being constructed; frees T's pool block when T carries a valid marker. Keeps all regs.
a.lab('RELEASE')
a.raw(b'\x81\x79\x28' + d32(MAGIC))      # cmp dword [ecx+28h], MAGIC
a.j8(JNZ, 'rl_ret')
a.b(0x50)                                # push eax
a.b(0x8B, 0x41, 0x14)                    # mov eax, [ecx+14h]
a.raw(b'\x2d' + d32(POOL))               # sub eax, POOL
a.raw(b'\x3d' + d32(NB * BLKSZ))         # cmp eax, NB*BLKSZ
a.j8(JAE, 'rl_pop')
a.raw(b'\xa9' + d32(BLKSZ - 1))          # test eax, BLKSZ-1
a.j8(JNZ, 'rl_pop')
a.raw(b'\x05' + d32(POOL))               # add eax, POOL
a.b(0x39, 0x08)                          # cmp [eax], ecx         ; owner
a.j8(JNZ, 'rl_pop')
a.raw(b'\xc7\x00' + d32(0))              # mov dword [eax], 0     ; free
a.raw(b'\xff\x05' + d32(ST_REL))         # inc dword [ST_REL]
a.lab('rl_pop')
a.b(0x58)                                # pop eax
a.lab('rl_ret')
a.b(0xC3)
# ---------------- PROMOTE: ebx = native T -> eax = block (0: none). Keeps ebx ecx edx esi edi ebp.
a.lab('PROMOTE')
a.b(0x51, 0x52, 0x56, 0x57, 0x55)        # push ecx edx esi edi ebp
a.lab('pr_lock')
a.raw(b'\xb8' + d32(1))                  # mov eax, 1
a.raw(b'\x87\x05' + d32(LOCK))           # xchg [LOCK], eax
a.b(0x85, 0xC0)                          # test eax, eax
a.j8(JZ, 'pr_got')
a.b(0xF3, 0x90)                          # pause
a.j8(JMP, 'pr_lock')
a.lab('pr_got')
a.raw(b'\xbe' + d32(POOL))               # mov esi, POOL
a.raw(b'\xb9' + d32(NB))                 # mov ecx, NB
a.lab('pr_free')
a.b(0x83, 0x3E, 0x00)                    # cmp dword [esi], 0
a.j8(JZ, 'pr_take')
a.raw(b'\x81\xc6' + d32(BLKSZ))          # add esi, BLKSZ
a.b(0x49)                                # dec ecx
a.j8(JNZ, 'pr_free')
a.raw(b'\xbe' + d32(POOL))               # mov esi, POOL
a.raw(b'\xb9' + d32(NB))                 # mov ecx, NB
a.raw(b'\x64\x8b\x15' + d32(8))          # mov edx, fs:[8]        ; stack limit (low)
a.raw(b'\x64\x8b\x2d' + d32(4))          # mov ebp, fs:[4]        ; stack base (high)
a.lab('pr_ev')
a.b(0x8B, 0x06)                          # mov eax, [esi]         ; owner
a.b(0x39, 0xD0)                          # cmp eax, edx
a.j8(JB, 'pr_next')                      # not on this thread's stack: keep
a.b(0x39, 0xE8)                          # cmp eax, ebp
a.j8(JAE, 'pr_next')
a.b(0x39, 0xE0)                          # cmp eax, esp
a.j8(JB, 'pr_evict')                     # below esp: dead frame
a.raw(b'\x81\x78\x28' + d32(MAGIC))      # cmp dword [eax+28h], MAGIC
a.j8(JNZ, 'pr_evict')                    # marker gone: rebuilt over
a.b(0x39, 0x70, 0x14)                    # cmp [eax+14h], esi
a.j8(JNZ, 'pr_evict')
a.lab('pr_next')
a.raw(b'\x81\xc6' + d32(BLKSZ))          # add esi, BLKSZ
a.b(0x49)                                # dec ecx
a.j8(JNZ, 'pr_ev')
a.raw(b'\xc7\x05' + d32(LOCK) + d32(0))  # mov dword [LOCK], 0
a.b(0x31, 0xC0)                          # xor eax, eax
a.j8(JMP, 'pr_out')
a.lab('pr_evict')
a.raw(b'\xff\x05' + d32(ST_EVICT))       # inc dword [ST_EVICT]
a.lab('pr_take')
a.b(0x89, 0x1E)                          # mov [esi], ebx         ; owner = T
a.raw(b'\xc7\x05' + d32(LOCK) + d32(0))  # mov dword [LOCK], 0
a.b(0x8D, 0x7E, 0x10)                    # lea edi, [esi+10h]
a.raw(b'\xb9' + d32(NS))                 # mov ecx, NS
a.lab('pr_clr')
a.raw(b'\xc7\x47\x14' + d32(0))          # mov dword [edi+14h], 0
a.b(0x83, 0xC7, 0x18)                    # add edi, 18h
a.b(0x49)                                # dec ecx
a.j8(JNZ, 'pr_clr')
a.b(0x8D, 0x7E, 0x10)                    # lea edi, [esi+10h]
a.b(0x8D, 0x53, 0x14)                    # lea edx, [ebx+14h]
a.raw(b'\xb9' + d32(50))                 # mov ecx, 50
a.lab('pr_cp')
for k in range(0, 0x18, 4):
    a.b(0x8B, 0x42, k)                   # mov eax, [edx+k]
    a.b(0x89, 0x47, k)                   # mov [edi+k], eax
a.b(0x83, 0xC2, 0x18)                    # add edx, 18h
a.b(0x83, 0xC7, 0x18)                    # add edi, 18h
a.b(0x49)                                # dec ecx
a.j8(JNZ, 'pr_cp')
a.b(0x89, 0x73, 0x14)                    # mov [ebx+14h], esi     ; marker
a.raw(b'\xc7\x43\x28' + d32(MAGIC))      # mov dword [ebx+28h], MAGIC
a.raw(b'\xff\x05' + d32(ST_PROMO))       # inc dword [ST_PROMO]
a.b(0x89, 0xF0)                          # mov eax, esi
a.lab('pr_out')
a.b(0x5D, 0x5F, 0x5E, 0x5A, 0x59)        # pop ebp edi esi edx ecx
a.b(0xC3)
# ---------------- ADD(T, i, W) stdcall, keeps every register
a.lab('ADD')
a.b(0x60)                                # pushad
a.b(0x8B, 0x5C, 0x24, 0x24)              # mov ebx, [esp+24h]     ; T
a.b(0x8B, 0x4C, 0x24, 0x28)              # mov ecx, [esp+28h]     ; i
a.b(0x8B, 0x7C, 0x24, 0x2C)              # mov edi, [esp+2Ch]     ; W
a.b(0x85, 0xC9)                          # test ecx, ecx
a.j8(JS, 'ad_fail')
a.lab('ad_retry')
a.j32(CALL, 'GEO')
a.b(0x39, 0xC1)                          # cmp ecx, eax
a.j8(JAE, 'ad_full')
a.b(0x8D, 0x04, 0x49)                    # lea eax, [ecx+ecx*2]
a.b(0x8D, 0x34, 0xC6)                    # lea esi, [esi+eax*8]   ; slot i
a.b(0x8B, 0x56, 0x14)                    # mov edx, [esi+14h]
a.b(0x83, 0xFA, 0x05)                    # cmp edx, 5
a.j8(JAE, 'ad_fail')                     # slot full (original overwrote its count)
a.b(0x89, 0x3C, 0x96)                    # mov [esi+edx*4], edi
a.b(0x83, 0x46, 0x14, 0x01)              # add dword [esi+14h], 1
a.b(0x8D, 0x41, 0x01)                    # lea eax, [ecx+1]
a.raw(b'\x3b\x83' + d32(0x4C4))          # cmp eax, [ebx+4C4h]
a.j8(JLE, 'ad_done')
a.raw(b'\x89\x83' + d32(0x4C4))          # mov [ebx+4C4h], eax
a.lab('ad_done')
a.b(0x61)                                # popad
a.b(0xC2, 0x0C, 0x00)                    # ret 0Ch
a.lab('ad_full')
a.raw(b'\x81\x7b\x28' + d32(MAGIC))      # cmp dword [ebx+28h], MAGIC
a.j8(JZ, 'ad_fail')                      # already in a block: index too high
a.j32(CALL, 'PROMOTE')
a.b(0x85, 0xC0)                          # test eax, eax
a.j8(JNZ, 'ad_retry')
a.lab('ad_fail')
a.b(0xC6, 0x47, 0x10, 0x00)              # mov byte [edi+10h], 0  ; W untracked
a.raw(b'\xff\x05' + d32(ST_FAIL))        # inc dword [ST_FAIL]
a.j8(JMP, 'ad_done')
# ---------------- REMOVE: replaces B66DE0 (thiscall T; W, rel, flag; ret 0Ch)
a.lab('REMOVE')
a.b(0x53, 0x55, 0x56, 0x57)              # push ebx ebp esi edi
a.b(0x8B, 0x6C, 0x24, 0x14)              # mov ebp, [esp+14h]     ; W
a.b(0x80, 0x7D, 0x10, 0x00)              # cmp byte [ebp+10h], 0
a.j32(b'\x0f\x84', 'rm_ret')
a.b(0x89, 0xCB)                          # mov ebx, ecx
a.b(0x8B, 0x7B, 0x0C)                    # mov edi, [ebx+0Ch]
a.b(0x03, 0x7C, 0x24, 0x18)              # add edi, [esp+18h]     ; i
a.j32(CALL, 'GEO')
a.b(0x39, 0xC7)                          # cmp edi, eax
a.j32(b'\x0f\x83', 'rm_ret')             # jae: index never tracked
a.b(0x8D, 0x04, 0x7F)                    # lea eax, [edi+edi*2]
a.b(0x8D, 0x14, 0xC6)                    # lea edx, [esi+eax*8]   ; slot i
a.b(0x8B, 0x4A, 0x14)                    # mov ecx, [edx+14h]
a.b(0x31, 0xC0)                          # xor eax, eax
a.lab('rm_find')
a.b(0x39, 0xC8)                          # cmp eax, ecx
a.j8(JGE, 'rm_nf')
a.b(0x39, 0x2C, 0x82)                    # cmp [edx+eax*4], ebp
a.j8(JZ, 'rm_found')
a.b(0x40)                                # inc eax
a.j8(JMP, 'rm_find')
a.lab('rm_found')
a.b(0x49)                                # dec ecx
a.b(0x8B, 0x2C, 0x8A)                    # mov ebp, [edx+ecx*4]   ; last
a.b(0x89, 0x2C, 0x82)                    # mov [edx+eax*4], ebp
a.b(0x89, 0x4A, 0x14)                    # mov [edx+14h], ecx
a.lab('rm_nf')
a.b(0x83, 0x7A, 0x14, 0x00)              # cmp dword [edx+14h], 0
a.j32(b'\x0f\x85', 'rm_ret')
a.b(0x80, 0x7C, 0x24, 0x1C, 0x00)        # cmp byte [esp+1Ch], 0  ; flag: pop the Lua value
a.j8(JZ, 'rm_shift')
a.b(0x52)                                # push edx
a.b(0x8B, 0x4B, 0x04)                    # mov ecx, [ebx+4]
a.j32(CALL, GETTOP)
a.b(0x8B, 0x54, 0x24, 0x1C)              # mov edx, [esp+1Ch]     ; rel (one push deeper)
a.b(0x39, 0xC2)                          # cmp edx, eax
a.b(0x8B, 0x4B, 0x04)                    # mov ecx, [ebx+4]
a.j8(JNZ, 'rm_lrem')
a.raw(b'\xba' + d32(0xFFFFFFFE))         # mov edx, -2
a.j32(CALL, SETTOP)
a.j8(JMP, 'rm_ldone')
a.lab('rm_lrem')
a.j32(CALL, LREMOVE)
a.lab('rm_ldone')
a.b(0x5A)                                # pop edx
a.lab('rm_shift')
a.raw(b'\x8b\x8b' + d32(0x4C4))          # mov ecx, [ebx+4C4h]    ; top
a.b(0x8D, 0x41, 0xFF)                    # lea eax, [ecx-1]
a.b(0x39, 0xC7)                          # cmp edi, eax
a.j8(JZ, 'rm_ret')
a.b(0x39, 0xCF)                          # cmp edi, ecx
a.j8(JAE, 'rm_ret')
a.b(0x8D, 0x04, 0x49)                    # lea eax, [ecx+ecx*2]
a.b(0x8D, 0x44, 0xC6, 0xE8)              # lea eax, [esi+eax*8-18h] ; slot top-1
a.lab('rm_sh')
a.b(0x39, 0xC2)                          # cmp edx, eax
a.j8(JAE, 'rm_shend')
for k in range(0, 0x18, 4):
    a.b(0x8B, 0x6A, 0x18 + k)            # mov ebp, [edx+18h+k]
    a.b(0x89, 0x6A, k)                   # mov [edx+k], ebp
a.b(0x83, 0xC2, 0x18)                    # add edx, 18h
a.j8(JMP, 'rm_sh')
a.lab('rm_shend')
a.raw(b'\xc7\x40\x14' + d32(0))          # mov dword [eax+14h], 0
a.b(0x8D, 0x14, 0x7F)                    # lea edx, [edi+edi*2]
a.b(0x8D, 0x14, 0xD6)                    # lea edx, [esi+edx*8]   ; slot i
a.b(0x8D, 0x04, 0x49)                    # lea eax, [ecx+ecx*2]
a.b(0x8D, 0x04, 0xC6)                    # lea eax, [esi+eax*8]   ; slot top (end)
a.lab('rm_d1')
a.b(0x39, 0xC2)                          # cmp edx, eax
a.j8(JAE, 'rm_ret')
a.b(0x31, 0xC9)                          # xor ecx, ecx
a.lab('rm_d2')
a.b(0x3B, 0x4A, 0x14)                    # cmp ecx, [edx+14h]
a.j8(JGE, 'rm_d3')
a.b(0x8B, 0x2C, 0x8A)                    # mov ebp, [edx+ecx*4]
a.b(0x83, 0x45, 0x08, 0xFF)              # add dword [ebp+8], -1
a.b(0x41)                                # inc ecx
a.j8(JMP, 'rm_d2')
a.lab('rm_d3')
a.b(0x83, 0xC2, 0x18)                    # add edx, 18h
a.j8(JMP, 'rm_d1')
a.lab('rm_ret')
a.b(0x5F, 0x5E, 0x5D, 0x5B)              # pop edi esi ebp ebx
a.b(0xC2, 0x0C, 0x00)                    # ret 0Ch
# ---------------- constructor stubs: RELEASE, the 5 overwritten bytes, back
for k, ct in enumerate(CTORS):
    a.lab('CT%d' % k)
    a.j32(CALL, 'RELEASE')
    a.raw(orig(ct, 5))
    a.j32(JMP32, ct + 5)
code, lab = a.build()

md = Cs(CS_ARCH_X86, CS_MODE_32)
lst = []; total = 0
for ins in md.disasm(code, CODE):
    total += ins.size
    name = [k for k, v in lab.items() if v == ins.address]
    lst.append('%-10s %08x  %-26s %s %s' % ((name[0] + ':') if name else '', ins.address, ins.bytes.hex(), ins.mnemonic, ins.op_str))
if total != len(code): raise SystemExit('disassembly does not cover the code: %d of %d' % (total, len(code)))
if CODE + len(code) > 0x1230000: raise SystemExit('code too long')

parts = []   # (kind, where, new hex, orig hex)
def add_va(va, new):
    parts.append({'va': va, 'new': new.hex(), 'orig': orig(va, len(new)).hex()})
# constructor checks: the 5 bytes must be whole instructions without relative operands
for ct in CTORS:
    n = 0
    for ins in md.disasm(orig(ct, 16), ct):
        if n >= 5: break
        if ins.mnemonic.startswith('j') or ins.mnemonic == 'call': raise SystemExit('relative insn in ctor head')
        n += ins.size
    if n != 5: raise SystemExit('ctor %x: 5 bytes are not whole instructions (%d)' % (ct, n))
# expected original bytes of each site start: cmp X, [T+4C4h]
for (st, en, t, i, w, tail) in SITES:
    ins = next(md.disasm(orig(st, 15), st))
    if ins.mnemonic != 'cmp' or ('%s + 0x4c4' % t) not in ins.op_str or not ins.op_str.startswith(i):
        raise SystemExit('site %x: %s %s' % (st, ins.mnemonic, ins.op_str))
    blk = b''.join(bytes([0x50 + R[r]]) for r in (w, i, t))
    blk += CALL + d32(lab['ADD'] - (st + len(blk) + 5))
    blk += tail
    if len(blk) > en - st: raise SystemExit('site %x too small' % st)
    blk += b'\x90' * (en - st - len(blk))
    add_va(st, blk)
add_va(REMOVE_ORIG, JMP32 + d32(lab['REMOVE'] - (REMOVE_ORIG + 5)) + b'\x90')
for k, ct in enumerate(CTORS):
    add_va(ct, JMP32 + d32(lab['CT%d' % k] - (ct + 5)))
add_va(CODE, code)

# no branch from anywhere in .text may land strictly inside a replaced range (except the original's own instructions)
ranges = [(p['va'], p['va'] + len(p['new']) // 2) for p in parts if p['va'] < 0x1000000]
tx = [s for s in secs if s[0] == '.text'][0]; td = b[tx[4]:tx[4] + tx[5]]
bad = []
for m in re.finditer(b'[\xe8\xe9]|\x0f[\x80-\x8f]', td):
    s = m.start(); ln = 6 if td[s] == 0x0F else 5
    if s + ln > len(td): continue
    src = tx[2] + s; t = (src + ln + struct.unpack_from('<i', td, s + ln - 4)[0]) & 0xFFFFFFFF
    for lo, hi in ranges:
        if lo < t < hi and not lo <= src < hi: bad.append((src, t))
# short jumps near the ranges (linear disassembly of the region)
REG_LO, REG_HI = 0xB66000, 0xB68000          # linear disassembly from known function starts (aligned)
for start, end in ((0xB669E0, 0xB678E0), (0xB66BD0, 0xB66C00), (0xB66C00, 0xB66C54)):
    o = off(start); covered = start
    for ins in md.disasm(b[o:o + end - start], start):
        covered = ins.address + ins.size
        if ins.mnemonic.startswith('j') and ins.op_str.startswith('0x'):
            t = int(ins.op_str, 16)
            for lo2, hi2 in ranges:
                if lo2 < t < hi2 and not lo2 <= ins.address < hi2: bad.append((ins.address, t))
    if covered < end - 16: raise SystemExit('linear disassembly stopped at %x' % covered)
real_starts = set()
o = off(0xB669E0)
for ins in md.disasm(b[o:o + 0xF00], 0xB669E0): real_starts.add(ins.address)
bad = [(s, t) for s, t in bad if not (0xB669E0 <= s < 0xB678E0) or s in real_starts]
# real rel32 hits are rare; byte-pattern false positives are checked by disassembling the source
real = []
for src, t in set(bad):
    ins = next(md.disasm(b[off(src):off(src) + 15], src), None)
    if ins and (ins.mnemonic.startswith('j') or ins.mnemonic == 'call') and ins.op_str == hex(t): real.append((src, t))
if real: raise SystemExit('branches into replaced code: ' + ', '.join('%x->%x' % x for x in sorted(real)))

ult = [s for s in secs if s[0] == '.ultra'][0]
hdr = {'vs_off': ult[1] + 8, 'vs_new': 0x22000, 'vs_orig': ult[3],
       'soi_off': pe + 24 + 56, 'soi_new': 0x1251000 - base, 'soi_orig': struct.unpack_from('<I', b, pe + 24 + 56)[0]}
json.dump({'parts': parts, 'hdr': hdr, 'labels': {k: hex(v) for k, v in lab.items()},
           'globals': {'LOCK': hex(LOCK), 'PROMO': hex(ST_PROMO), 'FAIL': hex(ST_FAIL), 'EVICT': hex(ST_EVICT), 'RELEASE': hex(ST_REL),
                       'POOL': hex(POOL), 'NB': NB, 'BLKSZ': hex(BLKSZ), 'NS': NS, 'MAGIC': hex(MAGIC)}},
          open(sys.argv[1], 'w'), indent=1)
print('\n'.join(lst))
print('code %d bytes at %x..%x; %d parts; header %s' % (len(code), CODE, CODE + len(code), len(parts), hdr))
for p in parts[:-1]:
    print('%x: ' % p['va'] + '; '.join('%s %s' % (i.mnemonic, i.op_str) for i in md.disasm(bytes.fromhex(p['new']), p['va']) if i.mnemonic != 'nop'))
