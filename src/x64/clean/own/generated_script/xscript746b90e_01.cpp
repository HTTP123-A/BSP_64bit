// xscript746b90e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript746b90e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscript746b90e {
namespace {
// 746B90
s32 UnitTypeName_Resolve(UnitTypeName* self, s32 defaultType) {
    if (exe::LuaObject_IsNil(self)) return defaultType;
    String string{};
    exe::NativeString_Assign(&string, exe::LuaObject_GetString(self));
    if (exe::NativeString_EqualsCStringInsensitive(&string, kText_Destroyer)) {
        string.destroy();
        return 7;
    }
    if (exe::NativeString_EqualsCStringInsensitive(&string, kText_Cruiser)) {
        string.destroy();
        return 10;
    }
    if (exe::NativeString_EqualsCStringInsensitive(&string, kText_LandingShip)) {
        string.destroy();
        return 12;
    }
    if (exe::NativeString_EqualsCStringInsensitive(&string, kText_Cargo)) {
        exe::NativeString_DestroyStorage(&string);
        return 11;
    }
    if (exe::NativeString_EqualsCStringInsensitive(&string, kText_BattleShip)) {
        exe::NativeString_DestroyStorage(&string);
        return 13;
    }
    if (exe::NativeString_EqualsCStringInsensitive(&string, kText_Submarine)) {
        exe::NativeString_DestroyStorage(&string);
        return 8;
    }
    if (exe::NativeString_EqualsCStringInsensitive(&string, kText_TorpedoBoat)) {
        exe::NativeString_DestroyStorage(&string);
        return 14;
    }
    if (exe::NativeString_EqualsCStringInsensitive(&string, kText_MotherShip)) {
        exe::NativeString_DestroyStorage(&string);
        return 9;
    }
    if (exe::NativeString_EqualsCStringInsensitive(&string, kText_ReconPlane)) {
        exe::NativeString_DestroyStorage(&string);
        return 20;
    }
    if (exe::NativeString_EqualsCStringInsensitive(&string, kText_Fighter)) {
        exe::NativeString_DestroyStorage(&string);
        return 19;
    }
    if (exe::NativeString_EqualsCStringInsensitive(&string, kText_DiveBomber)) {
        exe::NativeString_DestroyStorage(&string);
        return 18;
    }
    if (exe::NativeString_EqualsCStringInsensitive(&string, kText_TorpedoBomber)) {
        exe::NativeString_DestroyStorage(&string);
        return 17;
    }
    if (exe::NativeString_EqualsCStringInsensitive(&string, kText_Kamikaze)) {
        exe::NativeString_DestroyStorage(&string);
        return 23;
    }
    if (exe::NativeString_EqualsCStringInsensitive(&string, kText_Bomber)) {
        exe::NativeString_DestroyStorage(&string);
        return 16;
    }
    if (exe::NativeString_EqualsCStringInsensitive(&string, kText_AirField)) {
        exe::NativeString_DestroyStorage(&string);
        return 69;
    }
    if (exe::NativeString_EqualsCStringInsensitive(&string, kText_Shipyard)) {
        exe::NativeString_DestroyStorage(&string);
        return 70;
    }
    if (exe::NativeString_EqualsCStringInsensitive(&string, kText_LandVehicle)) {
        exe::NativeString_DestroyStorage(&string);
        return 25;
    }
    if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_LandFort)) {
        exe::NativeString_DestroyStorage(&string);
        return defaultType;
    }
    exe::NativeString_DestroyStorage(&string);
    return 27;
}

// 747800
void function_747800() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, 0xd83f98);
    return;
}

// 749210
// to be polished: plain form, because: plain form asked for
void enter_749210(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word74 = memory<u32>(entry - 0x74), &word78 = memory<u32>(entry - 0x78), &word7C = memory<u32>(entry - 0x7C), &word80 = memory<u32>(entry - 0x80);
    u32 &word84 = memory<u32>(entry - 0x84), &word88 = memory<u32>(entry - 0x88);
    word4 = 0xFFFFFFFFu;
    word8 = 0xC875A0u;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word74 = ebx;
    word78 = ebp;
    word7C = esi;
    word80 = edi;
    edi = arg1;
    word84 = edi;
    esi = ecx;
    enter(c, entry - 0x84, 0x960230u, 0x74923Bu);  // VehicleClass_ReadLuaFields
    word84 = 0xCE44ACu;  // "ExplosionEfx"
    eax = entry - 0x34;
    word88 = eax;
    ecx = edi;
    enter(c, entry - 0x88, 0xB67800u, 0x74924Cu);  // LuaObject_GetByName
    ebp = 0;
    word84 = 1;
    ecx = eax;
    word4 = ebp;
    enter(c, entry - 0x84, 0xB66290u, 0x74925Eu);  // LuaObject_GetInteger
    edx = eax;
    ecx = entry + 4;
    enter(c, entry - 0x84, 0x870CD0u, 0x74926Cu);  // EffectHandle_Acquire
    eax = memory<u32>(eax);
    ebx = memory<u32>(esi + 0x13C);
    { const u32 left = ebx, right = eax, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(1);
    if (zero) goto at7492AB;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x13C) = eax;
    if (zero) goto at749291;
    eax += 4;
    word84 = eax;
    enter(c, entry - 0x84, memory<u32>(0xCE221Cu), 0x749291u);
at749291:
    if (ebx == ebp) goto at7492AB;
    ecx = ebx + 4;
    word84 = ecx;
    enter(c, entry - 0x84, memory<u32>(0xCE2220u), 0x74929Fu);
    if (eax != 0) goto at7492AB;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0x80, eax, 0x7492ABu);
at7492AB:
    eax = arg1;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0);
    if (zero) goto at7492DA;
    ebx = eax;
    eax += 4;
    word84 = eax;
    enter(c, entry - 0x84, memory<u32>(0xCE2220u), 0x7492C7u);
    if (eax != 0) goto at7492D3;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0x80, eax, 0x7492D3u);
at7492D3:
    arg1 = ebp;
at7492DA:
    ecx = entry - 0x34;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x80, 0xB67700u, 0x7492EBu);  // LuaObject_Destruct
    word84 = 0xCFF8C4u;  // "SmokeFireEfx"
    ecx = entry - 0x70;
    word88 = ecx;
    ecx = edi;
    enter(c, entry - 0x88, 0xB67800u, 0x7492FCu);  // LuaObject_GetByName
    ecx = entry - 0x5C;
    word4 = 2;
    enter(c, entry - 0x80, 0xB65F50u, 0x74930Du);  // LuaObject_Construct
    ecx = entry - 0x48;
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x80, 0xB65F50u, 0x74931Bu);  // LuaObject_Construct
    edx = entry - 0x48;
    word84 = edx;
    eax = entry - 0x5C;
    setLow(ebx, 4);
    word88 = eax;
    ecx = entry - 0x70;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x88, 0xB67080u, 0x749337u);  // LuaObject_IterateFirst
    ecx = entry - 0x5C;
    word84 = ecx;
    ecx = entry - 0x70;
    enter(c, entry - 0x84, 0xB66420u, 0x749345u);  // LuaObject_IsUnbound
    if (u8(eax) != 0) goto at7493CE;
    word84 = 1;
    ecx = entry - 0x48;
    enter(c, entry - 0x84, 0xB66290u, 0x749358u);  // LuaObject_GetInteger
    edx = eax;
    ecx = entry + 4;
    enter(c, entry - 0x84, 0x870CD0u, 0x749366u);  // EffectHandle_Acquire
    eax = memory<u32>(eax);
    ebp = memory<u32>(esi + 0x160);
    { const u32 left = ebp, right = eax, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(5);
    if (zero) goto at7493A6;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esi + 0x160) = eax;
    if (zero) goto at74938B;
    eax += 4;
    word84 = eax;
    enter(c, entry - 0x84, memory<u32>(0xCE221Cu), 0x74938Bu);
at74938B:
    if (ebp == 0) goto at7493A6;
    edx = ebp + 4;
    word84 = edx;
    enter(c, entry - 0x84, memory<u32>(0xCE2220u), 0x749399u);
    if (eax != 0) goto at7493A6;
    eax = memory<u32>(ebp);
    edx = memory<u32>(eax);
    ecx = ebp;
    enter(c, entry - 0x80, edx, 0x7493A6u);
at7493A6:
    eax = arg1;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(u8(ebx));
    if (zero) goto at7493CE;
    ebp = eax;
    eax += 4;
    word84 = eax;
    enter(c, entry - 0x84, memory<u32>(0xCE2220u), 0x7493C1u);
    if (eax != 0) goto at7493CE;
    eax = memory<u32>(ebp);
    edx = memory<u32>(eax);
    ecx = ebp;
    enter(c, entry - 0x80, edx, 0x7493CEu);
at7493CE:
    word84 = 0xCFF8B4u;  // "DamageSmokeEfx"
    eax = entry - 0x34;
    word88 = eax;
    ecx = edi;
    enter(c, entry - 0x88, 0xB67800u, 0x7493DFu);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(6);
    enter(c, entry - 0x80, 0xB66A60u, 0x7493EBu);  // LuaObject_IsInteger
    ecx = entry - 0x34;
    part<u8>(arg1, 0) = u8(u8(eax));
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x80, 0xB67700u, 0x7493FFu);  // LuaObject_Destruct
    if (part<u8>(arg1, 0) == 0) goto at749494;
    word84 = 0xCFF8B4u;  // "DamageSmokeEfx"
    ecx = entry - 0x34;
    word88 = ecx;
    ecx = edi;
    enter(c, entry - 0x88, 0xB67800u, 0x74941Eu);  // LuaObject_GetByName
    word84 = 1;
    ecx = eax;
    part<u8>(word4, 0) = u8(7);
    enter(c, entry - 0x84, 0xB66290u, 0x74942Fu);  // LuaObject_GetInteger
    edx = eax;
    ecx = entry + 4;
    enter(c, entry - 0x84, 0x870CD0u, 0x74943Du);  // EffectHandle_Acquire
    word84 = eax;
    ecx = esi + 0x140;
    part<u8>(word4, 0) = u8(8);
    enter(c, entry - 0x84, 0x4D9C00u, 0x749451u);  // RefCountedPointerVector_PushBack
    eax = arg1;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(7);
    if (zero) goto at749485;
    ebp = eax;
    eax += 4;
    word84 = eax;
    enter(c, entry - 0x84, memory<u32>(0xCE2220u), 0x74946Du);
    if (eax != 0) goto at74947A;
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx);
    ecx = ebp;
    enter(c, entry - 0x80, eax, 0x74947Au);
at74947A:
    arg1 = 0;
at749485:
    ecx = entry - 0x34;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x80, 0xB67700u, 0x749492u);  // LuaObject_Destruct
    goto at7494A6;
at749494:
    ecx = esi + 0x160;
    word84 = ecx;
    ecx = esi + 0x140;
    enter(c, entry - 0x84, 0x4D9C00u, 0x7494A6u);  // RefCountedPointerVector_PushBack
at7494A6:
    word84 = 0xCFF8A0u;  // "SmokeFireChanceMul"
    edx = entry - 0x34;
    word88 = edx;
    ecx = edi;
    enter(c, entry - 0x88, 0xB67800u, 0x7494B7u);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(9);
    enter(c, entry - 0x80, 0xB66270u, 0x7494C3u);  // LuaObject_GetNumber
    memory<float>(esi + 0x164) = float(fpu.pop());
    ecx = entry - 0x34;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x80, 0xB67700u, 0x7494D6u);  // LuaObject_Destruct
    word84 = 0xCFF888u;  // "SmokeFireDurationMin"
    eax = entry - 0x34;
    word88 = eax;
    ecx = edi;
    enter(c, entry - 0x88, 0xB67800u, 0x7494E7u);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0xAu);
    enter(c, entry - 0x80, 0xB66270u, 0x7494F3u);  // LuaObject_GetNumber
    memory<float>(esi + 0x168) = float(fpu.pop());
    ecx = entry - 0x34;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x80, 0xB67700u, 0x749506u);  // LuaObject_Destruct
    word84 = 0xCFF870u;  // "SmokeFireDurationMax"
    ecx = entry - 0x34;
    word88 = ecx;
    ecx = edi;
    enter(c, entry - 0x88, 0xB67800u, 0x749517u);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0xBu);
    enter(c, entry - 0x80, 0xB66270u, 0x749523u);  // LuaObject_GetNumber
    memory<float>(esi + 0x16C) = float(fpu.pop());
    ecx = entry - 0x34;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x80, 0xB67700u, 0x749536u);  // LuaObject_Destruct
    word84 = 0xCFF864u;  // "CapturePost"
    edx = entry - 0x34;
    word88 = edx;
    ecx = edi;
    enter(c, entry - 0x88, 0xB67800u, 0x749547u);  // LuaObject_GetByName
    word84 = 0;
    ecx = eax;
    part<u8>(word4, 0) = u8(0xCu);
    enter(c, entry - 0x84, 0xB662F0u, 0x749558u);  // LuaReference_GetBooleanOrDefault
    ecx = entry - 0x34;
    memory<u8>(esi + 0x174) = u8(u8(eax));
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x80, 0xB67700u, 0x74956Bu);  // LuaObject_Destruct
    word84 = 0xCFF84Cu;  // "SecondaryExplosionEfx"
    eax = entry - 0x34;
    word88 = eax;
    ecx = edi;
    enter(c, entry - 0x88, 0xB67800u, 0x74957Cu);  // LuaObject_GetByName
    word84 = eax;
    ecx = entry - 0x70;
    part<u8>(word4, 0) = u8(0xDu);
    enter(c, entry - 0x84, 0xB67690u, 0x74958Eu);  // LuaObject_Assign
    ecx = entry - 0x34;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x80, 0xB67700u, 0x74959Bu);  // LuaObject_Destruct
    ecx = entry - 0x48;
    word84 = ecx;
    edx = entry - 0x5C;
    word88 = edx;
    ecx = entry - 0x70;
    enter(c, entry - 0x88, 0xB67080u, 0x7495AEu);  // LuaObject_IterateFirst
    eax = entry - 0x5C;
    word84 = eax;
    ecx = entry - 0x70;
    enter(c, entry - 0x84, 0xB66420u, 0x7495BCu);  // LuaObject_IsUnbound
    if (u8(eax) != 0) goto at74962E;
    ebp = esi + 0x150;
    goto at7495D0;
at7495D0:
    word84 = 1;
    ecx = entry - 0x48;
    enter(c, entry - 0x84, 0xB66290u, 0x7495DBu);  // LuaObject_GetInteger
    edx = eax;
    ecx = entry + 4;
    enter(c, entry - 0x84, 0x870CD0u, 0x7495E9u);  // EffectHandle_Acquire
    word84 = eax;
    ecx = ebp;
    part<u8>(word4, 0) = u8(0xEu);
    enter(c, entry - 0x84, 0x4D9C00u, 0x7495F9u);  // RefCountedPointerVector_PushBack
    ecx = entry + 4;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x80, 0x41DE40u, 0x749609u);  // RefCountedHandle_Release
    ecx = entry - 0x48;
    word84 = ecx;
    edx = entry - 0x5C;
    word88 = edx;
    ecx = entry - 0x70;
    enter(c, entry - 0x88, 0xB67190u, 0x74961Cu);  // LuaObject_IterateNext
    eax = entry - 0x5C;
    word84 = eax;
    ecx = entry - 0x70;
    enter(c, entry - 0x84, 0xB66420u, 0x74962Au);  // LuaObject_IsUnbound
    if (u8(eax) == 0) goto at7495D0;
at74962E:
    word84 = 0xCFF830u;  // "SecondaryExplosionChanceMul"
    ecx = entry - 0x34;
    word88 = ecx;
    ecx = edi;
    enter(c, entry - 0x88, 0xB67800u, 0x74963Fu);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0xFu);
    enter(c, entry - 0x80, 0xB66270u, 0x74964Bu);  // LuaObject_GetNumber
    memory<float>(esi + 0x170) = float(fpu.pop());
    ecx = entry - 0x34;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x80, 0xB67700u, 0x74965Eu);  // LuaObject_Destruct
    word84 = 0xCFF824u;  // "FakedType"
    edx = entry - 0x34;
    word88 = edx;
    ecx = edi;
    enter(c, entry - 0x88, 0xB67800u, 0x74966Fu);  // LuaObject_GetByName
    edx = 0x1Bu;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x10u);
    enter(c, entry - 0x80, 0x746B90u, 0x749680u);  // UnitTypeName_Resolve
    ecx = entry - 0x34;
    memory<u32>(esi + 0x178) = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x80, 0xB67700u, 0x749693u);  // LuaObject_Destruct
    word84 = 0xCFF81Cu;  // "MapIcon"
    eax = entry - 0x34;
    word88 = eax;
    ecx = edi;
    enter(c, entry - 0x88, 0xB67800u, 0x7496A4u);  // LuaObject_GetByName
    word84 = 0;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x11u);
    enter(c, entry - 0x84, 0xB66380u, 0x7496B5u);  // LuaReference_GetIntegerOrDefault
    ecx = entry - 0x34;
    memory<u32>(esi + 0x17C) = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x80, 0xB67700u, 0x7496C8u);  // LuaObject_Destruct
    word84 = 0xCFF810u;  // "Fortress"
    ecx = entry - 0x34;
    word88 = ecx;
    ecx = edi;
    enter(c, entry - 0x88, 0xB67800u, 0x7496D9u);  // LuaObject_GetByName
    word84 = 0;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x12u);
    enter(c, entry - 0x84, 0xB662F0u, 0x7496EAu);  // LuaReference_GetBooleanOrDefault
    ecx = entry - 0x34;
    memory<u8>(esi + 0x175) = u8(u8(eax));
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x80, 0xB67700u, 0x7496FDu);  // LuaObject_Destruct
    word84 = 0xCFF7F8u;  // "DamageModelChangeDelay"
    edx = entry - 0x20;
    word88 = edx;
    ecx = edi;
    enter(c, entry - 0x88, 0xB67800u, 0x74970Eu);  // LuaObject_GetByName
    fpu.push(0.0);
    word84 = ecx;
    part<float>(word84, 0) = float(fpu.pop());
    ecx = eax;
    part<u8>(word4, 0) = u8(0x13u);
    enter(c, entry - 0x84, 0xB66330u, 0x749723u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x138) = float(fpu.pop());
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x80, 0xB67700u, 0x749736u);  // LuaObject_Destruct
    ecx = entry - 0x48;
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x80, 0xB67700u, 0x749744u);  // LuaObject_Destruct
    ecx = entry - 0x5C;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x80, 0xB67700u, 0x749752u);  // LuaObject_Destruct
    ecx = entry - 0x70;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x80, 0xB67700u, 0x749763u);  // LuaObject_Destruct
    edi = word80;
    ecx = wordC;
    esi = word7C;
    ebp = word78;
    ebx = word74;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {0x746B90, "auto_script", "UnitTypeName_Resolve", GAME_REGISTERS(UnitTypeName_Resolve)},
    {0x747800, "auto_script", "function_747800", GAME_STDCALL(function_747800)},
    {0x749210, "auto_script", "StructureClass_ReadLuaFields", enter_749210},
};
extern "C" const x32::Fn k3a_00747800 = GAME_STDCALL(function_747800); extern "C" void k3_00747800(x32::Cpu& c) { k3a_00747800(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
