// xscript7d1f70f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript7d1f70f_calls.h"
#include "../auto/plain_support.h"

namespace game::xscript7d1f70f {
namespace {
// 7D1F70
// to be polished: plain form, because: plain form asked for
void patch12523A2_7D1F70(Cpu& c);
void patch125255A_7D1F70(Cpu& c);
// a patch of ours
void patch12523A2_7D1F70(Cpu& c) {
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
void patch125255A_7D1F70(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    esp -= 0xCu;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    push(c, edi);
    push(c, memory<u32>(esp + 0x20));
    eax = 0x870CD0u;
    enter(c, esp, eax, 0x125256Cu);
    push(c, 4);
    memory<u32>(esp + 0x14) = eax;
    esi = 0x384u;
    edi = 0;
    ebp = 0x870CD0u;
    ebx = pop(c);
at125257F:
    ecx = esi;
    enterPatch(c, esp, patch12523A2_7D1F70, 0x1252586u);
    if (eax != 0) goto at12525ED;
    if (memory<u8>(esi + 0x1252D21) != u8(eax)) goto at12525CD;
    push(c, memory<u32>(edi + 0x1252050));
    eax = memory<u32>(0xCE2120u);
    enter(c, esp, eax, 0x125259Fu);
    if (eax == 0xFFFFFFFFu) goto at12525ED;
    eax = memory<u32>(edi + 0x125203C);
    memory<u32>(esp + 0x18) = eax;
    eax = esp + 0x14;
    push(c, eax);
    eax = 0x871750u;
    memory<u32>(esp + 0x18) = 1;
    enter(c, esp, eax, 0x12525C2u);
    if (eax != esi) goto at12525ED;
    memory<u8>(esi + 0x1252D21) = u8(1);
at12525CD:
    push(c, 1);
    edx = esi;
    memory<u32>(esp + 0x24) = 0;
    ecx = esp + 0x24;
    enter(c, esp, ebp, 0x12525DFu);
    eax = memory<u32>(esp + 0x20);
    if (eax == 0) goto at12525ED;
    memory<u32>(edi + 0x125306C) = eax;
at12525ED:
    ++esi;
    edi += 4;
    ebx -= 1;
    if (ebx != 0) goto at125257F;
    eax = memory<u32>(esp + 0x10);
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp += 0xCu;
    c.esp = esp + 8; return;
}
void enter_7D1F70(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word50 = memory<u32>(entry - 0x50), &wordF4 = memory<u32>(entry - 0xF4), &word100 = memory<u32>(entry - 0x100), &word134 = memory<u32>(entry - 0x134);
    u32 &word138 = memory<u32>(entry - 0x138), &word13C = memory<u32>(entry - 0x13C), &word154 = memory<u32>(entry - 0x154), &word158 = memory<u32>(entry - 0x158);
    u32 &word15C = memory<u32>(entry - 0x15C), &word160 = memory<u32>(entry - 0x160), &word164 = memory<u32>(entry - 0x164), &word168 = memory<u32>(entry - 0x168);
    u32 &word16C = memory<u32>(entry - 0x16C), &word170 = memory<u32>(entry - 0x170), &word174 = memory<u32>(entry - 0x174);
    word4 = 0xFFFFFFFFu;
    word8 = 0xC8D5C9u;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word15C = ebx;
    word160 = ebp;
    word164 = esi;
    word168 = edi;
    edi = arg1;
    ebx = 0;
    word16C = edi;
    esi = ecx;
    word158 = ebx;
    enter(c, entry - 0x16C, 0x960230u, 0x7D1FA4u);  // VehicleClass_ReadLuaFields
    word16C = 0xD06528u;  // "ShortName"
    eax = entry - 0x150;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D1FB5u);  // LuaObject_GetByName
    word16C = 0xCE3A0Cu;
    ecx = entry - 0x13C;
    word170 = ecx;
    ecx = eax;
    word4 = ebx;
    enter(c, entry - 0x170, 0xB685C0u, 0x7D1FCDu);  // LuaObject_ConstructStringOrDefault
    ebp = eax;
    ebx = esi + 0x138;
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(1);
    if (zero) goto at7D2007;
    eax = memory<u32>(ebp);
    word16C = 1;
    word170 = eax;
    ecx = ebx;
    enter(c, entry - 0x170, 0x41DD40u, 0x7D1FEEu);  // NativeString_Resize
    if (memory<u32>(ebp) == 0) goto at7D2007;
    eax = memory<u32>(ebx);
    edx = memory<u32>(ebp + 4);
    word16C = eax;
    eax = memory<u32>(ebx + 4);
    word170 = edx;
    word174 = eax;
    enter(c, entry - 0x174, 0xBF7680u, 0x7D2004u);  // _memcpy
at7D2007:
    ecx = word138;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0);
    if (zero) goto at7D202E;
    eax = word13C;
    word16C = 1;
    eax += 1;
    word170 = eax;
    word174 = ecx;
    enter(c, entry - 0x174, 0x419CC0u, 0x7D2027u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x174, 0xBD1510u, 0x7D202Eu);  // SizedStoragePool_ReturnBlock
at7D202E:
    ebp |= 0xFFFFFFFFu;
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D2041u);  // LuaObject_Destruct
    word16C = 0xD0651Cu;  // "NumEngines"
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D2052u);  // LuaObject_GetByName
    ecx = eax;
    word4 = 2;
    enter(c, entry - 0x168, 0xB66270u, 0x7D2064u);  // LuaObject_GetNumber
    eax = truncated(fpu.pop());  // to a whole number
    ecx = entry - 0x150;
    memory<u32>(esi + 0x140) = eax;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D207Fu);  // LuaObject_Destruct
    word16C = 0xD06510u;  // "JetEngines"
    edx = entry - 0x150;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D2090u);  // LuaObject_GetByName
    word16C = 0;
    ecx = eax;
    word4 = 3;
    enter(c, entry - 0x16C, 0xB662F0u, 0x7D20A4u);  // LuaReference_GetBooleanOrDefault
    ecx = entry - 0x150;
    memory<u8>(esi + 0x144) = u8(u8(eax));
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D20BAu);  // LuaObject_Destruct
    word16C = 0xD06508u;  // "Accel"
    eax = entry - 0x150;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D20CBu);  // LuaObject_GetByName
    ecx = eax;
    word4 = 4;
    enter(c, entry - 0x168, 0xB66270u, 0x7D20DDu);  // LuaObject_GetNumber
    memory<float>(esi + 0x164) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D20F3u);  // LuaObject_Destruct
    enter(c, entry - 0x168, 0x42E740u, 0x7D20F8u);  // GameTuning_GetSingleton
    { const u32 bits = memory<u32>(eax + 0x31C); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(0xD7A24Cu))) goto at7D212F;
    enter(c, entry - 0x168, 0x42E740u, 0x7D210Eu);  // GameTuning_GetSingleton
    ebx = eax;
    enter(c, entry - 0x168, 0x42E740u, 0x7D2115u);  // GameTuning_GetSingleton
    fpu.push(memory<float>(eax + 0x320));
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebx + 0x31C));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0x164));
    memory<float>(esi + 0x164) = float(fpu.pop());
    goto at7D2144;
at7D212F:
    enter(c, entry - 0x168, 0x42E740u, 0x7D2134u);  // GameTuning_GetSingleton
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x31C) = x0.u[0];
at7D2144:
    word16C = 0xD06500u;  // "YDrag"
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D2155u);  // LuaObject_GetByName
    ecx = eax;
    word4 = 5;
    enter(c, entry - 0x168, 0xB66270u, 0x7D2167u);  // LuaObject_GetNumber
    memory<float>(esi + 0x170) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D217Du);  // LuaObject_Destruct
    word16C = 0xD064F8u;  // "XDrag"
    edx = entry - 0x150;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D218Eu);  // LuaObject_GetByName
    ecx = eax;
    word4 = 6;
    enter(c, entry - 0x168, 0xB66270u, 0x7D21A0u);  // LuaObject_GetNumber
    memory<float>(esi + 0x174) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D21B6u);  // LuaObject_Destruct
    word16C = 0xD064ECu;  // "ExtRotAccel"
    eax = entry - 0x150;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D21C7u);  // LuaObject_GetByName
    ecx = eax;
    word4 = 7;
    enter(c, entry - 0x168, 0xB66270u, 0x7D21D9u);  // LuaObject_GetNumber
    memory<float>(esi + 0x178) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D21EFu);  // LuaObject_Destruct
    word16C = 0xD064DCu;  // "StallRotAccel"
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D2200u);  // LuaObject_GetByName
    ecx = eax;
    word4 = 8;
    enter(c, entry - 0x168, 0xB66270u, 0x7D2212u);  // LuaObject_GetNumber
    memory<float>(esi + 0x17C) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D2228u);  // LuaObject_Destruct
    word16C = 0xD064CCu;  // "WaterRotAccel"
    edx = entry - 0x150;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D2239u);  // LuaObject_GetByName
    ecx = eax;
    word4 = 9;
    enter(c, entry - 0x168, 0xB66270u, 0x7D224Bu);  // LuaObject_GetNumber
    memory<float>(esi + 0x180) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D2261u);  // LuaObject_Destruct
    word16C = 0xD064BCu;  // "AirBrakeDrag"
    eax = entry - 0x150;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D2272u);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0xAu;
    enter(c, entry - 0x168, 0xB66270u, 0x7D2284u);  // LuaObject_GetNumber
    memory<float>(esi + 0x1DC) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D229Au);  // LuaObject_Destruct
    word16C = 0xD064B0u;  // "WheelBrake"
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D22ABu);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0xBu;
    enter(c, entry - 0x168, 0xB66270u, 0x7D22BDu);  // LuaObject_GetNumber
    memory<float>(esi + 0x1E0) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D22D3u);  // LuaObject_Destruct
    word16C = 0xD0649Cu;  // "BombControlLimit"
    edx = entry - 0x150;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D22E4u);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0xCu;
    enter(c, entry - 0x168, 0xB66270u, 0x7D22F6u);  // LuaObject_GetNumber
    memory<float>(esi + 0x15C) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D230Cu);  // LuaObject_Destruct
    word16C = 0xD06490u;  // "BombDelay"
    eax = entry - 0x150;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D231Du);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0xDu;
    enter(c, entry - 0x168, 0xB66270u, 0x7D232Fu);  // LuaObject_GetNumber
    memory<float>(esi + 0x1F4) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D2345u);  // LuaObject_Destruct
    word16C = 0xD06484u;  // "StallSpd"
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D2356u);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0xEu;
    enter(c, entry - 0x168, 0xB66270u, 0x7D2368u);  // LuaObject_GetNumber
    memory<float>(esi + 0x184) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D237Eu);  // LuaObject_Destruct
    word16C = 0xD0647Cu;  // "MaxSpd"
    edx = entry - 0x150;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D238Fu);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0xFu;
    enter(c, entry - 0x168, 0xB66270u, 0x7D23A1u);  // LuaObject_GetNumber
    memory<float>(esi + 0x188) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D23B7u);  // LuaObject_Destruct
    word16C = 0xD06470u;  // "TravelSpeed"
    eax = entry - 0x150;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D23C8u);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x10u;
    enter(c, entry - 0x168, 0xB66270u, 0x7D23DAu);  // LuaObject_GetNumber
    memory<float>(esi + 0x18C) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D23F0u);  // LuaObject_Destruct
    enter(c, entry - 0x168, 0x42E740u, 0x7D23F5u);  // GameTuning_GetSingleton
    fpu.push(memory<float>(eax + 0x334));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0x18C));
    word16C = 0xD06464u;  // "SwimHeight"
    ecx = entry - 0x150;
    memory<float>(esi + 0x190) = float(fpu.pop());
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D2418u);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x11u;
    enter(c, entry - 0x168, 0xB66270u, 0x7D242Au);  // LuaObject_GetNumber
    memory<float>(esi + 0x194) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D2440u);  // LuaObject_Destruct
    word16C = 0xD06458u;  // "MinWaterSpd"
    edx = entry - 0x150;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D2451u);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x12u;
    enter(c, entry - 0x168, 0xB66270u, 0x7D2463u);  // LuaObject_GetNumber
    memory<float>(esi + 0x198) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D2479u);  // LuaObject_Destruct
    word16C = 0xD0644Cu;  // "MaxWaterSpd"
    eax = entry - 0x150;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D248Au);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x13u;
    enter(c, entry - 0x168, 0xB66270u, 0x7D249Cu);  // LuaObject_GetNumber
    memory<float>(esi + 0x19C) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D24B2u);  // LuaObject_Destruct
    word16C = 0xD06440u;  // "WaterDecel"
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D24C3u);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x14u;
    enter(c, entry - 0x168, 0xB66270u, 0x7D24D5u);  // LuaObject_GetNumber
    memory<float>(esi + 0x1A0) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D24EBu);  // LuaObject_Destruct
    word16C = 0xD06430u;  // "WaterUnSpring"
    edx = entry - 0x150;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D24FCu);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x15u;
    enter(c, entry - 0x168, 0xB66270u, 0x7D250Eu);  // LuaObject_GetNumber
    memory<float>(esi + 0x1A4) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D2524u);  // LuaObject_Destruct
    word16C = 0xD06428u;  // "RollSpd"
    eax = entry - 0x150;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D2535u);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x16u;
    enter(c, entry - 0x168, 0xB66270u, 0x7D2547u);  // LuaObject_GetNumber
    memory<float>(esi + 0x1A8) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D255Du);  // LuaObject_Destruct
    word16C = 0xD0641Cu;  // "PitchSpd"
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D256Eu);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x17u;
    enter(c, entry - 0x168, 0xB66270u, 0x7D2580u);  // LuaObject_GetNumber
    memory<float>(esi + 0x1AC) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D2596u);  // LuaObject_Destruct
    word16C = 0xD06414u;  // "YawSpd"
    edx = entry - 0x150;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D25A7u);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x18u;
    enter(c, entry - 0x168, 0xB66270u, 0x7D25B9u);  // LuaObject_GetNumber
    memory<float>(esi + 0x1B0) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D25CFu);  // LuaObject_Destruct
    word16C = 0xD06408u;  // "TurnRollSpd"
    eax = entry - 0x150;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D25E0u);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x19u;
    enter(c, entry - 0x168, 0xB66270u, 0x7D25F2u);  // LuaObject_GetNumber
    memory<float>(esi + 0x1C8) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D2608u);  // LuaObject_Destruct
    word16C = 0xD063F8u;  // "YawLimitAngle"
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D2619u);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x1Au;
    enter(c, entry - 0x168, 0xB66270u, 0x7D262Bu);  // LuaObject_GetNumber
    memory<float>(esi + 0x1CC) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D2641u);  // LuaObject_Destruct
    word16C = 0xD063E8u;  // "PitchLimitAngle"
    edx = entry - 0x150;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D2652u);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x1Bu;
    enter(c, entry - 0x168, 0xB66270u, 0x7D2664u);  // LuaObject_GetNumber
    memory<float>(esi + 0x1D0) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D267Au);  // LuaObject_Destruct
    word16C = 0xD063D8u;  // "YawRollRatio"
    eax = entry - 0x150;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D268Bu);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x1Cu;
    enter(c, entry - 0x168, 0xB66270u, 0x7D269Du);  // LuaObject_GetNumber
    memory<float>(esi + 0x1B4) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D26B3u);  // LuaObject_Destruct
    word16C = 0xD063CCu;  // "SlideRatio"
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D26C4u);  // LuaObject_GetByName
    word4 = 0x1Du;
    ecx = eax;
    enter(c, entry - 0x168, 0xB66270u, 0x7D26D6u);  // LuaObject_GetNumber
    memory<float>(esi + 0x1B8) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D26ECu);  // LuaObject_Destruct
    word16C = 0xD063C0u;  // "RollAccel"
    edx = entry - 0x150;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D26FDu);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x1Eu;
    enter(c, entry - 0x168, 0xB66270u, 0x7D270Fu);  // LuaObject_GetNumber
    memory<float>(esi + 0x1BC) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D2725u);  // LuaObject_Destruct
    word16C = 0xD063B4u;  // "PitchAccel"
    eax = entry - 0x150;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D2736u);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x1Fu;
    enter(c, entry - 0x168, 0xB66270u, 0x7D2748u);  // LuaObject_GetNumber
    memory<float>(esi + 0x1C0) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D275Eu);  // LuaObject_Destruct
    word16C = 0xD063A8u;  // "YawAccel"
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D276Fu);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x20u;
    enter(c, entry - 0x168, 0xB66270u, 0x7D2781u);  // LuaObject_GetNumber
    memory<float>(esi + 0x1C4) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D2797u);  // LuaObject_Destruct
    word16C = 0xD06398u;  // "KameraMogotte"
    edx = entry - 0x150;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D27A8u);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCE38B8u));
    word16C = ecx;
    ecx = eax;
    part<float>(word16C, 0) = float(fpu.pop());
    word4 = 0x21u;
    enter(c, entry - 0x16C, 0xB66330u, 0x7D27C4u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x168) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D27DAu);  // LuaObject_Destruct
    word16C = 0xD06388u;  // "KameraFolotte"
    eax = entry - 0x150;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D27EBu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xCF87C8u));
    word16C = ecx;
    ecx = eax;
    part<float>(word16C, 0) = float(fpu.pop());
    word4 = 0x22u;
    enter(c, entry - 0x16C, 0xB66330u, 0x7D2807u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x16C) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D281Du);  // LuaObject_Destruct
    word16C = 0xD06378u;  // "DragPitchRatio"
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D282Eu);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x23u;
    enter(c, entry - 0x168, 0xB66270u, 0x7D2840u);  // LuaObject_GetNumber
    memory<float>(esi + 0x1D4) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D2856u);  // LuaObject_Destruct
    word16C = 0xD06364u;  // "NegativePitchRatio"
    edx = entry - 0x150;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D2867u);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x24u;
    enter(c, entry - 0x168, 0xB66270u, 0x7D2879u);  // LuaObject_GetNumber
    memory<float>(esi + 0x1D8) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D288Fu);  // LuaObject_Destruct
    word16C = 0xD06358u;  // "TurnRoll"
    eax = entry - 0x150;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D28A0u);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x25u;
    enter(c, entry - 0x168, 0xB66270u, 0x7D28B2u);  // LuaObject_GetNumber
    memory<float>(esi + 0x25C) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D28C8u);  // LuaObject_Destruct
    word16C = 0xD06348u;  // "TurnRollLeader"
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D28D9u);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x26u;
    enter(c, entry - 0x168, 0xB66270u, 0x7D28EBu);  // LuaObject_GetNumber
    memory<float>(esi + 0x260) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D2901u);  // LuaObject_Destruct
    word16C = 0xD06334u;  // "RollMaxforceLimit"
    edx = entry - 0x150;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D2912u);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x27u;
    enter(c, entry - 0x168, 0xB66270u, 0x7D2924u);  // LuaObject_GetNumber
    memory<float>(esi + 0x274) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D293Au);  // LuaObject_Destruct
    word16C = 0xD06320u;  // "PitchMaxforceLimit"
    eax = entry - 0x150;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D294Bu);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x28u;
    enter(c, entry - 0x168, 0xB66270u, 0x7D295Du);  // LuaObject_GetNumber
    memory<float>(esi + 0x278) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D2973u);  // LuaObject_Destruct
    word16C = 0xD0630Cu;  // "TurnCircleRadius"
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D2984u);  // LuaObject_GetByName
    word4 = 0x29u;
    ecx = eax;
    enter(c, entry - 0x168, 0xB66270u, 0x7D2996u);  // LuaObject_GetNumber
    memory<float>(esi + 0x268) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D29ACu);  // LuaObject_Destruct
    word16C = 0xD06300u;  // "WheelHeight"
    edx = entry - 0x128;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D29BDu);  // LuaObject_GetByName
    ebx = 1;
    ecx = eax;
    word4 = 0x2Au;
    word158 = ebx;
    enter(c, entry - 0x168, 0xB65FB0u, 0x7D29D8u);  // LuaObject_IsNil
    if (u8(eax) != 0) goto at7D2A11;
    word16C = 0xD062F4u;  // "GroundPitch"
    eax = entry - 0x150;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D29EDu);  // LuaObject_GetByName
    ebx = 3;
    ecx = eax;
    word4 = 0x2Bu;
    word158 = ebx;
    enter(c, entry - 0x168, 0xB65FB0u, 0x7D2A08u);  // LuaObject_IsNil
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    part<u8>(word154, 3) = u8(1);
    if (zero) goto at7D2A16;
at7D2A11:
    part<u8>(word154, 3) = u8(0);
at7D2A16:
    { const u8 result = u8(u8(ebx) & 2); zero = result == 0; }
    word4 = 0x2Au;
    if (zero) goto at7D2A36;
    ebx &= 0xFFFFFFFDu;
    ecx = entry - 0x150;
    word158 = ebx;
    enter(c, entry - 0x168, 0xB67700u, 0x7D2A36u);  // LuaObject_Destruct
at7D2A36:
    { const u8 result = u8(u8(ebx) & 1); zero = result == 0; }
    word4 = ebp;
    if (zero) goto at7D2A4B;
    ecx = entry - 0x128;
    enter(c, entry - 0x168, 0xB67700u, 0x7D2A4Bu);  // LuaObject_Destruct
at7D2A4B:
    if (part<u8>(word154, 3) == 0) goto at7D2ACB;
    word16C = 0xD06300u;  // "WheelHeight"
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = edi;
    memory<u8>(esi + 0x1F8) = u8(1);
    enter(c, entry - 0x170, 0xB67800u, 0x7D2A6Au);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x2Cu;
    enter(c, entry - 0x168, 0xB66270u, 0x7D2A7Cu);  // LuaObject_GetNumber
    memory<float>(esi + 0x1FC) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D2A92u);  // LuaObject_Destruct
    word16C = 0xD062F4u;  // "GroundPitch"
    edx = entry - 0x150;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D2AA3u);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x2Du;
    enter(c, entry - 0x168, 0xB66270u, 0x7D2AB5u);  // LuaObject_GetNumber
    memory<float>(esi + 0x200) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D2ACBu);  // LuaObject_Destruct
at7D2ACB:
    word16C = 0xD062E8u;  // "WaterPitch"
    eax = entry - 0x150;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D2ADCu);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x2Eu;
    enter(c, entry - 0x168, 0xB66270u, 0x7D2AEEu);  // LuaObject_GetNumber
    memory<float>(esi + 0x204) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D2B04u);  // LuaObject_Destruct
    word16C = 0xD062DCu;  // "GlideRate"
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D2B15u);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x2Fu;
    enter(c, entry - 0x168, 0xB66270u, 0x7D2B27u);  // LuaObject_GetNumber
    memory<float>(esi + 0x208) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D2B3Du);  // LuaObject_Destruct
    word16C = 0xD062CCu;  // "CarrierBased"
    edx = entry - 0x78;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D2B51u);  // LuaObject_GetByName
    ecx = entry - 0x78;
    word4 = 0x30u;
    enter(c, entry - 0x168, 0xB65FB0u, 0x7D2B68u);  // LuaObject_IsNil
    if (u8(eax) != 0) goto at7D2B80;
    ecx = entry - 0x78;
    enter(c, entry - 0x168, 0xB66250u, 0x7D2B78u);  // LuaObject_GetBoolean
    memory<u8>(esi + 0x160) = u8(u8(eax));
    goto at7D2B87;
at7D2B80:
    memory<u8>(esi + 0x160) = u8(0);
at7D2B87:
    word16C = 0xD062C0u;  // "DropAngle"
    eax = entry - 0x150;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D2B98u);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x31u);
    enter(c, entry - 0x168, 0xB66270u, 0x7D2BA7u);  // LuaObject_GetNumber
    memory<float>(esi + 0x1F0) = float(fpu.pop());
    ecx = entry - 0x150;
    part<u8>(word4, 0) = u8(0x30u);
    enter(c, entry - 0x168, 0xB67700u, 0x7D2BBEu);  // LuaObject_Destruct
    word16C = 0xD062ACu;  // "KamikazeBulletClass"
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D2BCFu);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x32u);
    enter(c, entry - 0x168, 0xB66290u, 0x7D2BDEu);  // LuaObject_GetInteger
    ecx = entry - 0x150;
    memory<u32>(esi + 0x20C) = eax;
    part<u8>(word4, 0) = u8(0x30u);
    enter(c, entry - 0x168, 0xB67700u, 0x7D2BF5u);  // LuaObject_Destruct
    edx = memory<u32>(esi + 0x20C);
    ecx = entry - 0x13C;
    enter(c, entry - 0x168, 0x6EA910u, 0x7D2C04u);  // BulletClass_GetOrCreate
    eax = memory<u32>(eax);
    ebx = memory<u32>(esi + 0x210);
    { const u32 left = ebx, right = eax, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x33u);
    if (zero) goto at7D2C46;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esi + 0x210) = eax;
    if (zero) goto at7D2C2C;
    eax += 4;
    word16C = eax;
    enter(c, entry - 0x16C, memory<u32>(0xCE221Cu), 0x7D2C2Cu);
at7D2C2C:
    if (ebx == 0) goto at7D2C46;
    edx = ebx + 4;
    word16C = edx;
    enter(c, entry - 0x16C, memory<u32>(0xCE2220u), 0x7D2C3Au);
    if (eax != 0) goto at7D2C46;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax);
    ecx = ebx;
    enter(c, entry - 0x168, edx, 0x7D2C46u);
at7D2C46:
    eax = word13C;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x30u);
    if (zero) goto at7D2C6E;
    ebx = eax;
    eax += 4;
    word16C = eax;
    enter(c, entry - 0x16C, memory<u32>(0xCE2220u), 0x7D2C62u);
    if (eax != 0) goto at7D2C6E;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax);
    ecx = ebx;
    enter(c, entry - 0x168, edx, 0x7D2C6Eu);
at7D2C6E:
    word16C = 0xCEA758u;  // "Wreck"
    eax = entry - 0x150;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D2C7Fu);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x34u);
    enter(c, entry - 0x168, 0xB65FB0u, 0x7D2C8Eu);  // LuaObject_IsNil
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = entry - 0x150;
    setLow(ebx, (zero) ? 1 : 0);
    part<u8>(word4, 0) = u8(0x30u);
    enter(c, entry - 0x168, 0xB67700u, 0x7D2CA4u);  // LuaObject_Destruct
    if (u8(ebx) == 0) goto at7D2D23;
    word16C = 0xCEA758u;  // "Wreck"
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D2CB9u);  // LuaObject_GetByName
    setLow(ebx, 0x35u);
    ecx = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x168, 0xB662B0u, 0x7D2CC9u);  // LuaObject_GetString
    word16C = eax;
    ecx = entry - 0x13C;
    enter(c, entry - 0x16C, 0x41E870u, 0x7D2CD3u);  // NativeString_Assign
    ecx = entry - 0x13C;
    part<u8>(word4, 0) = u8(0x36u);
    enter(c, entry - 0x168, 0x4B3D20u, 0x7D2CE4u);  // WreckClass_GetOrCreate
    memory<u32>(esi + 0x21C) = eax;
    eax = word138;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(u8(ebx));
    if (zero) goto at7D2D10;
    ecx = word13C;
    word16C = 1;
    ecx += 1;
    word170 = ecx;
    word174 = eax;
    enter(c, entry - 0x174, 0x419CC0u, 0x7D2D09u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x174, 0xBD1510u, 0x7D2D10u);  // SizedStoragePool_ReturnBlock
at7D2D10:
    ecx = entry - 0x150;
    part<u8>(word4, 0) = u8(0x30u);
    enter(c, entry - 0x168, 0xB67700u, 0x7D2D21u);  // LuaObject_Destruct
    goto at7D2D2D;
at7D2D23:
    memory<u32>(esi + 0x21C) = 0;
at7D2D2D:
    word16C = 0xCE44ACu;  // "ExplosionEfx"
    edx = entry - 0x150;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D2D3Eu);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x37u);
    enter(c, entry - 0x168, 0xB65FB0u, 0x7D2D4Du);  // LuaObject_IsNil
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = entry - 0x150;
    setLow(ebx, (zero) ? 1 : 0);
    part<u8>(word4, 0) = u8(0x30u);
    enter(c, entry - 0x168, 0xB67700u, 0x7D2D63u);  // LuaObject_Destruct
    if (u8(ebx) == 0) goto at7D2E1B;
    word16C = 0xCE44ACu;  // "ExplosionEfx"
    eax = entry - 0x150;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D2D7Cu);  // LuaObject_GetByName
    word16C = 1;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x38u);
    enter(c, entry - 0x16C, 0xB66290u, 0x7D2D8Du);  // LuaObject_GetInteger
    edx = eax;
    ecx = entry - 0x158;
    enter(c, entry - 0x16C, 0x870CD0u, 0x7D2D98u);  // EffectHandle_Acquire
    eax = memory<u32>(eax);
    ebx = memory<u32>(esi + 0x214);
    { const u32 left = ebx, right = eax, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x39u);
    if (zero) goto at7D2DDA;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esi + 0x214) = eax;
    if (zero) goto at7D2DC0;
    eax += 4;
    word16C = eax;
    enter(c, entry - 0x16C, memory<u32>(0xCE221Cu), 0x7D2DC0u);
at7D2DC0:
    if (ebx == 0) goto at7D2DDA;
    ecx = ebx + 4;
    word16C = ecx;
    enter(c, entry - 0x16C, memory<u32>(0xCE2220u), 0x7D2DCEu);
    if (eax != 0) goto at7D2DDA;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0x168, eax, 0x7D2DDAu);
at7D2DDA:
    eax = word158;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x38u);
    if (zero) goto at7D2E0A;
    ebx = eax;
    eax += 4;
    word16C = eax;
    enter(c, entry - 0x16C, memory<u32>(0xCE2220u), 0x7D2DF6u);
    if (eax != 0) goto at7D2E02;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0x168, eax, 0x7D2E02u);
at7D2E02:
    word158 = 0;
at7D2E0A:
    ecx = entry - 0x150;
    part<u8>(word4, 0) = u8(0x30u);
    enter(c, entry - 0x168, 0xB67700u, 0x7D2E1Bu);  // LuaObject_Destruct
at7D2E1B:
    word16C = 0xD062A0u;  // "ShellsEfx"
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D2E2Cu);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x3Au);
    enter(c, entry - 0x168, 0xB65FB0u, 0x7D2E3Bu);  // LuaObject_IsNil
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = entry - 0x150;
    setLow(ebx, (zero) ? 1 : 0);
    part<u8>(word4, 0) = u8(0x30u);
    enter(c, entry - 0x168, 0xB67700u, 0x7D2E51u);  // LuaObject_Destruct
    if (u8(ebx) == 0) goto at7D2F09;
    word16C = 0xD062A0u;  // "ShellsEfx"
    edx = entry - 0x150;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D2E6Au);  // LuaObject_GetByName
    word16C = 1;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x3Bu);
    enter(c, entry - 0x16C, 0xB66290u, 0x7D2E7Bu);  // LuaObject_GetInteger
    edx = eax;
    ecx = entry - 0x158;
    enter(c, entry - 0x16C, 0x870CD0u, 0x7D2E86u);  // EffectHandle_Acquire
    eax = memory<u32>(eax);
    ebx = memory<u32>(esi + 0x234);
    { const u32 left = ebx, right = eax, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x3Cu);
    if (zero) goto at7D2EC8;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esi + 0x234) = eax;
    if (zero) goto at7D2EAE;
    eax += 4;
    word16C = eax;
    enter(c, entry - 0x16C, memory<u32>(0xCE221Cu), 0x7D2EAEu);
at7D2EAE:
    if (ebx == 0) goto at7D2EC8;
    eax = ebx + 4;
    word16C = eax;
    enter(c, entry - 0x16C, memory<u32>(0xCE2220u), 0x7D2EBCu);
    if (eax != 0) goto at7D2EC8;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0x168, eax, 0x7D2EC8u);
at7D2EC8:
    eax = word158;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x3Bu);
    if (zero) goto at7D2EF8;
    ebx = eax;
    eax += 4;
    word16C = eax;
    enter(c, entry - 0x16C, memory<u32>(0xCE2220u), 0x7D2EE4u);
    if (eax != 0) goto at7D2EF0;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0x168, eax, 0x7D2EF0u);
at7D2EF0:
    word158 = 0;
at7D2EF8:
    ecx = entry - 0x150;
    part<u8>(word4, 0) = u8(0x30u);
    enter(c, entry - 0x168, 0xB67700u, 0x7D2F09u);  // LuaObject_Destruct
at7D2F09:
    word16C = 0xD06294u;  // "EngineEfxes"
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D2F1Au);  // LuaObject_GetByName
    ecx = entry - 0x150;
    part<u8>(word4, 0) = u8(0x3Du);
    enter(c, entry - 0x168, 0xB661B0u, 0x7D2F2Bu);  // LuaObject_IsTable
    if (u8(eax) == 0) goto at7D304B;
    ebx = 1;
    word16C = ebx;
    edx = entry - 0x128;
    word170 = edx;
    ecx = entry - 0x150;
    enter(c, entry - 0x170, 0xB67720u, 0x7D2F47u);  // LuaObject_GetByIndex
    ecx = eax;
    part<u8>(word4, 0) = u8(0x3Eu);
    enter(c, entry - 0x168, 0xB66A60u, 0x7D2F56u);  // LuaObject_IsInteger
    ecx = entry - 0x128;
    part<u8>(word154, 3) = u8(u8(eax));
    part<u8>(word4, 0) = u8(0x3Du);
    enter(c, entry - 0x168, 0xB67700u, 0x7D2F6Bu);  // LuaObject_Destruct
    if (part<u8>(word154, 3) == 0) goto at7D304B;
at7D2F76:
    word16C = ebx;
    eax = entry - 0x128;
    word170 = eax;
    ecx = entry - 0x150;
    enter(c, entry - 0x170, 0xB67720u, 0x7D2F85u);  // LuaObject_GetByIndex
    ecx = eax;
    part<u8>(word4, 0) = u8(0x3Fu);
    enter(c, entry - 0x168, 0xB66290u, 0x7D2F94u);  // LuaObject_GetInteger
    ecx = entry - 0x128;
    word13C = eax;
    part<u8>(word4, 0) = u8(0x3Du);
    enter(c, entry - 0x168, 0xB67700u, 0x7D2FA9u);  // LuaObject_Destruct
    edx = word13C;
    word16C = ecx;
    ecx = (entry - 0x16C);
    word158 = (entry - 0x16C);
    word170 = 1;
    enter(c, entry - 0x170, 0x870CD0u, 0x7D2FBBu);  // EffectHandle_Acquire
    ecx = entry - 0x50;
    enter(c, entry - 0x16C, 0x7C3510u, 0x7D2FC7u);  // PlaneEngineEffect_Construct
    word16C = eax;
    ecx = esi + 0x250;
    part<u8>(word4, 0) = u8(0x40u);
    enter(c, entry - 0x16C, 0x7CCCA0u, 0x7D2FDBu);  // PlaneEngineEffectVector_PushBack
    eax = word50;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x3Du);
    if (zero) goto at7D300A;
    word13C = eax;
    eax += 4;
    word16C = eax;
    enter(c, entry - 0x16C, memory<u32>(0xCE2220u), 0x7D2FFCu);
    if (eax != 0) goto at7D300A;
    ecx = word13C;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx);
    enter(c, entry - 0x168, eax, 0x7D300Au);
at7D300A:
    ebx += 1;
    word16C = ebx;
    ecx = entry - 0x128;
    word170 = ecx;
    ecx = entry - 0x150;
    enter(c, entry - 0x170, 0xB67720u, 0x7D301Cu);  // LuaObject_GetByIndex
    ecx = eax;
    part<u8>(word4, 0) = u8(0x3Eu);
    enter(c, entry - 0x168, 0xB66A60u, 0x7D302Bu);  // LuaObject_IsInteger
    ecx = entry - 0x128;
    part<u8>(word154, 3) = u8(u8(eax));
    part<u8>(word4, 0) = u8(0x3Du);
    enter(c, entry - 0x168, 0xB67700u, 0x7D3040u);  // LuaObject_Destruct
    if (part<u8>(word154, 3) != 0) goto at7D2F76;
at7D304B:
    ecx = entry - 0x150;
    part<u8>(word4, 0) = u8(0x30u);
    enter(c, entry - 0x168, 0xB67700u, 0x7D305Cu);  // LuaObject_Destruct
    word16C = 0xD06284u;  // "EngineFireEfx"
    edx = entry - 0x128;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D306Du);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x41u);
    enter(c, entry - 0x168, 0xB65FB0u, 0x7D307Cu);  // LuaObject_IsNil
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = entry - 0x128;
    setLow(ebx, (zero) ? 1 : 0);
    part<u8>(word4, 0) = u8(0x30u);
    enter(c, entry - 0x168, 0xB67700u, 0x7D3092u);  // LuaObject_Destruct
    if (u8(ebx) == 0) goto at7D314A;
    word16C = 0xD06284u;  // "EngineFireEfx"
    eax = entry - 0x150;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D30ABu);  // LuaObject_GetByName
    word16C = 1;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x42u);
    enter(c, entry - 0x16C, 0xB66290u, 0x7D30BCu);  // LuaObject_GetInteger
    edx = eax;
    ecx = entry - 0x158;
    enterPatch(c, entry - 0x16C, patch125255A_7D1F70, 0x7D30C7u);
    eax = memory<u32>(eax);
    ebx = memory<u32>(esi + 0x220);
    { const u32 left = ebx, right = eax, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x43u);
    if (zero) goto at7D3109;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esi + 0x220) = eax;
    if (zero) goto at7D30EF;
    eax += 4;
    word16C = eax;
    enter(c, entry - 0x16C, memory<u32>(0xCE221Cu), 0x7D30EFu);
at7D30EF:
    if (ebx == 0) goto at7D3109;
    ecx = ebx + 4;
    word16C = ecx;
    enter(c, entry - 0x16C, memory<u32>(0xCE2220u), 0x7D30FDu);
    if (eax != 0) goto at7D3109;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0x168, eax, 0x7D3109u);
at7D3109:
    eax = word158;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x42u);
    if (zero) goto at7D3139;
    ebx = eax;
    eax += 4;
    word16C = eax;
    enter(c, entry - 0x16C, memory<u32>(0xCE2220u), 0x7D3125u);
    if (eax != 0) goto at7D3131;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0x168, eax, 0x7D3131u);
at7D3131:
    word158 = 0;
at7D3139:
    ecx = entry - 0x150;
    part<u8>(word4, 0) = u8(0x30u);
    enter(c, entry - 0x168, 0xB67700u, 0x7D314Au);  // LuaObject_Destruct
at7D314A:
    word16C = 1;
    ebx = 0;
    word170 = 0xBu;
    ecx = entry - 0x13C;
    word13C = ebx;
    word138 = ebx;
    enter(c, entry - 0x170, 0x41DD40u, 0x7D3161u);  // NativeString_Resize
    eax = word138;
    if (eax == ebx) goto at7D317F;
    ecx = word13C;
    ecx += 1;
    word16C = ecx;
    word170 = 0xD06278u;  // "LowPlaneAlt"
    word174 = eax;
    enter(c, entry - 0x174, 0xBF7680u, 0x7D317Cu);  // _memcpy
at7D317F:
    word16C = 1;
    edx = entry - 0x13C;
    ecx = entry - 0x158;
    part<u8>(word4, 0) = u8(0x44u);
    enter(c, entry - 0x16C, 0x871BA0u, 0x7D3196u);  // EffectHandle_AcquireByName
    eax = memory<u32>(eax);
    ebx = memory<u32>(esi + 0x218);
    { const u32 left = ebx, right = eax, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x45u);
    if (zero) goto at7D31D8;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esi + 0x218) = eax;
    if (zero) goto at7D31BE;
    eax += 4;
    word16C = eax;
    enter(c, entry - 0x16C, memory<u32>(0xCE221Cu), 0x7D31BEu);
at7D31BE:
    if (ebx == 0) goto at7D31D8;
    edx = ebx + 4;
    word16C = edx;
    enter(c, entry - 0x16C, memory<u32>(0xCE2220u), 0x7D31CCu);
    if (eax != 0) goto at7D31D8;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax);
    ecx = ebx;
    enter(c, entry - 0x168, edx, 0x7D31D8u);
at7D31D8:
    eax = word158;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x44u);
    if (zero) goto at7D3208;
    ebx = eax;
    eax += 4;
    word16C = eax;
    enter(c, entry - 0x16C, memory<u32>(0xCE2220u), 0x7D31F4u);
    if (eax != 0) goto at7D3200;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax);
    ecx = ebx;
    enter(c, entry - 0x168, edx, 0x7D3200u);
at7D3200:
    word158 = 0;
at7D3208:
    ecx = word138;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x30u);
    if (zero) goto at7D322F;
    eax = word13C;
    word16C = 1;
    eax += 1;
    word170 = eax;
    word174 = ecx;
    enter(c, entry - 0x174, 0x419CC0u, 0x7D3228u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x174, 0xBD1510u, 0x7D322Fu);  // SizedStoragePool_ReturnBlock
at7D322F:
    word16C = 0xCFF8B4u;  // "DamageSmokeEfx"
    eax = entry - 0xB4;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D3243u);  // LuaObject_GetByName
    ecx = entry - 0xB4;
    part<u8>(word4, 0) = u8(0x46u);
    enter(c, entry - 0x168, 0xB661B0u, 0x7D3257u);  // LuaObject_IsTable
    if (u8(eax) == 0) goto at7D3376;
    ebx = 1;
    word16C = ebx;
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = entry - 0xB4;
    enter(c, entry - 0x170, 0xB67720u, 0x7D3276u);  // LuaObject_GetByIndex
    ecx = eax;
    part<u8>(word4, 0) = u8(0x47u);
    enter(c, entry - 0x168, 0xB66A60u, 0x7D3285u);  // LuaObject_IsInteger
    ecx = entry - 0x150;
    part<u8>(word154, 3) = u8(u8(eax));
    part<u8>(word4, 0) = u8(0x46u);
    enter(c, entry - 0x168, 0xB67700u, 0x7D329Au);  // LuaObject_Destruct
    if (part<u8>(word154, 3) == 0) goto at7D3376;
at7D32A5:
    word16C = ebx;
    edx = entry - 0x150;
    word170 = edx;
    ecx = entry - 0xB4;
    enter(c, entry - 0x170, 0xB67720u, 0x7D32B7u);  // LuaObject_GetByIndex
    ecx = eax;
    part<u8>(word4, 0) = u8(0x48u);
    enter(c, entry - 0x168, 0xB66290u, 0x7D32C6u);  // LuaObject_GetInteger
    ecx = entry - 0x150;
    word13C = eax;
    part<u8>(word4, 0) = u8(0x46u);
    enter(c, entry - 0x168, 0xB67700u, 0x7D32DBu);  // LuaObject_Destruct
    edx = word13C;
    word16C = 1;
    ecx = entry - 0x158;
    enter(c, entry - 0x16C, 0x870CD0u, 0x7D32EAu);  // EffectHandle_Acquire
    word16C = eax;
    ecx = esi + 0x224;
    part<u8>(word4, 0) = u8(0x49u);
    enter(c, entry - 0x16C, 0x4D9C00u, 0x7D32FEu);  // RefCountedPointerVector_PushBack
    eax = word158;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x46u);
    if (zero) goto at7D3332;
    word13C = eax;
    eax += 4;
    word16C = eax;
    enter(c, entry - 0x16C, memory<u32>(0xCE2220u), 0x7D331Cu);
    if (eax != 0) goto at7D332A;
    ecx = word13C;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax);
    enter(c, entry - 0x168, edx, 0x7D332Au);
at7D332A:
    word158 = 0;
at7D3332:
    ebx += 1;
    word16C = ebx;
    eax = entry - 0x150;
    word170 = eax;
    ecx = entry - 0xB4;
    enter(c, entry - 0x170, 0xB67720u, 0x7D3347u);  // LuaObject_GetByIndex
    ecx = eax;
    part<u8>(word4, 0) = u8(0x47u);
    enter(c, entry - 0x168, 0xB66A60u, 0x7D3356u);  // LuaObject_IsInteger
    ecx = entry - 0x150;
    part<u8>(word154, 3) = u8(u8(eax));
    part<u8>(word4, 0) = u8(0x46u);
    enter(c, entry - 0x168, 0xB67700u, 0x7D336Bu);  // LuaObject_Destruct
    if (part<u8>(word154, 3) != 0) goto at7D32A5;
at7D3376:
    word16C = 0xD0626Cu;  // "WingTipEfx"
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D3387u);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x4Au);
    enter(c, entry - 0x168, 0xB65FB0u, 0x7D3396u);  // LuaObject_IsNil
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = entry - 0x150;
    setLow(ebx, (zero) ? 1 : 0);
    part<u8>(word4, 0) = u8(0x46u);
    enter(c, entry - 0x168, 0xB67700u, 0x7D33ACu);  // LuaObject_Destruct
    if (u8(ebx) == 0) goto at7D3464;
    word16C = 0xD0626Cu;  // "WingTipEfx"
    edx = entry - 0x150;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D33C5u);  // LuaObject_GetByName
    word16C = 1;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x4Bu);
    enter(c, entry - 0x16C, 0xB66290u, 0x7D33D6u);  // LuaObject_GetInteger
    edx = eax;
    ecx = entry - 0x158;
    enter(c, entry - 0x16C, 0x870CD0u, 0x7D33E1u);  // EffectHandle_Acquire
    eax = memory<u32>(eax);
    ebx = memory<u32>(esi + 0x5A4);
    { const u32 left = ebx, right = eax, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x4Cu);
    if (zero) goto at7D3423;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esi + 0x5A4) = eax;
    if (zero) goto at7D3409;
    eax += 4;
    word16C = eax;
    enter(c, entry - 0x16C, memory<u32>(0xCE221Cu), 0x7D3409u);
at7D3409:
    if (ebx == 0) goto at7D3423;
    eax = ebx + 4;
    word16C = eax;
    enter(c, entry - 0x16C, memory<u32>(0xCE2220u), 0x7D3417u);
    if (eax != 0) goto at7D3423;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0x168, eax, 0x7D3423u);
at7D3423:
    eax = word158;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x4Bu);
    if (zero) goto at7D3453;
    ebx = eax;
    eax += 4;
    word16C = eax;
    enter(c, entry - 0x16C, memory<u32>(0xCE2220u), 0x7D343Fu);
    if (eax != 0) goto at7D344B;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0x168, eax, 0x7D344Bu);
at7D344B:
    word158 = 0;
at7D3453:
    ecx = entry - 0x150;
    part<u8>(word4, 0) = u8(0x46u);
    enter(c, entry - 0x168, 0xB67700u, 0x7D3464u);  // LuaObject_Destruct
at7D3464:
    word16C = 0xD06264u;  // "BayDoor"
    ecx = entry - 0xA0;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D3478u);  // LuaObject_GetByName
    ecx = entry - 0xA0;
    part<u8>(word4, 0) = u8(0x4Du);
    enter(c, entry - 0x168, 0xB661B0u, 0x7D348Cu);  // LuaObject_IsTable
    if (u8(eax) == 0) goto at7D354A;
    word16C = 0xD06258u;  // "OpenAngle"
    edx = entry - 0x150;
    word170 = edx;
    ecx = entry - 0xA0;
    enter(c, entry - 0x170, 0xB67800u, 0x7D34AAu);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x4Eu);
    enter(c, entry - 0x168, 0xB66270u, 0x7D34B9u);  // LuaObject_GetNumber
    memory<float>(esi + 0x5A8) = float(fpu.pop());
    ecx = entry - 0x150;
    part<u8>(word4, 0) = u8(0x4Du);
    enter(c, entry - 0x168, 0xB67700u, 0x7D34D0u);  // LuaObject_Destruct
    word16C = 0xD0624Cu;  // "ClosedAngle"
    eax = entry - 0x128;
    word170 = eax;
    ecx = entry - 0xA0;
    enter(c, entry - 0x170, 0xB67800u, 0x7D34E6u);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x4Fu);
    enter(c, entry - 0x168, 0xB66270u, 0x7D34F5u);  // LuaObject_GetNumber
    memory<float>(esi + 0x5AC) = float(fpu.pop());
    ecx = entry - 0x128;
    part<u8>(word4, 0) = u8(0x4Du);
    enter(c, entry - 0x168, 0xB67700u, 0x7D350Cu);  // LuaObject_Destruct
    word16C = 0xD06240u;  // "TimeToOpen"
    ecx = entry - 0xF0;
    word170 = ecx;
    ecx = entry - 0xA0;
    enter(c, entry - 0x170, 0xB67800u, 0x7D3522u);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x50u);
    enter(c, entry - 0x168, 0xB66270u, 0x7D3531u);  // LuaObject_GetNumber
    memory<float>(esi + 0x5B0) = float(fpu.pop());
    ecx = entry - 0xF0;
    part<u8>(word4, 0) = u8(0x4Du);
    enter(c, entry - 0x168, 0xB67700u, 0x7D3548u);  // LuaObject_Destruct
    goto at7D357A;
at7D354A:
    { const u32 bits = memory<u32>(0xCE7D1Cu); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x5A8) = x0.u[0];
    { const u32 bits = memory<u32>(0xCE7D20u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x5AC) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A2F0u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x5B0) = x0.u[0];
at7D357A:
    word16C = 0xD06234u;  // "BowWaves"
    edx = entry - 0x8C;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D358Eu);  // LuaObject_GetByName
    ecx = entry - 0x8C;
    part<u8>(word4, 0) = u8(0x51u);
    enter(c, entry - 0x168, 0xB661B0u, 0x7D35A2u);  // LuaObject_IsTable
    if (u8(eax) == 0) goto at7D370B;
    word16C = 1;
    eax = entry - 0x150;
    word170 = eax;
    ecx = entry - 0x8C;
    enter(c, entry - 0x170, 0xB67720u, 0x7D35BDu);  // LuaObject_GetByIndex
    ecx = eax;
    part<u8>(word4, 0) = u8(0x52u);
    enter(c, entry - 0x168, 0xB65FB0u, 0x7D35CCu);  // LuaObject_IsNil
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = entry - 0x150;
    setLow(ebx, (zero) ? 1 : 0);
    part<u8>(word4, 0) = u8(0x51u);
    enter(c, entry - 0x168, 0xB67700u, 0x7D35E2u);  // LuaObject_Destruct
    if (u8(ebx) == 0) goto at7D370B;
    word158 = 1;
at7D35F2:
    ecx = word158;
    word16C = ecx;
    edx = entry - 0x150;
    word170 = edx;
    ecx = entry - 0x8C;
    enter(c, entry - 0x170, 0xB67720u, 0x7D3608u);  // LuaObject_GetByIndex
    word100 = 0;
    word16C = 1;
    ecx = entry - 0x150;
    part<u8>(word4, 0) = u8(0x54u);
    enter(c, entry - 0x16C, 0xB66290u, 0x7D3623u);  // LuaObject_GetInteger
    edx = eax;
    ecx = entry - 0x13C;
    enter(c, entry - 0x16C, 0x870CD0u, 0x7D362Eu);  // EffectHandle_Acquire
    eax = memory<u32>(eax);
    if (eax == 0) goto at7D3642;
    word100 = eax;
    eax += 4;
    word16C = eax;
    enter(c, entry - 0x16C, memory<u32>(0xCE221Cu), 0x7D3642u);
at7D3642:
    eax = word13C;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x54u);
    if (zero) goto at7D3672;
    ebx = eax;
    eax += 4;
    word16C = eax;
    enter(c, entry - 0x16C, memory<u32>(0xCE2220u), 0x7D365Eu);
    if (eax != 0) goto at7D366A;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax);
    ecx = ebx;
    enter(c, entry - 0x168, edx, 0x7D366Au);
at7D366A:
    word13C = 0;
at7D3672:
    eax = entry - 0x100;
    word16C = eax;
    ecx = esi + 0x550;
    enter(c, entry - 0x16C, 0x7D1D30u, 0x7D3682u);  // PlaneBowWaveVector_PushBack
    ebx = word100;
    { const u32 result = u32(ebx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x53u);
    if (zero) goto at7D36B0;
    ecx = ebx + 4;
    word16C = ecx;
    enter(c, entry - 0x16C, memory<u32>(0xCE2220u), 0x7D369Cu);
    if (eax != 0) goto at7D36A8;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0x168, eax, 0x7D36A8u);
at7D36A8:
    word100 = 0;
at7D36B0:
    ecx = entry - 0x150;
    part<u8>(word4, 0) = u8(0x51u);
    enter(c, entry - 0x168, 0xB67700u, 0x7D36C1u);  // LuaObject_Destruct
    eax = word158;
    eax += 1;
    word16C = eax;
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = entry - 0x8C;
    word158 = eax;
    enter(c, entry - 0x170, 0xB67720u, 0x7D36DEu);  // LuaObject_GetByIndex
    ecx = eax;
    part<u8>(word4, 0) = u8(0x52u);
    enter(c, entry - 0x168, 0xB65FB0u, 0x7D36EDu);  // LuaObject_IsNil
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = entry - 0x150;
    setLow(ebx, (zero) ? 1 : 0);
    part<u8>(word4, 0) = u8(0x51u);
    enter(c, entry - 0x168, 0xB67700u, 0x7D3703u);  // LuaObject_Destruct
    if (u8(ebx) != 0) goto at7D35F2;
at7D370B:
    word16C = 0xD06228u;  // "ParaReload"
    edx = entry - 0x64;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D371Fu);  // LuaObject_GetByName
    ecx = entry - 0x64;
    part<u8>(word4, 0) = u8(0x56u);
    enter(c, entry - 0x168, 0xB65FB0u, 0x7D3733u);  // LuaObject_IsNil
    if (u8(eax) != 0) goto at7D374F;
    ecx = entry - 0x64;
    enter(c, entry - 0x168, 0xB66270u, 0x7D3743u);  // LuaObject_GetNumber
    fpu.push(1.0);
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    memory<float>(esi + 0x5B4) = float(fpu.pop());
    goto at7D375A;
at7D374F:
    x0 = {};
    memory<u32>(esi + 0x5B4) = x0.u[0];
at7D375A:
    eax = memory<u32>(esi);
    { const u32 bits = memory<u32>(0xCF87C8u); x0 = {}; x0.u[0] = bits; }
    edx = memory<u32>(eax + 0x18);
    word16C = 0x10u;
    ecx = esi;
    memory<u32>(esi + 0x5F8) = x0.u[0];
    enter(c, entry - 0x16C, edx, 0x7D3775u);
    if (u8(eax) != 0) goto at7D3788;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x18);
    word16C = 0x16u;
    ecx = esi;
    enter(c, entry - 0x16C, edx, 0x7D3784u);
    if (u8(eax) == 0) goto at7D3798;
at7D3788:
    { const u32 bits = memory<u32>(0xCE3D34u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x5F8) = x0.u[0];
at7D3798:
    word16C = 0xD06218u;  // "GearsPullTime"
    eax = entry - 0x150;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D37A9u);  // LuaObject_GetByName
    fpu.push(memory<float>(esi + 0x5F8));
    word16C = ecx;
    ecx = eax;
    part<float>(word16C, 0) = float(fpu.pop());
    part<u8>(word4, 0) = u8(0x57u);
    enter(c, entry - 0x16C, 0xB66330u, 0x7D37C2u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x5F8) = float(fpu.pop());
    ecx = entry - 0x150;
    part<u8>(word4, 0) = u8(0x56u);
    enter(c, entry - 0x168, 0xB67700u, 0x7D37D9u);  // LuaObject_Destruct
    word16C = 0xD0620Cu;  // "PartAnims"
    ecx = entry - 0xC8;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D37EDu);  // LuaObject_GetByName
    ecx = entry - 0xC8;
    part<u8>(word4, 0) = u8(0x58u);
    enter(c, entry - 0x168, 0xB661B0u, 0x7D3801u);  // LuaObject_IsTable
    if (u8(eax) == 0) goto at7D3CAA;
    word16C = 0xD06204u;  // "Gears"
    edx = entry - 0x150;
    word170 = edx;
    ecx = entry - 0xC8;
    enter(c, entry - 0x170, 0xB67800u, 0x7D381Fu);  // LuaObject_GetByName
    ecx = entry - 0x150;
    part<u8>(word4, 0) = u8(0x59u);
    enter(c, entry - 0x168, 0xB661B0u, 0x7D3830u);  // LuaObject_IsTable
    if (u8(eax) == 0) goto at7D397F;
    word16C = 2;
    eax = entry - 0x114;
    word170 = eax;
    ecx = entry - 0x150;
    enter(c, entry - 0x170, 0xB677E0u, 0x7D3848u);  // LuaObject_ArgumentAt
    ebx = eax;
    word16C = 1;
    ecx = entry - 0xDC;
    word170 = ecx;
    ecx = entry - 0x150;
    part<u8>(word4, 0) = u8(0x5Au);
    enter(c, entry - 0x170, 0xB677E0u, 0x7D3865u);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(0x5Bu);
    enter(c, entry - 0x168, 0xB66270u, 0x7D3874u);  // LuaObject_GetNumber
    part<float>(word13C, 0) = float(fpu.pop());
    ecx = ebx;
    enter(c, entry - 0x168, 0xB66270u, 0x7D387Fu);  // LuaObject_GetNumber
    part<float>(word158, 0) = float(fpu.pop());
    fpu.push(part<float>(word13C, 0));
    part<float>(word13C, 0) = float(fpu[0]);
    fpu.push(part<float>(word158, 0));
    part<float>(word138, 0) = float(fpu[0]);
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    part<float>(word158, 0) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(part<float>(word158, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7D38AD;
    { const u32 bits = word158; x0 = {}; x0.u[0] = bits; }
    goto at7D38BB;
at7D38AD:
    { const u32 bits = memory<u32>(0xD7A208u); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= part<float>(word158, 0);
at7D38BB:
    eax = word13C;
    ecx = word138;
    memory<u32>(esi + 0x5C8) = eax;
    word134 = x0.u[0];
    edx = word134;
    memory<u32>(esi + 0x5CC) = ecx;
    memory<u32>(esi + 0x5D0) = edx;
    part<u8>(wordF4, 0) = u8(1);
    edx = wordF4;
    ecx = entry - 0xDC;
    memory<u32>(esi + 0x5D4) = edx;
    part<u8>(word4, 0) = u8(0x5Au);
    enter(c, entry - 0x168, 0xB67700u, 0x7D3902u);  // LuaObject_Destruct
    ecx = entry - 0x114;
    part<u8>(word4, 0) = u8(0x59u);
    enter(c, entry - 0x168, 0xB67700u, 0x7D3913u);  // LuaObject_Destruct
    word16C = 3;
    eax = entry - 0x13C;
    word170 = eax;
    ecx = entry - 0x150;
    enter(c, entry - 0x170, 0xB677E0u, 0x7D3923u);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(0x5Cu);
    enter(c, entry - 0x168, 0xB66050u, 0x7D3932u);  // LuaObject_IsNumber
    ecx = entry - 0x13C;
    setLow(ebx, u8(eax));
    part<u8>(word4, 0) = u8(0x59u);
    enter(c, entry - 0x168, 0xB67700u, 0x7D3945u);  // LuaObject_Destruct
    if (u8(ebx) == 0) goto at7D397F;
    word16C = 3;
    ecx = entry - 0x114;
    word170 = ecx;
    ecx = entry - 0x150;
    enter(c, entry - 0x170, 0xB677E0u, 0x7D3959u);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(0x5Du);
    enter(c, entry - 0x168, 0xB66270u, 0x7D3968u);  // LuaObject_GetNumber
    memory<float>(esi + 0x5D0) = float(fpu.pop());
    ecx = entry - 0x114;
    part<u8>(word4, 0) = u8(0x59u);
    enter(c, entry - 0x168, 0xB67700u, 0x7D397Fu);  // LuaObject_Destruct
at7D397F:
    word16C = 0xD061FCu;  // "Wings"
    edx = entry - 0x128;
    word170 = edx;
    ecx = entry - 0xC8;
    enter(c, entry - 0x170, 0xB67800u, 0x7D3995u);  // LuaObject_GetByName
    ecx = entry - 0x128;
    part<u8>(word4, 0) = u8(0x5Eu);
    enter(c, entry - 0x168, 0xB661B0u, 0x7D39A6u);  // LuaObject_IsTable
    if (u8(eax) == 0) goto at7D3AF5;
    word16C = 2;
    eax = entry - 0xDC;
    word170 = eax;
    ecx = entry - 0x128;
    enter(c, entry - 0x170, 0xB677E0u, 0x7D39C1u);  // LuaObject_ArgumentAt
    ebx = eax;
    word16C = 1;
    ecx = entry - 0x114;
    word170 = ecx;
    ecx = entry - 0x128;
    part<u8>(word4, 0) = u8(0x5Fu);
    enter(c, entry - 0x170, 0xB677E0u, 0x7D39DBu);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(0x60u);
    enter(c, entry - 0x168, 0xB66270u, 0x7D39EAu);  // LuaObject_GetNumber
    part<float>(word13C, 0) = float(fpu.pop());
    ecx = ebx;
    enter(c, entry - 0x168, 0xB66270u, 0x7D39F5u);  // LuaObject_GetNumber
    part<float>(word158, 0) = float(fpu.pop());
    fpu.push(part<float>(word13C, 0));
    part<float>(word13C, 0) = float(fpu[0]);
    fpu.push(part<float>(word158, 0));
    part<float>(word138, 0) = float(fpu[0]);
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    part<float>(word158, 0) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(part<float>(word158, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7D3A23;
    { const u32 bits = word158; x0 = {}; x0.u[0] = bits; }
    goto at7D3A31;
at7D3A23:
    { const u32 bits = memory<u32>(0xD7A208u); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= part<float>(word158, 0);
at7D3A31:
    eax = word13C;
    ecx = word138;
    memory<u32>(esi + 0x5D8) = eax;
    word134 = x0.u[0];
    edx = word134;
    memory<u32>(esi + 0x5DC) = ecx;
    memory<u32>(esi + 0x5E0) = edx;
    part<u8>(wordF4, 0) = u8(1);
    edx = wordF4;
    ecx = entry - 0x114;
    memory<u32>(esi + 0x5E4) = edx;
    part<u8>(word4, 0) = u8(0x5Fu);
    enter(c, entry - 0x168, 0xB67700u, 0x7D3A75u);  // LuaObject_Destruct
    ecx = entry - 0xDC;
    part<u8>(word4, 0) = u8(0x5Eu);
    enter(c, entry - 0x168, 0xB67700u, 0x7D3A89u);  // LuaObject_Destruct
    word16C = 3;
    eax = entry - 0x13C;
    word170 = eax;
    ecx = entry - 0x128;
    enter(c, entry - 0x170, 0xB677E0u, 0x7D3A99u);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(0x61u);
    enter(c, entry - 0x168, 0xB66050u, 0x7D3AA8u);  // LuaObject_IsNumber
    ecx = entry - 0x13C;
    setLow(ebx, u8(eax));
    part<u8>(word4, 0) = u8(0x5Eu);
    enter(c, entry - 0x168, 0xB67700u, 0x7D3ABBu);  // LuaObject_Destruct
    if (u8(ebx) == 0) goto at7D3AF5;
    word16C = 3;
    ecx = entry - 0x114;
    word170 = ecx;
    ecx = entry - 0x128;
    enter(c, entry - 0x170, 0xB677E0u, 0x7D3ACFu);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(0x62u);
    enter(c, entry - 0x168, 0xB66270u, 0x7D3ADEu);  // LuaObject_GetNumber
    memory<float>(esi + 0x5E0) = float(fpu.pop());
    ecx = entry - 0x114;
    part<u8>(word4, 0) = u8(0x5Eu);
    enter(c, entry - 0x168, 0xB67700u, 0x7D3AF5u);  // LuaObject_Destruct
at7D3AF5:
    word16C = 0xD06264u;  // "BayDoor"
    edx = entry - 0xF0;
    word170 = edx;
    ecx = entry - 0xC8;
    enter(c, entry - 0x170, 0xB67800u, 0x7D3B0Bu);  // LuaObject_GetByName
    ecx = entry - 0xF0;
    part<u8>(word4, 0) = u8(0x63u);
    enter(c, entry - 0x168, 0xB661B0u, 0x7D3B1Cu);  // LuaObject_IsTable
    if (u8(eax) == 0) goto at7D3C77;
    word16C = 2;
    eax = entry - 0xDC;
    word170 = eax;
    ecx = entry - 0xF0;
    enter(c, entry - 0x170, 0xB677E0u, 0x7D3B3Au);  // LuaObject_ArgumentAt
    ebx = eax;
    word16C = 1;
    ecx = entry - 0x114;
    word170 = ecx;
    ecx = entry - 0xF0;
    part<u8>(word4, 0) = u8(0x64u);
    enter(c, entry - 0x170, 0xB677E0u, 0x7D3B57u);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(0x65u);
    enter(c, entry - 0x168, 0xB66270u, 0x7D3B66u);  // LuaObject_GetNumber
    part<float>(word13C, 0) = float(fpu.pop());
    ecx = ebx;
    enter(c, entry - 0x168, 0xB66270u, 0x7D3B71u);  // LuaObject_GetNumber
    part<float>(word158, 0) = float(fpu.pop());
    fpu.push(part<float>(word13C, 0));
    part<float>(word13C, 0) = float(fpu[0]);
    fpu.push(part<float>(word158, 0));
    part<float>(word138, 0) = float(fpu[0]);
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    part<float>(word158, 0) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(part<float>(word158, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7D3B9F;
    { const u32 bits = word158; x0 = {}; x0.u[0] = bits; }
    goto at7D3BAD;
at7D3B9F:
    { const u32 bits = memory<u32>(0xD7A208u); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= part<float>(word158, 0);
at7D3BAD:
    eax = word13C;
    ecx = word138;
    memory<u32>(esi + 0x5E8) = eax;
    word134 = x0.u[0];
    edx = word134;
    memory<u32>(esi + 0x5EC) = ecx;
    memory<u32>(esi + 0x5F0) = edx;
    part<u8>(wordF4, 0) = u8(1);
    edx = wordF4;
    ecx = entry - 0x114;
    memory<u32>(esi + 0x5F4) = edx;
    part<u8>(word4, 0) = u8(0x64u);
    enter(c, entry - 0x168, 0xB67700u, 0x7D3BF1u);  // LuaObject_Destruct
    ecx = entry - 0xDC;
    part<u8>(word4, 0) = u8(0x63u);
    enter(c, entry - 0x168, 0xB67700u, 0x7D3C05u);  // LuaObject_Destruct
    word16C = 3;
    eax = entry - 0x13C;
    word170 = eax;
    ecx = entry - 0xF0;
    enter(c, entry - 0x170, 0xB677E0u, 0x7D3C18u);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(0x66u);
    enter(c, entry - 0x168, 0xB66050u, 0x7D3C27u);  // LuaObject_IsNumber
    ecx = entry - 0x13C;
    setLow(ebx, u8(eax));
    part<u8>(word4, 0) = u8(0x63u);
    enter(c, entry - 0x168, 0xB67700u, 0x7D3C3Au);  // LuaObject_Destruct
    if (u8(ebx) == 0) goto at7D3C77;
    word16C = 3;
    ecx = entry - 0x114;
    word170 = ecx;
    ecx = entry - 0xF0;
    enter(c, entry - 0x170, 0xB677E0u, 0x7D3C51u);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(0x67u);
    enter(c, entry - 0x168, 0xB66270u, 0x7D3C60u);  // LuaObject_GetNumber
    memory<float>(esi + 0x5F0) = float(fpu.pop());
    ecx = entry - 0x114;
    part<u8>(word4, 0) = u8(0x63u);
    enter(c, entry - 0x168, 0xB67700u, 0x7D3C77u);  // LuaObject_Destruct
at7D3C77:
    ecx = entry - 0xF0;
    part<u8>(word4, 0) = u8(0x5Eu);
    enter(c, entry - 0x168, 0xB67700u, 0x7D3C88u);  // LuaObject_Destruct
    ecx = entry - 0x128;
    part<u8>(word4, 0) = u8(0x59u);
    enter(c, entry - 0x168, 0xB67700u, 0x7D3C99u);  // LuaObject_Destruct
    ecx = entry - 0x150;
    part<u8>(word4, 0) = u8(0x58u);
    enter(c, entry - 0x168, 0xB67700u, 0x7D3CAAu);  // LuaObject_Destruct
at7D3CAA:
    word16C = 0xD061F0u;  // "TurboTime"
    edx = entry - 0x114;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D3CBBu);  // LuaObject_GetByName
    fpu.push(0.0);
    word16C = ecx;
    part<float>(word16C, 0) = float(fpu.pop());
    ecx = eax;
    part<u8>(word4, 0) = u8(0x68u);
    enter(c, entry - 0x16C, 0xB66330u, 0x7D3CD0u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x5FC) = float(fpu.pop());
    ecx = entry - 0x114;
    part<u8>(word4, 0) = u8(0x58u);
    enter(c, entry - 0x168, 0xB67700u, 0x7D3CE7u);  // LuaObject_Destruct
    word16C = 0xD061DCu;  // "TurboRechargingTime"
    eax = entry - 0xDC;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D3CFBu);  // LuaObject_GetByName
    fpu.push(0.0);
    word16C = ecx;
    part<float>(word16C, 0) = float(fpu.pop());
    ecx = eax;
    part<u8>(word4, 0) = u8(0x69u);
    enter(c, entry - 0x16C, 0xB66330u, 0x7D3D10u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x600) = float(fpu.pop());
    ecx = entry - 0xDC;
    part<u8>(word4, 0) = u8(0x58u);
    enter(c, entry - 0x168, 0xB67700u, 0x7D3D2Au);  // LuaObject_Destruct
    word16C = 0xD061CCu;  // "TurboStrength"
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D3D3Bu);  // LuaObject_GetByName
    fpu.push(1.0);
    word16C = ecx;
    part<float>(word16C, 0) = float(fpu.pop());
    ecx = eax;
    part<u8>(word4, 0) = u8(0x6Au);
    enter(c, entry - 0x16C, 0xB66330u, 0x7D3D50u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x604) = float(fpu.pop());
    ecx = entry - 0x150;
    part<u8>(word4, 0) = u8(0x58u);
    enter(c, entry - 0x168, 0xB67700u, 0x7D3D67u);  // LuaObject_Destruct
    word16C = 0xD061B8u;  // "TurboControlLimit"
    edx = entry - 0xF0;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, 0xB67800u, 0x7D3D78u);  // LuaObject_GetByName
    fpu.push(1.0);
    word16C = ecx;
    part<float>(word16C, 0) = float(fpu.pop());
    ecx = eax;
    part<u8>(word4, 0) = u8(0x6Bu);
    enter(c, entry - 0x16C, 0xB66330u, 0x7D3D8Du);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x608) = float(fpu.pop());
    ecx = entry - 0xF0;
    part<u8>(word4, 0) = u8(0x58u);
    enter(c, entry - 0x168, 0xB67700u, 0x7D3DA4u);  // LuaObject_Destruct
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] >= memory<float>(esi + 0x604))) goto at7D3DC0;
    x0 = {};
    memory<u32>(esi + 0x5FC) = x0.u[0];
at7D3DC0:
    ecx = entry - 0xC8;
    part<u8>(word4, 0) = u8(0x56u);
    enter(c, entry - 0x168, 0xB67700u, 0x7D3DD4u);  // LuaObject_Destruct
    ecx = entry - 0x64;
    part<u8>(word4, 0) = u8(0x51u);
    enter(c, entry - 0x168, 0xB67700u, 0x7D3DE8u);  // LuaObject_Destruct
    ecx = entry - 0x8C;
    part<u8>(word4, 0) = u8(0x4Du);
    enter(c, entry - 0x168, 0xB67700u, 0x7D3DFCu);  // LuaObject_Destruct
    ecx = entry - 0xA0;
    part<u8>(word4, 0) = u8(0x46u);
    enter(c, entry - 0x168, 0xB67700u, 0x7D3E10u);  // LuaObject_Destruct
    ecx = entry - 0xB4;
    part<u8>(word4, 0) = u8(0x30u);
    enter(c, entry - 0x168, 0xB67700u, 0x7D3E24u);  // LuaObject_Destruct
    ecx = entry - 0x78;
    word4 = ebp;
    enter(c, entry - 0x168, 0xB67700u, 0x7D3E37u);  // LuaObject_Destruct
    ecx = wordC;
    edi = word168;
    esi = word164;
    ebp = word160;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word15C;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {0x7D1F70, "auto_script", "PlaneClass_ReadLuaFields", enter_7D1F70},
};
const bool installed = install(rows);
}  // namespace
}
