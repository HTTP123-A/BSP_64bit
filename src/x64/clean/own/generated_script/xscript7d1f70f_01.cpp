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
    eax = game::exe::fn::units::effectByName;
    enter(c, esp, eax, 0x125256Cu);
    push(c, 4);
    memory<u32>(esp + 0x14) = eax;
    esi = 0x384u;
    edi = 0;
    ebp = game::exe::fn::units::effectByName;
    ebx = pop(c);
at125257F:
    ecx = esi;
    enterPatch(c, esp, patch12523A2_7D1F70, 0x1252586u);
    if (eax != 0) goto at12525ED;
    if (memory<u8>(esi + game::exe::var::ultra::ultra_1252D21) != u8(eax)) goto at12525CD;
    push(c, memory<u32>(edi + game::exe::var::ultra::ultra_1252050));
    eax = memory<u32>(game::exe::var::import::kernel32_GetFileAttributesA);
    enter(c, esp, eax, 0x125259Fu);
    if (eax == 0xFFFFFFFFu) goto at12525ED;
    eax = memory<u32>(edi + game::exe::var::ultra::ultra_125203C);
    memory<u32>(esp + 0x18) = eax;
    eax = esp + 0x14;
    push(c, eax);
    eax = game::exe::fn::effects::idOfEffect;
    memory<u32>(esp + 0x18) = 1;
    enter(c, esp, eax, 0x12525C2u);
    if (eax != esi) goto at12525ED;
    memory<u8>(esi + game::exe::var::ultra::ultra_1252D21) = u8(1);
at12525CD:
    push(c, 1);
    edx = esi;
    memory<u32>(esp + 0x24) = 0;
    ecx = esp + 0x24;
    enter(c, esp, ebp, 0x12525DFu);
    eax = memory<u32>(esp + 0x20);
    if (eax == 0) goto at12525ED;
    memory<u32>(edi + game::exe::var::ultra::ultra_125306C) = eax;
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
    word8 = game::exe::fn::eh::BSP_PlaneClass_ReadLuaFields;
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
    enter(c, entry - 0x16C, game::exe::fn::script::BSP_VehicleClass_ReadLuaFields, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x34);  // VehicleClass_ReadLuaFields
    word16C = game::exe::var::text::ShortName;  // "ShortName"
    eax = entry - 0x150;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x45);  // LuaObject_GetByName
    word16C = game::exe::var::strings::empty;
    ecx = entry - 0x13C;
    word170 = ecx;
    ecx = eax;
    word4 = ebx;
    enter(c, entry - 0x170, game::exe::fn::script::BSP_LuaObject_ConstructStringOrDefault, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x5D);  // LuaObject_ConstructStringOrDefault
    ebp = eax;
    ebx = esi + 0x138;
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(1);
    if (zero) goto at7D2007;
    eax = memory<u32>(ebp);
    word16C = 1;
    word170 = eax;
    ecx = ebx;
    enter(c, entry - 0x170, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x7E);  // NativeString_Resize
    if (memory<u32>(ebp) == 0) goto at7D2007;
    eax = memory<u32>(ebx);
    edx = memory<u32>(ebp + 4);
    word16C = eax;
    eax = memory<u32>(ebx + 4);
    word170 = edx;
    word174 = eax;
    enter(c, entry - 0x174, game::exe::fn::other::memcpy, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x94);  // _memcpy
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
    enter(c, entry - 0x174, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xB7);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x174, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xBE);  // SizedStoragePool_ReturnBlock
at7D202E:
    ebp |= 0xFFFFFFFFu;
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xD1);  // LuaObject_Destruct
    word16C = game::exe::var::text::NumEngines;  // "NumEngines"
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xE2);  // LuaObject_GetByName
    ecx = eax;
    word4 = 2;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xF4);  // LuaObject_GetNumber
    eax = truncated(fpu.pop());  // to a whole number
    ecx = entry - 0x150;
    memory<u32>(esi + 0x140) = eax;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x10F);  // LuaObject_Destruct
    word16C = game::exe::var::text::JetEngines;  // "JetEngines"
    edx = entry - 0x150;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x120);  // LuaObject_GetByName
    word16C = 0;
    ecx = eax;
    word4 = 3;
    enter(c, entry - 0x16C, game::exe::fn::script::BSP_LuaReference_GetBooleanOrDefault, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x134);  // LuaReference_GetBooleanOrDefault
    ecx = entry - 0x150;
    memory<u8>(esi + 0x144) = u8(u8(eax));
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x14A);  // LuaObject_Destruct
    word16C = game::exe::var::text::Accel;  // "Accel"
    eax = entry - 0x150;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x15B);  // LuaObject_GetByName
    ecx = eax;
    word4 = 4;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x16D);  // LuaObject_GetNumber
    memory<float>(esi + 0x164) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x183);  // LuaObject_Destruct
    enter(c, entry - 0x168, game::exe::fn::settings::tuning, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x188);  // GameTuning_GetSingleton
    { const u32 bits = memory<u32>(eax + 0x31C); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_D7A24C))) goto at7D212F;
    enter(c, entry - 0x168, game::exe::fn::settings::tuning, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x19E);  // GameTuning_GetSingleton
    ebx = eax;
    enter(c, entry - 0x168, game::exe::fn::settings::tuning, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1A5);  // GameTuning_GetSingleton
    fpu.push(memory<float>(eax + 0x320));
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebx + 0x31C));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0x164));
    memory<float>(esi + 0x164) = float(fpu.pop());
    goto at7D2144;
at7D212F:
    enter(c, entry - 0x168, game::exe::fn::settings::tuning, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1C4);  // GameTuning_GetSingleton
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x31C) = x0.u[0];
at7D2144:
    word16C = game::exe::var::text::YDrag;  // "YDrag"
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1E5);  // LuaObject_GetByName
    ecx = eax;
    word4 = 5;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1F7);  // LuaObject_GetNumber
    memory<float>(esi + 0x170) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x20D);  // LuaObject_Destruct
    word16C = game::exe::var::text::XDrag;  // "XDrag"
    edx = entry - 0x150;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x21E);  // LuaObject_GetByName
    ecx = eax;
    word4 = 6;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x230);  // LuaObject_GetNumber
    memory<float>(esi + 0x174) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x246);  // LuaObject_Destruct
    word16C = game::exe::var::text::ExtRotAccel;  // "ExtRotAccel"
    eax = entry - 0x150;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x257);  // LuaObject_GetByName
    ecx = eax;
    word4 = 7;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x269);  // LuaObject_GetNumber
    memory<float>(esi + 0x178) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x27F);  // LuaObject_Destruct
    word16C = game::exe::var::text::StallRotAccel;  // "StallRotAccel"
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x290);  // LuaObject_GetByName
    ecx = eax;
    word4 = 8;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x2A2);  // LuaObject_GetNumber
    memory<float>(esi + 0x17C) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x2B8);  // LuaObject_Destruct
    word16C = game::exe::var::text::WaterRotAccel;  // "WaterRotAccel"
    edx = entry - 0x150;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x2C9);  // LuaObject_GetByName
    ecx = eax;
    word4 = 9;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x2DB);  // LuaObject_GetNumber
    memory<float>(esi + 0x180) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x2F1);  // LuaObject_Destruct
    word16C = game::exe::var::text::AirBrakeDrag;  // "AirBrakeDrag"
    eax = entry - 0x150;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x302);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0xAu;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x314);  // LuaObject_GetNumber
    memory<float>(esi + 0x1DC) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x32A);  // LuaObject_Destruct
    word16C = game::exe::var::text::WheelBrake;  // "WheelBrake"
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x33B);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0xBu;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x34D);  // LuaObject_GetNumber
    memory<float>(esi + 0x1E0) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x363);  // LuaObject_Destruct
    word16C = game::exe::var::text::BombControlLimit;  // "BombControlLimit"
    edx = entry - 0x150;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x374);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0xCu;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x386);  // LuaObject_GetNumber
    memory<float>(esi + 0x15C) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x39C);  // LuaObject_Destruct
    word16C = game::exe::var::text::BombDelay;  // "BombDelay"
    eax = entry - 0x150;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x3AD);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0xDu;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x3BF);  // LuaObject_GetNumber
    memory<float>(esi + 0x1F4) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x3D5);  // LuaObject_Destruct
    word16C = game::exe::var::text::StallSpd;  // "StallSpd"
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x3E6);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0xEu;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x3F8);  // LuaObject_GetNumber
    memory<float>(esi + 0x184) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x40E);  // LuaObject_Destruct
    word16C = game::exe::var::text::MaxSpd;  // "MaxSpd"
    edx = entry - 0x150;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x41F);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0xFu;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x431);  // LuaObject_GetNumber
    memory<float>(esi + 0x188) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x447);  // LuaObject_Destruct
    word16C = game::exe::var::text::TravelSpeed;  // "TravelSpeed"
    eax = entry - 0x150;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x458);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x10u;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x46A);  // LuaObject_GetNumber
    memory<float>(esi + 0x18C) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x480);  // LuaObject_Destruct
    enter(c, entry - 0x168, game::exe::fn::settings::tuning, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x485);  // GameTuning_GetSingleton
    fpu.push(memory<float>(eax + 0x334));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0x18C));
    word16C = game::exe::var::text::SwimHeight;  // "SwimHeight"
    ecx = entry - 0x150;
    memory<float>(esi + 0x190) = float(fpu.pop());
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x4A8);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x11u;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x4BA);  // LuaObject_GetNumber
    memory<float>(esi + 0x194) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x4D0);  // LuaObject_Destruct
    word16C = game::exe::var::text::MinWaterSpd;  // "MinWaterSpd"
    edx = entry - 0x150;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x4E1);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x12u;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x4F3);  // LuaObject_GetNumber
    memory<float>(esi + 0x198) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x509);  // LuaObject_Destruct
    word16C = game::exe::var::text::MaxWaterSpd;  // "MaxWaterSpd"
    eax = entry - 0x150;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x51A);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x13u;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x52C);  // LuaObject_GetNumber
    memory<float>(esi + 0x19C) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x542);  // LuaObject_Destruct
    word16C = game::exe::var::text::WaterDecel;  // "WaterDecel"
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x553);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x14u;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x565);  // LuaObject_GetNumber
    memory<float>(esi + 0x1A0) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x57B);  // LuaObject_Destruct
    word16C = game::exe::var::text::WaterUnSpring;  // "WaterUnSpring"
    edx = entry - 0x150;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x58C);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x15u;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x59E);  // LuaObject_GetNumber
    memory<float>(esi + 0x1A4) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x5B4);  // LuaObject_Destruct
    word16C = game::exe::var::text::RollSpd;  // "RollSpd"
    eax = entry - 0x150;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x5C5);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x16u;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x5D7);  // LuaObject_GetNumber
    memory<float>(esi + 0x1A8) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x5ED);  // LuaObject_Destruct
    word16C = game::exe::var::text::PitchSpd;  // "PitchSpd"
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x5FE);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x17u;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x610);  // LuaObject_GetNumber
    memory<float>(esi + 0x1AC) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x626);  // LuaObject_Destruct
    word16C = game::exe::var::text::YawSpd;  // "YawSpd"
    edx = entry - 0x150;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x637);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x18u;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x649);  // LuaObject_GetNumber
    memory<float>(esi + 0x1B0) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x65F);  // LuaObject_Destruct
    word16C = game::exe::var::text::TurnRollSpd;  // "TurnRollSpd"
    eax = entry - 0x150;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x670);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x19u;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x682);  // LuaObject_GetNumber
    memory<float>(esi + 0x1C8) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x698);  // LuaObject_Destruct
    word16C = game::exe::var::text::YawLimitAngle;  // "YawLimitAngle"
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x6A9);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x1Au;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x6BB);  // LuaObject_GetNumber
    memory<float>(esi + 0x1CC) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x6D1);  // LuaObject_Destruct
    word16C = game::exe::var::text::PitchLimitAngle;  // "PitchLimitAngle"
    edx = entry - 0x150;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x6E2);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x1Bu;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x6F4);  // LuaObject_GetNumber
    memory<float>(esi + 0x1D0) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x70A);  // LuaObject_Destruct
    word16C = game::exe::var::text::YawRollRatio;  // "YawRollRatio"
    eax = entry - 0x150;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x71B);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x1Cu;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x72D);  // LuaObject_GetNumber
    memory<float>(esi + 0x1B4) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x743);  // LuaObject_Destruct
    word16C = game::exe::var::text::SlideRatio;  // "SlideRatio"
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x754);  // LuaObject_GetByName
    word4 = 0x1Du;
    ecx = eax;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x766);  // LuaObject_GetNumber
    memory<float>(esi + 0x1B8) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x77C);  // LuaObject_Destruct
    word16C = game::exe::var::text::RollAccel;  // "RollAccel"
    edx = entry - 0x150;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x78D);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x1Eu;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x79F);  // LuaObject_GetNumber
    memory<float>(esi + 0x1BC) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x7B5);  // LuaObject_Destruct
    word16C = game::exe::var::text::PitchAccel;  // "PitchAccel"
    eax = entry - 0x150;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x7C6);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x1Fu;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x7D8);  // LuaObject_GetNumber
    memory<float>(esi + 0x1C0) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x7EE);  // LuaObject_Destruct
    word16C = game::exe::var::text::YawAccel;  // "YawAccel"
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x7FF);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x20u;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x811);  // LuaObject_GetNumber
    memory<float>(esi + 0x1C4) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x827);  // LuaObject_Destruct
    word16C = game::exe::var::text::KameraMogotte;  // "KameraMogotte"
    edx = entry - 0x150;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x838);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE38B8));
    word16C = ecx;
    ecx = eax;
    part<float>(word16C, 0) = float(fpu.pop());
    word4 = 0x21u;
    enter(c, entry - 0x16C, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x854);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x168) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x86A);  // LuaObject_Destruct
    word16C = game::exe::var::text::KameraFolotte;  // "KameraFolotte"
    eax = entry - 0x150;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x87B);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CF87C8));
    word16C = ecx;
    ecx = eax;
    part<float>(word16C, 0) = float(fpu.pop());
    word4 = 0x22u;
    enter(c, entry - 0x16C, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x897);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x16C) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x8AD);  // LuaObject_Destruct
    word16C = game::exe::var::text::DragPitchRatio;  // "DragPitchRatio"
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x8BE);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x23u;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x8D0);  // LuaObject_GetNumber
    memory<float>(esi + 0x1D4) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x8E6);  // LuaObject_Destruct
    word16C = game::exe::var::text::NegativePitchRatio;  // "NegativePitchRatio"
    edx = entry - 0x150;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x8F7);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x24u;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x909);  // LuaObject_GetNumber
    memory<float>(esi + 0x1D8) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x91F);  // LuaObject_Destruct
    word16C = game::exe::var::text::TurnRoll;  // "TurnRoll"
    eax = entry - 0x150;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x930);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x25u;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x942);  // LuaObject_GetNumber
    memory<float>(esi + 0x25C) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x958);  // LuaObject_Destruct
    word16C = game::exe::var::text::TurnRollLeader;  // "TurnRollLeader"
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x969);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x26u;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x97B);  // LuaObject_GetNumber
    memory<float>(esi + 0x260) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x991);  // LuaObject_Destruct
    word16C = game::exe::var::text::RollMaxforceLimit;  // "RollMaxforceLimit"
    edx = entry - 0x150;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x9A2);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x27u;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x9B4);  // LuaObject_GetNumber
    memory<float>(esi + 0x274) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x9CA);  // LuaObject_Destruct
    word16C = game::exe::var::text::PitchMaxforceLimit;  // "PitchMaxforceLimit"
    eax = entry - 0x150;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x9DB);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x28u;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x9ED);  // LuaObject_GetNumber
    memory<float>(esi + 0x278) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xA03);  // LuaObject_Destruct
    word16C = game::exe::var::text::TurnCircleRadius;  // "TurnCircleRadius"
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xA14);  // LuaObject_GetByName
    word4 = 0x29u;
    ecx = eax;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xA26);  // LuaObject_GetNumber
    memory<float>(esi + 0x268) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xA3C);  // LuaObject_Destruct
    word16C = game::exe::var::text::WheelHeight;  // "WheelHeight"
    edx = entry - 0x128;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xA4D);  // LuaObject_GetByName
    ebx = 1;
    ecx = eax;
    word4 = 0x2Au;
    word158 = ebx;
    enter(c, entry - 0x168, game::exe::fn::planes::luaIsNil, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xA68);  // LuaObject_IsNil
    if (u8(eax) != 0) goto at7D2A11;
    word16C = game::exe::var::text::GroundPitch;  // "GroundPitch"
    eax = entry - 0x150;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xA7D);  // LuaObject_GetByName
    ebx = 3;
    ecx = eax;
    word4 = 0x2Bu;
    word158 = ebx;
    enter(c, entry - 0x168, game::exe::fn::planes::luaIsNil, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xA98);  // LuaObject_IsNil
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
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xAC6);  // LuaObject_Destruct
at7D2A36:
    { const u8 result = u8(u8(ebx) & 1); zero = result == 0; }
    word4 = ebp;
    if (zero) goto at7D2A4B;
    ecx = entry - 0x128;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xADB);  // LuaObject_Destruct
at7D2A4B:
    if (part<u8>(word154, 3) == 0) goto at7D2ACB;
    word16C = game::exe::var::text::WheelHeight;  // "WheelHeight"
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = edi;
    memory<u8>(esi + 0x1F8) = u8(1);
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xAFA);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x2Cu;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xB0C);  // LuaObject_GetNumber
    memory<float>(esi + 0x1FC) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xB22);  // LuaObject_Destruct
    word16C = game::exe::var::text::GroundPitch;  // "GroundPitch"
    edx = entry - 0x150;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xB33);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x2Du;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xB45);  // LuaObject_GetNumber
    memory<float>(esi + 0x200) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xB5B);  // LuaObject_Destruct
at7D2ACB:
    word16C = game::exe::var::text::WaterPitch;  // "WaterPitch"
    eax = entry - 0x150;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xB6C);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x2Eu;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xB7E);  // LuaObject_GetNumber
    memory<float>(esi + 0x204) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xB94);  // LuaObject_Destruct
    word16C = game::exe::var::text::GlideRate;  // "GlideRate"
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xBA5);  // LuaObject_GetByName
    ecx = eax;
    word4 = 0x2Fu;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xBB7);  // LuaObject_GetNumber
    memory<float>(esi + 0x208) = float(fpu.pop());
    ecx = entry - 0x150;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xBCD);  // LuaObject_Destruct
    word16C = game::exe::var::text::CarrierBased;  // "CarrierBased"
    edx = entry - 0x78;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xBE1);  // LuaObject_GetByName
    ecx = entry - 0x78;
    word4 = 0x30u;
    enter(c, entry - 0x168, game::exe::fn::planes::luaIsNil, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xBF8);  // LuaObject_IsNil
    if (u8(eax) != 0) goto at7D2B80;
    ecx = entry - 0x78;
    enter(c, entry - 0x168, game::exe::fn::mission::yesNo, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xC08);  // LuaObject_GetBoolean
    memory<u8>(esi + 0x160) = u8(u8(eax));
    goto at7D2B87;
at7D2B80:
    memory<u8>(esi + 0x160) = u8(0);
at7D2B87:
    word16C = game::exe::var::text::DropAngle;  // "DropAngle"
    eax = entry - 0x150;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xC28);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x31u);
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xC37);  // LuaObject_GetNumber
    memory<float>(esi + 0x1F0) = float(fpu.pop());
    ecx = entry - 0x150;
    part<u8>(word4, 0) = u8(0x30u);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xC4E);  // LuaObject_Destruct
    word16C = game::exe::var::text::KamikazeBulletClass;  // "KamikazeBulletClass"
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xC5F);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x32u);
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toInteger, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xC6E);  // LuaObject_GetInteger
    ecx = entry - 0x150;
    memory<u32>(esi + 0x20C) = eax;
    part<u8>(word4, 0) = u8(0x30u);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xC85);  // LuaObject_Destruct
    edx = memory<u32>(esi + 0x20C);
    ecx = entry - 0x13C;
    enter(c, entry - 0x168, game::exe::fn::weapons::BSP_BulletClass_GetOrCreate, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xC94);  // BulletClass_GetOrCreate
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
    enter(c, entry - 0x16C, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xCBC);
at7D2C2C:
    if (ebx == 0) goto at7D2C46;
    edx = ebx + 4;
    word16C = edx;
    enter(c, entry - 0x16C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xCCA);
    if (eax != 0) goto at7D2C46;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax);
    ecx = ebx;
    enter(c, entry - 0x168, edx, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xCD6);
at7D2C46:
    eax = word13C;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x30u);
    if (zero) goto at7D2C6E;
    ebx = eax;
    eax += 4;
    word16C = eax;
    enter(c, entry - 0x16C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xCF2);
    if (eax != 0) goto at7D2C6E;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax);
    ecx = ebx;
    enter(c, entry - 0x168, edx, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xCFE);
at7D2C6E:
    word16C = game::exe::var::text::Wreck;  // "Wreck"
    eax = entry - 0x150;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xD0F);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x34u);
    enter(c, entry - 0x168, game::exe::fn::planes::luaIsNil, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xD1E);  // LuaObject_IsNil
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = entry - 0x150;
    setLow(ebx, (zero) ? 1 : 0);
    part<u8>(word4, 0) = u8(0x30u);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xD34);  // LuaObject_Destruct
    if (u8(ebx) == 0) goto at7D2D23;
    word16C = game::exe::var::text::Wreck;  // "Wreck"
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xD49);  // LuaObject_GetByName
    setLow(ebx, 0x35u);
    ecx = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x168, game::exe::fn::lua::text, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xD59);  // LuaObject_GetString
    word16C = eax;
    ecx = entry - 0x13C;
    enter(c, entry - 0x16C, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xD63);  // NativeString_Assign
    ecx = entry - 0x13C;
    part<u8>(word4, 0) = u8(0x36u);
    enter(c, entry - 0x168, game::exe::fn::other::BSP_WreckClass_GetOrCreate, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xD74);  // WreckClass_GetOrCreate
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
    enter(c, entry - 0x174, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xD99);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x174, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xDA0);  // SizedStoragePool_ReturnBlock
at7D2D10:
    ecx = entry - 0x150;
    part<u8>(word4, 0) = u8(0x30u);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xDB1);  // LuaObject_Destruct
    goto at7D2D2D;
at7D2D23:
    memory<u32>(esi + 0x21C) = 0;
at7D2D2D:
    word16C = game::exe::var::text::ExplosionEfx;  // "ExplosionEfx"
    edx = entry - 0x150;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xDCE);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x37u);
    enter(c, entry - 0x168, game::exe::fn::planes::luaIsNil, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xDDD);  // LuaObject_IsNil
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = entry - 0x150;
    setLow(ebx, (zero) ? 1 : 0);
    part<u8>(word4, 0) = u8(0x30u);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xDF3);  // LuaObject_Destruct
    if (u8(ebx) == 0) goto at7D2E1B;
    word16C = game::exe::var::text::ExplosionEfx;  // "ExplosionEfx"
    eax = entry - 0x150;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xE0C);  // LuaObject_GetByName
    word16C = 1;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x38u);
    enter(c, entry - 0x16C, game::exe::fn::scriptArgs::toInteger, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xE1D);  // LuaObject_GetInteger
    edx = eax;
    ecx = entry - 0x158;
    enter(c, entry - 0x16C, game::exe::fn::units::effectByName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xE28);  // EffectHandle_Acquire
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
    enter(c, entry - 0x16C, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xE50);
at7D2DC0:
    if (ebx == 0) goto at7D2DDA;
    ecx = ebx + 4;
    word16C = ecx;
    enter(c, entry - 0x16C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xE5E);
    if (eax != 0) goto at7D2DDA;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0x168, eax, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xE6A);
at7D2DDA:
    eax = word158;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x38u);
    if (zero) goto at7D2E0A;
    ebx = eax;
    eax += 4;
    word16C = eax;
    enter(c, entry - 0x16C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xE86);
    if (eax != 0) goto at7D2E02;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0x168, eax, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xE92);
at7D2E02:
    word158 = 0;
at7D2E0A:
    ecx = entry - 0x150;
    part<u8>(word4, 0) = u8(0x30u);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xEAB);  // LuaObject_Destruct
at7D2E1B:
    word16C = game::exe::var::text::ShellsEfx;  // "ShellsEfx"
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xEBC);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x3Au);
    enter(c, entry - 0x168, game::exe::fn::planes::luaIsNil, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xECB);  // LuaObject_IsNil
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = entry - 0x150;
    setLow(ebx, (zero) ? 1 : 0);
    part<u8>(word4, 0) = u8(0x30u);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xEE1);  // LuaObject_Destruct
    if (u8(ebx) == 0) goto at7D2F09;
    word16C = game::exe::var::text::ShellsEfx;  // "ShellsEfx"
    edx = entry - 0x150;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xEFA);  // LuaObject_GetByName
    word16C = 1;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x3Bu);
    enter(c, entry - 0x16C, game::exe::fn::scriptArgs::toInteger, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xF0B);  // LuaObject_GetInteger
    edx = eax;
    ecx = entry - 0x158;
    enter(c, entry - 0x16C, game::exe::fn::units::effectByName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xF16);  // EffectHandle_Acquire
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
    enter(c, entry - 0x16C, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xF3E);
at7D2EAE:
    if (ebx == 0) goto at7D2EC8;
    eax = ebx + 4;
    word16C = eax;
    enter(c, entry - 0x16C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xF4C);
    if (eax != 0) goto at7D2EC8;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0x168, eax, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xF58);
at7D2EC8:
    eax = word158;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x3Bu);
    if (zero) goto at7D2EF8;
    ebx = eax;
    eax += 4;
    word16C = eax;
    enter(c, entry - 0x16C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xF74);
    if (eax != 0) goto at7D2EF0;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0x168, eax, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xF80);
at7D2EF0:
    word158 = 0;
at7D2EF8:
    ecx = entry - 0x150;
    part<u8>(word4, 0) = u8(0x30u);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xF99);  // LuaObject_Destruct
at7D2F09:
    word16C = game::exe::var::text::EngineEfxes;  // "EngineEfxes"
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xFAA);  // LuaObject_GetByName
    ecx = entry - 0x150;
    part<u8>(word4, 0) = u8(0x3Du);
    enter(c, entry - 0x168, game::exe::fn::luaObject::isTable, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xFBB);  // LuaObject_IsTable
    if (u8(eax) == 0) goto at7D304B;
    ebx = 1;
    word16C = ebx;
    edx = entry - 0x128;
    word170 = edx;
    ecx = entry - 0x150;
    enter(c, entry - 0x170, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xFD7);  // LuaObject_GetByIndex
    ecx = eax;
    part<u8>(word4, 0) = u8(0x3Eu);
    enter(c, entry - 0x168, game::exe::fn::mission::isWhole, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xFE6);  // LuaObject_IsInteger
    ecx = entry - 0x128;
    part<u8>(word154, 3) = u8(u8(eax));
    part<u8>(word4, 0) = u8(0x3Du);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0xFFB);  // LuaObject_Destruct
    if (part<u8>(word154, 3) == 0) goto at7D304B;
at7D2F76:
    word16C = ebx;
    eax = entry - 0x128;
    word170 = eax;
    ecx = entry - 0x150;
    enter(c, entry - 0x170, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1015);  // LuaObject_GetByIndex
    ecx = eax;
    part<u8>(word4, 0) = u8(0x3Fu);
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toInteger, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1024);  // LuaObject_GetInteger
    ecx = entry - 0x128;
    word13C = eax;
    part<u8>(word4, 0) = u8(0x3Du);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1039);  // LuaObject_Destruct
    edx = word13C;
    word16C = ecx;
    ecx = (entry - 0x16C);
    word158 = (entry - 0x16C);
    word170 = 1;
    enter(c, entry - 0x170, game::exe::fn::units::effectByName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x104B);  // EffectHandle_Acquire
    ecx = entry - 0x50;
    enter(c, entry - 0x16C, game::exe::fn::planes::BSP_PlaneEngineEffect_Construct, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1057);  // PlaneEngineEffect_Construct
    word16C = eax;
    ecx = esi + 0x250;
    part<u8>(word4, 0) = u8(0x40u);
    enter(c, entry - 0x16C, game::exe::fn::planes::BSP_PlaneEngineEffectVector_PushBack, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x106B);  // PlaneEngineEffectVector_PushBack
    eax = word50;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x3Du);
    if (zero) goto at7D300A;
    word13C = eax;
    eax += 4;
    word16C = eax;
    enter(c, entry - 0x16C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x108C);
    if (eax != 0) goto at7D300A;
    ecx = word13C;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx);
    enter(c, entry - 0x168, eax, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x109A);
at7D300A:
    ebx += 1;
    word16C = ebx;
    ecx = entry - 0x128;
    word170 = ecx;
    ecx = entry - 0x150;
    enter(c, entry - 0x170, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x10AC);  // LuaObject_GetByIndex
    ecx = eax;
    part<u8>(word4, 0) = u8(0x3Eu);
    enter(c, entry - 0x168, game::exe::fn::mission::isWhole, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x10BB);  // LuaObject_IsInteger
    ecx = entry - 0x128;
    part<u8>(word154, 3) = u8(u8(eax));
    part<u8>(word4, 0) = u8(0x3Du);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x10D0);  // LuaObject_Destruct
    if (part<u8>(word154, 3) != 0) goto at7D2F76;
at7D304B:
    ecx = entry - 0x150;
    part<u8>(word4, 0) = u8(0x30u);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x10EC);  // LuaObject_Destruct
    word16C = game::exe::var::text::EngineFireEfx;  // "EngineFireEfx"
    edx = entry - 0x128;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x10FD);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x41u);
    enter(c, entry - 0x168, game::exe::fn::planes::luaIsNil, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x110C);  // LuaObject_IsNil
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = entry - 0x128;
    setLow(ebx, (zero) ? 1 : 0);
    part<u8>(word4, 0) = u8(0x30u);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1122);  // LuaObject_Destruct
    if (u8(ebx) == 0) goto at7D314A;
    word16C = game::exe::var::text::EngineFireEfx;  // "EngineFireEfx"
    eax = entry - 0x150;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x113B);  // LuaObject_GetByName
    word16C = 1;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x42u);
    enter(c, entry - 0x16C, game::exe::fn::scriptArgs::toInteger, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x114C);  // LuaObject_GetInteger
    edx = eax;
    ecx = entry - 0x158;
    enterPatch(c, entry - 0x16C, patch125255A_7D1F70, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1157);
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
    enter(c, entry - 0x16C, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x117F);
at7D30EF:
    if (ebx == 0) goto at7D3109;
    ecx = ebx + 4;
    word16C = ecx;
    enter(c, entry - 0x16C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x118D);
    if (eax != 0) goto at7D3109;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0x168, eax, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1199);
at7D3109:
    eax = word158;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x42u);
    if (zero) goto at7D3139;
    ebx = eax;
    eax += 4;
    word16C = eax;
    enter(c, entry - 0x16C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x11B5);
    if (eax != 0) goto at7D3131;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0x168, eax, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x11C1);
at7D3131:
    word158 = 0;
at7D3139:
    ecx = entry - 0x150;
    part<u8>(word4, 0) = u8(0x30u);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x11DA);  // LuaObject_Destruct
at7D314A:
    word16C = 1;
    ebx = 0;
    word170 = 0xBu;
    ecx = entry - 0x13C;
    word13C = ebx;
    word138 = ebx;
    enter(c, entry - 0x170, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x11F1);  // NativeString_Resize
    eax = word138;
    if (eax == ebx) goto at7D317F;
    ecx = word13C;
    ecx += 1;
    word16C = ecx;
    word170 = game::exe::var::text::LowPlaneAlt;  // "LowPlaneAlt"
    word174 = eax;
    enter(c, entry - 0x174, game::exe::fn::other::memcpy, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x120C);  // _memcpy
at7D317F:
    word16C = 1;
    edx = entry - 0x13C;
    ecx = entry - 0x158;
    part<u8>(word4, 0) = u8(0x44u);
    enter(c, entry - 0x16C, game::exe::fn::other::BSP_EffectHandle_AcquireByName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1226);  // EffectHandle_AcquireByName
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
    enter(c, entry - 0x16C, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x124E);
at7D31BE:
    if (ebx == 0) goto at7D31D8;
    edx = ebx + 4;
    word16C = edx;
    enter(c, entry - 0x16C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x125C);
    if (eax != 0) goto at7D31D8;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax);
    ecx = ebx;
    enter(c, entry - 0x168, edx, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1268);
at7D31D8:
    eax = word158;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x44u);
    if (zero) goto at7D3208;
    ebx = eax;
    eax += 4;
    word16C = eax;
    enter(c, entry - 0x16C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1284);
    if (eax != 0) goto at7D3200;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax);
    ecx = ebx;
    enter(c, entry - 0x168, edx, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1290);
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
    enter(c, entry - 0x174, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x12B8);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x174, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x12BF);  // SizedStoragePool_ReturnBlock
at7D322F:
    word16C = game::exe::var::text::DamageSmokeEfx;  // "DamageSmokeEfx"
    eax = entry - 0xB4;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x12D3);  // LuaObject_GetByName
    ecx = entry - 0xB4;
    part<u8>(word4, 0) = u8(0x46u);
    enter(c, entry - 0x168, game::exe::fn::luaObject::isTable, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x12E7);  // LuaObject_IsTable
    if (u8(eax) == 0) goto at7D3376;
    ebx = 1;
    word16C = ebx;
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = entry - 0xB4;
    enter(c, entry - 0x170, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1306);  // LuaObject_GetByIndex
    ecx = eax;
    part<u8>(word4, 0) = u8(0x47u);
    enter(c, entry - 0x168, game::exe::fn::mission::isWhole, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1315);  // LuaObject_IsInteger
    ecx = entry - 0x150;
    part<u8>(word154, 3) = u8(u8(eax));
    part<u8>(word4, 0) = u8(0x46u);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x132A);  // LuaObject_Destruct
    if (part<u8>(word154, 3) == 0) goto at7D3376;
at7D32A5:
    word16C = ebx;
    edx = entry - 0x150;
    word170 = edx;
    ecx = entry - 0xB4;
    enter(c, entry - 0x170, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1347);  // LuaObject_GetByIndex
    ecx = eax;
    part<u8>(word4, 0) = u8(0x48u);
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toInteger, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1356);  // LuaObject_GetInteger
    ecx = entry - 0x150;
    word13C = eax;
    part<u8>(word4, 0) = u8(0x46u);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x136B);  // LuaObject_Destruct
    edx = word13C;
    word16C = 1;
    ecx = entry - 0x158;
    enter(c, entry - 0x16C, game::exe::fn::units::effectByName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x137A);  // EffectHandle_Acquire
    word16C = eax;
    ecx = esi + 0x224;
    part<u8>(word4, 0) = u8(0x49u);
    enter(c, entry - 0x16C, game::exe::fn::other::BSP_RefCountedPointerVector_PushBack, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x138E);  // RefCountedPointerVector_PushBack
    eax = word158;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x46u);
    if (zero) goto at7D3332;
    word13C = eax;
    eax += 4;
    word16C = eax;
    enter(c, entry - 0x16C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x13AC);
    if (eax != 0) goto at7D332A;
    ecx = word13C;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax);
    enter(c, entry - 0x168, edx, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x13BA);
at7D332A:
    word158 = 0;
at7D3332:
    ebx += 1;
    word16C = ebx;
    eax = entry - 0x150;
    word170 = eax;
    ecx = entry - 0xB4;
    enter(c, entry - 0x170, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x13D7);  // LuaObject_GetByIndex
    ecx = eax;
    part<u8>(word4, 0) = u8(0x47u);
    enter(c, entry - 0x168, game::exe::fn::mission::isWhole, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x13E6);  // LuaObject_IsInteger
    ecx = entry - 0x150;
    part<u8>(word154, 3) = u8(u8(eax));
    part<u8>(word4, 0) = u8(0x46u);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x13FB);  // LuaObject_Destruct
    if (part<u8>(word154, 3) != 0) goto at7D32A5;
at7D3376:
    word16C = game::exe::var::text::WingTipEfx;  // "WingTipEfx"
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1417);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x4Au);
    enter(c, entry - 0x168, game::exe::fn::planes::luaIsNil, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1426);  // LuaObject_IsNil
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = entry - 0x150;
    setLow(ebx, (zero) ? 1 : 0);
    part<u8>(word4, 0) = u8(0x46u);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x143C);  // LuaObject_Destruct
    if (u8(ebx) == 0) goto at7D3464;
    word16C = game::exe::var::text::WingTipEfx;  // "WingTipEfx"
    edx = entry - 0x150;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1455);  // LuaObject_GetByName
    word16C = 1;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x4Bu);
    enter(c, entry - 0x16C, game::exe::fn::scriptArgs::toInteger, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1466);  // LuaObject_GetInteger
    edx = eax;
    ecx = entry - 0x158;
    enter(c, entry - 0x16C, game::exe::fn::units::effectByName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1471);  // EffectHandle_Acquire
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
    enter(c, entry - 0x16C, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1499);
at7D3409:
    if (ebx == 0) goto at7D3423;
    eax = ebx + 4;
    word16C = eax;
    enter(c, entry - 0x16C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x14A7);
    if (eax != 0) goto at7D3423;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0x168, eax, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x14B3);
at7D3423:
    eax = word158;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x4Bu);
    if (zero) goto at7D3453;
    ebx = eax;
    eax += 4;
    word16C = eax;
    enter(c, entry - 0x16C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x14CF);
    if (eax != 0) goto at7D344B;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0x168, eax, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x14DB);
at7D344B:
    word158 = 0;
at7D3453:
    ecx = entry - 0x150;
    part<u8>(word4, 0) = u8(0x46u);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x14F4);  // LuaObject_Destruct
at7D3464:
    word16C = game::exe::var::text::BayDoor;  // "BayDoor"
    ecx = entry - 0xA0;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1508);  // LuaObject_GetByName
    ecx = entry - 0xA0;
    part<u8>(word4, 0) = u8(0x4Du);
    enter(c, entry - 0x168, game::exe::fn::luaObject::isTable, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x151C);  // LuaObject_IsTable
    if (u8(eax) == 0) goto at7D354A;
    word16C = game::exe::var::text::OpenAngle;  // "OpenAngle"
    edx = entry - 0x150;
    word170 = edx;
    ecx = entry - 0xA0;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x153A);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x4Eu);
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1549);  // LuaObject_GetNumber
    memory<float>(esi + 0x5A8) = float(fpu.pop());
    ecx = entry - 0x150;
    part<u8>(word4, 0) = u8(0x4Du);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1560);  // LuaObject_Destruct
    word16C = game::exe::var::text::ClosedAngle;  // "ClosedAngle"
    eax = entry - 0x128;
    word170 = eax;
    ecx = entry - 0xA0;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1576);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x4Fu);
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1585);  // LuaObject_GetNumber
    memory<float>(esi + 0x5AC) = float(fpu.pop());
    ecx = entry - 0x128;
    part<u8>(word4, 0) = u8(0x4Du);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x159C);  // LuaObject_Destruct
    word16C = game::exe::var::text::TimeToOpen;  // "TimeToOpen"
    ecx = entry - 0xF0;
    word170 = ecx;
    ecx = entry - 0xA0;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x15B2);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x50u);
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x15C1);  // LuaObject_GetNumber
    memory<float>(esi + 0x5B0) = float(fpu.pop());
    ecx = entry - 0xF0;
    part<u8>(word4, 0) = u8(0x4Du);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x15D8);  // LuaObject_Destruct
    goto at7D357A;
at7D354A:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE7D1C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x5A8) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE7D20); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x5AC) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A2F0); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x5B0) = x0.u[0];
at7D357A:
    word16C = game::exe::var::text::BowWaves;  // "BowWaves"
    edx = entry - 0x8C;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x161E);  // LuaObject_GetByName
    ecx = entry - 0x8C;
    part<u8>(word4, 0) = u8(0x51u);
    enter(c, entry - 0x168, game::exe::fn::luaObject::isTable, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1632);  // LuaObject_IsTable
    if (u8(eax) == 0) goto at7D370B;
    word16C = 1;
    eax = entry - 0x150;
    word170 = eax;
    ecx = entry - 0x8C;
    enter(c, entry - 0x170, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x164D);  // LuaObject_GetByIndex
    ecx = eax;
    part<u8>(word4, 0) = u8(0x52u);
    enter(c, entry - 0x168, game::exe::fn::planes::luaIsNil, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x165C);  // LuaObject_IsNil
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = entry - 0x150;
    setLow(ebx, (zero) ? 1 : 0);
    part<u8>(word4, 0) = u8(0x51u);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1672);  // LuaObject_Destruct
    if (u8(ebx) == 0) goto at7D370B;
    word158 = 1;
at7D35F2:
    ecx = word158;
    word16C = ecx;
    edx = entry - 0x150;
    word170 = edx;
    ecx = entry - 0x8C;
    enter(c, entry - 0x170, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1698);  // LuaObject_GetByIndex
    word100 = 0;
    word16C = 1;
    ecx = entry - 0x150;
    part<u8>(word4, 0) = u8(0x54u);
    enter(c, entry - 0x16C, game::exe::fn::scriptArgs::toInteger, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x16B3);  // LuaObject_GetInteger
    edx = eax;
    ecx = entry - 0x13C;
    enter(c, entry - 0x16C, game::exe::fn::units::effectByName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x16BE);  // EffectHandle_Acquire
    eax = memory<u32>(eax);
    if (eax == 0) goto at7D3642;
    word100 = eax;
    eax += 4;
    word16C = eax;
    enter(c, entry - 0x16C, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x16D2);
at7D3642:
    eax = word13C;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x54u);
    if (zero) goto at7D3672;
    ebx = eax;
    eax += 4;
    word16C = eax;
    enter(c, entry - 0x16C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x16EE);
    if (eax != 0) goto at7D366A;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax);
    ecx = ebx;
    enter(c, entry - 0x168, edx, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x16FA);
at7D366A:
    word13C = 0;
at7D3672:
    eax = entry - 0x100;
    word16C = eax;
    ecx = esi + 0x550;
    enter(c, entry - 0x16C, game::exe::fn::planes::BSP_PlaneBowWaveVector_PushBack, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1712);  // PlaneBowWaveVector_PushBack
    ebx = word100;
    { const u32 result = u32(ebx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x53u);
    if (zero) goto at7D36B0;
    ecx = ebx + 4;
    word16C = ecx;
    enter(c, entry - 0x16C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x172C);
    if (eax != 0) goto at7D36A8;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0x168, eax, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1738);
at7D36A8:
    word100 = 0;
at7D36B0:
    ecx = entry - 0x150;
    part<u8>(word4, 0) = u8(0x51u);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1751);  // LuaObject_Destruct
    eax = word158;
    eax += 1;
    word16C = eax;
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = entry - 0x8C;
    word158 = eax;
    enter(c, entry - 0x170, game::exe::fn::lua::byIndex, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x176E);  // LuaObject_GetByIndex
    ecx = eax;
    part<u8>(word4, 0) = u8(0x52u);
    enter(c, entry - 0x168, game::exe::fn::planes::luaIsNil, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x177D);  // LuaObject_IsNil
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = entry - 0x150;
    setLow(ebx, (zero) ? 1 : 0);
    part<u8>(word4, 0) = u8(0x51u);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1793);  // LuaObject_Destruct
    if (u8(ebx) != 0) goto at7D35F2;
at7D370B:
    word16C = game::exe::var::text::ParaReload;  // "ParaReload"
    edx = entry - 0x64;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x17AF);  // LuaObject_GetByName
    ecx = entry - 0x64;
    part<u8>(word4, 0) = u8(0x56u);
    enter(c, entry - 0x168, game::exe::fn::planes::luaIsNil, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x17C3);  // LuaObject_IsNil
    if (u8(eax) != 0) goto at7D374F;
    ecx = entry - 0x64;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x17D3);  // LuaObject_GetNumber
    fpu.push(1.0);
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    memory<float>(esi + 0x5B4) = float(fpu.pop());
    goto at7D375A;
at7D374F:
    x0 = {};
    memory<u32>(esi + 0x5B4) = x0.u[0];
at7D375A:
    eax = memory<u32>(esi);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CF87C8); x0 = {}; x0.u[0] = bits; }
    edx = memory<u32>(eax + 0x18);
    word16C = 0x10u;
    ecx = esi;
    memory<u32>(esi + 0x5F8) = x0.u[0];
    enter(c, entry - 0x16C, edx, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1805);
    if (u8(eax) != 0) goto at7D3788;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x18);
    word16C = 0x16u;
    ecx = esi;
    enter(c, entry - 0x16C, edx, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1814);
    if (u8(eax) == 0) goto at7D3798;
at7D3788:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3D34); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x5F8) = x0.u[0];
at7D3798:
    word16C = game::exe::var::text::GearsPullTime;  // "GearsPullTime"
    eax = entry - 0x150;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1839);  // LuaObject_GetByName
    fpu.push(memory<float>(esi + 0x5F8));
    word16C = ecx;
    ecx = eax;
    part<float>(word16C, 0) = float(fpu.pop());
    part<u8>(word4, 0) = u8(0x57u);
    enter(c, entry - 0x16C, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1852);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x5F8) = float(fpu.pop());
    ecx = entry - 0x150;
    part<u8>(word4, 0) = u8(0x56u);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1869);  // LuaObject_Destruct
    word16C = game::exe::var::text::PartAnims;  // "PartAnims"
    ecx = entry - 0xC8;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x187D);  // LuaObject_GetByName
    ecx = entry - 0xC8;
    part<u8>(word4, 0) = u8(0x58u);
    enter(c, entry - 0x168, game::exe::fn::luaObject::isTable, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1891);  // LuaObject_IsTable
    if (u8(eax) == 0) goto at7D3CAA;
    word16C = game::exe::var::text::Gears;  // "Gears"
    edx = entry - 0x150;
    word170 = edx;
    ecx = entry - 0xC8;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x18AF);  // LuaObject_GetByName
    ecx = entry - 0x150;
    part<u8>(word4, 0) = u8(0x59u);
    enter(c, entry - 0x168, game::exe::fn::luaObject::isTable, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x18C0);  // LuaObject_IsTable
    if (u8(eax) == 0) goto at7D397F;
    word16C = 2;
    eax = entry - 0x114;
    word170 = eax;
    ecx = entry - 0x150;
    enter(c, entry - 0x170, game::exe::fn::scriptArgs::argument, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x18D8);  // LuaObject_ArgumentAt
    ebx = eax;
    word16C = 1;
    ecx = entry - 0xDC;
    word170 = ecx;
    ecx = entry - 0x150;
    part<u8>(word4, 0) = u8(0x5Au);
    enter(c, entry - 0x170, game::exe::fn::scriptArgs::argument, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x18F5);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(0x5Bu);
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1904);  // LuaObject_GetNumber
    part<float>(word13C, 0) = float(fpu.pop());
    ecx = ebx;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x190F);  // LuaObject_GetNumber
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
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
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
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1992);  // LuaObject_Destruct
    ecx = entry - 0x114;
    part<u8>(word4, 0) = u8(0x59u);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x19A3);  // LuaObject_Destruct
    word16C = 3;
    eax = entry - 0x13C;
    word170 = eax;
    ecx = entry - 0x150;
    enter(c, entry - 0x170, game::exe::fn::scriptArgs::argument, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x19B3);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(0x5Cu);
    enter(c, entry - 0x168, game::exe::fn::script::BSP_LuaObject_IsNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x19C2);  // LuaObject_IsNumber
    ecx = entry - 0x13C;
    setLow(ebx, u8(eax));
    part<u8>(word4, 0) = u8(0x59u);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x19D5);  // LuaObject_Destruct
    if (u8(ebx) == 0) goto at7D397F;
    word16C = 3;
    ecx = entry - 0x114;
    word170 = ecx;
    ecx = entry - 0x150;
    enter(c, entry - 0x170, game::exe::fn::scriptArgs::argument, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x19E9);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(0x5Du);
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x19F8);  // LuaObject_GetNumber
    memory<float>(esi + 0x5D0) = float(fpu.pop());
    ecx = entry - 0x114;
    part<u8>(word4, 0) = u8(0x59u);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1A0F);  // LuaObject_Destruct
at7D397F:
    word16C = game::exe::var::text::Wings;  // "Wings"
    edx = entry - 0x128;
    word170 = edx;
    ecx = entry - 0xC8;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1A25);  // LuaObject_GetByName
    ecx = entry - 0x128;
    part<u8>(word4, 0) = u8(0x5Eu);
    enter(c, entry - 0x168, game::exe::fn::luaObject::isTable, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1A36);  // LuaObject_IsTable
    if (u8(eax) == 0) goto at7D3AF5;
    word16C = 2;
    eax = entry - 0xDC;
    word170 = eax;
    ecx = entry - 0x128;
    enter(c, entry - 0x170, game::exe::fn::scriptArgs::argument, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1A51);  // LuaObject_ArgumentAt
    ebx = eax;
    word16C = 1;
    ecx = entry - 0x114;
    word170 = ecx;
    ecx = entry - 0x128;
    part<u8>(word4, 0) = u8(0x5Fu);
    enter(c, entry - 0x170, game::exe::fn::scriptArgs::argument, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1A6B);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(0x60u);
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1A7A);  // LuaObject_GetNumber
    part<float>(word13C, 0) = float(fpu.pop());
    ecx = ebx;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1A85);  // LuaObject_GetNumber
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
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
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
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1B05);  // LuaObject_Destruct
    ecx = entry - 0xDC;
    part<u8>(word4, 0) = u8(0x5Eu);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1B19);  // LuaObject_Destruct
    word16C = 3;
    eax = entry - 0x13C;
    word170 = eax;
    ecx = entry - 0x128;
    enter(c, entry - 0x170, game::exe::fn::scriptArgs::argument, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1B29);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(0x61u);
    enter(c, entry - 0x168, game::exe::fn::script::BSP_LuaObject_IsNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1B38);  // LuaObject_IsNumber
    ecx = entry - 0x13C;
    setLow(ebx, u8(eax));
    part<u8>(word4, 0) = u8(0x5Eu);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1B4B);  // LuaObject_Destruct
    if (u8(ebx) == 0) goto at7D3AF5;
    word16C = 3;
    ecx = entry - 0x114;
    word170 = ecx;
    ecx = entry - 0x128;
    enter(c, entry - 0x170, game::exe::fn::scriptArgs::argument, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1B5F);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(0x62u);
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1B6E);  // LuaObject_GetNumber
    memory<float>(esi + 0x5E0) = float(fpu.pop());
    ecx = entry - 0x114;
    part<u8>(word4, 0) = u8(0x5Eu);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1B85);  // LuaObject_Destruct
at7D3AF5:
    word16C = game::exe::var::text::BayDoor;  // "BayDoor"
    edx = entry - 0xF0;
    word170 = edx;
    ecx = entry - 0xC8;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1B9B);  // LuaObject_GetByName
    ecx = entry - 0xF0;
    part<u8>(word4, 0) = u8(0x63u);
    enter(c, entry - 0x168, game::exe::fn::luaObject::isTable, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1BAC);  // LuaObject_IsTable
    if (u8(eax) == 0) goto at7D3C77;
    word16C = 2;
    eax = entry - 0xDC;
    word170 = eax;
    ecx = entry - 0xF0;
    enter(c, entry - 0x170, game::exe::fn::scriptArgs::argument, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1BCA);  // LuaObject_ArgumentAt
    ebx = eax;
    word16C = 1;
    ecx = entry - 0x114;
    word170 = ecx;
    ecx = entry - 0xF0;
    part<u8>(word4, 0) = u8(0x64u);
    enter(c, entry - 0x170, game::exe::fn::scriptArgs::argument, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1BE7);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(0x65u);
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1BF6);  // LuaObject_GetNumber
    part<float>(word13C, 0) = float(fpu.pop());
    ecx = ebx;
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1C01);  // LuaObject_GetNumber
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
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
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
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1C81);  // LuaObject_Destruct
    ecx = entry - 0xDC;
    part<u8>(word4, 0) = u8(0x63u);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1C95);  // LuaObject_Destruct
    word16C = 3;
    eax = entry - 0x13C;
    word170 = eax;
    ecx = entry - 0xF0;
    enter(c, entry - 0x170, game::exe::fn::scriptArgs::argument, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1CA8);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(0x66u);
    enter(c, entry - 0x168, game::exe::fn::script::BSP_LuaObject_IsNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1CB7);  // LuaObject_IsNumber
    ecx = entry - 0x13C;
    setLow(ebx, u8(eax));
    part<u8>(word4, 0) = u8(0x63u);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1CCA);  // LuaObject_Destruct
    if (u8(ebx) == 0) goto at7D3C77;
    word16C = 3;
    ecx = entry - 0x114;
    word170 = ecx;
    ecx = entry - 0xF0;
    enter(c, entry - 0x170, game::exe::fn::scriptArgs::argument, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1CE1);  // LuaObject_ArgumentAt
    ecx = eax;
    part<u8>(word4, 0) = u8(0x67u);
    enter(c, entry - 0x168, game::exe::fn::scriptArgs::toNumber, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1CF0);  // LuaObject_GetNumber
    memory<float>(esi + 0x5F0) = float(fpu.pop());
    ecx = entry - 0x114;
    part<u8>(word4, 0) = u8(0x63u);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1D07);  // LuaObject_Destruct
at7D3C77:
    ecx = entry - 0xF0;
    part<u8>(word4, 0) = u8(0x5Eu);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1D18);  // LuaObject_Destruct
    ecx = entry - 0x128;
    part<u8>(word4, 0) = u8(0x59u);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1D29);  // LuaObject_Destruct
    ecx = entry - 0x150;
    part<u8>(word4, 0) = u8(0x58u);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1D3A);  // LuaObject_Destruct
at7D3CAA:
    word16C = game::exe::var::text::TurboTime;  // "TurboTime"
    edx = entry - 0x114;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1D4B);  // LuaObject_GetByName
    fpu.push(0.0);
    word16C = ecx;
    part<float>(word16C, 0) = float(fpu.pop());
    ecx = eax;
    part<u8>(word4, 0) = u8(0x68u);
    enter(c, entry - 0x16C, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1D60);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x5FC) = float(fpu.pop());
    ecx = entry - 0x114;
    part<u8>(word4, 0) = u8(0x58u);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1D77);  // LuaObject_Destruct
    word16C = game::exe::var::text::TurboRechargingTime;  // "TurboRechargingTime"
    eax = entry - 0xDC;
    word170 = eax;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1D8B);  // LuaObject_GetByName
    fpu.push(0.0);
    word16C = ecx;
    part<float>(word16C, 0) = float(fpu.pop());
    ecx = eax;
    part<u8>(word4, 0) = u8(0x69u);
    enter(c, entry - 0x16C, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1DA0);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x600) = float(fpu.pop());
    ecx = entry - 0xDC;
    part<u8>(word4, 0) = u8(0x58u);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1DBA);  // LuaObject_Destruct
    word16C = game::exe::var::text::TurboStrength;  // "TurboStrength"
    ecx = entry - 0x150;
    word170 = ecx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1DCB);  // LuaObject_GetByName
    fpu.push(1.0);
    word16C = ecx;
    part<float>(word16C, 0) = float(fpu.pop());
    ecx = eax;
    part<u8>(word4, 0) = u8(0x6Au);
    enter(c, entry - 0x16C, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1DE0);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x604) = float(fpu.pop());
    ecx = entry - 0x150;
    part<u8>(word4, 0) = u8(0x58u);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1DF7);  // LuaObject_Destruct
    word16C = game::exe::var::text::TurboControlLimit;  // "TurboControlLimit"
    edx = entry - 0xF0;
    word170 = edx;
    ecx = edi;
    enter(c, entry - 0x170, game::exe::fn::lua::byName, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1E08);  // LuaObject_GetByName
    fpu.push(1.0);
    word16C = ecx;
    part<float>(word16C, 0) = float(fpu.pop());
    ecx = eax;
    part<u8>(word4, 0) = u8(0x6Bu);
    enter(c, entry - 0x16C, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1E1D);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x608) = float(fpu.pop());
    ecx = entry - 0xF0;
    part<u8>(word4, 0) = u8(0x58u);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1E34);  // LuaObject_Destruct
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] >= memory<float>(esi + 0x604))) goto at7D3DC0;
    x0 = {};
    memory<u32>(esi + 0x5FC) = x0.u[0];
at7D3DC0:
    ecx = entry - 0xC8;
    part<u8>(word4, 0) = u8(0x56u);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1E64);  // LuaObject_Destruct
    ecx = entry - 0x64;
    part<u8>(word4, 0) = u8(0x51u);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1E78);  // LuaObject_Destruct
    ecx = entry - 0x8C;
    part<u8>(word4, 0) = u8(0x4Du);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1E8C);  // LuaObject_Destruct
    ecx = entry - 0xA0;
    part<u8>(word4, 0) = u8(0x46u);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1EA0);  // LuaObject_Destruct
    ecx = entry - 0xB4;
    part<u8>(word4, 0) = u8(0x30u);
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1EB4);  // LuaObject_Destruct
    ecx = entry - 0x78;
    word4 = ebp;
    enter(c, entry - 0x168, game::exe::fn::lua::end, game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields + 0x1EC7);  // LuaObject_Destruct
    ecx = wordC;
    edi = word168;
    esi = word164;
    ebp = word160;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word15C;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::planes::BSP_PlaneClass_ReadLuaFields), "auto_script", "PlaneClass_ReadLuaFields", enter_7D1F70},
};
const bool installed = install(rows);
}  // namespace
}
