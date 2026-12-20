# 2026-12-04 RADAR3: third turning antenna (Note "radar_3", 18 rpm) on top of RADAR_SPIN, hand-encoded (no assembler on this
# machine), checked by disassembly with capstone.  Usage: python -I radar3_build.py <exe> <out.json>
# Writes nothing to the exe: prints the patch (address -> bytes) as JSON for radar3_patch.ps1.
#
# REG3 at .ultra+0x300 (VA 0x122F300), entered by "jmp REG3" written over REGP's tail at 0xCE14F9 (popad; mov al,1; pop esi; ret),
#   still inside REGP's pushad, esi = ship: item3 = FindItem(holder, "radar_3"); the ship's entry in the RADAR_SPIN table (just
#   written or rewritten by REGP when it has radar_1/radar_2) gets item3 at +24 and the start angle (+16) at +28; then REGP's tail.
# UPD3 after REG3: RADAR_SPIN's UPDP ends with "jmp [KRETU]" (0xCE1FD4 = 0x8350C2); KRETU now points to UPD3, which keeps flags
#   and registers (pushfd/pushad), finds the ship's entry, checks the model pointer, turns item3 with SPIN (0xCE1E8E, xmm0 = dt,
#   xmm1 = omega3, edx = &angle3, esi = item) and jumps to 0x8350C2.
# Constants: omega3 at 0xCE1FD8 (K+24), "radar_3" at 0xCE1FF0 (K+48); both were zero.
import sys, struct, json, math
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

TAB = 0x109FF90; FINDI = 0x71AD50; SPIN = 0xCE1E8E; RET_U = 0x8350C2; KRETU = 0xCE1FD4
KOM3 = 0xCE1FD8; KSTR3 = 0xCE1FF0; HOOK_R = 0xCE14F9; BASE = 0x122F300

def d32(v): return struct.pack('<I', v & 0xFFFFFFFF)

class Asm:
    def __init__(s, base): s.base = base; s.items = []
    def b(s, *bs): s.items.append(('b', bytes(bs)))
    def raw(s, by): s.items.append(('b', by))
    def lab(s, n): s.items.append(('l', n))
    def jcc8(s, op, n): s.items.append(('j8', op, n))      # op: 0x74 jz, 0x75 jnz, 0xEB jmp
    def rel32(s, op, target): s.items.append(('r32', op, target))  # op bytes, absolute target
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
                n = len(it[1]) + 4; out += it[1] + d32(it[2] - (pc + n)); pc += n
        return bytes(out), lab

a = Asm(BASE)
# ---------------- REG3 (inside REGP's pushad; esi = ship)
a.lab('REG3')
a.raw(b'\x8b\x3d' + d32(TAB))            # mov edi, [TAB]
a.b(0x85, 0xFF)                          # test edi, edi
a.jcc8(0x74, 'r3done')                   # jz r3done
a.b(0x31, 0xED)                          # xor ebp, ebp            ; item3 = 0
a.b(0x8B, 0x86); a.raw(d32(0x360))       # mov eax, [esi+360h]
a.b(0x85, 0xC0)                          # test eax, eax
a.jcc8(0x74, 'r3look')
a.b(0x8B, 0x88); a.raw(d32(0x160))       # mov ecx, [eax+160h]
a.b(0x85, 0xC9)                          # test ecx, ecx
a.jcc8(0x74, 'r3look')
a.raw(b'\x68' + d32(KSTR3))              # push "radar_3"
a.raw(b'\xb8' + d32(FINDI))              # mov eax, FINDI
a.b(0xFF, 0xD0)                          # call eax                ; thiscall, ret 4
a.b(0x89, 0xC5)                          # mov ebp, eax
a.lab('r3look')
a.b(0x89, 0xF0)                          # mov eax, esi
a.b(0xC1, 0xE8, 0x04)                    # shr eax, 4
a.raw(b'\x25' + d32(0x7FF))              # and eax, 7FFh
a.raw(b'\xb9' + d32(32))                 # mov ecx, 32
a.lab('r3lp')
a.b(0x89, 0xC3)                          # mov ebx, eax
a.b(0xC1, 0xE3, 0x05)                    # shl ebx, 5
a.b(0x01, 0xFB)                          # add ebx, edi
a.b(0x39, 0x33)                          # cmp [ebx], esi
a.jcc8(0x74, 'r3found')
a.b(0x40)                                # inc eax
a.raw(b'\x25' + d32(0x7FF))              # and eax, 7FFh
a.b(0x49)                                # dec ecx
a.jcc8(0x75, 'r3lp')
a.jcc8(0xEB, 'r3done')
a.lab('r3found')
a.b(0x89, 0x6B, 0x18)                    # mov [ebx+18h], ebp      ; item3
a.b(0x8B, 0x43, 0x10)                    # mov eax, [ebx+10h]      ; start angle = radar_1's phase
a.b(0x89, 0x43, 0x1C)                    # mov [ebx+1Ch], eax
a.lab('r3done')
a.b(0x61)                                # popad                   ; REGP's own tail
a.b(0xB0, 0x01)                          # mov al, 1
a.b(0x5E)                                # pop esi
a.b(0xC3)                                # ret
# ---------------- UPD3 (al / flags from UPDP's "mov al,[ebp+61h]; test al,al"; ebp = ship; dt at [esp+120h])
a.lab('UPD3')
a.b(0x9C)                                # pushfd
a.b(0x60)                                # pushad                  ; dt now at [esp+144h]
a.raw(b'\x8b\x3d' + d32(TAB))            # mov edi, [TAB]
a.b(0x85, 0xFF)                          # test edi, edi
a.jcc8(0x74, 'u3out')
a.b(0x89, 0xE8)                          # mov eax, ebp
a.b(0xC1, 0xE8, 0x04)                    # shr eax, 4
a.raw(b'\x25' + d32(0x7FF))              # and eax, 7FFh
a.raw(b'\xb9' + d32(32))                 # mov ecx, 32
a.lab('u3lp')
a.b(0x89, 0xC3)                          # mov ebx, eax
a.b(0xC1, 0xE3, 0x05)                    # shl ebx, 5
a.b(0x01, 0xFB)                          # add ebx, edi
a.b(0x8B, 0x13)                          # mov edx, [ebx]
a.b(0x39, 0xEA)                          # cmp edx, ebp
a.jcc8(0x74, 'u3found')
a.b(0x85, 0xD2)                          # test edx, edx
a.jcc8(0x74, 'u3out')
a.b(0x40)                                # inc eax
a.raw(b'\x25' + d32(0x7FF))              # and eax, 7FFh
a.b(0x49)                                # dec ecx
a.jcc8(0x75, 'u3lp')
a.jcc8(0xEB, 'u3out')
a.lab('u3found')
a.b(0x8B, 0x85); a.raw(d32(0x360))       # mov eax, [ebp+360h]
a.b(0x39, 0x43, 0x04)                    # cmp [ebx+4], eax
a.jcc8(0x75, 'u3out')
a.b(0x8B, 0x73, 0x18)                    # mov esi, [ebx+18h]
a.b(0x85, 0xF6)                          # test esi, esi
a.jcc8(0x74, 'u3out')
a.b(0x8D, 0x53, 0x1C)                    # lea edx, [ebx+1Ch]
a.raw(b'\xf3\x0f\x10\x84\x24' + d32(0x144))   # movss xmm0, [esp+144h]
a.raw(b'\xf3\x0f\x10\x0d' + d32(KOM3))        # movss xmm1, [KOM3]
a.rel32(b'\xe8', SPIN)                   # call SPIN
a.lab('u3out')
a.b(0x61)                                # popad
a.b(0x9D)                                # popfd
a.rel32(b'\xe9', RET_U)                  # jmp 0x8350C2
code, lab = a.build()

md = Cs(CS_ARCH_X86, CS_MODE_32)
lst = []
for ins in md.disasm(code, BASE):
    lst.append('%08x  %-24s %s %s' % (ins.address, ins.bytes.hex(), ins.mnemonic, ins.op_str))
total = sum(len(i.bytes) for i in md.disasm(code, BASE))
if total != len(code): raise SystemExit('disassembly does not cover the code: %d of %d' % (total, len(code)))
jr = b'\xe9' + d32(lab['REG3'] - (HOOK_R + 5))
om3 = struct.pack('<f', float(sys.argv[3]) * 2 * math.pi / 60 if len(sys.argv) > 3 else 18 * 2 * math.pi / 60)
patch = {'code_va': BASE, 'code': code.hex(), 'hook_r_va': HOOK_R, 'hook_r': jr.hex(), 'hook_r_orig': '61b0015ec3',
         'kretu_va': KRETU, 'kretu': d32(lab['UPD3']).hex(), 'kretu_orig': d32(RET_U).hex(),
         'kom3_va': KOM3, 'kom3': om3.hex(), 'kstr3_va': KSTR3, 'kstr3': (b'radar_3\x00').hex(), 'labels': {k: hex(v) for k, v in lab.items()}}
json.dump(patch, open(sys.argv[2], 'w'), indent=1)
print('\n'.join(lst)); print('code %d bytes, REG3 %s UPD3 %s, hook %s' % (len(code), hex(lab['REG3']), hex(lab['UPD3']), jr.hex()))
print('hook disasm: ' + '; '.join('%s %s' % (i.mnemonic, i.op_str) for i in md.disasm(jr, HOOK_R)))
