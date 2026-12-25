#include "own/camera_input/lens.h"
// xeffects60abd0f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffects60abd0f_calls.h"
#include "../auto/plain_support.h"
#include "own/weapons/director/state/orders.h"
#include "own/weapons/parts/weapon_line.h"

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
    if (memory<u32>(game::exe::var::ultra::ultra_123012C) >= 0x12Cu) goto at122F967;
    ++memory<u32>(game::exe::var::ultra::ultra_123012C);
    goto at4254B0;
at122F967:
    c.esp = entry + 4; return;
}
// a patch of ours
void patch122F968_60ABD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    if (memory<u8>(game::exe::var::ultra::ultra_1230121) != 0) goto at122FB6A;
    edi = memory<u32>(esi + 0xB8);
    if (esi == memory<u32>(game::exe::var::ultra::ultra_1230104)) goto at122FA0D;
    if (memory<u32>(game::exe::var::ultra::ultra_1230104) == 0) goto at122F9A6;
    ++memory<u32>(game::exe::var::ultra::ultra_1230124);
    if (memory<u32>(game::exe::var::ultra::ultra_1230124) < 0x12Cu) goto at122FB6A;
at122F9A6:
    push(c, memory<u32>(game::exe::var::ultra::ultra_1230104));
    push(c, esi);
    push(c, 0x122FC36u);
    enterPatch(c, esp, patch122F950_60ABD0, 0x122F9B7u);
    esp += 0xCu;
    memory<u32>(game::exe::var::ultra::ultra_1230104) = esi;
    enterPatch(c, esp, patch12527F3_60ABD0, 0x122F9C5u);
    memory<u32>(game::exe::var::ultra::ultra_1230100) = 0;
    memory<u32>(game::exe::var::ultra::ultra_1230108) = 0;
    memory<u32>(game::exe::var::ultra::ultra_1230110) = 0;
    memory<u32>(game::exe::var::ultra::ultra_1230114) = 0;
    memory<u32>(game::exe::var::ultra::ultra_1230118) = 0;
    memory<u32>(game::exe::var::ultra::ultra_123011C) = 0;
    memory<u8>(game::exe::var::ultra::ultra_1230120) = u8(0);
at122FA0D:
    memory<u32>(game::exe::var::ultra::ultra_1230124) = 0;
    if (memory<u32>(game::exe::var::ultra::ultra_123010C) == 0) goto at122FA40;
    if (edi == 0) goto at122FA3A;
    if (edi != memory<u32>(game::exe::var::ultra::ultra_1230108)) goto at122FA3A;
    if (memory<u8>(game::exe::var::ultra::ultra_1252C64) == 0) goto at122FA3A;
    c.esp = esp + 4; return;
at122FA3A:
    enterPatch(c, esp, patch122FB6B_60ABD0, 0x122FA3Fu);
    c.esp = esp + 4; return;
at122FA40:
    if (edi == 0) goto at122FB6A;
    if (memory<u8>(game::exe::var::ultra::ultra_1252C64) == 0) goto at122FB6A;
    if (memory<u32>(game::exe::var::ultra::ultra_1230100) != 0) goto at122FA97;
    if (memory<u8>(game::exe::var::ultra::ultra_1230120) != 0) goto at122FB6A;
    memory<u8>(game::exe::var::ultra::ultra_1230120) = u8(1);
    enterPatch(c, esp, patch122FBC0_60ABD0, 0x122FA77u);
    push(c, memory<u32>(game::exe::var::ultra::ultra_1230100));
    push(c, 0x122FC50u);
    enterPatch(c, esp, patch122F950_60ABD0, 0x122FA87u);
    esp += 8;
    if (memory<u32>(game::exe::var::ultra::ultra_1230100) == 0) goto at122FB6A;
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
    if (memory<u32>(game::exe::var::ultra::ultra_1230128) < 0x7D0u) goto at122FAEC;
    memory<u8>(game::exe::var::ultra::ultra_1230121) = u8(1);
    push(c, 0x122FCD3u);
    enterPatch(c, esp, patch122F950_60ABD0, 0x122FAE8u);
    esp += 4;
    c.esp = esp + 4; return;
at122FAEC:
    memory<u32>(game::exe::var::ultra::ultra_123010C) = ecx;
    memory<u32>(game::exe::var::ultra::ultra_1230108) = edi;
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
    eax = memory<u32>(game::exe::var::ultra::ultra_1230100);
    push(c, eax);
    ecx = eax + 4;
    push(c, ecx);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedIncrement), 0x122FB30u);
    edx = memory<u32>(edi + 0x4A4);
    ecx = ebp * 4 + 0x1230110;
    enter(c, esp, game::exe::fn::effect::startOnNode, 0x122FB42u);  // PointEffect_CreateWithParentMatrix
    ++memory<u32>(game::exe::var::ultra::ultra_1230128);
    ++ebp;
    if (ebp < memory<u32>(0x123010Cu)) goto at122FB0B;
    push(c, memory<u32>(game::exe::var::ultra::ultra_1230114));
    push(c, memory<u32>(game::exe::var::ultra::ultra_1230110));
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
    word4 = memory<u32>(game::exe::var::ultra::ultra_123010C);
    word8 = game::exe::var::ultra::ultra_122FCC0;
    enterPatch(c, entry - 8, patch122F950_60ABD0, 0x122FB7Bu);
    ebp = 0;
at122FB80:
    edi = memory<u32>(ebp * 4 + game::exe::var::ultra::ultra_1230110);
    if (edi == 0) goto at122FBAF;
    ecx = edi;
    enter(c, entry, game::exe::fn::pointEffect::stopAllParts, 0x122FB92u);  // PointEffect_StopChildren
    memory<u8>(edi + 9) = u8(1);
    word4 = 0;
    ecx = ebp * 4 + 0x1230110;
    enter(c, entry - 4, game::exe::fn::other::BSP_EffectReference_AdoptWithoutRetain, 0x122FBA4u);  // EffectReference_AdoptWithoutRetain
    memory<u32>(ebp * 4 + game::exe::var::ultra::ultra_1230110) = 0;
at122FBAF:
    ++ebp;
    if (ebp < 4) goto at122FB80;
    memory<u32>(game::exe::var::ultra::ultra_123010C) = 0;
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
    enter(c, entry - 0x10, game::exe::fn::other::BSP_NativeString_Resize, 0x122FBDFu);  // NativeString_Resize
    eax = word4;
    if (eax == 0) goto at122FC22;
    ecx = word8;
    ++ecx;
    wordC = ecx;
    word10 = game::exe::var::ultra::ultra_122FC26;
    word14 = eax;
    enter(c, entry - 0x14, game::exe::fn::other::memcpy, 0x122FBF7u);  // _memcpy
    wordC = 1;
    edx = entry - 8;
    ecx = game::exe::var::ultra::ultra_1230100;
    enterPatch(c, entry - 0xC, patch12526EC_60ABD0, 0x122FC0Au);
    eax = word4;
    ecx = word8;
    wordC = 1;
    ++ecx;
    word10 = ecx;
    word14 = eax;
    enter(c, entry - 0x14, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, 0x122FC1Bu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x14, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, 0x122FC22u);  // SizedStoragePool_ReturnBlock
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
    eax = memory<u32>(game::exe::var::data::data_F87440);
    if (eax == 0) goto at1251060;
    edx = memory<u32>(game::exe::var::ultra::ultra_12550A0);
    if (edx != 0) goto at125103D;
    edx = memory<u32>(eax + 0x210);
    memory<u32>(game::exe::var::ultra::ultra_12550A0) = edx;
at125103D:
    ecx = memory<u32>(edi + 0x538);
    if (ecx < 0x10000u) goto at125105A;
    if (memory<u8>(ecx + 0x144) == 0) goto at125105A;
    edx = memory<u32>(game::exe::var::ultra::ultra_12516C1);
at125105A:
    memory<u32>(eax + 0x210) = edx;
at1251060:
    if (edi == memory<u32>(game::exe::var::ultra::ultra_1255000)) goto at125109F;
    memory<u32>(game::exe::var::ultra::ultra_1255000) = edi;
    eax = memory<u32>(edi);
    memory<u32>(game::exe::var::ultra::ultra_1255004) = eax;
    eax = memory<u32>(edi + 0x538);
    memory<u32>(game::exe::var::ultra::ultra_1255008) = eax;
    memory<u32>(game::exe::var::ultra::ultra_125500C) &= 0;
    memory<u32>(game::exe::var::ultra::ultra_125503C) &= 0;
    memory<u32>(game::exe::var::ultra::ultra_12550B4) &= 0;
    memory<u32>(game::exe::var::ultra::ultra_1255018) = 0x3Cu;
at125109F:
    ++memory<u32>(game::exe::var::ultra::ultra_125501C);
    if ((memory<u8>(game::exe::var::ultra::ultra_125501C) & 7) != 0) goto at12510B9;
    enterPatch(c, esp, patch12515A2_60ABD0, 0x12510B3u);
    edi = memory<u32>(game::exe::var::ultra::ultra_1255000);
at12510B9:
    enterPatch(c, esp, patch1251230_60ABD0, 0x12510BEu);
    goto at125119D;
at12510C3:
    if (memory<u32>(game::exe::var::ultra::ultra_1255018) == 0) goto at1251130;
    { const u32 left = memory<u32>(game::exe::var::ultra::ultra_1255018), right = 1, result = u32(left - right); memory<u32>(game::exe::var::ultra::ultra_1255018) = result; zero = result == 0; }
    if (!zero) goto at1251130;
    enterPatch(c, esp, patch125137B_60ABD0, 0x12510D9u);
    if (ebx < 2) goto at125122F;
    ecx = 0;
at12510E4:
    if (s32(memory<u32>(ecx * 4 + game::exe::var::ultra::ultra_1255060)) > 0) goto at12510F8;
    ++ecx;
    if (ecx < ebx) goto at12510E4;
    goto at125122F;
at12510F8:
    eax = memory<u32>(ecx * 4 + game::exe::var::ultra::ultra_12550C0);
    memory<u32>(game::exe::var::ultra::ultra_12550B4) = eax;
    eax = memory<u32>(ecx * 4 + game::exe::var::ultra::ultra_1255040);
    memory<u32>(game::exe::var::ultra::ultra_125500C) = eax;
    memory<u32>(game::exe::var::ultra::ultra_125503C) &= 0;
    memory<u32>(game::exe::var::ultra::ultra_12550A4) = game::exe::var::ultra::ultra_12516DD;
    memory<u32>(game::exe::var::ultra::ultra_12550A8) = game::exe::var::ultra::ultra_125170D;
    goto at12514A1;
at1251130:
    if ((memory<u8>(game::exe::var::ultra::ultra_125501C) & 0xFu) != 0) goto at125122F;
    if (memory<u32>(game::exe::var::ultra::ultra_125500C) == 0) goto at125122F;
    if (memory<u32>(game::exe::var::ultra::ultra_125503C) != 0) goto at125122F;
    enterPatch(c, esp, patch12513B8_60ABD0, 0x125115Cu);
    enterPatch(c, esp, patch125139B_60ABD0, 0x1251161u);
    if (edx == 0xFFFFFFFFu) goto at125122F;
    if (s32(memory<u32>(edx * 4 + game::exe::var::ultra::ultra_1255060)) > 0) goto at125122F;
    memory<u32>(game::exe::var::ultra::ultra_125503C) = 1;
    ecx = edx;
    memory<u32>(game::exe::var::ultra::ultra_12550A4) = game::exe::var::ultra::ultra_12516EF;
    memory<u32>(game::exe::var::ultra::ultra_12550A8) = game::exe::var::ultra::ultra_12516FE;
    goto at12514A1;
at125119D:
    if (memory<u8>(game::exe::var::ultra::ultra_12550B0) != 0) goto at12511CD;
    memory<u8>(game::exe::var::ultra::ultra_12550B0) = u8(1);
    push(c, 0x12516C5u);
    enter(c, esp, memory<u32>(game::exe::var::import::kernel32_GetModuleHandleA), 0x12511B8u);
    if (eax == 0) goto at12511CD;
    push(c, 0x12516CCu);
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::import::kernel32_GetProcAddress), 0x12511C8u);
    memory<u32>(game::exe::var::ultra::ultra_1255014) = eax;
at12511CD:
    if (memory<u32>(game::exe::var::ultra::ultra_1255014) == 0) goto at12510C3;
    enter(c, esp, memory<u32>(game::exe::var::import::user32_GetFocus), 0x12511E0u);
    if (eax != 0) goto at12511F0;
    memory<u32>(game::exe::var::ultra::ultra_1255010) &= 0;
    goto at12510C3;
at12511F0:
    ebx = 0;
at12511F2:
    eax = ebx + 0x31;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::ultra::ultra_1255014), 0x12511FCu);
    if ((u16(eax) & 0x8000u) == 0) goto at125121D;
    if (memory<u8>(ebx + game::exe::var::ultra::ultra_1255010) != 0) goto at1251224;
    memory<u8>(ebx + game::exe::var::ultra::ultra_1255010) = u8(1);
    memory<u32>(game::exe::var::ultra::ultra_12550AC) = ebx;
    goto at1251281;
at125121D:
    memory<u8>(ebx + game::exe::var::ultra::ultra_1255010) = u8(0);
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
    ebp = memory<u32>(game::exe::var::ultra::ultra_12550AC);
    ++ebp;
    ecx = edx;
    if (edx == 0xFFFFFFFFu) goto at12512A7;
    if (memory<u32>(edx * 4 + game::exe::var::ultra::ultra_12550C0) == ebp) goto at12512AA;
at12512A7:
    ecx |= 0xFFFFFFFFu;
at12512AA:
    edx = ebx;
at12512AC:
    ++ecx;
    if (s32(ecx) < s32(ebx)) goto at12512B3;
    ecx = 0;
at12512B3:
    if (memory<u32>(ecx * 4 + game::exe::var::ultra::ultra_12550C0) != ebp) goto at12512C6;
    if (s32(memory<u32>(ecx * 4 + game::exe::var::ultra::ultra_1255060)) > 0) goto at1251316;
at12512C6:
    --edx;
    if (edx != 0) goto at12512AC;
    ecx = 0;
at12512CB:
    if (ecx >= ebx) goto at125134E;
    if (memory<u32>(ecx * 4 + game::exe::var::ultra::ultra_12550C0) == ebp) goto at12512DB;
    ++ecx;
    goto at12512CB;
at12512DB:
    eax = memory<u32>(ecx * 4 + game::exe::var::ultra::ultra_12550C0);
    memory<u32>(game::exe::var::ultra::ultra_12550B4) = eax;
    eax = memory<u32>(ecx * 4 + game::exe::var::ultra::ultra_1255040);
    memory<u32>(game::exe::var::ultra::ultra_125500C) = eax;
    memory<u32>(game::exe::var::ultra::ultra_125503C) = 1;
    memory<u32>(game::exe::var::ultra::ultra_12550A4) = game::exe::var::ultra::ultra_12516EF;
    memory<u32>(game::exe::var::ultra::ultra_12550A8) = game::exe::var::ultra::ultra_12516FE;
    goto at12514A1;
at1251316:
    eax = memory<u32>(ecx * 4 + game::exe::var::ultra::ultra_12550C0);
    memory<u32>(game::exe::var::ultra::ultra_12550B4) = eax;
    eax = memory<u32>(ecx * 4 + game::exe::var::ultra::ultra_1255040);
    memory<u32>(game::exe::var::ultra::ultra_125500C) = eax;
    memory<u32>(game::exe::var::ultra::ultra_125503C) &= 0;
    memory<u32>(game::exe::var::ultra::ultra_12550A4) = game::exe::var::ultra::ultra_12516DD;
    memory<u32>(game::exe::var::ultra::ultra_12550A8) = game::exe::var::ultra::ultra_1251723;
    goto at12514A1;
at125134E:
    eax = game::exe::var::ultra::ultra_1251724;
    if (ebp == 1) goto at1251367;
    eax = game::exe::var::ultra::ultra_125173E;
    if (ebp == 2) goto at1251367;
    eax = game::exe::var::ultra::ultra_125176A;
at1251367:
    edi = game::exe::var::ultra::ultra_1255100;
    esi = eax;
    enterPatch(c, esp, patch1251617_60ABD0, 0x1251373u);
    memory<u8>(edi) = u8(0);
    goto at1251538;
at12514A1:
    memory<u32>(game::exe::var::ultra::ultra_1255038) = ecx;
    edi = game::exe::var::ultra::ultra_1255100;
    esi = memory<u32>(game::exe::var::ultra::ultra_12550A4);
    enterPatch(c, esp, patch1251617_60ABD0, 0x12514B7u);
    ecx = memory<u32>(game::exe::var::ultra::ultra_1255038);
    eax = memory<u32>(ecx * 4 + game::exe::var::ultra::ultra_1255040);
    esi = game::exe::var::ultra::ultra_1251797;
    eax = memory<u32>(eax + 0x54);
    if (eax < 0x10000u) goto at12514E2;
    esi = eax;
    if (memory<u32>(eax) != 0x626F6C67u) goto at12514E2;
    esi = game::exe::var::ultra::ultra_1251791;
at12514E2:
    enterPatch(c, esp, patch1251617_60ABD0, 0x12514E7u);
    memory<u8>(edi) = u8(0x20u);
    memory<u8>(edi + 1) = u8(0x28u);
    edi += 2;
    ecx = memory<u32>(game::exe::var::ultra::ultra_1255038);
    eax = memory<u32>(ecx * 4 + game::exe::var::ultra::ultra_1255060);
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
    esi = memory<u32>(game::exe::var::ultra::ultra_12550A8);
    enterPatch(c, esp, patch1251617_60ABD0, 0x1251535u);
    memory<u8>(edi) = u8(0);
at1251538:
    edi += weapon_line::apart(pointer<char>(game::exe::var::ultra::ultra_1255100), 256);   // by hand (locleft): name and number apart, for the text lookup
    eax = edi;
    eax -= game::exe::var::ultra::ultra_1255100;
    memory<u32>(game::exe::var::ultra::ultra_1255020) = eax;
    memory<u32>(game::exe::var::ultra::ultra_1255024) = game::exe::var::ultra::ultra_1255100;
    if (memory<u32>(game::exe::var::ultra::ultra_1255034) >= 0x64u) goto at1251578;
    ++memory<u32>(game::exe::var::ultra::ultra_1255034);
    push(c, memory<u32>(game::exe::var::ultra::ultra_1255030));
    push(c, 0x1255100u);
    push(c, 0x1251799u);
    enter(c, esp, game::exe::fn::planes::complain, 0x1251575u);
    esp += 0xCu;
at1251578:
    eax = memory<u32>(game::exe::var::theGame);
    if (eax == 0) goto at12515A1;
    ecx = memory<u32>(eax + 0x21E8);
    if (ecx == 0) goto at12515A1;
    push(c, 0);
    push(c, 0x1255028u);
    push(c, 0x1255020u);
    enter(c, esp, game::exe::fn::narrativeList::replaceAll, 0x125159Cu);  // NarrativeList_ReplaceAll
    goto at12515A2;
at12515A1:
    c.esp = esp + 4; return;
at12515A2:
    eax = memory<u32>(game::exe::var::theGame);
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
    enter(c, esp, game::exe::fn::other::BSP_NarrativeEntry_Destruct, 0x1251606u);  // NarrativeEntry_Destruct
    push(c, edi);
    enter(c, esp, game::exe::fn::ship::deleteSlot, 0x125160Cu);  // _free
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
    if (memory<u32>(game::exe::var::ultra::ultra_12550B4) != 0x7Fu) goto at1251266;
    if (memory<u32>(edi + 0x970) == 0x12u) goto at1251280;
    if (edi == memory<u32>(game::exe::var::ultra::ultra_12550B8)) goto at125125B;
    eax = memory<u32>(edi + 0x970);
    memory<u32>(game::exe::var::ultra::ultra_12550BC) = eax;
    memory<u32>(game::exe::var::ultra::ultra_12550B8) = edi;
at125125B:
    memory<u32>(edi + 0x970) = 0x12u;
    c.esp = entry + 4; return;
at1251266:
    if (edi != memory<u32>(game::exe::var::ultra::ultra_12550B8)) goto at1251280;
    eax = memory<u32>(game::exe::var::ultra::ultra_12550BC);
    memory<u32>(edi + 0x970) = eax;
    memory<u32>(game::exe::var::ultra::ultra_12550B8) &= 0;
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
    eax = memory<u32>(game::exe::var::ultra::ultra_125500C);
at12513A5:
    if (ecx >= ebx) goto at12513B7;
    if (memory<u32>(ecx * 4 + game::exe::var::ultra::ultra_1255040) == eax) goto at12513B5;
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
    if (eax == game::exe::vtable::BombRack) goto at12513E6;
    if (eax != game::exe::vtable::MultipleBombRack) goto at1251491;
at12513E6:
    eax = memory<u32>(edx + 0x3F4);
    if (eax == 0) goto at1251491;
    ecx = 0;
at12513F6:
    if (ecx >= ebx) goto at1251406;
    if (memory<u32>(ecx * 4 + game::exe::var::ultra::ultra_1255040) == eax) goto at125146D;
    ++ecx;
    goto at12513F6;
at1251406:
    if (ebx >= 8) goto at1251491;
    memory<u32>(ebx * 4 + game::exe::var::ultra::ultra_1255040) = eax;
    memory<u32>(ebx * 4 + game::exe::var::ultra::ultra_1255080) = edx;
    memory<u32>(ebx * 4 + game::exe::var::ultra::ultra_1255060) = 0;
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
    memory<u32>(ebx * 4 + game::exe::var::ultra::ultra_12550C0) = eax;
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
    memory<u32>(ecx * 4 + game::exe::var::ultra::ultra_1255060) += eax;
at1251491:
    edx = memory<u32>(edx + 0x44);
    goto at12513C3;
at1251499:
    edi = word4;
    memory<u32>(game::exe::var::ultra::ultra_1255030) = ebx;
    c.esp = entry + 4; return;
}
// a patch of ours
void patch12515A2_60ABD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    eax = memory<u32>(game::exe::var::theGame);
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
    enter(c, entry - 4, game::exe::fn::other::BSP_NarrativeEntry_Destruct, 0x1251606u);  // NarrativeEntry_Destruct
    word8 = edi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, 0x125160Cu);  // _free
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
    enter(c, esp, memory<u32>(game::exe::var::import::kernel32_GetTickCount), 0x1252327u);
    edi = eax;
    ecx = esi + 0xAB0;
    eax = game::exe::fn::planes::forwardSpeed;
    enter(c, esp, eax, 0x1252336u);
    memory<float>(ebp - 4) = float(fpu.pop());
    { const u32 bits = memory<u32>(ebp - 4); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; }
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    if (even((high(eax) & 0x44u))) goto at125235B;
    memory<u32>(game::exe::var::ultra::ultra_125309C) = x0.u[0];
    memory<u32>(game::exe::var::ultra::ultra_1253088) = esi;
    memory<u32>(game::exe::var::ultra::ultra_125308C) = edi;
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
    memory<u8>(game::exe::var::ultra::ultra_12530A1) = u8(1);
    memory<u32>(game::exe::var::ultra::ultra_1253084) = eax;
at1252397:
    memory<u8>(game::exe::var::ultra::ultra_1252C64) = u8(0);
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
    eax = memory<u32>(game::exe::var::effects::theKinds);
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
    { leaveTo(c, entry, game::exe::fn::other::BSP_EffectHandle_AcquireByName); return; }  // EffectHandle_AcquireByName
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
    if (memory<u32>(game::exe::var::ultra::ultra_123010C) == 0) goto at1252804;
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
    edi = memory<u32>(game::exe::var::ultra::ultra_123010C);
    if (memory<u8>(game::exe::var::ultra::ultra_12530A0) == 0) goto at125287C;
    eax = memory<u32>(game::exe::var::ultra::ultra_1230128);
    { const u32 left = eax, right = memory<u32>(game::exe::var::ultra::ultra_1253094), result = u32(left - right); eax = result; negative = s32(result) < 0; }
    word10 = 0;
    ecx = word10;
    if (negative) eax = ecx;
    memory<u8>(game::exe::var::ultra::ultra_12530A0) = u8(u8(ecx));
    memory<u32>(game::exe::var::ultra::ultra_1230128) = eax;
    memory<u32>(game::exe::var::ultra::ultra_1253090) = ecx;
    goto at1252882;
at125287C:
    ecx = memory<u32>(game::exe::var::ultra::ultra_1253090);
at1252882:
    if (memory<u8>(game::exe::var::ultra::ultra_1252C64) == 0) goto at12528C7;
    if (s32(ecx) <= 0) goto at12528C7;
    if (memory<u32>(game::exe::var::ultra::ultra_1230100) != 0) goto at12528C1;
    ecx = memory<u32>(game::exe::var::ultra::ultra_1253090);
    ecx = ecx + 0x383;
    enterPatch(c, entry - 0xC, patch12523A2_60ABD0, 0x12528A9u);
    if (eax == 0) goto at12528C1;
    ecx = memory<u32>(game::exe::var::ultra::ultra_1253090);
    eax = memory<u32>(ecx * 4 + game::exe::var::ultra::ultra_1253068);
    memory<u32>(game::exe::var::ultra::ultra_1230100) = eax;
    goto at12528C7;
at12528C1:
    ecx = memory<u32>(game::exe::var::ultra::ultra_1253090);
at12528C7:
    ebx = arg1;
    x0 = {};
    { const u32 bits = memory<u32>(game::exe::var::ultra::ultra_1252174); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(ebx + 0x9F0); x3 = {}; x3.u[0] = bits; }
    if (!(x3.f[0] >= x0.f[0])) goto at12528E7;
    if (x1.f[0] >= x3.f[0]) goto at12528EA;
at12528E7:
    x3 = {};
at12528EA:
    edx = arg2;
    word10 = esi;
    esi = memory<u32>(game::exe::var::ultra::ultra_1253080);
    if (esi == 0) goto at125290B;
    eax = edx;
    eax -= esi;
    { const u32 bits = eax; x0 = {}; x0.u[0] = bits; }
    for (int i = 0; i < 4; ++i) x0.f[i] = float(s32(x0.u[i]));
    x0.f[0] *= memory<float>(game::exe::var::ultra::ultra_1252154);
at125290B:
    { const u32 bits = memory<u32>(game::exe::var::ultra::ultra_1253098); x2 = {}; x2.u[0] = bits; }
    { const double left = x3.f[0], right = x2.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<u32>(game::exe::var::ultra::ultra_1253080) = edx;
    if (!carry && !zero) goto at1252926;
    { const u32 bits = memory<u32>(game::exe::var::ultra::ultra_1252180); x1 = {}; x1.u[0] = bits; }
at1252926:
    if (!(x0.f[0] >= x1.f[0])) goto at1252935;
    { const u32 bits = memory<u32>(game::exe::var::ultra::ultra_1252168); x0 = {}; x0.u[0] = bits; }
    goto at1252939;
at1252935:
    x0.f[0] /= x1.f[0];
at1252939:
    setLow(eax, memory<u8>(ebx + 0x9F8));
    x3.f[0] -= x2.f[0];
    { const u32 bits = memory<u32>(game::exe::var::ultra::ultra_1252160); x1 = {}; x1.u[0] = bits; }
    ebx = 0;
    word14 = 4;
    part<u8>(arg1, 3) = u8(u8(eax));
    x3.f[0] *= x0.f[0];
    { const u32 bits = memory<u32>(game::exe::var::ultra::ultra_1252164); x0 = {}; x0.u[0] = bits; }
    x3.f[0] += x2.f[0];
    { const u32 bits = memory<u32>(game::exe::var::ultra::ultra_125215C); x2 = {}; x2.u[0] = bits; }
    { const double left = x0.f[0], right = x3.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<u32>(game::exe::var::ultra::ultra_1253098) = x3.u[0];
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
    if (ebx == memory<u32>(game::exe::var::ultra::ultra_1252010)) goto at12529AA;
    eax = edx;
    memory<u32>(game::exe::var::ultra::ultra_1252010) = ebx;
    memory<u32>(game::exe::var::ultra::ultra_125307C) = eax;
    goto at12529AF;
at12529AA:
    eax = memory<u32>(game::exe::var::ultra::ultra_125307C);
at12529AF:
    if (ebx == ecx) goto at12529E5;
    if (part<u8>(arg1, 3) != 0) goto at12529C3;
    edx -= eax;
    if (edx < 0x12Cu) goto at12529E5;
at12529C3:
    if (memory<u8>(game::exe::var::ultra::ultra_1252C64) == 0) goto at12529E9;
    if (edi == 0) goto at12529E9;
    eax = 0;
    memory<u32>(game::exe::var::ultra::ultra_1253094) = edi;
    ++eax;
    memory<u8>(game::exe::var::ultra::ultra_12530A0) = u8(u8(eax));
at12529DE:
    memory<u8>(game::exe::var::ultra::ultra_1252C64) = u8(0);
at12529E5:
    edi = wordC;
    ebx = word8;
    ebp = word4;
    c.esp = entry + 4; return;
at12529E9:
    memory<u32>(game::exe::var::ultra::ultra_1253090) = ebx;
    if (ebx == 0) goto at12529DE;
    if (memory<u32>(ebx * 4 + game::exe::var::ultra::ultra_1253068) == 0) goto at12529DE;
    ecx = ebx + 0x383;
    enterPatch(c, entry - 0xC, patch12523A2_60ABD0, 0x1252A08u);
    if (eax == 0) goto at12529DE;
    eax = memory<u32>(ebx * 4 + game::exe::var::ultra::ultra_1253068);
    memory<u32>(game::exe::var::ultra::ultra_1230100) = eax;
    eax = 0;
    ++eax;
    memory<u8>(game::exe::var::ultra::ultra_1252C64) = u8(u8(eax));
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
    word8 = game::exe::fn::eh::BSP_HudPlaneEffectsScreen_Update;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word1C8 = ebx;
    word1CC = ebp;
    word1D0 = esi;
    esi = ecx;
    enterPatch(c, entry - 0x1D0, patch1251000_60ABD0, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x25);
    ebx = 0;
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    word1D4 = edi;
    if (!zero) goto at60AC0F;
at60ABFD:
    eax = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(eax + 0x40);
    enter(c, entry - 0x1D4, game::exe::fn::inGameHudRoot::forceSelectUnit, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x3A);  // InGameHudRoot_ForceSelectUnit
    goto at60C591;
at60AC0F:
    fpu.push(part<float>(arg1, 0));
    word1D8 = ecx;
    part<float>(word1D8, 0) = float(fpu.pop());
    enter(c, entry - 0x1D8, game::exe::fn::planes::BSP_Plane_StepCountdown964, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x4F);  // Plane_StepCountdown964
    if (memory<u32>(esi + 0x98) == ebx) goto at60AC4D;
    ecx = memory<u32>(esi + 0xB8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x1C0);
    enter(c, entry - 0x1D4, eax, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x67);
    if (eax == 0) goto at60AC4D;
    ecx = memory<u32>(esi + 0x98);
    word1D8 = ecx;
    ecx = memory<u32>(esi + 0xB8);
    enter(c, entry - 0x1D8, game::exe::fn::weapons::BSP_Plane_SyncCockpitCameraGunShake, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x7D);  // Plane_SyncCockpitCameraGunShake
at60AC4D:
    ecx = memory<u32>(esi + 0xB8);
    word1D8 = 1;
    enter(c, entry - 0x1D8, game::exe::fn::unit::isLocalPlayersRole, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x8A);  // UnitInstance_IsLocalPlayerRole
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    x0 = {};
    if (zero) goto at60ACB5;
    edx = memory<u32>(game::exe::var::theGame);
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
    enter(c, entry - 0x1DC, game::exe::fn::message::sendRole, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xE5);  // UnitInstance_SendRoleTransfer
at60ACB5:
    ecx = memory<u32>(esi + 0xB8);
    enter(c, entry - 0x1D4, game::exe::fn::planes::BSP_Plane_IsLocalInputEnabled, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xF0);  // Plane_IsLocalInputEnabled
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    eax = memory<u32>(esi + 0xB8);
    if (!zero) goto at60ACF8;
    ecx = memory<u32>(eax + 0x9D4);
    edx = memory<u32>(game::exe::var::view);
    word1D8 = ecx;
    ecx = memory<u32>(edx + 0x40);
    enter(c, entry - 0x1D8, game::exe::fn::unit::show, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x10F);  // InGameHudRoot_SetSpectatedUnit
    eax = memory<u32>(esi + 0xB8);
    ecx = memory<u32>(game::exe::var::view);
    word1D8 = eax;
    word1DC = 0x24u;
    enter(c, entry - 0x1DC, game::exe::fn::screen::open, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x123);  // FrontEndManager_PushInterfaceRequest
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
    enter(c, entry - 0x1D4, game::exe::fn::unit::isSelectableForCurrentPlayer, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x173);  // Unit_IsSelectableForCurrentPlayer
    if (u8(eax) == 0) goto at60ABFD;
    edx = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(edx + 0x40);
    word1D8 = esi;
    enter(c, entry - 0x1D8, game::exe::fn::unit::show, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x18A);  // InGameHudRoot_SetSpectatedUnit
    goto at60C591;
at60AD5F:
    setLow(ecx, memory<u8>(eax + 0xC24));
    part<u8>(word1A0, 0) = u8(u8(ecx));
    ecx = memory<u32>(game::exe::var::theGame);
    word1D8 = 0xDFu;
    enter(c, entry - 0x1D8, game::exe::fn::input::actionPressed, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x1A9);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at60ADB7;
    ecx = memory<u32>(esi + 0xB8);
    enter(c, entry - 0x1D4, game::exe::fn::planes::isParkBomber, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x1B8);  // UnitClass_IsParkBomber
    if (u8(eax) != 0) goto at60ADB7;
    ecx = esi;
    enter(c, entry - 0x1D4, game::exe::fn::planes::BSP_PlaneHudScreen_GetCockpitViewFlag, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x1C3);  // PlaneHudScreen_GetCockpitViewFlag
    if (eax != 0) goto at60AD9F;
    if (memory<u8>(game::exe::var::data::data_F88A32) == u8(ebx)) goto at60ADB7;
at60AD9F:
    edx = 1;
    edx -= memory<u32>(esi + 0xFC);
    ecx = esi;
    memory<u32>(esi + 0xFC) = edx;
    enter(c, entry - 0x1D4, game::exe::fn::planes::BSP_PlaneHudScreen_ApplyViewMode, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x1E7);  // PlaneHudScreen_ApplyViewMode
at60ADB7:
    ecx = esi;
    enter(c, entry - 0x1D4, game::exe::fn::planes::BSP_PlaneHudScreen_UpdateViewFov, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x1EE);  // PlaneHudScreen_UpdateViewFov
    ecx = memory<u32>(esi + 0xB8);
    if (ecx != ebx) goto at60ADD0;
    memory<u8>(esi + 4) = u8(u8(ebx));
    goto at60C591;
at60ADD0:
    if (memory<u8>(ecx + 0x5D) != u8(ebx)) goto at60B457;
    fpu.push(memory<float>(esi + 0x7C));
    fpu[0] = fpu.sub(fpu[0], part<float>(arg1, 0));
    memory<float>(esi + 0x7C) = float(fpu.pop());
    enter(c, entry - 0x1D4, game::exe::fn::models::BSP_Entity_IsKind17AndReady, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x21B);  // Entity_IsKind17AndReady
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
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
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
    enter(c, entry - 0x1EC, game::exe::fn::shared::fn_440490, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x301);
    edx = edi;
    ecx = entry - 0x1C4;
    enter(c, entry - 0x1E8, game::exe::fn::effect::startOnNode, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x30C);  // PointEffect_CreateWithParentMatrix
    word1D8 = eax;
    ecx = ebp;
    word4 = ebx;
    enter(c, entry - 0x1D8, game::exe::fn::effect::keepEffect, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x31B);  // RetainedReference_Assign_004845D0
    ecx = entry - 0x1C4;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x1D4, game::exe::fn::planes::releaseEffect, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x32F);  // RefPtrSlot_Release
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
    enter(c, entry - 0x1D4, game::exe::fn::pointEffect::stopAllParts, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x34F);  // PointEffect_StopChildren
    word1D8 = ebx;
    ecx = ebp;
    memory<u8>(edi + 9) = u8(1);
    enter(c, entry - 0x1D8, game::exe::fn::other::BSP_EffectReference_AdoptWithoutRetain, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x35B);  // EffectReference_AdoptWithoutRetain
at60AF2B:
    enterPatch(c, entry - 0x1D4, patch1252773_60ABD0, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x360);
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
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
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
    enter(c, entry - 0x1EC, game::exe::fn::shared::fn_440490, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x448);
    edx = ebp;
    ecx = entry - 0x1C4;
    enter(c, entry - 0x1E8, game::exe::fn::effect::startOnNode, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x453);  // PointEffect_CreateWithParentMatrix
    word4 = 1;
    goto at60B04F;
at60B030:
    edx = esi + 0x74;
    word1EC = edx;
    enter(c, entry - 0x1EC, game::exe::fn::shared::fn_440490, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x469);
    edx = ebp;
    ecx = entry - 0x1C4;
    enter(c, entry - 0x1E8, game::exe::fn::effect::startOnNode, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x474);  // PointEffect_CreateWithParentMatrix
    word4 = 2;
at60B04F:
    word1D8 = eax;
    ecx = edi;
    enter(c, entry - 0x1D8, game::exe::fn::effect::keepEffect, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x487);  // RetainedReference_Assign_004845D0
    ecx = entry - 0x1C4;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x1D4, game::exe::fn::planes::releaseEffect, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x49B);  // RefPtrSlot_Release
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
    enter(c, entry - 0x1D4, game::exe::fn::pointEffect::stopAllParts, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x4BB);  // PointEffect_StopChildren
    word1D8 = ebx;
    ecx = ebp;
    memory<u8>(edi + 9) = u8(1);
    enter(c, entry - 0x1D8, game::exe::fn::other::BSP_EffectReference_AdoptWithoutRetain, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x4C7);  // EffectReference_AdoptWithoutRetain
at60B097:
    ecx = memory<u32>(esi + 0xB8);
    if (memory<u8>(ecx + 0x9F8) == 0) goto at60B112;
    if (memory<u32>(esi + 0x94) == ebx) goto at60B112;
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A238));
    edi = memory<u32>(esi + 0x94);
    part<float>(word1D8, 0) = float(fpu.pop());
    ecx = 1;
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A300));
    part<float>(word1DC, 0) = float(fpu.pop());
    enter(c, entry - 0x1DC, game::exe::fn::random::between, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x504);  // Random_UniformFloatRange
    fpu[0] = fpu.add(fpu[0], memory<float>(edi + 0x3B4));
    ecx = 1;
    memory<float>(edi + 0x3B4) = float(fpu.pop());
    edi = memory<u32>(esi + 0x94);
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A238));
    part<float>(word1D8, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A300));
    part<float>(word1DC, 0) = float(fpu.pop());
    enter(c, entry - 0x1DC, game::exe::fn::random::between, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x536);  // Random_UniformFloatRange
    fpu[0] = fpu.add(fpu[0], memory<float>(edi + 0x3B8));
    memory<float>(edi + 0x3B8) = float(fpu.pop());
at60B112:
    ecx = memory<u32>(esi + 0xB8);
    word10 = ebx;
    enter(c, entry - 0x1D4, game::exe::fn::other::BSP_EntityPose_GetWorldMatrix, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x554);  // EntityPose_GetWorldMatrix
    fpu.push(memory<float>(eax + 0x20));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CF01D0));
    ecx = memory<u32>(esi + 0xB8);
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    part<float>(word1C4, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x24));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word1C0, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0x28));
    part<float>(word1B8, 0) = float(fpu.pop());
    enter(c, entry - 0x1D4, game::exe::fn::entity::worldPosition, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x580);  // EntityPose_GetWorldPositionRefreshed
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
    enter(c, entry - 0x1D4, game::exe::fn::other::BSP_EntityPose_GetWorldMatrix, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x5C3);  // EntityPose_GetWorldMatrix
    fpu.push(memory<float>(eax + 0x20));
    ecx = memory<u32>(esi + 0xB8);
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3938));
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    part<float>(word1C4, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x24));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word1C0, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0x28));
    part<float>(word1B8, 0) = float(fpu.pop());
    enter(c, entry - 0x1D4, game::exe::fn::entity::worldPosition, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x5EF);  // EntityPose_GetWorldPositionRefreshed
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
    enter(c, entry - 0x1DC, game::exe::fn::other::BSP_ContactPointList_Append, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x63D);  // ContactPointList_Append
    ecx = entry - 0x124;
    enter(c, entry - 0x1D4, game::exe::fn::hit::reset, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x649);  // HitRecord_Reset
    word4 = 3;
    enter(c, entry - 0x1D4, game::exe::fn::hit::space, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x659);  // SpatialIndex_GetSingleton
    ecx = entry - 0x124;
    word1D8 = ecx;
    word1DC = ebx;
    edx = entry - 0xD0;
    word1E0 = edx;
    ecx = eax;
    enter(c, entry - 0x1E0, game::exe::fn::hit::meetsObject, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x671);  // SpatialIndex_SweepSegments
    if (u8(eax) == 0) goto at60B254;
    ecx = memory<u32>(esi + 0xB8);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x38);
    enter(c, entry - 0x1D4, edx, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x682);
     fpu.drop();
at60B254:
    ecx = memory<u32>(esi + 0xB8);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x34);
    edx = entry - 0x194;
    word1D8 = edx;
    enter(c, entry - 0x1D8, eax, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x696);
    ecx = eax;
    enter(c, entry - 0x1D4, game::exe::fn::other::BSP_Vector3f_Length, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x69D);  // Vector3f_Length
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF48A8));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE4D70));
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
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE685C); x0 = {}; x0.u[0] = bits; }
    word1E0 = 1;
    edx = entry - 0x194;
    ecx = entry - 0x170;
    word18C = x0.u[0];
    enter(c, entry - 0x1E0, game::exe::fn::app::BSP_Transform_InitTranslation_0047c240, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x6F9);  // Transform_InitTranslation_0047c240
    edx = memory<u32>(esi + 0xB8);
    ebp = memory<u32>(edx + 0x4A4);
    word1E4 = eax;
    word1E8 = ecx;
    eax = esi + 0x60;
    ecx = (entry - 0x1E8);
    word198 = (entry - 0x1E8);
    word1EC = eax;
    enter(c, entry - 0x1EC, game::exe::fn::shared::fn_440490, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x716);
    edx = ebp;
    ecx = entry - 0x1C4;
    enter(c, entry - 0x1E8, game::exe::fn::effect::startOnNode, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x721);  // PointEffect_CreateWithParentMatrix
    word1D8 = eax;
    ecx = edi;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x1D8, game::exe::fn::effect::keepEffect, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x731);  // RetainedReference_Assign_004845D0
    ecx = entry - 0x1C4;
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x1D4, game::exe::fn::planes::releaseEffect, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x742);  // RefPtrSlot_Release
    ecx = memory<u32>(edi);
    { const u32 old = ecx, result = u32(0 - old); ecx = result; carry = old != 0; }
    ecx = carry ? 0xFFFFFFFFu : 0;
    if ((ecx & 0xE186ECu) == 0) goto at60B43E;
    ecx = memory<u32>(esi + 0xB8);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x34);
    eax = entry - 0x130;
    word1D8 = eax;
    enter(c, entry - 0x1D8, edx, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x769);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x2 = {}; x2.u[0] = bits; }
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
    enter(c, entry - 0x1D4, game::exe::fn::other::BSP_Vector3f_Normalize, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x7A6);  // Vector3f_Normalize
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
    enter(c, entry - 0x1D8, eax, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x7E4);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x2 = {}; x2.u[0] = bits; }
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
    enter(c, entry - 0x1D4, game::exe::fn::other::BSP_Vector3f_Normalize, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x821);  // Vector3f_Normalize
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
    enter(c, entry - 0x1D4, game::exe::fn::pointEffect::stopAllParts, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x862);  // PointEffect_StopChildren
    word1D8 = ebx;
    ecx = ebp;
    memory<u8>(edi + 9) = u8(1);
    enter(c, entry - 0x1D8, game::exe::fn::other::BSP_EffectReference_AdoptWithoutRetain, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x86E);  // EffectReference_AdoptWithoutRetain
at60B43E:
    ecx = entry - 0x124;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x1D4, game::exe::fn::hit::letGo, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x885);  // HitRecord_Destroy
    goto at60B47E;
at60B457:
    edi = memory<u32>(esi + 0x64);
    ebp = esi + 0x64;
    edx = edi;
    { const u32 old = edx, result = u32(0 - old); edx = result; carry = old != 0; }
    edx = carry ? 0xFFFFFFFFu : 0;
    if ((edx & 0xE186ECu) == 0) goto at60B47E;
    ecx = edi;
    enter(c, entry - 0x1D4, game::exe::fn::pointEffect::stopAllParts, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x8A2);  // PointEffect_StopChildren
    word1D8 = ebx;
    ecx = ebp;
    memory<u8>(edi + 9) = u8(1);
    enter(c, entry - 0x1D8, game::exe::fn::other::BSP_EffectReference_AdoptWithoutRetain, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x8AE);  // EffectReference_AdoptWithoutRetain
at60B47E:
    if (memory<u8>(esi + 0x9C) != 0) goto at60B4A8;
    if (memory<u8>(esi + 0xBD) != 0) goto at60B4A8;
    ecx = memory<u32>(game::exe::var::theGame);
    word1D8 = 0xA0u;
    enter(c, entry - 0x1D8, game::exe::fn::camera::BSP_InputManager_IsActionHeld, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x8D0);  // InputManager_IsActionHeld
    if (u8(eax) == 0) goto at60B4A8;
    setLow(ebx, 1);
    goto at60B4AA;
at60B4A8:
    setLow(ebx, 0);
at60B4AA:
    if (memory<u8>(esi + 0x9C) == 0) goto at60B4CB;
    ecx = memory<u32>(game::exe::var::theGame);
    word1D8 = 0xA0u;
    enter(c, entry - 0x1D8, game::exe::fn::camera::BSP_InputManager_IsActionHeld, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x8F3);  // InputManager_IsActionHeld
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
    enter(c, entry - 0x1D4, eax, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x946);
    eax = ::weapons::director::activeTarget(eax).found().address;    // the unit it was ordered to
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
    enter(c, entry - 0x1D8, eax, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x99D);
    if (u8(eax) != 0) goto at60B584;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x5C);
    word1D8 = 0x18u;
    ecx = edi;
    enter(c, entry - 0x1D8, eax, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x9AC);
    if (u8(eax) == 0) goto at60B651;
at60B584:
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x5C);
    word1D8 = 0x18u;
    ecx = edi;
    enter(c, entry - 0x1D8, eax, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x9BF);
    if (u8(eax) == 0) goto at60B599;
    edi = memory<u32>(edi + 0x3D0);
at60B599:
    ecx = memory<u32>(esi + 0xB8);
    enter(c, entry - 0x1D4, game::exe::fn::entity::worldPosition, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x9D4);  // EntityPose_GetWorldPositionRefreshed
    word1D8 = eax;
    ecx = entry - 0x194;
    word1DC = ecx;
    ecx = edi;
    enter(c, entry - 0x1DC, game::exe::fn::entity::worldPosition, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x9E1);  // EntityPose_GetWorldPositionRefreshed
    ecx = eax;
    enter(c, entry - 0x1DC, game::exe::fn::other::BSP_Vector3f_SubtractTo, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x9E8);  // Vector3f_SubtractTo
    ecx = entry - 0x194;
    enter(c, entry - 0x1D4, game::exe::fn::math::normalize, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x9F1);  // Geometry_NormalizeVectorWithFloor
    ecx = memory<u32>(esi + 0xB8);
    word1D8 = 0;
    enter(c, entry - 0x1D8, game::exe::fn::entity::inverseOf, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x9FE);  // EntityPose_GetDerivedAffineInverse
    word1DC = eax;
    edx = entry - 0x194;
    ecx = entry - 0x1B4;
    enter(c, entry - 0x1DC, game::exe::fn::entity::intoWorld, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xA0C);  // Vector3f_TransformDirectionOptionalNormalize
    edx = entry - 0x1C0;
    word1D8 = edx;
    edx = entry - 0x1C4;
    ecx = entry - 0x1B4;
    enter(c, entry - 0x1D8, game::exe::fn::other::BSP_Direction_ToPitchYaw, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xA1E);  // Direction_ToPitchYaw
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= part<float>(word1C4, 0);
    goto at60B7B6;
at60B601:
    if (u8(eax) == 0) goto at60B4F1;
    ecx = memory<u32>(esi + 0x98);
    if (ecx == 0) goto at60B626;
    word1D8 = 0;
    part<float>(word1DC, 0) = float(fpu[0]);
    part<float>(word1E0, 0) = float(fpu.pop());
    enter(c, entry - 0x1E0, game::exe::fn::camera::BSP_Camera_SetAngles, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xA54);  // Camera_SetAngles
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
    ecx = memory<u32>(game::exe::var::theGame);
    word1D8 = 0xB0u;
    edi = esi + 0xA0;
    enter(c, entry - 0x1D8, game::exe::fn::camera::BSP_InputManager_GetActionHoldTime, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xAB1);  // InputManager_GetActionHoldTime
    fpu[0] = fpu.add(fpu[0], memory<float>(edi));
    ebp = esi + 0xA4;
    word1D8 = 0xB1u;
    memory<float>(edi) = float(fpu.pop());
    ecx = memory<u32>(game::exe::var::theGame);
    fpu.push(memory<float>(ebp));
    memory<double>(entry - 0x1B4) = fpu.pop();
    enter(c, entry - 0x1D8, game::exe::fn::camera::BSP_InputManager_GetActionHoldTime, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xAD2);  // InputManager_GetActionHoldTime
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A264); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.sub(memory<double>(entry - 0x1B4), fpu[0]);
    eax = entry - 0x1C4;
    word1C4 = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE684C); x0 = {}; x0.u[0] = bits; }
    memory<float>(ebp) = float(fpu.pop());
    word1D8 = eax;
    edx = entry - 0x1C0;
    ecx = edi;
    word1C0 = x0.u[0];
    enter(c, entry - 0x1D8, game::exe::fn::other::BSP_Math_ClampInPlace, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xB05);  // Math_ClampInPlace
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3C64); x0 = {}; x0.u[0] = bits; }
    ecx = entry - 0x1C4;
    word1C4 = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3CCC); x0 = {}; x0.u[0] = bits; }
    word1D8 = ecx;
    edx = entry - 0x1C0;
    ecx = ebp;
    word1C0 = x0.u[0];
    enter(c, entry - 0x1D8, game::exe::fn::other::BSP_Math_ClampInPlace, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xB31);  // Math_ClampInPlace
    ecx = memory<u32>(game::exe::var::theGame);
    word1D8 = 0xA1u;
    enter(c, entry - 0x1D8, game::exe::fn::camera::BSP_InputManager_GetActionHoldTime, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xB41);  // InputManager_GetActionHoldTime
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D28));
    ecx = memory<u32>(game::exe::var::theGame);
    word1D8 = 0xA2u;
    fpu[0] = fpu.add(fpu[0], memory<float>(edi));
    part<float>(word1C0, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp));
    memory<double>(entry - 0x1B4) = fpu.pop();
    enter(c, entry - 0x1D8, game::exe::fn::camera::BSP_InputManager_GetActionHoldTime, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xB64);  // InputManager_GetActionHoldTime
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3830));
    ecx = memory<u32>(esi + 0xB8);
    word1D8 = 1;
    fpu[0] = fpu.sub(memory<double>(entry - 0x1B4), fpu[0]);
    part<float>(word1A8, 0) = float(fpu.pop());
    enter(c, entry - 0x1D8, game::exe::fn::entity::ancestor, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xB7F);  // EntityAncestor
    if (eax == 0) goto at60B76D;
    x0 = {};
    edx = entry - 0x1C4;
    ecx = entry - 0x1A8;
    word1C4 = x0.u[0];
    enter(c, entry - 0x1D4, game::exe::fn::other::BSP_Math_MaxFloatByRef, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xB99);  // Math_MaxFloatByRef
    part<float>(word1A8, 0) = float(fpu.pop());
at60B76D:
    ecx = memory<u32>(esi + 0xB8);
    enter(c, entry - 0x1D4, game::exe::fn::entity::worldPosition, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xBA8);  // EntityPose_GetWorldPositionRefreshed
    fpu.push(memory<float>(eax + 4));
    part<float>(word1C4, 0) = float(fpu.pop());
    fpu.push(part<float>(word1C4, 0));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3938));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (carry || zero) goto at60B7AC;
    fpu[1] = fpu.div(fpu[1], fpu[0]); fpu.drop();
    edx = entry - 0x1C4;
    ecx = entry - 0x1A8;
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF48A0));
    part<float>(word1C4, 0) = float(fpu.pop());
    enter(c, entry - 0x1D4, game::exe::fn::other::BSP_Math_MaxFloatByRef, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xBD6);  // Math_MaxFloatByRef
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
    enter(c, entry - 0x1D4, eax, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xC24);
    if (eax == 0) goto at60BA10;
    enter(c, entry - 0x1D4, game::exe::fn::settings::tuning, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xC31);  // GameTuning_GetSingleton
    { const u32 bits = memory<u32>(eax + 0xA0); x0 = {}; x0.u[0] = bits; }
    word1A8 = x0.u[0];
    enter(c, entry - 0x1D4, game::exe::fn::settings::tuning, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xC44);  // GameTuning_GetSingleton
    { const u32 bits = memory<u32>(eax + 0xA8); x0 = {}; x0.u[0] = bits; }
    word1C0 = x0.u[0];
    enter(c, entry - 0x1D4, game::exe::fn::settings::tuning, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xC57);  // GameTuning_GetSingleton
    { const u32 result = u32(edi); zero = result == 0; }
    { const u32 bits = memory<u32>(eax + 0xA4); x0 = {}; x0.u[0] = bits; }
    word1C4 = x0.u[0];
    if (zero) goto at60B8B3;
    ecx = memory<u32>(esi + 0xB8);
    if (edi == ecx) goto at60B8B3;
    if (edi == memory<u32>(ecx + 0x9D4)) goto at60B8B3;
    enter(c, entry - 0x1D4, game::exe::fn::entity::worldPosition, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xC80);  // EntityPose_GetWorldPositionRefreshed
    word1D8 = eax;
    ecx = entry - 0x194;
    word1DC = ecx;
    ecx = edi;
    enter(c, entry - 0x1DC, game::exe::fn::entity::worldPosition, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xC8D);  // EntityPose_GetWorldPositionRefreshed
    ecx = eax;
    enter(c, entry - 0x1DC, game::exe::fn::other::BSP_Vector3f_SubtractTo, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xC94);  // Vector3f_SubtractTo
    ecx = entry - 0x194;
    enter(c, entry - 0x1D4, game::exe::fn::math::normalize, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xC9D);  // Geometry_NormalizeVectorWithFloor
    ecx = memory<u32>(esi + 0xB8);
    word1D8 = 0;
    enter(c, entry - 0x1D8, game::exe::fn::entity::inverseOf, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xCAA);  // EntityPose_GetDerivedAffineInverse
    word1DC = eax;
    edx = entry - 0x194;
    ecx = entry - 0x1B4;
    enter(c, entry - 0x1DC, game::exe::fn::entity::intoWorld, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xCB8);  // Vector3f_TransformDirectionOptionalNormalize
    edx = entry - 0x1B8;
    word1D8 = edx;
    edx = entry - 0x1BC;
    ecx = entry - 0x1B4;
    enter(c, entry - 0x1D8, game::exe::fn::other::BSP_Direction_ToPitchYaw, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xCCA);  // Direction_ToPitchYaw
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= part<float>(word1BC, 0);
    word1BC = x0.u[0];
    goto at60B9A5;
at60B8B3:
    ecx = memory<u32>(game::exe::var::theGame);
    word1D8 = 0xB1u;
    enter(c, entry - 0x1D8, game::exe::fn::camera::BSP_InputManager_GetActionHoldTime, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xCF3);  // InputManager_GetActionHoldTime
    part<float>(word1BC, 0) = float(fpu.pop());
    ecx = memory<u32>(game::exe::var::theGame);
    word1D8 = 0xB0u;
    enter(c, entry - 0x1D8, game::exe::fn::camera::BSP_InputManager_GetActionHoldTime, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xD07);  // InputManager_GetActionHoldTime
    part<float>(word1B8, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0xA0));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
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
    enter(c, entry - 0x1D8, game::exe::fn::other::BSP_Math_ClampInPlace, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xD51);  // Math_ClampInPlace
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= part<float>(word1C4, 0);
    ecx = entry - 0x1C0;
    word1D8 = ecx;
    edx = entry - 0x1B8;
    ecx = ebp;
    word1B4 = x0.u[0];
    word1B8 = x0.u[0];
    enter(c, entry - 0x1D8, game::exe::fn::other::BSP_Math_ClampInPlace, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xD7B);  // Math_ClampInPlace
    ecx = memory<u32>(game::exe::var::theGame);
    word1D8 = 0xA1u;
    enter(c, entry - 0x1D8, game::exe::fn::camera::BSP_InputManager_GetActionHoldTime, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xD8B);  // InputManager_GetActionHoldTime
    part<float>(word1B8, 0) = float(fpu.pop());
    ecx = memory<u32>(game::exe::var::theGame);
    word1D8 = 0xA2u;
    enter(c, entry - 0x1D8, game::exe::fn::camera::BSP_InputManager_GetActionHoldTime, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xD9F);  // InputManager_GetActionHoldTime
    part<float>(word1BC, 0) = float(fpu.pop());
    fpu.push(part<float>(word1B8, 0));
    { const u32 bits = word1B4; x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.mul(fpu[0], part<float>(word1A8, 0));
    edx = entry - 0x1B4;
    ecx = entry - 0x1C0;
    word1B4 = x0.u[0];
    fpu[0] = fpu.add(fpu[0], memory<float>(edi));
    part<float>(word1B8, 0) = float(fpu.pop());
    enter(c, entry - 0x1D4, game::exe::fn::other::BSP_Math_MinFloatByRef, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xDCA);  // Math_MinFloatByRef
    fpu[0] = fpu.mul(fpu[0], part<float>(word1BC, 0));
    fpu[0] = fpu.add(fpu[0], memory<float>(ebp));
    part<float>(word1BC, 0) = float(fpu.pop());
at60B9A5:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= part<float>(word1A8, 0);
    edx = entry - 0x1A8;
    word1D8 = edx;
    edx = entry - 0x1B4;
    ecx = entry - 0x1B8;
    word1B4 = x0.u[0];
    enter(c, entry - 0x1D8, game::exe::fn::other::BSP_Math_ClampInPlace, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xDFB);  // Math_ClampInPlace
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= part<float>(word1C4, 0);
    eax = entry - 0x1C0;
    word1D8 = eax;
    edx = entry - 0x1B4;
    ecx = entry - 0x1BC;
    word1B4 = x0.u[0];
    enter(c, entry - 0x1D8, game::exe::fn::other::BSP_Math_ClampInPlace, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xE21);  // Math_ClampInPlace
    fpu.push(part<float>(word1BC, 0));
    ecx = memory<u32>(esi + 0x98);
    word1D8 = 0;
    part<float>(word1DC, 0) = float(fpu.pop());
    fpu.push(part<float>(word1B8, 0));
    part<float>(word1E0, 0) = float(fpu.pop());
    enter(c, entry - 0x1E0, game::exe::fn::camera::BSP_Camera_SetAngles, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xE40);  // Camera_SetAngles
at60BA10:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    eax = 0;
    word17C = eax;
    word188 = eax;
    word184 = eax;
    word180 = eax;
    word178 = eax;
    word174 = eax;
    word17C = x0.u[0];
    enter(c, entry - 0x1D4, game::exe::fn::input::get, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xE6D);  // InputManager_GetSingleton
    ecx = memory<u32>(eax + 4);
    { const u32 bits = memory<u32>(ecx + 0x20C4); x0 = {}; x0.u[0] = bits; }
    word1C4 = x0.u[0];
    enter(c, entry - 0x1D4, game::exe::fn::input::get, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xE83);  // InputManager_GetSingleton
    edx = memory<u32>(eax + 4);
    { const u32 bits = memory<u32>(edx + 0x20F4); x0 = {}; x0.u[0] = bits; }
    word1C0 = x0.u[0];
    enter(c, entry - 0x1D4, game::exe::fn::input::get, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xE99);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    { const u32 bits = memory<u32>(eax + 0x1F14); x0 = {}; x0.u[0] = bits; }
    word1B4 = x0.u[0];
    enter(c, entry - 0x1D4, game::exe::fn::input::get, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xEAF);  // InputManager_GetSingleton
    { const u8 left = memory<u8>(esi + 0x9C), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = memory<u32>(eax + 4);
    { const u32 bits = memory<u32>(ecx + 0x1F44); x0 = {}; x0.u[0] = bits; }
    word1B8 = x0.u[0];
    if (zero) goto at60BACE;
    ecx = memory<u32>(game::exe::var::playerObject);
    if (ecx == 0) goto at60BACE;
    enter(c, entry - 0x1D4, game::exe::fn::ai::BSP_ControlledTarget, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xED8);  // ControlledTarget
    if (eax == 0) goto at60BACE;
    ecx = memory<u32>(game::exe::var::playerObject);
    enter(c, entry - 0x1D4, game::exe::fn::ai::BSP_ControlledTarget, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xEE7);  // ControlledTarget
    if (eax != memory<u32>(game::exe::var::playerObject)) goto at60BACE;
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
    enter(c, entry - 0x1E0, game::exe::fn::other::BSP_AxisFilter_Step, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xF26);  // AxisFilter_Step
    ecx = memory<u32>(esi + 0xEC);
    part<float>(word1B4, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    part<float>(word1D8, 0) = float(fpu.pop());
    fpu.push(part<float>(word1B8, 0));
    part<float>(word1DC, 0) = float(fpu.pop());
    fpu.push(part<float>(word1C0, 0));
    part<float>(word1E0, 0) = float(fpu.pop());
    enter(c, entry - 0x1E0, game::exe::fn::other::BSP_AxisFilter_Step, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xF52);  // AxisFilter_Step
    ecx = memory<u32>(esi + 0xB8);
    part<float>(word1B8, 0) = float(fpu.pop());
    word1D8 = 0;
    enter(c, entry - 0x1D8, game::exe::fn::planes::canDrop, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xF63);  // Unit_CanDropOrdnance
    ecx = esi;
    enter(c, entry - 0x1D4, game::exe::fn::planes::BSP_PlaneHudScreen_GetCockpitViewFlag, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xF6A);  // PlaneHudScreen_GetCockpitViewFlag
    if (eax != 0) goto at60BB48;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    goto at60BB55;
at60BB48:
    enter(c, entry - 0x1D4, game::exe::fn::settings::tuning, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xF7D);  // GameTuning_GetSingleton
    { const u32 bits = memory<u32>(eax + 0x680); x0 = {}; x0.u[0] = bits; }
at60BB55:
    ecx = esi;
    word1C4 = x0.u[0];
    enter(c, entry - 0x1D4, game::exe::fn::planes::BSP_PlaneHudScreen_GetCockpitViewFlag, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xF92);  // PlaneHudScreen_GetCockpitViewFlag
    if (eax != 0) goto at60BB70;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    goto at60BB7D;
at60BB70:
    enter(c, entry - 0x1D4, game::exe::fn::settings::tuning, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xFA5);  // GameTuning_GetSingleton
    { const u32 bits = memory<u32>(eax + 0x67C); x0 = {}; x0.u[0] = bits; }
at60BB7D:
    fpu.push(part<float>(word1C4, 0));
    word1C0 = x0.u[0];
    fpu[0] = fpu.mul(fpu[0], part<float>(word1B4, 0));
    part<float>(word180, 0) = float(fpu.pop());
    fpu.push(part<float>(word1C0, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(word1B8, 0));
    part<float>(word184, 0) = float(fpu.pop());
    enter(c, entry - 0x1D4, game::exe::fn::other::BSP_PriorityLists_GetTopPopulatedLevel, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xFD0);  // PriorityLists_GetTopPopulatedLevel
    if (s32(eax) <= 1) goto at60BBAE;
    memory<u8>(game::exe::var::data::data_E19694) = u8(1);
    goto at60BBDC;
at60BBAE:
    if (memory<u8>(game::exe::var::data::data_E19694) == 0) goto at60BBDC;
    ecx = memory<u32>(game::exe::var::theGame);
    word1D8 = 0xA3u;
    enter(c, entry - 0x1D8, game::exe::fn::camera::BSP_InputManager_GetActionHoldTime, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0xFF7);  // InputManager_GetActionHoldTime
    fpu.push(0.0);
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; } fpu.drop();
     fpu.drop();
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    if (even((high(eax) & 0x44u))) goto at60BBDC;
    memory<u8>(game::exe::var::data::data_E19694) = u8(0);
at60BBDC:
    enter(c, entry - 0x1D4, game::exe::fn::input::get, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x1011);  // InputManager_GetSingleton
    ecx = memory<u32>(eax + 4);
    ecx += 0x1E90u;
    enter(c, entry - 0x1D4, game::exe::fn::input::hasScaledBinding, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x101F);  // InputAction_AnyBindingForcesUnitScale
    setLow(ebx, u8(eax));
    part<u8>(word19C, 3) = u8(u8(ebx));
    enter(c, entry - 0x1D4, game::exe::fn::input::get, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x102A);  // InputManager_GetSingleton
    ecx = memory<u32>(eax + 4);
    ecx += 0x1E90u;
    enter(c, entry - 0x1D4, game::exe::fn::camera::BSP_InputAction_HasDeviceQuery1C, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x1038);  // InputAction_HasDeviceQuery1C
    if (u8(eax) != 0) goto at60BC48;
    if (u8(ebx) != 0) goto at60BC48;
    part<u8>(word1A4, 3) = u8(u8(eax));
at60BC14:
    ecx = memory<u32>(game::exe::var::theGame);
    word1D8 = 0xA3u;
    enter(c, entry - 0x1D8, game::exe::fn::camera::BSP_InputManager_IsActionEnabled, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x1054);  // InputManager_IsActionEnabled
    part<u8>(word1C4, 0) = u8(u8(eax));
at60BC28:
    setLow(eax, memory<u8>(game::exe::var::data::data_E19694));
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
    ecx = memory<u32>(game::exe::var::theGame);
    word1D8 = 0xA3u;
    enter(c, entry - 0x1D8, game::exe::fn::camera::BSP_InputManager_GetActionHoldTime, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x1098);  // InputManager_GetActionHoldTime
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
    enter(c, entry - 0x1D8, game::exe::fn::unit::isLocalPlayersRole, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x10D8);  // UnitInstance_IsLocalPlayerRole
    if (u8(eax) == 0) goto at60BCCC;
    ecx = memory<u32>(esi + 0xB8);
    word1D8 = 1;
    enter(c, entry - 0x1D8, game::exe::fn::unit::isLocalPlayersRole, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x10E9);  // UnitInstance_IsLocalPlayerRole
    if (u8(eax) != 0) goto at60BCCC;
    ecx = memory<u32>(esi + 0xB8);
    word1D8 = 1;
    word1DC = 2;
    enter(c, entry - 0x1DC, game::exe::fn::message::sendRole, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x10FC);  // UnitInstance_SendRoleTransfer
at60BCCC:
    edx = memory<u32>(esi + 0xB8);
    fpu.push(memory<float>(edx + 0x9F0));
    eax = memory<u32>(game::exe::var::theGame);
    { const u8 left = memory<u8>(eax + 0x634), right = 0, result = u8(left - right); zero = result == 0; }
    part<float>(word1B4, 0) = float(fpu.pop());
    fpu.push(part<float>(word1B4, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    part<float>(word1BC, 0) = float(fpu.pop());
    if (!zero) goto at60BD04;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= part<float>(word1A8, 0);
    goto at60BD07;
at60BD04:
    x0 = {};
at60BD07:
    { const u8 left = memory<u8>(esi + 0x9C), right = 0, result = u8(left - right); zero = result == 0; }
    word1B8 = x0.u[0];
    if (zero) goto at60BD7C;
    ecx = memory<u32>(game::exe::var::playerObject);
    if (ecx == 0) goto at60BEF0;
    enter(c, entry - 0x1D4, game::exe::fn::ai::BSP_ControlledTarget, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x1159);  // ControlledTarget
    if (eax == 0) goto at60BEF0;
    ecx = memory<u32>(game::exe::var::playerObject);
    enter(c, entry - 0x1D4, game::exe::fn::ai::BSP_ControlledTarget, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x116C);  // ControlledTarget
    ecx = memory<u32>(game::exe::var::playerObject);
    if (eax == ecx) goto at60BEF0;
    enter(c, entry - 0x1D4, game::exe::fn::ai::BSP_ControlledTarget, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x117F);  // ControlledTarget
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x5C);
    word1D8 = 5;
    enter(c, entry - 0x1D8, eax, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x118A);
    if (u8(eax) != 0) goto at60BD7C;
    ecx = memory<u32>(game::exe::var::playerObject);
    enter(c, entry - 0x1D4, game::exe::fn::ai::BSP_ControlledTarget, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x1199);  // ControlledTarget
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x5C);
    word1D8 = 0x18u;
    enter(c, entry - 0x1D8, eax, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x11A4);
    if (u8(eax) == 0) goto at60BEF0;
at60BD7C:
    ecx = memory<u32>(game::exe::var::theGame);
    word1D8 = 0xA4u;
    enter(c, entry - 0x1D8, game::exe::fn::camera::BSP_InputManager_GetActionHoldTime, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x11BC);  // InputManager_GetActionHoldTime
    fpu[0] = fpu.mul(fpu[0], part<float>(word1C0, 0));
    eax = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(eax + 0xC0);
    { const u8 left = memory<u8>(ecx + 4), right = 0, result = u8(left - right); zero = result == 0; }
    part<float>(word1B4, 0) = float(fpu.pop());
    if (!zero) goto at60BDB4;
    ecx = memory<u32>(eax + 0xBC);
    enter(c, entry - 0x1D4, game::exe::fn::shared::fn_6529E0, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x11E0);
    if (u8(eax) == 0) goto at60BDD6;
at60BDB4:
    eax = memory<u32>(game::exe::var::menus::options);
    if (eax == 0) goto at60BDD6;
    if (memory<u32>(eax + 0x40) == 0) goto at60BDD6;
    ecx = memory<u32>(eax + 0x40);
    word1D8 = 0;
    enter(c, entry - 0x1D8, game::exe::fn::other::BSP_BitFlagSet_TestFlag, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x11FD);  // BitFlagSet_TestFlag
    if (u8(eax) == 0) goto at60BDD6;
    x0 = {};
    goto at60BDDC;
at60BDD6:
    { const u32 bits = word1B4; x0 = {}; x0.u[0] = bits; }
at60BDDC:
    setLow(ecx, part<u8>(word1A4, 3));
    if (u8(ecx) != 0) goto at60BE6E;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x2 = {}; x2.u[0] = bits; }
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
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEC9E0));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    goto at60BEEC;
at60BEA6:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= part<float>(word1A8, 0);
    { const double left = x0.f[0], right = memory<float>(game::exe::var::rdata::rdata_CE69D0); carry = !(left >= right); zero = sameOrUnordered(left, right); }
    word1B4 = x0.u[0];
    if (carry || zero) goto at60BF28;
    fpu.push(part<float>(word1B4, 0));
    part<float>(word1D8, 0) = float(fpu.pop());
    fpu.push(1.0);
    part<float>(word1DC, 0) = float(fpu[0]);
    part<float>(word1E0, 0) = float(fpu.pop());
    fpu.push(0.0);
    part<float>(word1E4, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE69D0));
    part<float>(word1E8, 0) = float(fpu.pop());
    enter(c, entry - 0x1E8, game::exe::fn::math::rampThroughTwo, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x131C);  // Math_InterpolateClamped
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
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    if (!(x0.f[0] > x1.f[0])) goto at60BF64;
    word1BC = x1.u[0];
at60BF64:
    fpu.push(part<float>(word1BC, 0));
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    part<float>(word1B4, 0) = float(fpu.pop());
    fpu.push(part<float>(word1B4, 0));
    ecx = memory<u32>(game::exe::var::theGame);
    word1D8 = 0xAAu;
    part<float>(word17C, 0) = float(fpu.pop());
    enter(c, entry - 0x1D8, game::exe::fn::camera::BSP_InputManager_IsActionHeld, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x13B9);  // InputManager_IsActionHeld
    ecx = memory<u32>(esi + 0xB8);
    word1D8 = 0;
    part<u8>(word174, 0) = u8(u8(eax));
    enter(c, entry - 0x1D8, game::exe::fn::unit::isLocalPlayersRole, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x13CA);  // UnitInstance_IsLocalPlayerRole
    if (u8(eax) == 0) goto at60C0A1;
    ecx = memory<u32>(esi + 0xB8);
    word1D8 = 1;
    enter(c, entry - 0x1D8, game::exe::fn::unit::isLocalPlayersRole, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x13DF);  // UnitInstance_IsLocalPlayerRole
    if (u8(eax) != 0) goto at60C0A1;
    ecx = memory<u32>(game::exe::var::theGame);
    word1D8 = 0xAEu;
    enter(c, entry - 0x1D8, game::exe::fn::camera::BSP_InputManager_WasActionPressed, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x13F7);  // InputManager_WasActionPressed
    if (u8(eax) != 0) goto at60C08B;
    ecx = memory<u32>(game::exe::var::theGame);
    word1D8 = 0xAFu;
    enter(c, entry - 0x1D8, game::exe::fn::camera::BSP_InputManager_WasActionPressed, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x140F);  // InputManager_WasActionPressed
    if (u8(eax) != 0) goto at60C08B;
    ecx = memory<u32>(game::exe::var::theGame);
    word1D8 = 0xA5u;
    enter(c, entry - 0x1D8, game::exe::fn::camera::BSP_InputManager_WasActionPressed, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x1427);  // InputManager_WasActionPressed
    if (u8(eax) != 0) goto at60C08B;
    ecx = memory<u32>(game::exe::var::theGame);
    word1D8 = 0xA6u;
    enter(c, entry - 0x1D8, game::exe::fn::camera::BSP_InputManager_WasActionPressed, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x143F);  // InputManager_WasActionPressed
    if (u8(eax) != 0) goto at60C08B;
    ecx = memory<u32>(game::exe::var::theGame);
    word1D8 = 0xA3u;
    enter(c, entry - 0x1D8, game::exe::fn::camera::BSP_InputManager_WasActionPressed, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x1453);  // InputManager_WasActionPressed
    if (u8(eax) != 0) goto at60C08B;
    ecx = memory<u32>(game::exe::var::theGame);
    word1D8 = 0xAAu;
    enter(c, entry - 0x1D8, game::exe::fn::camera::BSP_InputManager_WasActionPressed, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x1467);  // InputManager_WasActionPressed
    if (u8(eax) != 0) goto at60C08B;
    ecx = memory<u32>(game::exe::var::theGame);
    word1D8 = 0xA4u;
    enter(c, entry - 0x1D8, game::exe::fn::camera::BSP_InputManager_WasActionPressed, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x147B);  // InputManager_WasActionPressed
    if (u8(eax) != 0) goto at60C08B;
    ecx = memory<u32>(game::exe::var::theGame);
    word1D8 = 0xA9u;
    enter(c, entry - 0x1D8, game::exe::fn::camera::BSP_InputManager_WasActionPressed, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x148F);  // InputManager_WasActionPressed
    if (u8(eax) != 0) goto at60C08B;
    ecx = memory<u32>(game::exe::var::theGame);
    word1D8 = 0xA8u;
    enter(c, entry - 0x1D8, game::exe::fn::camera::BSP_InputManager_WasActionPressed, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x14A3);  // InputManager_WasActionPressed
    if (u8(eax) != 0) goto at60C08B;
    ecx = memory<u32>(game::exe::var::theGame);
    word1D8 = 0xA7u;
    enter(c, entry - 0x1D8, game::exe::fn::camera::BSP_InputManager_WasActionPressed, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x14B7);  // InputManager_WasActionPressed
    if (u8(eax) == 0) goto at60C0A1;
at60C08B:
    ecx = memory<u32>(esi + 0xB8);
    word1D8 = 1;
    word1DC = 2;
    enter(c, entry - 0x1DC, game::exe::fn::message::sendRole, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x14CA);  // UnitInstance_SendRoleTransfer
    memory<u8>(esi + 0x10C) = u8(0);
at60C0A1:
    ecx = memory<u32>(esi + 0xB8);
    word1D8 = 1;
    enter(c, entry - 0x1D8, game::exe::fn::unit::isLocalPlayersRole, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x14DE);  // UnitInstance_IsLocalPlayerRole
    if (u8(eax) == 0) goto at60C0C0;
    eax = entry - 0x188;
    word1D8 = eax;
    ecx = esi;
    enter(c, entry - 0x1D8, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x14EE);  // PlaneHudScreen_UpdateBombFire
    goto at60C0CC;
at60C0C0:
    memory<u8>(esi + 0xBC) = u8(0);
    part<u8>(word174, 2) = u8(0);
at60C0CC:
    ecx = memory<u32>(esi + 0xB8);
    word1D8 = 1;
    enter(c, entry - 0x1D8, game::exe::fn::unit::isLocalPlayersRole, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x1509);  // UnitInstance_IsLocalPlayerRole
    if (u8(eax) == 0) goto at60C230;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0xB8);
    word1C4 = x0.u[0];
    enter(c, entry - 0x1D4, game::exe::fn::entity::worldPosition, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x152A);  // EntityPose_GetWorldPositionRefreshed
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3850); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(eax + 4))) goto at60C152;
    enter(c, entry - 0x1D4, game::exe::fn::settings::tuning, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x153D);  // GameTuning_GetSingleton
    ecx = memory<u32>(esi + 0xB8);
    fpu.push(memory<float>(ecx + 0xC64));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= memory<float>(eax + 0x2B8);
    part<float>(word1D8, 0) = float(fpu.pop());
    fpu.push(0.0);
    part<float>(word1DC, 0) = float(fpu[0]);
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    word1E0 = x0.u[0];
    part<float>(word1E4, 0) = float(fpu.pop());
    part<float>(word1E8, 0) = float(fpu.pop());
    enter(c, entry - 0x1E8, game::exe::fn::math::rampThroughTwo, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x157E);  // Math_InterpolateClamped
    part<float>(word1C4, 0) = float(fpu.pop());
at60C152:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    edx = entry - 0x1B4;
    word1B4 = x0.u[0];
    x0 = {};
    word1D8 = edx;
    edx = entry - 0x1C0;
    ecx = entry - 0x17C;
    word1C0 = x0.u[0];
    enter(c, entry - 0x1D8, game::exe::fn::other::BSP_Math_ClampInPlace, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x15AB);  // Math_ClampInPlace
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    eax = entry - 0x1B4;
    word1B4 = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x0 = {}; x0.u[0] = bits; }
    word1D8 = eax;
    edx = entry - 0x1C0;
    ecx = entry - 0x188;
    word1C0 = x0.u[0];
    enter(c, entry - 0x1D8, game::exe::fn::other::BSP_Math_ClampInPlace, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x15D9);  // Math_ClampInPlace
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    ecx = entry - 0x1B4;
    word1B4 = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x0 = {}; x0.u[0] = bits; }
    word1D8 = ecx;
    edx = entry - 0x1C0;
    ecx = entry - 0x180;
    word1C0 = x0.u[0];
    enter(c, entry - 0x1D8, game::exe::fn::other::BSP_Math_ClampInPlace, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x1607);  // Math_ClampInPlace
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    edx = entry - 0x1B4;
    word1D8 = edx;
    edx = entry - 0x1C4;
    ecx = entry - 0x184;
    word1B4 = x0.u[0];
    enter(c, entry - 0x1D8, game::exe::fn::other::BSP_Math_ClampInPlace, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x1627);  // Math_ClampInPlace
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    eax = entry - 0x1B4;
    word1B4 = x0.u[0];
    x0 = {};
    word1D8 = eax;
    edx = entry - 0x1C4;
    ecx = entry - 0x178;
    word1C4 = x0.u[0];
    enter(c, entry - 0x1D8, game::exe::fn::other::BSP_Math_ClampInPlace, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x1650);  // Math_ClampInPlace
    ecx = entry - 0x188;
    word1D8 = ecx;
    ecx = memory<u32>(esi + 0xB8);
    enter(c, entry - 0x1D8, game::exe::fn::planes::BSP_Plane_SetPilotCommandBlock, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x1660);  // Plane_SetPilotCommandBlock
at60C230:
    { const u32 bits = memory<u32>(esi + 0xCC); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = memory<float>(game::exe::var::rdata::rdata_D7A218); carry = !(left >= right); zero = sameOrUnordered(left, right); }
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
    enter(c, entry - 0x1D8, eax, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x16BC);
    if (u8(eax) == 0) goto at60C2DE;
    ecx = memory<u32>(esi + 0xB8);
    enter(c, entry - 0x1D4, game::exe::fn::planes::firstBomb, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x16CB);  // WeaponController_FirstBombClass
    edi = eax;
    if (edi == 0) goto at60C2DE;
    if (memory<u8>(edi + 0x5C) == 0) goto at60C2DE;
    ecx = memory<u32>(esi + 0xB8);
    enter(c, entry - 0x1D4, game::exe::fn::weapons::BSP_WeaponController_TotalBombRounds, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x16E2);  // WeaponController_TotalBombRounds
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3E18));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at60C2DE;
    word1D8 = edi;
    ecx = esi + 0xD0;
    enter(c, entry - 0x1D8, game::exe::fn::other::BSP_ObserverRef_Set_0042ECA0, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x16FC);  // ObserverRef_Set_0042ECA0
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A238); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0xCC) = x0.u[0];
    goto at60C33E;
at60C2DE:
    ecx = memory<u32>(esi + 0xE4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x108);
    enter(c, entry - 0x1D4, eax, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x171E);
    if (eax == 0) goto at60C32D;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x38);
    enter(c, entry - 0x1D4, eax, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x172B);
    if (u8(eax) == 0) goto at60C32D;
    ecx = memory<u32>(game::exe::var::view);
    edx = memory<u32>(ecx + 0xBC);
    if (memory<u8>(edx + 5) != 0) goto at60C32D;
    eax = memory<u32>(ecx + 0xC0);
    if (memory<u8>(eax + 5) != 0) goto at60C32D;
    edx = memory<u32>(esi + 0xE4);
    word1D8 = edx;
    word1DC = 0x26u;
    enter(c, entry - 0x1DC, game::exe::fn::screen::open, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x175B);  // FrontEndManager_PushInterfaceRequest
    goto at60C33E;
at60C32D:
    enter(c, entry - 0x1D4, game::exe::fn::settings::get, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x1762);  // GameSettings_GetSingleton
    fpu.push(memory<float>(eax + 0x460));
    memory<float>(esi + 0xCC) = float(fpu.pop());
at60C33E:
    ecx = memory<u8>(esi + 0xBD);
    fpu.push(part<float>(arg1, 0));
    eax = word1A0;
    edx = memory<u32>(game::exe::var::view);
    word1D8 = eax;
    word1DC = ecx;
    word1E0 = ecx;
    ecx = memory<u32>(edx + 0x68);
    part<float>(word1E0, 0) = float(fpu.pop());
    enter(c, entry - 0x1E0, game::exe::fn::plane::instruments, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x1794);  // HudPlaneScreen_UpdateInstruments
    ecx = memory<u32>(esi + 0xB8);
    if (ecx == 0) goto at60C591;
    eax = memory<u32>(game::exe::var::theGame);
    if (eax == 0) goto at60C591;
    if (memory<u32>(eax + 0x19FC) == 0) goto at60C591;
    { const u32 bits = arg1; x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_D7A218))) goto at60C591;
    eax = memory<u32>(eax + 0x19FC);
    { const u32 bits = bitsOf(optics::camera(x32::gp(eax)).angle); x0 = {}; x0.u[0] = bits; }
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x204);
    word1C4 = x0.u[0];
    enter(c, entry - 0x1D4, eax, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x17F0);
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
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEF290));
    part<float>(word1BC, 0) = float(fpu.pop());
at60C413:
    enter(c, entry - 0x1D4, game::exe::fn::settings::tuning, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x1848);  // GameTuning_GetSingleton
    edi = eax;
    enter(c, entry - 0x1D4, game::exe::fn::settings::tuning, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x184F);  // GameTuning_GetSingleton
    edi += 0xBCu;
    word1D8 = edi;
    edx = eax + 0xB8;
    ecx = entry - 0x1BC;
    enter(c, entry - 0x1D8, game::exe::fn::other::BSP_Float_ClampByPointer, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x1865);  // Float_ClampByPointer
    part<float>(word1BC, 0) = float(fpu.pop());
    enter(c, entry - 0x1D4, game::exe::fn::settings::tuning, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x186E);  // GameTuning_GetSingleton
    edi = eax;
    enter(c, entry - 0x1D4, game::exe::fn::settings::tuning, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x1875);  // GameTuning_GetSingleton
    ebp = eax;
    enter(c, entry - 0x1D4, game::exe::fn::settings::tuning, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x187C);  // GameTuning_GetSingleton
    fpu.push(part<float>(word1BC, 0));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0xB8));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D28));
    fpu.push(memory<float>(ebp + 0xBC));
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax + 0xB8));
    fpu[1] = fpu.div(fpu[1], fpu[0]); fpu.drop();
    part<float>(word1A0, 0) = float(fpu.pop());
    fpu.push(part<float>(word1A0, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(word198, 0) = float(fpu.pop());
    enter(c, entry - 0x1D4, game::exe::fn::settings::tuning, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x18AD);  // GameTuning_GetSingleton
    ebp = eax;
    enter(c, entry - 0x1D4, game::exe::fn::settings::tuning, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x18B4);  // GameTuning_GetSingleton
    ebx = eax;
    enter(c, entry - 0x1D4, game::exe::fn::settings::tuning, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x18BB);  // GameTuning_GetSingleton
    word1A0 = eax;
    enter(c, entry - 0x1D4, game::exe::fn::settings::tuning, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x18C4);  // GameTuning_GetSingleton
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
    enter(c, entry - 0x1EC, game::exe::fn::math::rampThroughTwo, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x1910);  // Math_InterpolateClamped
    fpu[0] = fpu.mul(fpu[0], part<float>(word1C4, 0));
    word1DC = ecx;
    ecx = edi;
    part<float>(word1A0, 0) = float(fpu.pop());
    fpu.push(part<float>(word1A0, 0));
    part<float>(word1DC, 0) = float(fpu.pop());
    enter(c, entry - 0x1DC, game::exe::fn::math::stepTowards, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x1927);  // Math_StepTowards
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
    edx = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(edx + 0x19FC);
    part<float>(word1D8, 0) = float(fpu.pop());
    enter(c, entry - 0x1D8, game::exe::fn::camera::setValue1C4, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update + 0x1969);  // Camera_SetFieldOfView
    edi = memory<u32>(esi + 0x94);
    if (edi == 0) goto at60C591;
    fpu.push(memory<float>(esi + 0x80));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    part<float>(word198, 0) = float(fpu.pop());
    fpu.push(part<float>(word198, 0));
    fpu[0] = std::tan(fpu[0]);  // tan
    part<float>(word198, 0) = float(fpu.pop());
    fpu.push(part<float>(word198, 0));
    part<float>(word1A0, 0) = float(fpu.pop());
    fpu.push(part<float>(word1C4, 0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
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
    {s32(game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update), "auto_effects", "HudPlaneEffectsScreen_Update", enter_60ABD0},
};
const bool installed = install(rows);
}  // namespace
}
