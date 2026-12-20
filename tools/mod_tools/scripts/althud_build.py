# 2026-12-05 ALTHUD: altitude in metres as 4 digits on the plane HUD (bottom right), next to the speed digits.
# Hand-encoded (no assembler), checked by capstone.  Usage: python althud_build.py <out.json>   (writes nothing to the exe)
#
# Engine facts (machine code):
#   plane HUD object (esi): init 0x607400.. looks up its icons by name (string object {len, ptr} built by 0x41DD40 +
#     0xBF7680, root [hud+0B4h], find 0xAA7E00) -> ship_speed_num1..3_Icon at [hud+0F4h/0F8h/0FCh];
#     0x6093D0 builds the speed number display (0x1C B, ctor 0x43DFF0(num1, num2, num3); digit 0 = last arg = ones),
#     kept at [hud+108h].  More digits: 0x43DCA0(&icon) appends the next higher digit.
#   per frame 0x609DA6: call 0x43B370 (display, value, dt) -> smoothed; 0x43B2F0 (display, value) writes the digits now.
#   [hud+168h] = the plane; its height (m) is [plane+100h] (refreshed by 0x414DB0 when byte [plane+0C8h] = 0).
# Patch: 0x609DA6 call 0x43B370 -> call ALTU: the original call, then (all registers kept) ALTDO:
#   once per HUD object (owner = hud and its speed display), find plane_alt_num1..4_Icon (gui_plane.lua); when all 4 exist,
#   build a display (ctor with num2, num3, num4 + append num1 = thousands) and keep it in .ultra bss;
#   every frame write the plane height to it.  No icons in gui_plane.lua -> nothing happens.
import sys, struct, json
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

EXE = r'C:\Program Files (x86)\Steam\steamapps\common\Battlestations Pacific\battlestationspacific.exe'
CODE = 0x122F760
G = 0x1230040                  # bss (.ultra, zeroed at load; LUASLOT uses 0x1230000..0x1230013 and 0x1231000..)
OWN = G; OWN2 = G + 4; DISP = G + 8; ICONS = G + 0x10   # 4 icon pointers
HOOK = 0x609DA6
SMOOTH = 0x43B370; SETNUM = 0x43B2F0; CTOR = 0x43DFF0; APPEND = 0x43DCA0; NEW = 0xBF681B
STRINIT = 0x41DD40; STRCPY = 0xBF7680; FIND = 0xAA7E00; ALLOCR = 0x419CC0; FREE = 0xBD1510; REFRESH = 0x414DB0
NAMES = [b'plane_alt_num1_Icon', b'plane_alt_num2_Icon', b'plane_alt_num3_Icon', b'plane_alt_num4_Icon']

def d32(v): return struct.pack('<I', v & 0xFFFFFFFF)

class Asm:
    def __init__(s, base): s.base = base; s.items = []
    def b(s, *bs): s.items.append(('b', bytes(bs)))
    def raw(s, by): s.items.append(('b', by))
    def lab(s, n): s.items.append(('l', n))
    def j8(s, op, n): s.items.append(('j8', op, n))
    def j32(s, op, t): s.items.append(('r32', op, t))
    def a32(s, op, t): s.items.append(('a32', op, t))     # op bytes + absolute address of a label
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
            elif it[0] == 'a32':
                out += it[1] + d32(lab[it[2]]); pc += len(it[1]) + 4
            else:
                t = lab[it[2]] if isinstance(it[2], str) else it[2]
                n = len(it[1]) + 4; out += it[1] + d32(t - (pc + n)); pc += n
        return bytes(out), lab

JZ, JNZ, JMP = 0x74, 0x75, 0xEB
CALL = b'\xe8'

a = Asm(CODE)
# ---------------- ALTU: replaces "call 43B370" (thiscall ecx = speed display, 2 float args, ret 8)
a.lab('ALTU')
a.b(0x8B, 0x44, 0x24, 0x08)               # mov eax, [esp+8]     ; arg2
a.b(0x50)                                 # push eax
a.b(0x8B, 0x44, 0x24, 0x08)               # mov eax, [esp+8]     ; arg1
a.b(0x50)                                 # push eax
a.j32(CALL, SMOOTH)                       # call 43B370 (ret 8)
a.b(0x60)                                 # pushad
a.j32(CALL, 'ALTDO')
a.b(0x61)                                 # popad
a.b(0xC2, 0x08, 0x00)                     # ret 8
# ---------------- FIND: [esp+4] = name, [esp+8] = length; esi = hud -> eax = element (0 if none). Uses eax ecx edx.
a.lab('FIND')
a.b(0x83, 0xEC, 0x0C)                     # sub esp, 0Ch         ; [esp] len, [esp+4] ptr, [esp+8] result
a.raw(b'\xc7\x04\x24' + d32(0))           # mov dword [esp], 0
a.raw(b'\xc7\x44\x24\x04' + d32(0))       # mov dword [esp+4], 0
a.raw(b'\xc7\x44\x24\x08' + d32(0))       # mov dword [esp+8], 0
a.b(0x6A, 0x01)                           # push 1
a.b(0xFF, 0x74, 0x24, 0x18)               # push dword [esp+18h] ; length (arg2: esp+0Ch+8+4)
a.b(0x8D, 0x4C, 0x24, 0x08)               # lea ecx, [esp+8]     ; string object
a.j32(CALL, STRINIT)                      # 41DD40 (ret 8)
a.b(0x8B, 0x44, 0x24, 0x04)               # mov eax, [esp+4]
a.b(0x85, 0xC0)                           # test eax, eax
a.j8(JZ, 'f_ret')
a.b(0x8B, 0x0C, 0x24)                     # mov ecx, [esp]
a.b(0x41)                                 # inc ecx
a.b(0x51)                                 # push ecx             ; size
a.b(0xFF, 0x74, 0x24, 0x14)               # push dword [esp+14h] ; name (arg1: esp+0Ch+4+4)
a.b(0x50)                                 # push eax             ; buffer
a.j32(CALL, STRCPY)                       # cdecl
a.b(0x83, 0xC4, 0x0C)                     # add esp, 0Ch
a.b(0x8B, 0x8E, 0xB4, 0x00, 0x00, 0x00)   # mov ecx, [esi+0B4h]  ; GUI root
a.b(0x85, 0xC9)                           # test ecx, ecx
a.j8(JZ, 'f_free')
a.b(0x6A, 0x01)                           # push 1
a.b(0x8D, 0x54, 0x24, 0x04)               # lea edx, [esp+4]     ; string object
a.b(0x52)                                 # push edx
a.j32(CALL, FIND)                         # AA7E00 (ret 8)
a.b(0x89, 0x44, 0x24, 0x08)               # mov [esp+8], eax
a.lab('f_free')
a.b(0x8B, 0x44, 0x24, 0x04)               # mov eax, [esp+4]
a.b(0x8B, 0x0C, 0x24)                     # mov ecx, [esp]
a.b(0x6A, 0x01)                           # push 1
a.b(0x41)                                 # inc ecx
a.b(0x51)                                 # push ecx
a.b(0x50)                                 # push eax
a.j32(CALL, ALLOCR)                       # 419CC0 -> allocator
a.b(0x8B, 0xC8)                           # mov ecx, eax
a.j32(CALL, FREE)                         # BD1510
a.lab('f_ret')
a.b(0x8B, 0x44, 0x24, 0x08)               # mov eax, [esp+8]
a.b(0x83, 0xC4, 0x0C)                     # add esp, 0Ch
a.b(0xC2, 0x08, 0x00)                     # ret 8
# ---------------- ALTDO: esi = hud (registers saved by the caller)
a.lab('ALTDO')
a.raw(b'\x3b\x35' + d32(OWN))             # cmp esi, [OWN]
a.j8(JNZ, 'build')
a.b(0x8B, 0x86, 0x08, 0x01, 0x00, 0x00)   # mov eax, [esi+108h]  ; speed display of this HUD
a.raw(b'\x3b\x05' + d32(OWN2))            # cmp eax, [OWN2]
a.j32(b'\x0f\x84', 'have')
a.lab('build')
a.raw(b'\x89\x35' + d32(OWN))             # mov [OWN], esi
a.b(0x8B, 0x86, 0x08, 0x01, 0x00, 0x00)   # mov eax, [esi+108h]
a.raw(b'\xa3' + d32(OWN2))                # mov [OWN2], eax
a.raw(b'\xc7\x05' + d32(DISP) + d32(0))   # mov dword [DISP], 0
a.b(0x31, 0xDB)                           # xor ebx, ebx         ; k
a.lab('b_loop')
a.b(0x6A, len(NAMES[0]))                  # push len (all 19)
a.b(0x8B, 0xC3)                           # mov eax, ebx
a.b(0x6B, 0xC0, 0x14)                     # imul eax, eax, 20    ; names are 20 B apart
a.a32(b'\x05', 'names')                   # add eax, names
a.b(0x50)                                 # push eax
a.j32(CALL, 'FIND')
a.b(0x85, 0xC0)                           # test eax, eax
a.j32(b'\x0f\x84', 'ret')
a.raw(b'\x89\x04\x9d' + d32(ICONS))       # mov [ICONS + ebx*4], eax
a.b(0x43)                                 # inc ebx
a.b(0x83, 0xFB, 0x04)                     # cmp ebx, 4
a.j8(0x72, 'b_loop')                      # jb
a.b(0x6A, 0x1C)                           # push 1Ch
a.j32(CALL, NEW)                          # operator new (cdecl)
a.b(0x83, 0xC4, 0x04)                     # add esp, 4
a.b(0x85, 0xC0)                           # test eax, eax
a.j32(b'\x0f\x84', 'ret')
a.b(0x8B, 0xD8)                           # mov ebx, eax
a.raw(b'\xff\x35' + d32(ICONS + 12))      # push [ICONS+12]      ; num4 = ones (digit 0)
a.raw(b'\xff\x35' + d32(ICONS + 8))       # push [ICONS+8]       ; num3
a.raw(b'\xff\x35' + d32(ICONS + 4))       # push [ICONS+4]       ; num2
a.b(0x8B, 0xCB)                           # mov ecx, ebx
a.j32(CALL, CTOR)                         # 43DFF0 (ret 0Ch)
a.raw(b'\x68' + d32(ICONS))               # push offset ICONS    ; &num1 = thousands (digit 3)
a.b(0x8B, 0xCB)                           # mov ecx, ebx
a.j32(CALL, APPEND)                       # 43DCA0 (ret 4)
a.raw(b'\x89\x1d' + d32(DISP))            # mov [DISP], ebx
a.lab('have')
a.raw(b'\x8b\x0d' + d32(DISP))            # mov ecx, [DISP]
a.b(0x85, 0xC9)                           # test ecx, ecx
a.j32(b'\x0f\x84', 'ret')
a.b(0x8B, 0xBE, 0x68, 0x01, 0x00, 0x00)   # mov edi, [esi+168h]  ; plane
a.b(0x85, 0xFF)                           # test edi, edi
a.j32(b'\x0f\x84', 'ret')
a.b(0x80, 0xBF, 0xC8, 0x00, 0x00, 0x00, 0x00)  # cmp byte [edi+0C8h], 0
a.j8(JNZ, 'h_ok')
a.b(0x8B, 0xCF)                           # mov ecx, edi
a.j32(CALL, REFRESH)                      # 414DB0
a.raw(b'\x8b\x0d' + d32(DISP))            # mov ecx, [DISP]
a.lab('h_ok')
a.b(0xD9, 0x87, 0x00, 0x01, 0x00, 0x00)   # fld dword [edi+100h] ; height (m)
a.b(0x51)                                 # push ecx (slot)
a.b(0xD9, 0x1C, 0x24)                     # fstp dword [esp]
a.j32(CALL, SETNUM)                       # 43B2F0 (ret 4)
a.lab('ret')
a.b(0xC3)
a.lab('names')
for n in NAMES: a.raw(n + b'\0' * (20 - len(n)))
code, lab = a.build()
assert len(NAMES[0]) == 19 and all(len(n) == 19 for n in NAMES)

b = open(EXE, 'rb').read()
pe = struct.unpack_from('<I', b, 0x3c)[0]; nsec = struct.unpack_from('<H', b, pe + 6)[0]; opt = struct.unpack_from('<H', b, pe + 20)[0]
base = struct.unpack_from('<I', b, pe + 52)[0]; secs = []
for k in range(nsec):
    o = pe + 24 + opt + 40 * k; vs, va, rs, ra = struct.unpack_from('<IIII', b, o + 8)
    secs.append((b[o:o + 8].rstrip(b'\0').decode(), va + base, vs, ra, rs))
def off(v):
    for nm, va, vs, ra, rs in secs:
        if va <= v < va + rs: return ra + v - va
    raise SystemExit('bad va %x' % v)
orig_hook = b[off(HOOK):off(HOOK) + 5]
if orig_hook != CALL + d32(SMOOTH - (HOOK + 5)): raise SystemExit('hook bytes differ: ' + orig_hook.hex())
area = b[off(CODE):off(CODE) + len(code)]
if CODE + len(code) > 0x1230000: raise SystemExit('code too long')
if area != b'\0' * len(code): raise SystemExit('.ultra target area not empty')
newhook = CALL + d32(lab['ALTU'] - (HOOK + 5))
parts = [{'va': CODE, 'new': code.hex(), 'orig': area.hex()}, {'va': HOOK, 'new': newhook.hex(), 'orig': orig_hook.hex()}]
md = Cs(CS_ARCH_X86, CS_MODE_32)
inv = {v: k for k, v in lab.items()}
for ins in md.disasm(code[:lab['names'] - CODE], CODE):
    print(('%-6s' % inv.get(ins.address, '')) + '%08x  %s %s' % (ins.address, ins.mnemonic, ins.op_str))
json.dump({'name': 'ALTHUD', 'parts': parts, 'labels': {k: hex(v) for k, v in lab.items()}}, open(sys.argv[1], 'w'), indent=1)
print('code %d bytes at %x..%x' % (len(code), CODE, CODE + len(code)))
