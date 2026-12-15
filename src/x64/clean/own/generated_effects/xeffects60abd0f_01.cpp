// xeffects60abd0f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffects60abd0f_calls.h"
#include "../auto/plain_support.h"

namespace game::xeffects60abd0f {
namespace {
// 60ABD0
// to be polished: plain form, because: a value of a register nobody set
void patch122F950_60ABD0(Cpu& c);
void patch122F968_60ABD0(Cpu& c);
void patch122FB6B_60ABD0(Cpu& c);
void patch122FBC0_60ABD0(Cpu& c);
void patch1251000_60ABD0(Cpu& c);
void patch1251010_60ABD0(Cpu& c);
void patch1251230_60ABD0(Cpu& c);
void patch125137B_60ABD0(Cpu& c);
void patch125139B_60ABD0(Cpu& c);
void patch12513B8_60ABD0(Cpu& c);
void patch12515A2_60ABD0(Cpu& c);
void patch1251617_60ABD0(Cpu& c);
void patch1252311_60ABD0(Cpu& c);
void patch12523A2_60ABD0(Cpu& c);
void patch12526EC_60ABD0(Cpu& c);
void patch1252773_60ABD0(Cpu& c);
void patch12527F3_60ABD0(Cpu& c);
void patch1252844_60ABD0(Cpu& c);
// a patch of ours
void patch122F950_60ABD0(Cpu& c) {
    using namespace plain;
    const u32 entry = c.esp;
    goto at122F950;
at4254B0:
    c.esp = entry + 4; return;
at122F950:
    if (memory<u32>(0x123012Cu) >= 0x12Cu) goto at122F967;
    ++memory<u32>(0x123012Cu);
    goto at4254B0;
at122F967:
    c.esp = entry + 4; return;
}
// a patch of ours
void patch122F968_60ABD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    if (memory<u8>(0x1230121u) != 0) goto at122FB6A;
    edi = memory<u32>(esi + 0xB8);
    if (esi == memory<u32>(0x1230104u)) goto at122FA0D;
    if (memory<u32>(0x1230104u) == 0) goto at122F9A6;
    ++memory<u32>(0x1230124u);
    if (memory<u32>(0x1230124u) < 0x12Cu) goto at122FB6A;
at122F9A6:
    push(c, memory<u32>(0x1230104u));
    push(c, esi);
    push(c, 0x122FC36u);
    enterPatch(c, esp, patch122F950_60ABD0, 0x122F9B7u);
    esp += 0xCu;
    memory<u32>(0x1230104u) = esi;
    enterPatch(c, esp, patch12527F3_60ABD0, 0x122F9C5u);
    memory<u32>(0x1230100u) = 0;
    memory<u32>(0x1230108u) = 0;
    memory<u32>(0x1230110u) = 0;
    memory<u32>(0x1230114u) = 0;
    memory<u32>(0x1230118u) = 0;
    memory<u32>(0x123011Cu) = 0;
    memory<u8>(0x1230120u) = u8(0);
at122FA0D:
    memory<u32>(0x1230124u) = 0;
    if (memory<u32>(0x123010Cu) == 0) goto at122FA40;
    if (edi == 0) goto at122FA3A;
    if (edi != memory<u32>(0x1230108u)) goto at122FA3A;
    if (memory<u8>(0x1252C64u) == 0) goto at122FA3A;
    c.esp = esp + 4; return;
at122FA3A:
    enterPatch(c, esp, patch122FB6B_60ABD0, 0x122FA3Fu);
    c.esp = esp + 4; return;
at122FA40:
    if (edi == 0) goto at122FB6A;
    if (memory<u8>(0x1252C64u) == 0) goto at122FB6A;
    if (memory<u32>(0x1230100u) != 0) goto at122FA97;
    if (memory<u8>(0x1230120u) != 0) goto at122FB6A;
    memory<u8>(0x1230120u) = u8(1);
    enterPatch(c, esp, patch122FBC0_60ABD0, 0x122FA77u);
    push(c, memory<u32>(0x1230100u));
    push(c, 0x122FC50u);
    enterPatch(c, esp, patch122F950_60ABD0, 0x122FA87u);
    esp += 8;
    if (memory<u32>(0x1230100u) == 0) goto at122FB6A;
at122FA97:
    ebx = memory<u32>(edi + 0x538);
    if (ebx == 0) goto at122FB6A;
    ecx = memory<u32>(ebx + 0x254);
    if (s32(ecx) <= 0) goto at122FB6A;
    if (ecx <= 4) goto at122FABD;
    ecx = 4;
at122FABD:
    edx = memory<u32>(edi + 0x4A4);
    if (edx == 0) goto at122FB6A;
    if (memory<u32>(0x1230128u) < 0x7D0u) goto at122FAEC;
    memory<u8>(0x1230121u) = u8(1);
    push(c, 0x122FCD3u);
    enterPatch(c, esp, patch122F950_60ABD0, 0x122FAE8u);
    esp += 4;
    c.esp = esp + 4; return;
at122FAEC:
    memory<u32>(0x123010Cu) = ecx;
    memory<u32>(0x1230108u) = edi;
    push(c, edx);
    push(c, ecx);
    push(c, ebx);
    push(c, edi);
    push(c, 0x122FC78u);
    enterPatch(c, esp, patch122F950_60ABD0, 0x122FB06u);
    esp += 0x14u;
    ebp = 0;
at122FB0B:
    push(c, 0);
    push(c, 0);
    push(c, 1);
    eax = memory<u32>(ebx + 0x250);
    edx = ebp * 0x44u;
    eax += edx;
    eax += 4;
    push(c, eax);
    eax = memory<u32>(0x1230100u);
    push(c, eax);
    ecx = eax + 4;
    push(c, ecx);
    enter(c, esp, memory<u32>(0xCE221Cu), 0x122FB30u);
    edx = memory<u32>(edi + 0x4A4);
    ecx = ebp * 4 + 0x1230110;
    enter(c, esp, 0x8687C0u, 0x122FB42u);  // PointEffect_CreateWithParentMatrix
    ++memory<u32>(0x1230128u);
    ++ebp;
    if (ebp < memory<u32>(0x123010Cu)) goto at122FB0B;
    push(c, memory<u32>(0x1230114u));
    push(c, memory<u32>(0x1230110u));
    push(c, 0x122FCA8u);
    enterPatch(c, esp, patch122F950_60ABD0, 0x122FB67u);
    esp += 0xCu;
at122FB6A:
    c.esp = esp + 4; return;
}
// a patch of ours
void patch122FB6B_60ABD0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebp = c.ebp, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = memory<u32>(0x123010Cu);
    word8 = 0x122FCC0u;
    enterPatch(c, entry - 8, patch122F950_60ABD0, 0x122FB7Bu);
    ebp = 0;
at122FB80:
    edi = memory<u32>(ebp * 4 + 0x1230110);
    if (edi == 0) goto at122FBAF;
    ecx = edi;
    enter(c, entry, 0x867B10u, 0x122FB92u);  // PointEffect_StopChildren
    memory<u8>(edi + 9) = u8(1);
    word4 = 0;
    ecx = ebp * 4 + 0x1230110;
    enter(c, entry - 4, 0x484620u, 0x122FBA4u);  // EffectReference_AdoptWithoutRetain
    memory<u32>(ebp * 4 + 0x1230110) = 0;
at122FBAF:
    ++ebp;
    if (ebp < 4) goto at122FB80;
    memory<u32>(0x123010Cu) = 0;
    c.esp = entry + 4; return;
}
// a patch of ours
void patch122FBC0_60ABD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14);
    word8 = 0;
    word4 = 0;
    wordC = 1;
    word10 = 0xFu;
    ecx = entry - 8;
    enter(c, entry - 0x10, 0x41DD40u, 0x122FBDFu);  // NativeString_Resize
    eax = word4;
    if (eax == 0) goto at122FC22;
    ecx = word8;
    ++ecx;
    wordC = ecx;
    word10 = 0x122FC26u;
    word14 = eax;
    enter(c, entry - 0x14, 0xBF7680u, 0x122FBF7u);  // _memcpy
    wordC = 1;
    edx = entry - 8;
    ecx = 0x1230100u;
    enterPatch(c, entry - 0xC, patch12526EC_60ABD0, 0x122FC0Au);
    eax = word4;
    ecx = word8;
    wordC = 1;
    ++ecx;
    word10 = ecx;
    word14 = eax;
    enter(c, entry - 0x14, 0x419CC0u, 0x122FC1Bu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x14, 0xBD1510u, 0x122FC22u);  // SizedStoragePool_ReturnBlock
at122FC22:
    c.esp = entry + 4; return;
}
// a patch of ours
void patch1251000_60ABD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false, negative = false, overflow = false, parity = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24);
    word4 = 0x202u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7 | u32(overflow) << 11;
    word24 = edi; word20 = esi; word1C = ebp; word18 = entry - 4; word14 = ebx; word10 = edx; wordC = ecx; word8 = eax;
    enterPatch(c, entry - 0x24, patch1251010_60ABD0, 0x1251007u);
    edi = word24; esi = word20; ebp = word1C; ebx = word14; edx = word10; ecx = wordC; eax = word8;
    { const u32 bits = word4;  }
    ecx = memory<u32>(esi + 0xB8);
    c.esp = entry + 4; return;
}
// a patch of ours
void patch1251010_60ABD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool zero = false;
    edi = memory<u32>(esi + 0xB8);
    if (edi == 0) goto at125122F;
    eax = memory<u32>(0xF87440u);
    if (eax == 0) goto at1251060;
    edx = memory<u32>(0x12550A0u);
    if (edx != 0) goto at125103D;
    edx = memory<u32>(eax + 0x210);
    memory<u32>(0x12550A0u) = edx;
at125103D:
    ecx = memory<u32>(edi + 0x538);
    if (ecx < 0x10000u) goto at125105A;
    if (memory<u8>(ecx + 0x144) == 0) goto at125105A;
    edx = memory<u32>(0x12516C1u);
at125105A:
    memory<u32>(eax + 0x210) = edx;
at1251060:
    if (edi == memory<u32>(0x1255000u)) goto at125109F;
    memory<u32>(0x1255000u) = edi;
    eax = memory<u32>(edi);
    memory<u32>(0x1255004u) = eax;
    eax = memory<u32>(edi + 0x538);
    memory<u32>(0x1255008u) = eax;
    memory<u32>(0x125500Cu) &= 0;
    memory<u32>(0x125503Cu) &= 0;
    memory<u32>(0x12550B4u) &= 0;
    memory<u32>(0x1255018u) = 0x3Cu;
at125109F:
    ++memory<u32>(0x125501Cu);
    if ((memory<u8>(0x125501Cu) & 7) != 0) goto at12510B9;
    enterPatch(c, esp, patch12515A2_60ABD0, 0x12510B3u);
    edi = memory<u32>(0x1255000u);
at12510B9:
    enterPatch(c, esp, patch1251230_60ABD0, 0x12510BEu);
    goto at125119D;
at12510C3:
    if (memory<u32>(0x1255018u) == 0) goto at1251130;
    { const u32 left = memory<u32>(0x1255018u), right = 1, result = u32(left - right); memory<u32>(0x1255018u) = result; zero = result == 0; }
    if (!zero) goto at1251130;
    enterPatch(c, esp, patch125137B_60ABD0, 0x12510D9u);
    if (ebx < 2) goto at125122F;
    ecx = 0;
at12510E4:
    if (s32(memory<u32>(ecx * 4 + 0x1255060)) > 0) goto at12510F8;
    ++ecx;
    if (ecx < ebx) goto at12510E4;
    goto at125122F;
at12510F8:
    eax = memory<u32>(ecx * 4 + 0x12550C0);
    memory<u32>(0x12550B4u) = eax;
    eax = memory<u32>(ecx * 4 + 0x1255040);
    memory<u32>(0x125500Cu) = eax;
    memory<u32>(0x125503Cu) &= 0;
    memory<u32>(0x12550A4u) = 0x12516DDu;
    memory<u32>(0x12550A8u) = 0x125170Du;
    goto at12514A1;
at1251130:
    if ((memory<u8>(0x125501Cu) & 0xFu) != 0) goto at125122F;
    if (memory<u32>(0x125500Cu) == 0) goto at125122F;
    if (memory<u32>(0x125503Cu) != 0) goto at125122F;
    enterPatch(c, esp, patch12513B8_60ABD0, 0x125115Cu);
    enterPatch(c, esp, patch125139B_60ABD0, 0x1251161u);
    if (edx == 0xFFFFFFFFu) goto at125122F;
    if (s32(memory<u32>(edx * 4 + 0x1255060)) > 0) goto at125122F;
    memory<u32>(0x125503Cu) = 1;
    ecx = edx;
    memory<u32>(0x12550A4u) = 0x12516EFu;
    memory<u32>(0x12550A8u) = 0x12516FEu;
    goto at12514A1;
at125119D:
    if (memory<u8>(0x12550B0u) != 0) goto at12511CD;
    memory<u8>(0x12550B0u) = u8(1);
    push(c, 0x12516C5u);
    enter(c, esp, memory<u32>(0xCE215Cu), 0x12511B8u);
    if (eax == 0) goto at12511CD;
    push(c, 0x12516CCu);
    push(c, eax);
    enter(c, esp, memory<u32>(0xCE20F4u), 0x12511C8u);
    memory<u32>(0x1255014u) = eax;
at12511CD:
    if (memory<u32>(0x1255014u) == 0) goto at12510C3;
    enter(c, esp, memory<u32>(0xCE2310u), 0x12511E0u);
    if (eax != 0) goto at12511F0;
    memory<u32>(0x1255010u) &= 0;
    goto at12510C3;
at12511F0:
    ebx = 0;
at12511F2:
    eax = ebx + 0x31;
    push(c, eax);
    enter(c, esp, memory<u32>(0x1255014u), 0x12511FCu);
    if ((u16(eax) & 0x8000u) == 0) goto at125121D;
    if (memory<u8>(ebx + 0x1255010) != 0) goto at1251224;
    memory<u8>(ebx + 0x1255010) = u8(1);
    memory<u32>(0x12550ACu) = ebx;
    goto at1251281;
at125121D:
    memory<u8>(ebx + 0x1255010) = u8(0);
at1251224:
    ++ebx;
    if (ebx < 3) goto at12511F2;
    goto at12510C3;
at125122F:
    c.esp = esp + 4; return;
at1251281:
    enterPatch(c, esp, patch125137B_60ABD0, 0x1251286u);
    if (ebx < 2) goto at125122F;
    enterPatch(c, esp, patch125139B_60ABD0, 0x1251290u);
    ebp = memory<u32>(0x12550ACu);
    ++ebp;
    ecx = edx;
    if (edx == 0xFFFFFFFFu) goto at12512A7;
    if (memory<u32>(edx * 4 + 0x12550C0) == ebp) goto at12512AA;
at12512A7:
    ecx |= 0xFFFFFFFFu;
at12512AA:
    edx = ebx;
at12512AC:
    ++ecx;
    if (s32(ecx) < s32(ebx)) goto at12512B3;
    ecx = 0;
at12512B3:
    if (memory<u32>(ecx * 4 + 0x12550C0) != ebp) goto at12512C6;
    if (s32(memory<u32>(ecx * 4 + 0x1255060)) > 0) goto at1251316;
at12512C6:
    --edx;
    if (edx != 0) goto at12512AC;
    ecx = 0;
at12512CB:
    if (ecx >= ebx) goto at125134E;
    if (memory<u32>(ecx * 4 + 0x12550C0) == ebp) goto at12512DB;
    ++ecx;
    goto at12512CB;
at12512DB:
    eax = memory<u32>(ecx * 4 + 0x12550C0);
    memory<u32>(0x12550B4u) = eax;
    eax = memory<u32>(ecx * 4 + 0x1255040);
    memory<u32>(0x125500Cu) = eax;
    memory<u32>(0x125503Cu) = 1;
    memory<u32>(0x12550A4u) = 0x12516EFu;
    memory<u32>(0x12550A8u) = 0x12516FEu;
    goto at12514A1;
at1251316:
    eax = memory<u32>(ecx * 4 + 0x12550C0);
    memory<u32>(0x12550B4u) = eax;
    eax = memory<u32>(ecx * 4 + 0x1255040);
    memory<u32>(0x125500Cu) = eax;
    memory<u32>(0x125503Cu) &= 0;
    memory<u32>(0x12550A4u) = 0x12516DDu;
    memory<u32>(0x12550A8u) = 0x1251723u;
    goto at12514A1;
at125134E:
    eax = 0x1251724u;
    if (ebp == 1) goto at1251367;
    eax = 0x125173Eu;
    if (ebp == 2) goto at1251367;
    eax = 0x125176Au;
at1251367:
    edi = 0x1255100u;
    esi = eax;
    enterPatch(c, esp, patch1251617_60ABD0, 0x1251373u);
    memory<u8>(edi) = u8(0);
    goto at1251538;
at12514A1:
    memory<u32>(0x1255038u) = ecx;
    edi = 0x1255100u;
    esi = memory<u32>(0x12550A4u);
    enterPatch(c, esp, patch1251617_60ABD0, 0x12514B7u);
    ecx = memory<u32>(0x1255038u);
    eax = memory<u32>(ecx * 4 + 0x1255040);
    esi = 0x1251797u;
    eax = memory<u32>(eax + 0x54);
    if (eax < 0x10000u) goto at12514E2;
    esi = eax;
    if (memory<u32>(eax) != 0x626F6C67u) goto at12514E2;
    esi = 0x1251791u;
at12514E2:
    enterPatch(c, esp, patch1251617_60ABD0, 0x12514E7u);
    memory<u8>(edi) = u8(0x20u);
    memory<u8>(edi + 1) = u8(0x28u);
    edi += 2;
    ecx = memory<u32>(0x1255038u);
    eax = memory<u32>(ecx * 4 + 0x1255060);
    if (eax > 0x3E7u) goto at1251522;
    ecx = 0;
    ebp = 0xAu;
at125150C:
    edx = 0;
    { const u64 number = wide(eax, edx); const u32 by = ebp; eax = u32(number / by); edx = u32(number % by); }
    setLow(edx, u8(edx) + 0x30u);
    push(c, edx);
    ++ecx;
    if (eax != 0) goto at125150C;
at1251519:
    eax = pop(c);
    memory<u8>(edi) = u8(u8(eax));
    ++edi;
    --ecx;
    if (ecx != 0) goto at1251519;
    goto at1251526;
at1251522:
    memory<u8>(edi) = u8(0x2Bu);
    ++edi;
at1251526:
    memory<u8>(edi) = u8(0x29u);
    ++edi;
    esi = memory<u32>(0x12550A8u);
    enterPatch(c, esp, patch1251617_60ABD0, 0x1251535u);
    memory<u8>(edi) = u8(0);
at1251538:
    eax = edi;
    eax -= 0x1255100u;
    memory<u32>(0x1255020u) = eax;
    memory<u32>(0x1255024u) = 0x1255100u;
    if (memory<u32>(0x1255034u) >= 0x64u) goto at1251578;
    ++memory<u32>(0x1255034u);
    push(c, memory<u32>(0x1255030u));
    push(c, 0x1255100u);
    push(c, 0x1251799u);
    enter(c, esp, 0x4254B0u, 0x1251575u);
    esp += 0xCu;
at1251578:
    eax = memory<u32>(0xE188A8u);
    if (eax == 0) goto at12515A1;
    ecx = memory<u32>(eax + 0x21E8);
    if (ecx == 0) goto at12515A1;
    push(c, 0);
    push(c, 0x1255028u);
    push(c, 0x1255020u);
    enter(c, esp, 0x734E50u, 0x125159Cu);  // NarrativeList_ReplaceAll
    goto at12515A2;
at12515A1:
    c.esp = esp + 4; return;
at12515A2:
    eax = memory<u32>(0xE188A8u);
    if (eax == 0) goto at1251616;
    esi = memory<u32>(eax + 0x21E8);
    if (esi == 0) goto at1251616;
    ebx = memory<u32>(esi + 8);
    if (ebx == 0) goto at1251616;
    edi = memory<u32>(ebx);
    if (edi == ebx) goto at1251616;
    edi = memory<u32>(edi);
    ebp = 0x40u;
at12515C9:
    if (edi == ebx) goto at1251616;
    --ebp;
    if (ebp == 0) goto at1251616;
    eax = memory<u32>(edi + 0x10);
    if (s32(memory<u32>(edi + 0xC)) < 4) goto at1251612;
    if (eax < 0x10000u) goto at1251612;
    if (memory<u32>(eax) == 0x50414557u) goto at12515F0;
    if (memory<u32>(eax) != 0x204D4141u) goto at1251612;
at12515F0:
    eax = memory<u32>(edi);
    edx = memory<u32>(edi + 4);
    memory<u32>(edx) = eax;
    memory<u32>(eax + 4) = edx;
    --memory<u32>(esi + 0xC);
    push(c, eax);
    ecx = edi + 8;
    enter(c, esp, 0x733DC0u, 0x1251606u);  // NarrativeEntry_Destruct
    push(c, edi);
    enter(c, esp, 0xBF65ACu, 0x125160Cu);  // _free
    esp += 4;
    edi = pop(c);
    goto at12515C9;
at1251612:
    edi = memory<u32>(edi);
    goto at12515C9;
at1251616:
    c.esp = esp + 4; return;
}
// a patch of ours
void patch1251230_60ABD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &edi = c.edi;
    const u32 entry = c.esp;
    if (memory<u32>(0x12550B4u) != 0x7Fu) goto at1251266;
    if (memory<u32>(edi + 0x970) == 0x12u) goto at1251280;
    if (edi == memory<u32>(0x12550B8u)) goto at125125B;
    eax = memory<u32>(edi + 0x970);
    memory<u32>(0x12550BCu) = eax;
    memory<u32>(0x12550B8u) = edi;
at125125B:
    memory<u32>(edi + 0x970) = 0x12u;
    c.esp = entry + 4; return;
at1251266:
    if (edi != memory<u32>(0x12550B8u)) goto at1251280;
    eax = memory<u32>(0x12550BCu);
    memory<u32>(edi + 0x970) = eax;
    memory<u32>(0x12550B8u) &= 0;
at1251280:
    c.esp = entry + 4; return;
}
// a patch of ours
void patch125137B_60ABD0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebx = c.ebx, &edi = c.edi;
    const u32 entry = c.esp;
    enterPatch(c, entry, patch12513B8_60ABD0, 0x1251380u);
    ecx = memory<u32>(edi + 0x538);
    if (ecx < 0x10000u) goto at1251398;
    if (memory<u8>(ecx + 0x144) == 0) goto at1251398;
    c.esp = entry + 4; return;
at1251398:
    ebx = 0;
    c.esp = entry + 4; return;
}
// a patch of ours
void patch125139B_60ABD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx;
    const u32 entry = c.esp;
    edx |= 0xFFFFFFFFu;
    ecx = 0;
    eax = memory<u32>(0x125500Cu);
at12513A5:
    if (ecx >= ebx) goto at12513B7;
    if (memory<u32>(ecx * 4 + 0x1255040) == eax) goto at12513B5;
    ++ecx;
    goto at12513A5;
at12513B5:
    edx = ecx;
at12513B7:
    c.esp = entry + 4; return;
}
// a patch of ours
void patch12513B8_60ABD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    ebx = 0;
    edx = memory<u32>(edi + 0x48);
    word4 = edi;
    ebp = 0xC8u;
at12513C3:
    if (edx == 0) goto at1251499;
    --ebp;
    if (ebp == 0) goto at1251499;
    eax = memory<u32>(edx);
    if (eax == 0xCF96A8u) goto at12513E6;
    if (eax != 0xCF9918u) goto at1251491;
at12513E6:
    eax = memory<u32>(edx + 0x3F4);
    if (eax == 0) goto at1251491;
    ecx = 0;
at12513F6:
    if (ecx >= ebx) goto at1251406;
    if (memory<u32>(ecx * 4 + 0x1255040) == eax) goto at125146D;
    ++ecx;
    goto at12513F6;
at1251406:
    if (ebx >= 8) goto at1251491;
    memory<u32>(ebx * 4 + 0x1255040) = eax;
    memory<u32>(ebx * 4 + 0x1255080) = edx;
    memory<u32>(ebx * 4 + 0x1255060) = 0;
    word8 = eax;
    if (s32(memory<u32>(eax + 0xE0)) < 1065353216) goto at1251456;
    eax = memory<u32>(eax + 0x54);
    if (eax < 0x10000u) goto at125144F;
    if (memory<u32>(eax) == 0x2D4D4941u) goto at125145D;
    if (memory<u32>(eax) == 0x33332D52u) goto at125145D;
at125144F:
    eax = 2;
    goto at1251462;
at1251456:
    eax = 1;
    goto at1251462;
at125145D:
    eax = 3;
at1251462:
    memory<u32>(ebx * 4 + 0x12550C0) = eax;
    eax = word8;
    ecx = ebx;
    ++ebx;
at125146D:
    eax = memory<u32>(edx + 0x484);
    if (s32(eax) > 0) goto at1251479;
    eax = 0;
at1251479:
    esi = memory<u32>(edx + 0x48);
    word8 = 0x40u;
    edi = word8;
at125147F:
    if (esi == 0) goto at125148A;
    ++eax;
    esi = memory<u32>(esi + 0x44);
    --edi;
    if (edi != 0) goto at125147F;
at125148A:
    memory<u32>(ecx * 4 + 0x1255060) += eax;
at1251491:
    edx = memory<u32>(edx + 0x44);
    goto at12513C3;
at1251499:
    edi = word4;
    memory<u32>(0x1255030u) = ebx;
    c.esp = entry + 4; return;
}
// a patch of ours
void patch12515A2_60ABD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    eax = memory<u32>(0xE188A8u);
    if (eax == 0) goto at1251616;
    esi = memory<u32>(eax + 0x21E8);
    if (esi == 0) goto at1251616;
    ebx = memory<u32>(esi + 8);
    if (ebx == 0) goto at1251616;
    edi = memory<u32>(ebx);
    if (edi == ebx) goto at1251616;
    edi = memory<u32>(edi);
    ebp = 0x40u;
at12515C9:
    if (edi == ebx) goto at1251616;
    --ebp;
    if (ebp == 0) goto at1251616;
    eax = memory<u32>(edi + 0x10);
    if (s32(memory<u32>(edi + 0xC)) < 4) goto at1251612;
    if (eax < 0x10000u) goto at1251612;
    if (memory<u32>(eax) == 0x50414557u) goto at12515F0;
    if (memory<u32>(eax) != 0x204D4141u) goto at1251612;
at12515F0:
    eax = memory<u32>(edi);
    edx = memory<u32>(edi + 4);
    memory<u32>(edx) = eax;
    memory<u32>(eax + 4) = edx;
    --memory<u32>(esi + 0xC);
    word4 = eax;
    ecx = edi + 8;
    enter(c, entry - 4, 0x733DC0u, 0x1251606u);  // NarrativeEntry_Destruct
    word8 = edi;
    enter(c, entry - 8, 0xBF65ACu, 0x125160Cu);  // _free
    edi = word4;
    goto at12515C9;
at1251612:
    edi = memory<u32>(edi);
    goto at12515C9;
at1251616:
    c.esp = entry + 4; return;
}
// a patch of ours
void patch1251617_60ABD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    ebp = 0x3Cu;
at125161C:
    setLow(eax, memory<u8>(esi));
    if (u8(eax) == 0) goto at1251629;
    memory<u8>(edi) = u8(u8(eax));
    ++esi;
    ++edi;
    --ebp;
    if (ebp != 0) goto at125161C;
at1251629:
    c.esp = entry + 4; return;
}
// a patch of ours
void patch1252311_60ABD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false, negative = false, parity = false, less = false;
    push(c, ebp);
    ebp = esp;
    push(c, ecx);
    push(c, esi);
    esi = memory<u32>(ecx + 0xB8);
    if (esi == 0) goto at125239F;
    push(c, edi);
    enter(c, esp, memory<u32>(0xCE22ACu), 0x1252327u);
    edi = eax;
    ecx = esi + 0xAB0;
    eax = 0x7D99C0u;
    enter(c, esp, eax, 0x1252336u);
    memory<float>(ebp - 4) = float(fpu.pop());
    { const u32 bits = memory<u32>(ebp - 4); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; }
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    if (even((high(eax) & 0x44u))) goto at125235B;
    memory<u32>(0x125309Cu) = x0.u[0];
    memory<u32>(0x1253088u) = esi;
    memory<u32>(0x125308Cu) = edi;
at125235B:
    eax = memory<u32>(esi + 0x538);
    if (eax == 0) goto at125237C;
    eax = memory<u32>(eax + 0x254);
    { const u32 result = u32(eax); zero = result == 0; less = s32(result) < 0; }
    if (zero) goto at125237C;
    if (less || zero) goto at1252397;
    push(c, edi);
    push(c, esi);
    enterPatch(c, esp, patch1252844_60ABD0, 0x1252378u);
    ecx = pop(c);
    ecx = pop(c);
    goto at125239E;
at125237C:
    if (memory<u8>(esi + 0x9F8) == 0) goto at1252397;
    eax = edi + 0x96;
    memory<u8>(0x12530A1u) = u8(1);
    memory<u32>(0x1253084u) = eax;
at1252397:
    memory<u8>(0x1252C64u) = u8(0);
at125239E:
    edi = pop(c);
at125239F:
    esi = pop(c);
    esp = ebp; ebp = pop(c);
    c.esp = esp + 4; return;
}
// a patch of ours
void patch12523A2_60ABD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    eax = memory<u32>(0xF87664u);
    word4 = esi;
    esi = ecx;
    if (eax != 0) goto at12523B1;
    ++eax;
    esi = word4;
    c.esp = entry + 4; return;
at12523B1:
    word8 = ebx;
    ebx = memory<u32>(eax + 8);
    ecx = 0;
    wordC = edi;
    edx = ebx;
    edi = ecx;
    eax = memory<u32>(ebx + 4);
at12523BF:
    if (memory<u8>(eax + 0x15) != u8(ecx)) goto at12523D8;
    if (s32(memory<u32>(eax + 0xC)) >= s32(esi)) goto at12523CE;
    eax = memory<u32>(eax + 8);
    goto at12523D2;
at12523CE:
    edx = eax;
    eax = memory<u32>(eax);
at12523D2:
    ++edi;
    if (s32(edi) < 64) goto at12523BF;
at12523D8:
    edi = wordC;
    { const u32 left = edx, right = ebx, result = u32(left - right); zero = result == 0; }
    ebx = word8;
    if (zero) goto at12523E6;
    if (memory<u32>(edx + 0xC) != esi) goto at12523E6;
    ecx = 0;
    ++ecx;
at12523E6:
    eax = ecx;
    esi = word4;
    c.esp = entry + 4; return;
}
// a patch of ours
void patch12526EC_60ABD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = ecx;
    word8 = edx;
    ecx = 0x2D4u;
    enterPatch(c, entry - 8, patch12523A2_60ABD0, 0x12526F8u);
    edx = word8;
    ecx = word4;
    if (eax == 0) goto at1252703;
    { leaveTo(c, entry, 0x871BA0u); return; }  // EffectHandle_AcquireByName
at1252703:
    memory<u32>(ecx) = 0;
    eax = ecx;
    c.esp = entry + 8; return;
}
// a patch of ours
void patch1252773_60ABD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false, negative = false, overflow = false, parity = false, less = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24);
    goto at1252773;
at122F940:
    word4 = 0x202u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7 | u32(overflow) << 11;
    word24 = edi; word20 = esi; word1C = ebp; word18 = entry - 4; word14 = ebx; word10 = edx; wordC = ecx; word8 = eax;
    enterPatch(c, entry - 0x24, patch122F968_60ABD0, 0x122F947u);
    edi = word24; esi = word20; ebp = word1C; ebx = word14; edx = word10; ecx = wordC; eax = word8;
    { const u32 bits = word4;  }
    eax = memory<u32>(esi + 0xB8);
    c.esp = entry + 4; return;
at1252773:
    word20 = edi; word1C = esi; word18 = ebp; word14 = entry; word10 = ebx; wordC = edx; word8 = ecx; word4 = eax;
    word24 = 0x202u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7 | u32(overflow) << 11;
    ecx = esi;
    enterPatch(c, entry - 0x24, patch1252311_60ABD0, 0x125277Cu);
    { const u32 bits = word24; carry = (bits & 1) != 0; zero = (bits & 0x40) != 0; negative = (bits & 0x80) != 0; overflow = (bits & 0x800) != 0; parity = (bits & 4) != 0; less = ((bits & 0x80) != 0) != ((bits & 0x800) != 0); }
    edi = word20; esi = word1C; ebp = word18; ebx = word10; edx = wordC; ecx = word8; eax = word4;
    goto at122F940;
}
// a patch of ours
void patch12527F3_60ABD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false, negative = false, overflow = false, parity = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24);
    word20 = edi; word1C = esi; word18 = ebp; word14 = entry; word10 = ebx; wordC = edx; word8 = ecx; word4 = eax;
    word24 = 0x202u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7 | u32(overflow) << 11;
    if (memory<u32>(0x123010Cu) == 0) goto at1252804;
    enterPatch(c, entry - 0x24, patch122FB6B_60ABD0, 0x1252804u);
at1252804:
    { const u32 bits = word24;  }
    edi = word20; esi = word1C; ebp = word18; ebx = word10; edx = wordC; ecx = word8; eax = word4;
    c.esp = entry + 4; return;
}
// a patch of ours
void patch1252844_60ABD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2], &x3 = c.x[3];
    bool carry = false, zero = false, negative = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = ebx;
    wordC = edi;
    edi = memory<u32>(0x123010Cu);
    if (memory<u8>(0x12530A0u) == 0) goto at125287C;
    eax = memory<u32>(0x1230128u);
    { const u32 left = eax, right = memory<u32>(0x1253094u), result = u32(left - right); eax = result; negative = s32(result) < 0; }
    word10 = 0;
    ecx = word10;
    if (negative) eax = ecx;
    memory<u8>(0x12530A0u) = u8(u8(ecx));
    memory<u32>(0x1230128u) = eax;
    memory<u32>(0x1253090u) = ecx;
    goto at1252882;
at125287C:
    ecx = memory<u32>(0x1253090u);
at1252882:
    if (memory<u8>(0x1252C64u) == 0) goto at12528C7;
    if (s32(ecx) <= 0) goto at12528C7;
    if (memory<u32>(0x1230100u) != 0) goto at12528C1;
    ecx = memory<u32>(0x1253090u);
    ecx = ecx + 0x383;
    enterPatch(c, entry - 0xC, patch12523A2_60ABD0, 0x12528A9u);
    if (eax == 0) goto at12528C1;
    ecx = memory<u32>(0x1253090u);
    eax = memory<u32>(ecx * 4 + 0x1253068);
    memory<u32>(0x1230100u) = eax;
    goto at12528C7;
at12528C1:
    ecx = memory<u32>(0x1253090u);
at12528C7:
    ebx = arg1;
    x0 = {};
    { const u32 bits = memory<u32>(0x1252174u); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(ebx + 0x9F0); x3 = {}; x3.u[0] = bits; }
    if (!(x3.f[0] >= x0.f[0])) goto at12528E7;
    if (x1.f[0] >= x3.f[0]) goto at12528EA;
at12528E7:
    x3 = {};
at12528EA:
    edx = arg2;
    word10 = esi;
    esi = memory<u32>(0x1253080u);
    if (esi == 0) goto at125290B;
    eax = edx;
    eax -= esi;
    { const u32 bits = eax; x0 = {}; x0.u[0] = bits; }
    for (int i = 0; i < 4; ++i) x0.f[i] = float(s32(x0.u[i]));
    x0.f[0] *= memory<float>(0x1252154u);
at125290B:
    { const u32 bits = memory<u32>(0x1253098u); x2 = {}; x2.u[0] = bits; }
    { const double left = x3.f[0], right = x2.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<u32>(0x1253080u) = edx;
    if (!carry && !zero) goto at1252926;
    { const u32 bits = memory<u32>(0x1252180u); x1 = {}; x1.u[0] = bits; }
at1252926:
    if (!(x0.f[0] >= x1.f[0])) goto at1252935;
    { const u32 bits = memory<u32>(0x1252168u); x0 = {}; x0.u[0] = bits; }
    goto at1252939;
at1252935:
    x0.f[0] /= x1.f[0];
at1252939:
    setLow(eax, memory<u8>(ebx + 0x9F8));
    x3.f[0] -= x2.f[0];
    { const u32 bits = memory<u32>(0x1252160u); x1 = {}; x1.u[0] = bits; }
    ebx = 0;
    word14 = 4;
    part<u8>(arg1, 3) = u8(u8(eax));
    x3.f[0] *= x0.f[0];
    { const u32 bits = memory<u32>(0x1252164u); x0 = {}; x0.u[0] = bits; }
    x3.f[0] += x2.f[0];
    { const u32 bits = memory<u32>(0x125215Cu); x2 = {}; x2.u[0] = bits; }
    { const double left = x0.f[0], right = x3.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<u32>(0x1253098u) = x3.u[0];
    setLow(ebx, (carry || zero) ? 1 : 0);
    esi = 0;
    ++esi;
    ebx += 2;
    if (x1.f[0] > x3.f[0]) ebx = esi;
    esi = 0;
    if (x2.f[0] > x3.f[0]) ebx = esi;
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    esi = word14;
    if (!zero) ebx = esi;
    esi = word10;
    if (ebx == memory<u32>(0x1252010u)) goto at12529AA;
    eax = edx;
    memory<u32>(0x1252010u) = ebx;
    memory<u32>(0x125307Cu) = eax;
    goto at12529AF;
at12529AA:
    eax = memory<u32>(0x125307Cu);
at12529AF:
    if (ebx == ecx) goto at12529E5;
    if (part<u8>(arg1, 3) != 0) goto at12529C3;
    edx -= eax;
    if (edx < 0x12Cu) goto at12529E5;
at12529C3:
    if (memory<u8>(0x1252C64u) == 0) goto at12529E9;
    if (edi == 0) goto at12529E9;
    eax = 0;
    memory<u32>(0x1253094u) = edi;
    ++eax;
    memory<u8>(0x12530A0u) = u8(u8(eax));
at12529DE:
    memory<u8>(0x1252C64u) = u8(0);
at12529E5:
    edi = wordC;
    ebx = word8;
    ebp = word4;
    c.esp = entry + 4; return;
at12529E9:
    memory<u32>(0x1253090u) = ebx;
    if (ebx == 0) goto at12529DE;
    if (memory<u32>(ebx * 4 + 0x1253068) == 0) goto at12529DE;
    ecx = ebx + 0x383;
    enterPatch(c, entry - 0xC, patch12523A2_60ABD0, 0x1252A08u);
    if (eax == 0) goto at12529DE;
    eax = memory<u32>(ebx * 4 + 0x1253068);
    memory<u32>(0x1230100u) = eax;
    eax = 0;
    ++eax;
    memory<u8>(0x1252C64u) = u8(u8(eax));
    goto at12529E5;
}
void enter_60ABD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2];
    const Fpu fpu{c};
    bool carry = false, zero = false, negative = false, parity = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word134 = memory<u32>(entry - 0x134), &word138 = memory<u32>(entry - 0x138), &word13C = memory<u32>(entry - 0x13C);
    u32 &word140 = memory<u32>(entry - 0x140), &word144 = memory<u32>(entry - 0x144), &word148 = memory<u32>(entry - 0x148), &word14C = memory<u32>(entry - 0x14C);
    u32 &word150 = memory<u32>(entry - 0x150), &word154 = memory<u32>(entry - 0x154), &word158 = memory<u32>(entry - 0x158), &word15C = memory<u32>(entry - 0x15C);
    u32 &word160 = memory<u32>(entry - 0x160), &word164 = memory<u32>(entry - 0x164), &word168 = memory<u32>(entry - 0x168), &word16C = memory<u32>(entry - 0x16C);
    u32 &word170 = memory<u32>(entry - 0x170), &word174 = memory<u32>(entry - 0x174), &word178 = memory<u32>(entry - 0x178), &word17C = memory<u32>(entry - 0x17C);
    u32 &word180 = memory<u32>(entry - 0x180), &word184 = memory<u32>(entry - 0x184), &word188 = memory<u32>(entry - 0x188), &word18C = memory<u32>(entry - 0x18C);
    u32 &word190 = memory<u32>(entry - 0x190), &word194 = memory<u32>(entry - 0x194), &word198 = memory<u32>(entry - 0x198), &word19C = memory<u32>(entry - 0x19C);
    u32 &word1A0 = memory<u32>(entry - 0x1A0), &word1A4 = memory<u32>(entry - 0x1A4), &word1A8 = memory<u32>(entry - 0x1A8), &word1AC = memory<u32>(entry - 0x1AC);
    u32 &word1B0 = memory<u32>(entry - 0x1B0), &word1B4 = memory<u32>(entry - 0x1B4), &word1B8 = memory<u32>(entry - 0x1B8), &word1BC = memory<u32>(entry - 0x1BC);
    u32 &word1C0 = memory<u32>(entry - 0x1C0), &word1C4 = memory<u32>(entry - 0x1C4), &word1C8 = memory<u32>(entry - 0x1C8), &word1CC = memory<u32>(entry - 0x1CC);
    u32 &word1D0 = memory<u32>(entry - 0x1D0), &word1D4 = memory<u32>(entry - 0x1D4), &word1D8 = memory<u32>(entry - 0x1D8), &word1DC = memory<u32>(entry - 0x1DC);
    u32 &word1E0 = memory<u32>(entry - 0x1E0), &word1E4 = memory<u32>(entry - 0x1E4), &word1E8 = memory<u32>(entry - 0x1E8), &word1EC = memory<u32>(entry - 0x1EC);
    word4 = 0xFFFFFFFFu;
    eax = memory<u32>(x32::g_fs);
    word8 = 0xC77557u;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word1C8 = ebx;
    word1CC = ebp;
    word1D0 = esi;
    esi = ecx;
    enterPatch(c, entry - 0x1D0, patch1251000_60ABD0, 0x60ABF5u);
    ebx = 0;
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    word1D4 = edi;
    if (!zero) goto at60AC0F;
at60ABFD:
    eax = memory<u32>(0xE198C4u);
    ecx = memory<u32>(eax + 0x40);
    enter(c, entry - 0x1D4, 0x6485A0u, 0x60AC0Au);  // InGameHudRoot_ForceSelectUnit
    goto at60C591;
at60AC0F:
    fpu.push(part<float>(arg1, 0));
    word1D8 = ecx;
    part<float>(word1D8, 0) = float(fpu.pop());
    enter(c, entry - 0x1D8, 0x7C3CB0u, 0x60AC1Fu);  // Plane_StepCountdown964
    if (memory<u32>(esi + 0x98) == ebx) goto at60AC4D;
    ecx = memory<u32>(esi + 0xB8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x1C0);
    enter(c, entry - 0x1D4, eax, 0x60AC37u);
    if (eax == 0) goto at60AC4D;
    ecx = memory<u32>(esi + 0x98);
    word1D8 = ecx;
    ecx = memory<u32>(esi + 0xB8);
    enter(c, entry - 0x1D8, 0x7C7800u, 0x60AC4Du);  // Plane_SyncCockpitCameraGunShake
at60AC4D:
    ecx = memory<u32>(esi + 0xB8);
    word1D8 = 1;
    enter(c, entry - 0x1D8, 0x927F30u, 0x60AC5Au);  // UnitInstance_IsLocalPlayerRole
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    x0 = {};
    if (zero) goto at60ACB5;
    edx = memory<u32>(0xE188A8u);
    if (memory<u8>(edx + 0x19C4) == u8(ebx)) goto at60ACB5;
    eax = memory<u32>(esi + 0xE8);
    memory<u8>(eax) = u8(u8(ebx));
    memory<u32>(eax + 8) = x0.u[0];
    memory<u32>(eax + 0xC) = x0.u[0];
    memory<u32>(eax + 0x10) = x0.u[0];
    memory<u32>(eax + 4) = x0.u[0];
    eax = memory<u32>(esi + 0xEC);
    word1D8 = ebx;
    memory<u8>(eax) = u8(u8(ebx));
    memory<u32>(eax + 8) = x0.u[0];
    memory<u32>(eax + 0xC) = x0.u[0];
    memory<u32>(eax + 0x10) = x0.u[0];
    memory<u32>(eax + 4) = x0.u[0];
    ecx = memory<u32>(esi + 0xB8);
    word1DC = 2;
    enter(c, entry - 0x1DC, 0x77C470u, 0x60ACB5u);  // UnitInstance_SendRoleTransfer
at60ACB5:
    ecx = memory<u32>(esi + 0xB8);
    enter(c, entry - 0x1D4, 0x7BB9A0u, 0x60ACC0u);  // Plane_IsLocalInputEnabled
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    eax = memory<u32>(esi + 0xB8);
    if (!zero) goto at60ACF8;
    ecx = memory<u32>(eax + 0x9D4);
    edx = memory<u32>(0xE198C4u);
    word1D8 = ecx;
    ecx = memory<u32>(edx + 0x40);
    enter(c, entry - 0x1D8, 0x647300u, 0x60ACDFu);  // InGameHudRoot_SetSpectatedUnit
    eax = memory<u32>(esi + 0xB8);
    ecx = memory<u32>(0xE198C4u);
    word1D8 = eax;
    word1DC = 0x24u;
    enter(c, entry - 0x1DC, 0x4CC460u, 0x60ACF3u);  // FrontEndManager_PushInterfaceRequest
    goto at60C591;
at60ACF8:
    ecx = memory<u32>(eax + 0x900);
    if (ecx == 7) goto at60AD5F;
    if (ecx == 6) goto at60AD5F;
    if (ecx == 3) goto at60AD5F;
    if (ecx != 4) goto at60AD1A;
    if (memory<u8>(eax + 0x904) == u8(ebx)) goto at60AD5F;
at60AD1A:
    if (memory<u8>(eax + 0xBF8) == u8(ebx)) goto at60C591;
    eax = memory<u32>(eax + 0xBF4);
    if (eax == ebx) goto at60C591;
    ecx = memory<u32>(eax + 4);
    esi = memory<u32>(ecx + 0x7C);
    setLow(edx, 1);
    ecx = esi;
    enter(c, entry - 0x1D4, 0x645160u, 0x60AD43u);  // Unit_IsSelectableForCurrentPlayer
    if (u8(eax) == 0) goto at60ABFD;
    edx = memory<u32>(0xE198C4u);
    ecx = memory<u32>(edx + 0x40);
    word1D8 = esi;
    enter(c, entry - 0x1D8, 0x647300u, 0x60AD5Au);  // InGameHudRoot_SetSpectatedUnit
    goto at60C591;
at60AD5F:
    setLow(ecx, memory<u8>(eax + 0xC24));
    part<u8>(word1A0, 0) = u8(u8(ecx));
    ecx = memory<u32>(0xE188A8u);
    word1D8 = 0xDFu;
    enter(c, entry - 0x1D8, 0x4C43C0u, 0x60AD79u);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at60ADB7;
    ecx = memory<u32>(esi + 0xB8);
    enter(c, entry - 0x1D4, 0x47B850u, 0x60AD88u);  // UnitClass_IsParkBomber
    if (u8(eax) != 0) goto at60ADB7;
    ecx = esi;
    enter(c, entry - 0x1D4, 0x604F30u, 0x60AD93u);  // PlaneHudScreen_GetCockpitViewFlag
    if (eax != 0) goto at60AD9F;
    if (memory<u8>(0xF88A32u) == u8(ebx)) goto at60ADB7;
at60AD9F:
    edx = 1;
    edx -= memory<u32>(esi + 0xFC);
    ecx = esi;
    memory<u32>(esi + 0xFC) = edx;
    enter(c, entry - 0x1D4, 0x608280u, 0x60ADB7u);  // PlaneHudScreen_ApplyViewMode
at60ADB7:
    ecx = esi;
    enter(c, entry - 0x1D4, 0x6068A0u, 0x60ADBEu);  // PlaneHudScreen_UpdateViewFov
    ecx = memory<u32>(esi + 0xB8);
    if (ecx != ebx) goto at60ADD0;
    memory<u8>(esi + 4) = u8(u8(ebx));
    goto at60C591;
at60ADD0:
    if (memory<u8>(ecx + 0x5D) != u8(ebx)) goto at60B457;
    fpu.push(memory<float>(esi + 0x7C));
    fpu[0] = fpu.sub(fpu[0], part<float>(arg1, 0));
    memory<float>(esi + 0x7C) = float(fpu.pop());
    enter(c, entry - 0x1D4, 0x604A50u, 0x60ADEBu);  // Entity_IsKind17AndReady
    if (u8(eax) == 0) goto at60AF2B;
    eax = memory<u32>(esi + 0xB8);
    setLow(ecx, memory<u8>(eax + 0x9F8));
    if (u8(ecx) == 0) goto at60AF05;
    edx = memory<u32>(esi + 0x6C);
    ebp = esi + 0x6C;
    { const u32 old = edx, result = u32(0 - old); edx = result; carry = old != 0; }
    edx = carry ? 0xFFFFFFFFu : 0;
    if ((edx & 0xE186ECu) != 0) goto at60AF01;
    x0 = {};
    { const u32 bits = memory<u32>(0xD7A24Cu); x1 = {}; x1.u[0] = bits; }
    word1D8 = ebx;
    word1DC = ebx;
    word1E0 = 1;
    ecx = entry - 0x170;
    word1E4 = ecx;
    word1E8 = ecx;
    edx = esi + 0x68;
    ecx = (entry - 0x1E8);
    word1B4 = (entry - 0x1E8);
    word170 = x1.u[0];
    word16C = x0.u[0];
    word168 = x0.u[0];
    word164 = x0.u[0];
    word160 = x0.u[0];
    word15C = x1.u[0];
    word158 = x0.u[0];
    word154 = x0.u[0];
    word150 = x0.u[0];
    word14C = x0.u[0];
    word148 = x1.u[0];
    word144 = x0.u[0];
    word140 = x0.u[0];
    word13C = x0.u[0];
    word138 = x0.u[0];
    word134 = x1.u[0];
    edi = memory<u32>(eax + 0x4A4);
    word1EC = edx;
    enter(c, entry - 0x1EC, 0x440490u, 0x60AED1u);
    edx = edi;
    ecx = entry - 0x1C4;
    enter(c, entry - 0x1E8, 0x8687C0u, 0x60AEDCu);  // PointEffect_CreateWithParentMatrix
    word1D8 = eax;
    ecx = ebp;
    word4 = ebx;
    enter(c, entry - 0x1D8, 0x4845D0u, 0x60AEEBu);  // RetainedReference_Assign_004845D0
    ecx = entry - 0x1C4;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x1D4, 0x440A30u, 0x60AEFFu);  // RefPtrSlot_Release
    goto at60AF2B;
at60AF01:
    if (u8(ecx) != 0) goto at60AF2B;
at60AF05:
    edi = memory<u32>(esi + 0x6C);
    ebp = esi + 0x6C;
    eax = edi;
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    if ((eax & 0xE186ECu) == 0) goto at60AF2B;
    ecx = edi;
    enter(c, entry - 0x1D4, 0x867B10u, 0x60AF1Fu);  // PointEffect_StopChildren
    word1D8 = ebx;
    ecx = ebp;
    memory<u8>(edi + 9) = u8(1);
    enter(c, entry - 0x1D8, 0x484620u, 0x60AF2Bu);  // EffectReference_AdoptWithoutRetain
at60AF2B:
    enterPatch(c, entry - 0x1D4, patch1252773_60ABD0, 0x60AF30u);
    setLow(ecx, memory<u8>(eax + 0x9F8));
    if (u8(ecx) == 0) goto at60B071;
    edx = memory<u32>(esi + 0x70);
    edi = esi + 0x70;
    { const u32 old = edx, result = u32(0 - old); edx = result; carry = old != 0; }
    edx = carry ? 0xFFFFFFFFu : 0;
    if ((edx & 0xE186ECu) != 0) goto at60B06D;
    x0 = {};
    ecx = memory<u32>(eax + 0x538);
    { const u8 left = memory<u8>(ecx + 0x144), right = 0, result = u8(left - right); zero = result == 0; }
    { const u32 bits = memory<u32>(0xD7A24Cu); x1 = {}; x1.u[0] = bits; }
    word1D8 = ebx;
    word1DC = ebx;
    ecx = entry - 0x170;
    word1E0 = 1;
    word1E4 = ecx;
    word1E8 = ecx;
    word170 = x1.u[0];
    word15C = x1.u[0];
    word148 = x1.u[0];
    word134 = x1.u[0];
    word16C = x0.u[0];
    word168 = x0.u[0];
    word164 = x0.u[0];
    word160 = x0.u[0];
    word158 = x0.u[0];
    word154 = x0.u[0];
    word150 = x0.u[0];
    word14C = x0.u[0];
    word144 = x0.u[0];
    word140 = x0.u[0];
    word13C = x0.u[0];
    word138 = x0.u[0];
    ebp = memory<u32>(eax + 0x4A4);
    ecx = (entry - 0x1E8);
    word1B4 = (entry - 0x1E8);
    if (zero) goto at60B030;
    edx = esi + 0x78;
    word1EC = edx;
    enter(c, entry - 0x1EC, 0x440490u, 0x60B018u);
    edx = ebp;
    ecx = entry - 0x1C4;
    enter(c, entry - 0x1E8, 0x8687C0u, 0x60B023u);  // PointEffect_CreateWithParentMatrix
    word4 = 1;
    goto at60B04F;
at60B030:
    edx = esi + 0x74;
    word1EC = edx;
    enter(c, entry - 0x1EC, 0x440490u, 0x60B039u);
    edx = ebp;
    ecx = entry - 0x1C4;
    enter(c, entry - 0x1E8, 0x8687C0u, 0x60B044u);  // PointEffect_CreateWithParentMatrix
    word4 = 2;
at60B04F:
    word1D8 = eax;
    ecx = edi;
    enter(c, entry - 0x1D8, 0x4845D0u, 0x60B057u);  // RetainedReference_Assign_004845D0
    ecx = entry - 0x1C4;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x1D4, 0x440A30u, 0x60B06Bu);  // RefPtrSlot_Release
    goto at60B097;
at60B06D:
    if (u8(ecx) != 0) goto at60B097;
at60B071:
    edi = memory<u32>(esi + 0x70);
    ebp = esi + 0x70;
    eax = edi;
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    if ((eax & 0xE186ECu) == 0) goto at60B097;
    ecx = edi;
    enter(c, entry - 0x1D4, 0x867B10u, 0x60B08Bu);  // PointEffect_StopChildren
    word1D8 = ebx;
    ecx = ebp;
    memory<u8>(edi + 9) = u8(1);
    enter(c, entry - 0x1D8, 0x484620u, 0x60B097u);  // EffectReference_AdoptWithoutRetain
at60B097:
    ecx = memory<u32>(esi + 0xB8);
    if (memory<u8>(ecx + 0x9F8) == 0) goto at60B112;
    if (memory<u32>(esi + 0x94) == ebx) goto at60B112;
    fpu.push(memory<float>(0xD7A238u));
    edi = memory<u32>(esi + 0x94);
    part<float>(word1D8, 0) = float(fpu.pop());
    ecx = 1;
    fpu.push(memory<float>(0xD7A300u));
    part<float>(word1DC, 0) = float(fpu.pop());
    enter(c, entry - 0x1DC, 0xBD2F10u, 0x60B0D4u);  // Random_UniformFloatRange
    fpu[0] = fpu.add(fpu[0], memory<float>(edi + 0x3B4));
    ecx = 1;
    memory<float>(edi + 0x3B4) = float(fpu.pop());
    edi = memory<u32>(esi + 0x94);
    fpu.push(memory<float>(0xD7A238u));
    part<float>(word1D8, 0) = float(fpu.pop());
    fpu.push(memory<float>(0xD7A300u));
    part<float>(word1DC, 0) = float(fpu.pop());
    enter(c, entry - 0x1DC, 0xBD2F10u, 0x60B106u);  // Random_UniformFloatRange
    fpu[0] = fpu.add(fpu[0], memory<float>(edi + 0x3B8));
    memory<float>(edi + 0x3B8) = float(fpu.pop());
at60B112:
    ecx = memory<u32>(esi + 0xB8);
    word10 = ebx;
    enter(c, entry - 0x1D4, 0x42D7E0u, 0x60B124u);  // EntityPose_GetWorldMatrix
    fpu.push(memory<float>(eax + 0x20));
    fpu.push(memory<double>(0xCF01D0u));
    ecx = memory<u32>(esi + 0xB8);
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    part<float>(word1C4, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x24));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word1C0, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0x28));
    part<float>(word1B8, 0) = float(fpu.pop());
    enter(c, entry - 0x1D4, 0x427EB0u, 0x60B150u);  // EntityPose_GetWorldPositionRefreshed
    fpu.push(part<float>(word1C4, 0));
    ecx = memory<u32>(esi + 0xB8);
    fpu[0] = fpu.add(fpu[0], memory<float>(eax));
    part<float>(word1C4, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.add(fpu[0], part<float>(word1C0, 0));
    part<float>(word1C0, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    fpu[0] = fpu.add(fpu[0], part<float>(word1B8, 0));
    part<float>(word1B8, 0) = float(fpu.pop());
    fpu.push(part<float>(word1C4, 0));
    part<float>(word1B4, 0) = float(fpu.pop());
    fpu.push(part<float>(word1C0, 0));
    part<float>(word1B0, 0) = float(fpu.pop());
    fpu.push(part<float>(word1B8, 0));
    part<float>(word1AC, 0) = float(fpu.pop());
    enter(c, entry - 0x1D4, 0x42D7E0u, 0x60B193u);  // EntityPose_GetWorldMatrix
    fpu.push(memory<float>(eax + 0x20));
    ecx = memory<u32>(esi + 0xB8);
    fpu.push(memory<double>(0xCE3938u));
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    part<float>(word1C4, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x24));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word1C0, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0x28));
    part<float>(word1B8, 0) = float(fpu.pop());
    enter(c, entry - 0x1D4, 0x427EB0u, 0x60B1BFu);  // EntityPose_GetWorldPositionRefreshed
    fpu.push(part<float>(word1C4, 0));
    edx = entry - 0x1B4;
    fpu[0] = fpu.add(fpu[0], memory<float>(eax));
    word1D8 = edx;
    ecx = entry - 0xD0;
    part<float>(word1C4, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.add(fpu[0], part<float>(word1C0, 0));
    part<float>(word1C0, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    eax = entry - 0x194;
    fpu[0] = fpu.add(fpu[0], part<float>(word1B8, 0));
    word1DC = eax;
    part<float>(word1B8, 0) = float(fpu.pop());
    fpu.push(part<float>(word1C4, 0));
    part<float>(word194, 0) = float(fpu.pop());
    fpu.push(part<float>(word1C0, 0));
    part<float>(word190, 0) = float(fpu.pop());
    fpu.push(part<float>(word1B8, 0));
    part<float>(word18C, 0) = float(fpu.pop());
    enter(c, entry - 0x1DC, 0x42B570u, 0x60B20Du);  // ContactPointList_Append
    ecx = entry - 0x124;
    enter(c, entry - 0x1D4, 0x470470u, 0x60B219u);  // HitRecord_Reset
    word4 = 3;
    enter(c, entry - 0x1D4, 0x42E630u, 0x60B229u);  // SpatialIndex_GetSingleton
    ecx = entry - 0x124;
    word1D8 = ecx;
    word1DC = ebx;
    edx = entry - 0xD0;
    word1E0 = edx;
    ecx = eax;
    enter(c, entry - 0x1E0, 0x98B370u, 0x60B241u);  // SpatialIndex_SweepSegments
    if (u8(eax) == 0) goto at60B254;
    ecx = memory<u32>(esi + 0xB8);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x38);
    enter(c, entry - 0x1D4, edx, 0x60B252u);
     fpu.drop();
at60B254:
    ecx = memory<u32>(esi + 0xB8);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x34);
    edx = entry - 0x194;
    word1D8 = edx;
    enter(c, entry - 0x1D8, eax, 0x60B266u);
    ecx = eax;
    enter(c, entry - 0x1D4, 0x419440u, 0x60B26Du);  // Vector3f_Length
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xCF48A8u));
    fpu.push(memory<double>(0xCE4D70u));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at60B417;
    ecx = memory<u32>(esi + 0x64);
    edi = esi + 0x64;
    { const u32 old = ecx, result = u32(0 - old); ecx = result; carry = old != 0; }
    ecx = carry ? 0xFFFFFFFFu : 0;
    if ((ecx & 0xE186ECu) != 0) goto at60B39F;
    x0 = {};
    word1D8 = ebx;
    word1DC = ebx;
    word194 = x0.u[0];
    word190 = x0.u[0];
    { const u32 bits = memory<u32>(0xCE685Cu); x0 = {}; x0.u[0] = bits; }
    word1E0 = 1;
    edx = entry - 0x194;
    ecx = entry - 0x170;
    word18C = x0.u[0];
    enter(c, entry - 0x1E0, 0x47C240u, 0x60B2C9u);  // Transform_InitTranslation_0047c240
    edx = memory<u32>(esi + 0xB8);
    ebp = memory<u32>(edx + 0x4A4);
    word1E4 = eax;
    word1E8 = ecx;
    eax = esi + 0x60;
    ecx = (entry - 0x1E8);
    word198 = (entry - 0x1E8);
    word1EC = eax;
    enter(c, entry - 0x1EC, 0x440490u, 0x60B2E6u);
    edx = ebp;
    ecx = entry - 0x1C4;
    enter(c, entry - 0x1E8, 0x8687C0u, 0x60B2F1u);  // PointEffect_CreateWithParentMatrix
    word1D8 = eax;
    ecx = edi;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x1D8, 0x4845D0u, 0x60B301u);  // RetainedReference_Assign_004845D0
    ecx = entry - 0x1C4;
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x1D4, 0x440A30u, 0x60B312u);  // RefPtrSlot_Release
    ecx = memory<u32>(edi);
    { const u32 old = ecx, result = u32(0 - old); ecx = result; carry = old != 0; }
    ecx = carry ? 0xFFFFFFFFu : 0;
    if ((ecx & 0xE186ECu) == 0) goto at60B43E;
    ecx = memory<u32>(esi + 0xB8);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x34);
    eax = entry - 0x130;
    word1D8 = eax;
    enter(c, entry - 0x1D8, edx, 0x60B339u);
    { const u32 bits = memory<u32>(0xD7A208u); x2 = {}; x2.u[0] = bits; }
    edi = memory<u32>(edi);
    x0 = x2;
    x0.f[0] -= memory<float>(eax);
    x1 = x2;
    x1.f[0] -= memory<float>(eax + 4);
    x2.f[0] -= memory<float>(eax + 8);
    edx = entry - 0x194;
    ecx = entry - 0x1B4;
    word194 = x0.u[0];
    word190 = x1.u[0];
    word18C = x2.u[0];
    enter(c, entry - 0x1D4, 0x419510u, 0x60B376u);  // Vector3f_Normalize
    { const u32 bits = word1B4; x0 = {}; x0.u[0] = bits; }
    memory<u32>(edi + 0x5C) = x0.u[0];
    { const u32 bits = word1B0; x0 = {}; x0.u[0] = bits; }
    memory<u32>(edi + 0x60) = x0.u[0];
    { const u32 bits = word1AC; x0 = {}; x0.u[0] = bits; }
    memory<u32>(edi + 0x64) = x0.u[0];
    memory<u32>(edi + 0x28) = ebx;
    goto at60B43E;
at60B39F:
    ecx = memory<u32>(esi + 0xB8);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x34);
    edx = entry - 0x130;
    word1D8 = edx;
    enter(c, entry - 0x1D8, eax, 0x60B3B4u);
    { const u32 bits = memory<u32>(0xD7A208u); x2 = {}; x2.u[0] = bits; }
    edi = memory<u32>(edi);
    x0 = x2;
    x0.f[0] -= memory<float>(eax);
    x1 = x2;
    x1.f[0] -= memory<float>(eax + 4);
    x2.f[0] -= memory<float>(eax + 8);
    edx = entry - 0x194;
    ecx = entry - 0x1B4;
    word194 = x0.u[0];
    word190 = x1.u[0];
    word18C = x2.u[0];
    enter(c, entry - 0x1D4, 0x419510u, 0x60B3F1u);  // Vector3f_Normalize
    { const u32 bits = word1B4; x0 = {}; x0.u[0] = bits; }
    memory<u32>(edi + 0x5C) = x0.u[0];
    { const u32 bits = word1B0; x0 = {}; x0.u[0] = bits; }
    memory<u32>(edi + 0x60) = x0.u[0];
    { const u32 bits = word1AC; x0 = {}; x0.u[0] = bits; }
    memory<u32>(edi + 0x64) = x0.u[0];
    memory<u32>(edi + 0x28) = ebx;
    goto at60B43E;
at60B417:
    edi = memory<u32>(esi + 0x64);
    ebp = esi + 0x64;
    ecx = edi;
    { const u32 old = ecx, result = u32(0 - old); ecx = result; carry = old != 0; }
    ecx = carry ? 0xFFFFFFFFu : 0;
    if ((ecx & 0xE186ECu) == 0) goto at60B43E;
    ecx = edi;
    enter(c, entry - 0x1D4, 0x867B10u, 0x60B432u);  // PointEffect_StopChildren
    word1D8 = ebx;
    ecx = ebp;
    memory<u8>(edi + 9) = u8(1);
    enter(c, entry - 0x1D8, 0x484620u, 0x60B43Eu);  // EffectReference_AdoptWithoutRetain
at60B43E:
    ecx = entry - 0x124;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x1D4, 0x4704B0u, 0x60B455u);  // HitRecord_Destroy
    goto at60B47E;
at60B457:
    edi = memory<u32>(esi + 0x64);
    ebp = esi + 0x64;
    edx = edi;
    { const u32 old = edx, result = u32(0 - old); edx = result; carry = old != 0; }
    edx = carry ? 0xFFFFFFFFu : 0;
    if ((edx & 0xE186ECu) == 0) goto at60B47E;
    ecx = edi;
    enter(c, entry - 0x1D4, 0x867B10u, 0x60B472u);  // PointEffect_StopChildren
    word1D8 = ebx;
    ecx = ebp;
    memory<u8>(edi + 9) = u8(1);
    enter(c, entry - 0x1D8, 0x484620u, 0x60B47Eu);  // EffectReference_AdoptWithoutRetain
at60B47E:
    if (memory<u8>(esi + 0x9C) != 0) goto at60B4A8;
    if (memory<u8>(esi + 0xBD) != 0) goto at60B4A8;
    ecx = memory<u32>(0xE188A8u);
    word1D8 = 0xA0u;
    enter(c, entry - 0x1D8, 0x4C5090u, 0x60B4A0u);  // InputManager_IsActionHeld
    if (u8(eax) == 0) goto at60B4A8;
    setLow(ebx, 1);
    goto at60B4AA;
at60B4A8:
    setLow(ebx, 0);
at60B4AA:
    if (memory<u8>(esi + 0x9C) == 0) goto at60B4CB;
    ecx = memory<u32>(0xE188A8u);
    word1D8 = 0xA0u;
    enter(c, entry - 0x1D8, 0x4C5090u, 0x60B4C3u);  // InputManager_IsActionHeld
    if (u8(eax) != 0) goto at60B4CB;
    setLow(eax, 1);
    goto at60B4CD;
at60B4CB:
    setLow(eax, 0);
at60B4CD:
    { const u8 result = u8(u8(ebx)); zero = result == 0; }
    fpu.push(0.0);
    if (zero) goto at60B601;
    x0 = {};
    memory<u8>(esi + 0x9C) = u8(1);
    memory<u32>(esi + 0xA0) = x0.u[0];
    memory<u32>(esi + 0xA4) = x0.u[0];
at60B4F1:
     fpu.drop();
at60B4F3:
    if (memory<u8>(esi + 0x9C) == 0) goto at60BA10;
    eax = memory<u32>(esi + 0xB8);
    ecx = memory<u32>(eax + 0x9D4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x114);
    enter(c, entry - 0x1D4, eax, 0x60B516u);
    ecx = eax;
    enter(c, entry - 0x1D4, 0x71EB60u, 0x60B51Du);  // EntityCommand_ActiveTargetDescriptor
    ecx = eax;
    enter(c, entry - 0x1D4, 0x521EA0u, 0x60B524u);  // CommandTarget_ResolveObject
    { const u32 left = memory<u32>(esi + 0x94), right = 0, result = u32(left - right); zero = result == 0; }
    edi = eax;
    if (zero) goto at60B7D7;
    if (memory<u8>(esi + 0xBD) != 0) goto at60B651;
    if (edi == 0) goto at60B651;
    eax = memory<u32>(esi + 0xB8);
    if (edi == eax) goto at60B651;
    if (edi == memory<u32>(eax + 0x9D4)) goto at60B651;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x5C);
    word1D8 = 5;
    ecx = edi;
    enter(c, entry - 0x1D8, eax, 0x60B56Du);
    if (u8(eax) != 0) goto at60B584;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x5C);
    word1D8 = 0x18u;
    ecx = edi;
    enter(c, entry - 0x1D8, eax, 0x60B57Cu);
    if (u8(eax) == 0) goto at60B651;
at60B584:
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x5C);
    word1D8 = 0x18u;
    ecx = edi;
    enter(c, entry - 0x1D8, eax, 0x60B58Fu);
    if (u8(eax) == 0) goto at60B599;
    edi = memory<u32>(edi + 0x3D0);
at60B599:
    ecx = memory<u32>(esi + 0xB8);
    enter(c, entry - 0x1D4, 0x427EB0u, 0x60B5A4u);  // EntityPose_GetWorldPositionRefreshed
    word1D8 = eax;
    ecx = entry - 0x194;
    word1DC = ecx;
    ecx = edi;
    enter(c, entry - 0x1DC, 0x427EB0u, 0x60B5B1u);  // EntityPose_GetWorldPositionRefreshed
    ecx = eax;
    enter(c, entry - 0x1DC, 0x427C90u, 0x60B5B8u);  // Vector3f_SubtractTo
    ecx = entry - 0x194;
    enter(c, entry - 0x1D4, 0x42B260u, 0x60B5C1u);  // Geometry_NormalizeVectorWithFloor
    ecx = memory<u32>(esi + 0xB8);
    word1D8 = 0;
    enter(c, entry - 0x1D8, 0x414E10u, 0x60B5CEu);  // EntityPose_GetDerivedAffineInverse
    word1DC = eax;
    edx = entry - 0x194;
    ecx = entry - 0x1B4;
    enter(c, entry - 0x1DC, 0x42D0D0u, 0x60B5DCu);  // Vector3f_TransformDirectionOptionalNormalize
    edx = entry - 0x1C0;
    word1D8 = edx;
    edx = entry - 0x1C4;
    ecx = entry - 0x1B4;
    enter(c, entry - 0x1D8, 0x521370u, 0x60B5EEu);  // Direction_ToPitchYaw
    { const u32 bits = memory<u32>(0xD7A208u); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= part<float>(word1C4, 0);
    goto at60B7B6;
at60B601:
    if (u8(eax) == 0) goto at60B4F1;
    ecx = memory<u32>(esi + 0x98);
    if (ecx == 0) goto at60B626;
    word1D8 = 0;
    part<float>(word1DC, 0) = float(fpu[0]);
    part<float>(word1E0, 0) = float(fpu.pop());
    enter(c, entry - 0x1E0, 0x42AA00u, 0x60B624u);  // Camera_SetAngles
    goto at60B628;
at60B626:
     fpu.drop();
at60B628:
    eax = memory<u32>(esi + 0x94);
    if (eax == 0) goto at60B645;
    x0 = {};
    memory<u32>(eax + 0x3E8) = x0.u[0];
    memory<u32>(eax + 0x3E4) = x0.u[0];
at60B645:
    memory<u8>(esi + 0x9C) = u8(0);
    goto at60B4F3;
at60B651:
    if (memory<u32>(esi + 0x94) == 0) goto at60B7D7;
    if (memory<u8>(esi + 0xBD) != 0) goto at60B7D7;
    ecx = memory<u32>(0xE188A8u);
    word1D8 = 0xB0u;
    edi = esi + 0xA0;
    enter(c, entry - 0x1D8, 0x4C5070u, 0x60B681u);  // InputManager_GetActionHoldTime
    fpu[0] = fpu.add(fpu[0], memory<float>(edi));
    ebp = esi + 0xA4;
    word1D8 = 0xB1u;
    memory<float>(edi) = float(fpu.pop());
    ecx = memory<u32>(0xE188A8u);
    fpu.push(memory<float>(ebp));
    memory<double>(entry - 0x1B4) = fpu.pop();
    enter(c, entry - 0x1D8, 0x4C5070u, 0x60B6A2u);  // InputManager_GetActionHoldTime
    { const u32 bits = memory<u32>(0xD7A264u); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.sub(memory<double>(entry - 0x1B4), fpu[0]);
    eax = entry - 0x1C4;
    word1C4 = x0.u[0];
    { const u32 bits = memory<u32>(0xCE684Cu); x0 = {}; x0.u[0] = bits; }
    memory<float>(ebp) = float(fpu.pop());
    word1D8 = eax;
    edx = entry - 0x1C0;
    ecx = edi;
    word1C0 = x0.u[0];
    enter(c, entry - 0x1D8, 0x415690u, 0x60B6D5u);  // Math_ClampInPlace
    { const u32 bits = memory<u32>(0xCE3C64u); x0 = {}; x0.u[0] = bits; }
    ecx = entry - 0x1C4;
    word1C4 = x0.u[0];
    { const u32 bits = memory<u32>(0xCE3CCCu); x0 = {}; x0.u[0] = bits; }
    word1D8 = ecx;
    edx = entry - 0x1C0;
    ecx = ebp;
    word1C0 = x0.u[0];
    enter(c, entry - 0x1D8, 0x415690u, 0x60B701u);  // Math_ClampInPlace
    ecx = memory<u32>(0xE188A8u);
    word1D8 = 0xA1u;
    enter(c, entry - 0x1D8, 0x4C5070u, 0x60B711u);  // InputManager_GetActionHoldTime
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xCE3D28u));
    ecx = memory<u32>(0xE188A8u);
    word1D8 = 0xA2u;
    fpu[0] = fpu.add(fpu[0], memory<float>(edi));
    part<float>(word1C0, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp));
    memory<double>(entry - 0x1B4) = fpu.pop();
    enter(c, entry - 0x1D8, 0x4C5070u, 0x60B734u);  // InputManager_GetActionHoldTime
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xCE3830u));
    ecx = memory<u32>(esi + 0xB8);
    word1D8 = 1;
    fpu[0] = fpu.sub(memory<double>(entry - 0x1B4), fpu[0]);
    part<float>(word1A8, 0) = float(fpu.pop());
    enter(c, entry - 0x1D8, 0x923810u, 0x60B74Fu);  // EntityAncestor
    if (eax == 0) goto at60B76D;
    x0 = {};
    edx = entry - 0x1C4;
    ecx = entry - 0x1A8;
    word1C4 = x0.u[0];
    enter(c, entry - 0x1D4, 0x415550u, 0x60B769u);  // Math_MaxFloatByRef
    part<float>(word1A8, 0) = float(fpu.pop());
at60B76D:
    ecx = memory<u32>(esi + 0xB8);
    enter(c, entry - 0x1D4, 0x427EB0u, 0x60B778u);  // EntityPose_GetWorldPositionRefreshed
    fpu.push(memory<float>(eax + 4));
    part<float>(word1C4, 0) = float(fpu.pop());
    fpu.push(part<float>(word1C4, 0));
    fpu.push(memory<double>(0xCE3938u));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (carry || zero) goto at60B7AC;
    fpu[1] = fpu.div(fpu[1], fpu[0]); fpu.drop();
    edx = entry - 0x1C4;
    ecx = entry - 0x1A8;
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xCF48A0u));
    part<float>(word1C4, 0) = float(fpu.pop());
    enter(c, entry - 0x1D4, 0x415550u, 0x60B7A6u);  // Math_MaxFloatByRef
    part<float>(word1A8, 0) = float(fpu.pop());
    goto at60B7B0;
at60B7AC:
    fpu[1] = fpu[0]; fpu.drop();
     fpu.drop();
at60B7B0:
    { const u32 bits = word1A8; x0 = {}; x0.u[0] = bits; }
at60B7B6:
    eax = memory<u32>(esi + 0x94);
    memory<u32>(eax + 0x3E8) = x0.u[0];
    { const u32 bits = word1C0; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x3E4) = x0.u[0];
    goto at60BA10;
at60B7D7:
    if (memory<u32>(esi + 0x98) == 0) goto at60BA10;
    ecx = memory<u32>(esi + 0xB8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x1C0);
    enter(c, entry - 0x1D4, eax, 0x60B7F4u);
    if (eax == 0) goto at60BA10;
    enter(c, entry - 0x1D4, 0x42E740u, 0x60B801u);  // GameTuning_GetSingleton
    { const u32 bits = memory<u32>(eax + 0xA0); x0 = {}; x0.u[0] = bits; }
    word1A8 = x0.u[0];
    enter(c, entry - 0x1D4, 0x42E740u, 0x60B814u);  // GameTuning_GetSingleton
    { const u32 bits = memory<u32>(eax + 0xA8); x0 = {}; x0.u[0] = bits; }
    word1C0 = x0.u[0];
    enter(c, entry - 0x1D4, 0x42E740u, 0x60B827u);  // GameTuning_GetSingleton
    { const u32 result = u32(edi); zero = result == 0; }
    { const u32 bits = memory<u32>(eax + 0xA4); x0 = {}; x0.u[0] = bits; }
    word1C4 = x0.u[0];
    if (zero) goto at60B8B3;
    ecx = memory<u32>(esi + 0xB8);
    if (edi == ecx) goto at60B8B3;
    if (edi == memory<u32>(ecx + 0x9D4)) goto at60B8B3;
    enter(c, entry - 0x1D4, 0x427EB0u, 0x60B850u);  // EntityPose_GetWorldPositionRefreshed
    word1D8 = eax;
    ecx = entry - 0x194;
    word1DC = ecx;
    ecx = edi;
    enter(c, entry - 0x1DC, 0x427EB0u, 0x60B85Du);  // EntityPose_GetWorldPositionRefreshed
    ecx = eax;
    enter(c, entry - 0x1DC, 0x427C90u, 0x60B864u);  // Vector3f_SubtractTo
    ecx = entry - 0x194;
    enter(c, entry - 0x1D4, 0x42B260u, 0x60B86Du);  // Geometry_NormalizeVectorWithFloor
    ecx = memory<u32>(esi + 0xB8);
    word1D8 = 0;
    enter(c, entry - 0x1D8, 0x414E10u, 0x60B87Au);  // EntityPose_GetDerivedAffineInverse
    word1DC = eax;
    edx = entry - 0x194;
    ecx = entry - 0x1B4;
    enter(c, entry - 0x1DC, 0x42D0D0u, 0x60B888u);  // Vector3f_TransformDirectionOptionalNormalize
    edx = entry - 0x1B8;
    word1D8 = edx;
    edx = entry - 0x1BC;
    ecx = entry - 0x1B4;
    enter(c, entry - 0x1D8, 0x521370u, 0x60B89Au);  // Direction_ToPitchYaw
    { const u32 bits = memory<u32>(0xD7A208u); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= part<float>(word1BC, 0);
    word1BC = x0.u[0];
    goto at60B9A5;
at60B8B3:
    ecx = memory<u32>(0xE188A8u);
    word1D8 = 0xB1u;
    enter(c, entry - 0x1D8, 0x4C5070u, 0x60B8C3u);  // InputManager_GetActionHoldTime
    part<float>(word1BC, 0) = float(fpu.pop());
    ecx = memory<u32>(0xE188A8u);
    word1D8 = 0xB0u;
    enter(c, entry - 0x1D8, 0x4C5070u, 0x60B8D7u);  // InputManager_GetActionHoldTime
    part<float>(word1B8, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0xA0));
    { const u32 bits = memory<u32>(0xD7A208u); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.add(fpu[0], part<float>(word1B8, 0));
    x0.f[0] -= part<float>(word1A8, 0);
    edi = esi + 0xA0;
    ebp = esi + 0xA4;
    memory<float>(edi) = float(fpu.pop());
    eax = entry - 0x1A8;
    fpu.push(memory<float>(ebp));
    word1D8 = eax;
    fpu[0] = fpu.sub(fpu[0], part<float>(word1BC, 0));
    edx = entry - 0x1B8;
    ecx = edi;
    word1B8 = x0.u[0];
    memory<float>(ebp) = float(fpu.pop());
    enter(c, entry - 0x1D8, 0x415690u, 0x60B921u);  // Math_ClampInPlace
    { const u32 bits = memory<u32>(0xD7A208u); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= part<float>(word1C4, 0);
    ecx = entry - 0x1C0;
    word1D8 = ecx;
    edx = entry - 0x1B8;
    ecx = ebp;
    word1B4 = x0.u[0];
    word1B8 = x0.u[0];
    enter(c, entry - 0x1D8, 0x415690u, 0x60B94Bu);  // Math_ClampInPlace
    ecx = memory<u32>(0xE188A8u);
    word1D8 = 0xA1u;
    enter(c, entry - 0x1D8, 0x4C5070u, 0x60B95Bu);  // InputManager_GetActionHoldTime
    part<float>(word1B8, 0) = float(fpu.pop());
    ecx = memory<u32>(0xE188A8u);
    word1D8 = 0xA2u;
    enter(c, entry - 0x1D8, 0x4C5070u, 0x60B96Fu);  // InputManager_GetActionHoldTime
    part<float>(word1BC, 0) = float(fpu.pop());
    fpu.push(part<float>(word1B8, 0));
    { const u32 bits = word1B4; x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.mul(fpu[0], part<float>(word1A8, 0));
    edx = entry - 0x1B4;
    ecx = entry - 0x1C0;
    word1B4 = x0.u[0];
    fpu[0] = fpu.add(fpu[0], memory<float>(edi));
    part<float>(word1B8, 0) = float(fpu.pop());
    enter(c, entry - 0x1D4, 0x415510u, 0x60B99Au);  // Math_MinFloatByRef
    fpu[0] = fpu.mul(fpu[0], part<float>(word1BC, 0));
    fpu[0] = fpu.add(fpu[0], memory<float>(ebp));
    part<float>(word1BC, 0) = float(fpu.pop());
at60B9A5:
    { const u32 bits = memory<u32>(0xD7A208u); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= part<float>(word1A8, 0);
    edx = entry - 0x1A8;
    word1D8 = edx;
    edx = entry - 0x1B4;
    ecx = entry - 0x1B8;
    word1B4 = x0.u[0];
    enter(c, entry - 0x1D8, 0x415690u, 0x60B9CBu);  // Math_ClampInPlace
    { const u32 bits = memory<u32>(0xD7A208u); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= part<float>(word1C4, 0);
    eax = entry - 0x1C0;
    word1D8 = eax;
    edx = entry - 0x1B4;
    ecx = entry - 0x1BC;
    word1B4 = x0.u[0];
    enter(c, entry - 0x1D8, 0x415690u, 0x60B9F1u);  // Math_ClampInPlace
    fpu.push(part<float>(word1BC, 0));
    ecx = memory<u32>(esi + 0x98);
    word1D8 = 0;
    part<float>(word1DC, 0) = float(fpu.pop());
    fpu.push(part<float>(word1B8, 0));
    part<float>(word1E0, 0) = float(fpu.pop());
    enter(c, entry - 0x1E0, 0x42AA00u, 0x60BA10u);  // Camera_SetAngles
at60BA10:
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    eax = 0;
    word17C = eax;
    word188 = eax;
    word184 = eax;
    word180 = eax;
    word178 = eax;
    word174 = eax;
    word17C = x0.u[0];
    enter(c, entry - 0x1D4, 0x4BEC00u, 0x60BA3Du);  // InputManager_GetSingleton
    ecx = memory<u32>(eax + 4);
    { const u32 bits = memory<u32>(ecx + 0x20C4); x0 = {}; x0.u[0] = bits; }
    word1C4 = x0.u[0];
    enter(c, entry - 0x1D4, 0x4BEC00u, 0x60BA53u);  // InputManager_GetSingleton
    edx = memory<u32>(eax + 4);
    { const u32 bits = memory<u32>(edx + 0x20F4); x0 = {}; x0.u[0] = bits; }
    word1C0 = x0.u[0];
    enter(c, entry - 0x1D4, 0x4BEC00u, 0x60BA69u);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    { const u32 bits = memory<u32>(eax + 0x1F14); x0 = {}; x0.u[0] = bits; }
    word1B4 = x0.u[0];
    enter(c, entry - 0x1D4, 0x4BEC00u, 0x60BA7Fu);  // InputManager_GetSingleton
    { const u8 left = memory<u8>(esi + 0x9C), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = memory<u32>(eax + 4);
    { const u32 bits = memory<u32>(ecx + 0x1F44); x0 = {}; x0.u[0] = bits; }
    word1B8 = x0.u[0];
    if (zero) goto at60BACE;
    ecx = memory<u32>(0xE188D8u);
    if (ecx == 0) goto at60BACE;
    enter(c, entry - 0x1D4, 0x927880u, 0x60BAA8u);  // ControlledTarget
    if (eax == 0) goto at60BACE;
    ecx = memory<u32>(0xE188D8u);
    enter(c, entry - 0x1D4, 0x927880u, 0x60BAB7u);  // ControlledTarget
    if (eax != memory<u32>(0xE188D8u)) goto at60BACE;
    x0 = {};
    word1C0 = x0.u[0];
    word1C4 = x0.u[0];
at60BACE:
    fpu.push(part<float>(arg1, 0));
    ecx = memory<u32>(esi + 0xE8);
    part<float>(word1D8, 0) = float(fpu.pop());
    fpu.push(part<float>(word1B4, 0));
    part<float>(word1DC, 0) = float(fpu.pop());
    fpu.push(part<float>(word1C4, 0));
    part<float>(word1E0, 0) = float(fpu.pop());
    enter(c, entry - 0x1E0, 0x6062B0u, 0x60BAF6u);  // AxisFilter_Step
    ecx = memory<u32>(esi + 0xEC);
    part<float>(word1B4, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    part<float>(word1D8, 0) = float(fpu.pop());
    fpu.push(part<float>(word1B8, 0));
    part<float>(word1DC, 0) = float(fpu.pop());
    fpu.push(part<float>(word1C0, 0));
    part<float>(word1E0, 0) = float(fpu.pop());
    enter(c, entry - 0x1E0, 0x6062B0u, 0x60BB22u);  // AxisFilter_Step
    ecx = memory<u32>(esi + 0xB8);
    part<float>(word1B8, 0) = float(fpu.pop());
    word1D8 = 0;
    enter(c, entry - 0x1D8, 0x7B9140u, 0x60BB33u);  // Unit_CanDropOrdnance
    ecx = esi;
    enter(c, entry - 0x1D4, 0x604F30u, 0x60BB3Au);  // PlaneHudScreen_GetCockpitViewFlag
    if (eax != 0) goto at60BB48;
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    goto at60BB55;
at60BB48:
    enter(c, entry - 0x1D4, 0x42E740u, 0x60BB4Du);  // GameTuning_GetSingleton
    { const u32 bits = memory<u32>(eax + 0x680); x0 = {}; x0.u[0] = bits; }
at60BB55:
    ecx = esi;
    word1C4 = x0.u[0];
    enter(c, entry - 0x1D4, 0x604F30u, 0x60BB62u);  // PlaneHudScreen_GetCockpitViewFlag
    if (eax != 0) goto at60BB70;
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    goto at60BB7D;
at60BB70:
    enter(c, entry - 0x1D4, 0x42E740u, 0x60BB75u);  // GameTuning_GetSingleton
    { const u32 bits = memory<u32>(eax + 0x67C); x0 = {}; x0.u[0] = bits; }
at60BB7D:
    fpu.push(part<float>(word1C4, 0));
    word1C0 = x0.u[0];
    fpu[0] = fpu.mul(fpu[0], part<float>(word1B4, 0));
    part<float>(word180, 0) = float(fpu.pop());
    fpu.push(part<float>(word1C0, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(word1B8, 0));
    part<float>(word184, 0) = float(fpu.pop());
    enter(c, entry - 0x1D4, 0x4F7740u, 0x60BBA0u);  // PriorityLists_GetTopPopulatedLevel
    if (s32(eax) <= 1) goto at60BBAE;
    memory<u8>(0xE19694u) = u8(1);
    goto at60BBDC;
at60BBAE:
    if (memory<u8>(0xE19694u) == 0) goto at60BBDC;
    ecx = memory<u32>(0xE188A8u);
    word1D8 = 0xA3u;
    enter(c, entry - 0x1D8, 0x4C5070u, 0x60BBC7u);  // InputManager_GetActionHoldTime
    fpu.push(0.0);
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; } fpu.drop();
     fpu.drop();
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    if (even((high(eax) & 0x44u))) goto at60BBDC;
    memory<u8>(0xE19694u) = u8(0);
at60BBDC:
    enter(c, entry - 0x1D4, 0x4BEC00u, 0x60BBE1u);  // InputManager_GetSingleton
    ecx = memory<u32>(eax + 4);
    ecx += 0x1E90u;
    enter(c, entry - 0x1D4, 0xA92050u, 0x60BBEFu);  // InputAction_AnyBindingForcesUnitScale
    setLow(ebx, u8(eax));
    part<u8>(word19C, 3) = u8(u8(ebx));
    enter(c, entry - 0x1D4, 0x4BEC00u, 0x60BBFAu);  // InputManager_GetSingleton
    ecx = memory<u32>(eax + 4);
    ecx += 0x1E90u;
    enter(c, entry - 0x1D4, 0xA92090u, 0x60BC08u);  // InputAction_HasDeviceQuery1C
    if (u8(eax) != 0) goto at60BC48;
    if (u8(ebx) != 0) goto at60BC48;
    part<u8>(word1A4, 3) = u8(u8(eax));
at60BC14:
    ecx = memory<u32>(0xE188A8u);
    word1D8 = 0xA3u;
    enter(c, entry - 0x1D8, 0x606250u, 0x60BC24u);  // InputManager_IsActionEnabled
    part<u8>(word1C4, 0) = u8(u8(eax));
at60BC28:
    setLow(eax, memory<u8>(0xE19694u));
    setLow(ebx, (u8(eax) != 0) ? 1 : 0);
    setLow(ebx, u8(ebx) - 1);
    ebx &= word1C4;
    if (u8(eax) == 0) goto at60BC58;
    x0 = {};
    word1A8 = x0.u[0];
    goto at60BC6C;
at60BC48:
    { const u8 result = u8(u8(ebx)); zero = result == 0; }
    part<u8>(word1A4, 3) = u8(1);
    if (zero) goto at60BC14;
    part<u8>(word1C4, 0) = u8(1);
    goto at60BC28;
at60BC58:
    ecx = memory<u32>(0xE188A8u);
    word1D8 = 0xA3u;
    enter(c, entry - 0x1D8, 0x4C5070u, 0x60BC68u);  // InputManager_GetActionHoldTime
    part<float>(word1A8, 0) = float(fpu.pop());
at60BC6C:
    if (memory<u8>(esi + 0x10C) == 0) goto at60BCCC;
    if (part<u8>(word19C, 3) == 0) goto at60BCCC;
    fpu.push(memory<float>(esi + 0x108));
    fpu.push(part<float>(word1A8, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; } fpu.drop();
     fpu.drop();
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    if (even((high(eax) & 0x44u))) goto at60BC94;
    setLow(ebx, 0);
    goto at60BCCC;
at60BC94:
    ecx = memory<u32>(esi + 0xB8);
    word1D8 = 0;
    memory<u8>(esi + 0x10C) = u8(0);
    enter(c, entry - 0x1D8, 0x927F30u, 0x60BCA8u);  // UnitInstance_IsLocalPlayerRole
    if (u8(eax) == 0) goto at60BCCC;
    ecx = memory<u32>(esi + 0xB8);
    word1D8 = 1;
    enter(c, entry - 0x1D8, 0x927F30u, 0x60BCB9u);  // UnitInstance_IsLocalPlayerRole
    if (u8(eax) != 0) goto at60BCCC;
    ecx = memory<u32>(esi + 0xB8);
    word1D8 = 1;
    word1DC = 2;
    enter(c, entry - 0x1DC, 0x77C470u, 0x60BCCCu);  // UnitInstance_SendRoleTransfer
at60BCCC:
    edx = memory<u32>(esi + 0xB8);
    fpu.push(memory<float>(edx + 0x9F0));
    eax = memory<u32>(0xE188A8u);
    { const u8 left = memory<u8>(eax + 0x634), right = 0, result = u8(left - right); zero = result == 0; }
    part<float>(word1B4, 0) = float(fpu.pop());
    fpu.push(part<float>(word1B4, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    part<float>(word1BC, 0) = float(fpu.pop());
    if (!zero) goto at60BD04;
    { const u32 bits = memory<u32>(0xD7A208u); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= part<float>(word1A8, 0);
    goto at60BD07;
at60BD04:
    x0 = {};
at60BD07:
    { const u8 left = memory<u8>(esi + 0x9C), right = 0, result = u8(left - right); zero = result == 0; }
    word1B8 = x0.u[0];
    if (zero) goto at60BD7C;
    ecx = memory<u32>(0xE188D8u);
    if (ecx == 0) goto at60BEF0;
    enter(c, entry - 0x1D4, 0x927880u, 0x60BD29u);  // ControlledTarget
    if (eax == 0) goto at60BEF0;
    ecx = memory<u32>(0xE188D8u);
    enter(c, entry - 0x1D4, 0x927880u, 0x60BD3Cu);  // ControlledTarget
    ecx = memory<u32>(0xE188D8u);
    if (eax == ecx) goto at60BEF0;
    enter(c, entry - 0x1D4, 0x927880u, 0x60BD4Fu);  // ControlledTarget
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x5C);
    word1D8 = 5;
    enter(c, entry - 0x1D8, eax, 0x60BD5Au);
    if (u8(eax) != 0) goto at60BD7C;
    ecx = memory<u32>(0xE188D8u);
    enter(c, entry - 0x1D4, 0x927880u, 0x60BD69u);  // ControlledTarget
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x5C);
    word1D8 = 0x18u;
    enter(c, entry - 0x1D8, eax, 0x60BD74u);
    if (u8(eax) == 0) goto at60BEF0;
at60BD7C:
    ecx = memory<u32>(0xE188A8u);
    word1D8 = 0xA4u;
    enter(c, entry - 0x1D8, 0x4C5070u, 0x60BD8Cu);  // InputManager_GetActionHoldTime
    fpu[0] = fpu.mul(fpu[0], part<float>(word1C0, 0));
    eax = memory<u32>(0xE198C4u);
    ecx = memory<u32>(eax + 0xC0);
    { const u8 left = memory<u8>(ecx + 4), right = 0, result = u8(left - right); zero = result == 0; }
    part<float>(word1B4, 0) = float(fpu.pop());
    if (!zero) goto at60BDB4;
    ecx = memory<u32>(eax + 0xBC);
    enter(c, entry - 0x1D4, 0x6529E0u, 0x60BDB0u);
    if (u8(eax) == 0) goto at60BDD6;
at60BDB4:
    eax = memory<u32>(0xE198B8u);
    if (eax == 0) goto at60BDD6;
    if (memory<u32>(eax + 0x40) == 0) goto at60BDD6;
    ecx = memory<u32>(eax + 0x40);
    word1D8 = 0;
    enter(c, entry - 0x1D8, 0x608C00u, 0x60BDCDu);  // BitFlagSet_TestFlag
    if (u8(eax) == 0) goto at60BDD6;
    x0 = {};
    goto at60BDDC;
at60BDD6:
    { const u32 bits = word1B4; x0 = {}; x0.u[0] = bits; }
at60BDDC:
    setLow(ecx, part<u8>(word1A4, 3));
    if (u8(ecx) != 0) goto at60BE6E;
    { const u32 bits = memory<u32>(0xD7A24Cu); x2 = {}; x2.u[0] = bits; }
    word1B4 = x0.u[0];
    edx = word1B4;
    edx &= 0x7FFFFFFFu;
    word1B4 = edx;
    if (!(x2.f[0] > part<float>(word1B4, 0))) goto at60BE6E;
    { const u32 bits = word1B8; x1 = {}; x1.u[0] = bits; }
    word1B4 = x1.u[0];
    eax = word1B4;
    eax &= 0x7FFFFFFFu;
    word1B4 = eax;
    if (!(x2.f[0] > part<float>(word1B4, 0))) goto at60BE6E;
    word1B4 = x0.u[0];
    edx = word1B4;
    word1B4 = x1.u[0];
    eax = word1B4;
    eax &= 0x7FFFFFFFu;
    edx &= 0x7FFFFFFFu;
    word1B4 = eax;
    fpu.push(part<float>(word1B4, 0));
    word1C4 = edx;
    fpu.push(part<float>(word1C4, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at60BE6B;
    x1 = {};
    word1B8 = x1.u[0];
    goto at60BE6E;
at60BE6B:
    x0 = {};
at60BE6E:
    { const u8 result = u8(u8(ecx)); zero = result == 0; }
    word188 = x0.u[0];
    if (!zero) goto at60BE89;
    fpu.push(part<float>(word1B8, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(arg1, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word1BC, 0));
    goto at60BEEC;
at60BE89:
    if (u8(ebx) == 0) goto at60BEF0;
    if (part<u8>(word19C, 3) == 0) goto at60BEA6;
    fpu.push(part<float>(word1A8, 0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xCEC9E0u));
    fpu[0] = fpu.add(fpu[0], memory<double>(0xD7A280u));
    goto at60BEEC;
at60BEA6:
    { const u32 bits = memory<u32>(0xD7A208u); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= part<float>(word1A8, 0);
    { const double left = x0.f[0], right = memory<float>(0xCE69D0u); carry = !(left >= right); zero = sameOrUnordered(left, right); }
    word1B4 = x0.u[0];
    if (carry || zero) goto at60BF28;
    fpu.push(part<float>(word1B4, 0));
    part<float>(word1D8, 0) = float(fpu.pop());
    fpu.push(1.0);
    part<float>(word1DC, 0) = float(fpu[0]);
    part<float>(word1E0, 0) = float(fpu.pop());
    fpu.push(0.0);
    part<float>(word1E4, 0) = float(fpu.pop());
    fpu.push(memory<float>(0xCE69D0u));
    part<float>(word1E8, 0) = float(fpu.pop());
    enter(c, entry - 0x1E8, 0x419010u, 0x60BEECu);  // Math_InterpolateClamped
at60BEEC:
    part<float>(word1BC, 0) = float(fpu.pop());
at60BEF0:
    { const u32 bits = word1BC; x0 = {}; x0.u[0] = bits; }
    x1 = {};
    if (!(x1.f[0] > x0.f[0])) goto at60BF4B;
    setLow(ecx, part<u8>(word1A4, 3));
at60BF02:
    { const u8 result = u8(u8(ecx)); zero = result == 0; }
    word1BC = x1.u[0];
    if (!zero) goto at60BF2D;
    { const u32 bits = word1A8; x0 = {}; x0.u[0] = bits; }
    word1B4 = x0.u[0];
    ecx = word1B4;
    ecx &= 0x7FFFFFFFu;
    word178 = ecx;
    goto at60BF64;
at60BF28:
    x1 = {};
    goto at60BF02;
at60BF2D:
    if (u8(ebx) == 0) goto at60BF64;
    fpu.push(part<float>(word1A8, 0));
    fpu[0] = fpu.add(fpu[0], fpu[0]);
    part<float>(word1B4, 0) = float(fpu.pop());
    edx = word1B4;
    edx &= 0x7FFFFFFFu;
    word178 = edx;
    goto at60BF64;
at60BF4B:
    word178 = x1.u[0];
    { const u32 bits = memory<u32>(0xD7A24Cu); x1 = {}; x1.u[0] = bits; }
    if (!(x0.f[0] > x1.f[0])) goto at60BF64;
    word1BC = x1.u[0];
at60BF64:
    fpu.push(part<float>(word1BC, 0));
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    part<float>(word1B4, 0) = float(fpu.pop());
    fpu.push(part<float>(word1B4, 0));
    ecx = memory<u32>(0xE188A8u);
    word1D8 = 0xAAu;
    part<float>(word17C, 0) = float(fpu.pop());
    enter(c, entry - 0x1D8, 0x4C5090u, 0x60BF89u);  // InputManager_IsActionHeld
    ecx = memory<u32>(esi + 0xB8);
    word1D8 = 0;
    part<u8>(word174, 0) = u8(u8(eax));
    enter(c, entry - 0x1D8, 0x927F30u, 0x60BF9Au);  // UnitInstance_IsLocalPlayerRole
    if (u8(eax) == 0) goto at60C0A1;
    ecx = memory<u32>(esi + 0xB8);
    word1D8 = 1;
    enter(c, entry - 0x1D8, 0x927F30u, 0x60BFAFu);  // UnitInstance_IsLocalPlayerRole
    if (u8(eax) != 0) goto at60C0A1;
    ecx = memory<u32>(0xE188A8u);
    word1D8 = 0xAEu;
    enter(c, entry - 0x1D8, 0x4C50D0u, 0x60BFC7u);  // InputManager_WasActionPressed
    if (u8(eax) != 0) goto at60C08B;
    ecx = memory<u32>(0xE188A8u);
    word1D8 = 0xAFu;
    enter(c, entry - 0x1D8, 0x4C50D0u, 0x60BFDFu);  // InputManager_WasActionPressed
    if (u8(eax) != 0) goto at60C08B;
    ecx = memory<u32>(0xE188A8u);
    word1D8 = 0xA5u;
    enter(c, entry - 0x1D8, 0x4C50D0u, 0x60BFF7u);  // InputManager_WasActionPressed
    if (u8(eax) != 0) goto at60C08B;
    ecx = memory<u32>(0xE188A8u);
    word1D8 = 0xA6u;
    enter(c, entry - 0x1D8, 0x4C50D0u, 0x60C00Fu);  // InputManager_WasActionPressed
    if (u8(eax) != 0) goto at60C08B;
    ecx = memory<u32>(0xE188A8u);
    word1D8 = 0xA3u;
    enter(c, entry - 0x1D8, 0x4C50D0u, 0x60C023u);  // InputManager_WasActionPressed
    if (u8(eax) != 0) goto at60C08B;
    ecx = memory<u32>(0xE188A8u);
    word1D8 = 0xAAu;
    enter(c, entry - 0x1D8, 0x4C50D0u, 0x60C037u);  // InputManager_WasActionPressed
    if (u8(eax) != 0) goto at60C08B;
    ecx = memory<u32>(0xE188A8u);
    word1D8 = 0xA4u;
    enter(c, entry - 0x1D8, 0x4C50D0u, 0x60C04Bu);  // InputManager_WasActionPressed
    if (u8(eax) != 0) goto at60C08B;
    ecx = memory<u32>(0xE188A8u);
    word1D8 = 0xA9u;
    enter(c, entry - 0x1D8, 0x4C50D0u, 0x60C05Fu);  // InputManager_WasActionPressed
    if (u8(eax) != 0) goto at60C08B;
    ecx = memory<u32>(0xE188A8u);
    word1D8 = 0xA8u;
    enter(c, entry - 0x1D8, 0x4C50D0u, 0x60C073u);  // InputManager_WasActionPressed
    if (u8(eax) != 0) goto at60C08B;
    ecx = memory<u32>(0xE188A8u);
    word1D8 = 0xA7u;
    enter(c, entry - 0x1D8, 0x4C50D0u, 0x60C087u);  // InputManager_WasActionPressed
    if (u8(eax) == 0) goto at60C0A1;
at60C08B:
    ecx = memory<u32>(esi + 0xB8);
    word1D8 = 1;
    word1DC = 2;
    enter(c, entry - 0x1DC, 0x77C470u, 0x60C09Au);  // UnitInstance_SendRoleTransfer
    memory<u8>(esi + 0x10C) = u8(0);
at60C0A1:
    ecx = memory<u32>(esi + 0xB8);
    word1D8 = 1;
    enter(c, entry - 0x1D8, 0x927F30u, 0x60C0AEu);  // UnitInstance_IsLocalPlayerRole
    if (u8(eax) == 0) goto at60C0C0;
    eax = entry - 0x188;
    word1D8 = eax;
    ecx = esi;
    enter(c, entry - 0x1D8, 0x6082D0u, 0x60C0BEu);  // PlaneHudScreen_UpdateBombFire
    goto at60C0CC;
at60C0C0:
    memory<u8>(esi + 0xBC) = u8(0);
    part<u8>(word174, 2) = u8(0);
at60C0CC:
    ecx = memory<u32>(esi + 0xB8);
    word1D8 = 1;
    enter(c, entry - 0x1D8, 0x927F30u, 0x60C0D9u);  // UnitInstance_IsLocalPlayerRole
    if (u8(eax) == 0) goto at60C230;
    { const u32 bits = memory<u32>(0xD7A260u); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0xB8);
    word1C4 = x0.u[0];
    enter(c, entry - 0x1D4, 0x427EB0u, 0x60C0FAu);  // EntityPose_GetWorldPositionRefreshed
    { const u32 bits = memory<u32>(0xCE3850u); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(eax + 4))) goto at60C152;
    enter(c, entry - 0x1D4, 0x42E740u, 0x60C10Du);  // GameTuning_GetSingleton
    ecx = memory<u32>(esi + 0xB8);
    fpu.push(memory<float>(ecx + 0xC64));
    { const u32 bits = memory<u32>(0xD7A208u); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= memory<float>(eax + 0x2B8);
    part<float>(word1D8, 0) = float(fpu.pop());
    fpu.push(0.0);
    part<float>(word1DC, 0) = float(fpu[0]);
    fpu.push(memory<float>(0xD7A260u));
    word1E0 = x0.u[0];
    part<float>(word1E4, 0) = float(fpu.pop());
    part<float>(word1E8, 0) = float(fpu.pop());
    enter(c, entry - 0x1E8, 0x419010u, 0x60C14Eu);  // Math_InterpolateClamped
    part<float>(word1C4, 0) = float(fpu.pop());
at60C152:
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    edx = entry - 0x1B4;
    word1B4 = x0.u[0];
    x0 = {};
    word1D8 = edx;
    edx = entry - 0x1C0;
    ecx = entry - 0x17C;
    word1C0 = x0.u[0];
    enter(c, entry - 0x1D8, 0x415690u, 0x60C17Bu);  // Math_ClampInPlace
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    eax = entry - 0x1B4;
    word1B4 = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A260u); x0 = {}; x0.u[0] = bits; }
    word1D8 = eax;
    edx = entry - 0x1C0;
    ecx = entry - 0x188;
    word1C0 = x0.u[0];
    enter(c, entry - 0x1D8, 0x415690u, 0x60C1A9u);  // Math_ClampInPlace
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    ecx = entry - 0x1B4;
    word1B4 = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A260u); x0 = {}; x0.u[0] = bits; }
    word1D8 = ecx;
    edx = entry - 0x1C0;
    ecx = entry - 0x180;
    word1C0 = x0.u[0];
    enter(c, entry - 0x1D8, 0x415690u, 0x60C1D7u);  // Math_ClampInPlace
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    edx = entry - 0x1B4;
    word1D8 = edx;
    edx = entry - 0x1C4;
    ecx = entry - 0x184;
    word1B4 = x0.u[0];
    enter(c, entry - 0x1D8, 0x415690u, 0x60C1F7u);  // Math_ClampInPlace
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    eax = entry - 0x1B4;
    word1B4 = x0.u[0];
    x0 = {};
    word1D8 = eax;
    edx = entry - 0x1C4;
    ecx = entry - 0x178;
    word1C4 = x0.u[0];
    enter(c, entry - 0x1D8, 0x415690u, 0x60C220u);  // Math_ClampInPlace
    ecx = entry - 0x188;
    word1D8 = ecx;
    ecx = memory<u32>(esi + 0xB8);
    enter(c, entry - 0x1D8, 0x7B8C90u, 0x60C230u);  // Plane_SetPilotCommandBlock
at60C230:
    { const u32 bits = memory<u32>(esi + 0xCC); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = memory<float>(0xD7A218u); carry = !(left >= right); zero = sameOrUnordered(left, right); }
    word1B4 = x0.u[0];
    if (carry || zero) goto at60C33E;
    fpu.push(part<float>(word1B4, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(arg1, 0));
    part<float>(word1B4, 0) = float(fpu.pop());
    fpu.push(part<float>(word1B4, 0));
    memory<float>(esi + 0xCC) = float(fpu[0]);
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); } fpu.drop();
     fpu.drop();
    if (carry) goto at60C33E;
    if (memory<u32>(esi + 0xE4) == 0) goto at60C33E;
    ecx = memory<u32>(esi + 0xB8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    word1D8 = 0x10u;
    enter(c, entry - 0x1D8, eax, 0x60C28Cu);
    if (u8(eax) == 0) goto at60C2DE;
    ecx = memory<u32>(esi + 0xB8);
    enter(c, entry - 0x1D4, 0x7B9510u, 0x60C29Bu);  // WeaponController_FirstBombClass
    edi = eax;
    if (edi == 0) goto at60C2DE;
    if (memory<u8>(edi + 0x5C) == 0) goto at60C2DE;
    ecx = memory<u32>(esi + 0xB8);
    enter(c, entry - 0x1D4, 0x7BC8C0u, 0x60C2B2u);  // WeaponController_TotalBombRounds
    fpu.push(memory<float>(0xCE3E18u));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at60C2DE;
    word1D8 = edi;
    ecx = esi + 0xD0;
    enter(c, entry - 0x1D8, 0x42ECA0u, 0x60C2CCu);  // ObserverRef_Set_0042ECA0
    { const u32 bits = memory<u32>(0xD7A238u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0xCC) = x0.u[0];
    goto at60C33E;
at60C2DE:
    ecx = memory<u32>(esi + 0xE4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x108);
    enter(c, entry - 0x1D4, eax, 0x60C2EEu);
    if (eax == 0) goto at60C32D;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x38);
    enter(c, entry - 0x1D4, eax, 0x60C2FBu);
    if (u8(eax) == 0) goto at60C32D;
    ecx = memory<u32>(0xE198C4u);
    edx = memory<u32>(ecx + 0xBC);
    if (memory<u8>(edx + 5) != 0) goto at60C32D;
    eax = memory<u32>(ecx + 0xC0);
    if (memory<u8>(eax + 5) != 0) goto at60C32D;
    edx = memory<u32>(esi + 0xE4);
    word1D8 = edx;
    word1DC = 0x26u;
    enter(c, entry - 0x1DC, 0x4CC460u, 0x60C32Bu);  // FrontEndManager_PushInterfaceRequest
    goto at60C33E;
at60C32D:
    enter(c, entry - 0x1D4, 0x424C40u, 0x60C332u);  // GameSettings_GetSingleton
    fpu.push(memory<float>(eax + 0x460));
    memory<float>(esi + 0xCC) = float(fpu.pop());
at60C33E:
    ecx = memory<u8>(esi + 0xBD);
    fpu.push(part<float>(arg1, 0));
    eax = word1A0;
    edx = memory<u32>(0xE198C4u);
    word1D8 = eax;
    word1DC = ecx;
    word1E0 = ecx;
    ecx = memory<u32>(edx + 0x68);
    part<float>(word1E0, 0) = float(fpu.pop());
    enter(c, entry - 0x1E0, 0x609BD0u, 0x60C364u);  // HudPlaneScreen_UpdateInstruments
    ecx = memory<u32>(esi + 0xB8);
    if (ecx == 0) goto at60C591;
    eax = memory<u32>(0xE188A8u);
    if (eax == 0) goto at60C591;
    if (memory<u32>(eax + 0x19FC) == 0) goto at60C591;
    { const u32 bits = arg1; x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(0xD7A218u))) goto at60C591;
    eax = memory<u32>(eax + 0x19FC);
    { const u32 bits = memory<u32>(eax + 0x1C4); x0 = {}; x0.u[0] = bits; }
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x204);
    word1C4 = x0.u[0];
    enter(c, entry - 0x1D4, eax, 0x60C3C0u);
    ecx = memory<u32>(esi + 0x5C);
    x0 = {};
    memory<float>(esi + ecx * 4 + 0x1C) = float(fpu.pop());
    edx = memory<u32>(esi + 0x5C);
    eax = memory<u32>(esi + 0xB8);
    edx += 1;
    edx &= 0xFu;
    memory<u32>(esi + 0x5C) = edx;
    { const u8 left = memory<u8>(eax + 0x9F8), right = 0, result = u8(left - right); zero = result == 0; }
    word1BC = x0.u[0];
    if (zero) goto at60C413;
    eax = esi + 0x1C;
    ecx = 0x10u;
at60C3F3:
    fpu.push(memory<float>(eax));
    eax += 4;
    { const u32 left = ecx, right = 1, result = u32(left - right); ecx = result; zero = result == 0; }
    fpu[0] = fpu.add(fpu[0], part<float>(word1BC, 0));
    part<float>(word1BC, 0) = float(fpu.pop());
    if (!zero) goto at60C3F3;
    fpu.push(part<float>(word1BC, 0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xCEF290u));
    part<float>(word1BC, 0) = float(fpu.pop());
at60C413:
    enter(c, entry - 0x1D4, 0x42E740u, 0x60C418u);  // GameTuning_GetSingleton
    edi = eax;
    enter(c, entry - 0x1D4, 0x42E740u, 0x60C41Fu);  // GameTuning_GetSingleton
    edi += 0xBCu;
    word1D8 = edi;
    edx = eax + 0xB8;
    ecx = entry - 0x1BC;
    enter(c, entry - 0x1D8, 0x4155B0u, 0x60C435u);  // Float_ClampByPointer
    part<float>(word1BC, 0) = float(fpu.pop());
    enter(c, entry - 0x1D4, 0x42E740u, 0x60C43Eu);  // GameTuning_GetSingleton
    edi = eax;
    enter(c, entry - 0x1D4, 0x42E740u, 0x60C445u);  // GameTuning_GetSingleton
    ebp = eax;
    enter(c, entry - 0x1D4, 0x42E740u, 0x60C44Cu);  // GameTuning_GetSingleton
    fpu.push(part<float>(word1BC, 0));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0xB8));
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xCE3D28u));
    fpu.push(memory<float>(ebp + 0xBC));
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax + 0xB8));
    fpu[1] = fpu.div(fpu[1], fpu[0]); fpu.drop();
    part<float>(word1A0, 0) = float(fpu.pop());
    fpu.push(part<float>(word1A0, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(word198, 0) = float(fpu.pop());
    enter(c, entry - 0x1D4, 0x42E740u, 0x60C47Du);  // GameTuning_GetSingleton
    ebp = eax;
    enter(c, entry - 0x1D4, 0x42E740u, 0x60C484u);  // GameTuning_GetSingleton
    ebx = eax;
    enter(c, entry - 0x1D4, 0x42E740u, 0x60C48Bu);  // GameTuning_GetSingleton
    word1A0 = eax;
    enter(c, entry - 0x1D4, 0x42E740u, 0x60C494u);  // GameTuning_GetSingleton
    fpu.push(part<float>(arg1, 0));
    ecx = word1A0;
    part<float>(word1D8, 0) = float(fpu.pop());
    edi = esi + 0x84;
    fpu.push(part<float>(word1BC, 0));
    part<float>(word1DC, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0xC4));
    part<float>(word1E0, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0xBC));
    part<float>(word1E4, 0) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0xC0));
    part<float>(word1E8, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0xB8));
    part<float>(word1EC, 0) = float(fpu.pop());
    enter(c, entry - 0x1EC, 0x419010u, 0x60C4E0u);  // Math_InterpolateClamped
    fpu[0] = fpu.mul(fpu[0], part<float>(word1C4, 0));
    word1DC = ecx;
    ecx = edi;
    part<float>(word1A0, 0) = float(fpu.pop());
    fpu.push(part<float>(word1A0, 0));
    part<float>(word1DC, 0) = float(fpu.pop());
    enter(c, entry - 0x1DC, 0x42AC60u, 0x60C4F7u);  // Math_StepTowards
    fpu.push(memory<float>(esi + 0x80));
    word1D8 = ecx;
    part<float>(word1A0, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi));
    fpu.push(part<float>(word1A0, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    fpu.push(part<float>(arg1, 0));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word1A0, 0) = float(fpu.pop());
    fpu.push(part<float>(word1A0, 0));
    memory<float>(esi + 0x80) = float(fpu[0]);
    edx = memory<u32>(0xE188A8u);
    ecx = memory<u32>(edx + 0x19FC);
    part<float>(word1D8, 0) = float(fpu.pop());
    enter(c, entry - 0x1D8, 0xB6FBB0u, 0x60C539u);  // Camera_SetFieldOfView
    edi = memory<u32>(esi + 0x94);
    if (edi == 0) goto at60C591;
    fpu.push(memory<float>(esi + 0x80));
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xD7A280u));
    part<float>(word198, 0) = float(fpu.pop());
    fpu.push(part<float>(word198, 0));
    fpu[0] = std::tan(fpu[0]);  // tan
    part<float>(word198, 0) = float(fpu.pop());
    fpu.push(part<float>(word198, 0));
    part<float>(word1A0, 0) = float(fpu.pop());
    fpu.push(part<float>(word1C4, 0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xD7A280u));
    part<float>(word198, 0) = float(fpu.pop());
    fpu.push(part<float>(word198, 0));
    fpu[0] = std::tan(fpu[0]);  // tan
    part<float>(word198, 0) = float(fpu.pop());
    fpu.push(part<float>(word198, 0));
    fpu[0] = fpu.div(part<float>(word1A0, 0), fpu[0]);
    memory<float>(edi + 0x384) = float(fpu.pop());
at60C591:
    ecx = wordC;
    edi = word1D4;
    esi = word1D0;
    ebp = word1CC;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word1C8;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {0x60ABD0, "auto_effects", "HudPlaneEffectsScreen_Update", enter_60ABD0},
};
const bool installed = install(rows);
}  // namespace
}
