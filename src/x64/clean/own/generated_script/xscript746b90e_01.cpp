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
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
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
    word8 = game::exe::fn::eh::BSP_StructureClass_ReadLuaFields;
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
    enter(c, entry - 0x84, game::exe::fn::script::BSP_VehicleClass_ReadLuaFields, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x2B);  // VehicleClass_ReadLuaFields
    word84 = game::exe::var::text::ExplosionEfx;  // "ExplosionEfx"
    eax = entry - 0x34;
    word88 = eax;
    ecx = edi;
    enter(c, entry - 0x88, game::exe::fn::lua::byName, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x3C);  // LuaObject_GetByName
    ebp = 0;
    word84 = 1;
    ecx = eax;
    word4 = ebp;
    enter(c, entry - 0x84, game::exe::fn::scriptArgs::toInteger, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x4E);  // LuaObject_GetInteger
    edx = eax;
    ecx = entry + 4;
    enter(c, entry - 0x84, game::exe::fn::units::effectByName, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x5C);  // EffectHandle_Acquire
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
    enter(c, entry - 0x84, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x81);
at749291:
    if (ebx == ebp) goto at7492AB;
    ecx = ebx + 4;
    word84 = ecx;
    enter(c, entry - 0x84, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x8F);
    if (eax != 0) goto at7492AB;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0x80, eax, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x9B);
at7492AB:
    eax = arg1;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0);
    if (zero) goto at7492DA;
    ebx = eax;
    eax += 4;
    word84 = eax;
    enter(c, entry - 0x84, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0xB7);
    if (eax != 0) goto at7492D3;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0x80, eax, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0xC3);
at7492D3:
    arg1 = ebp;
at7492DA:
    ecx = entry - 0x34;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x80, game::exe::fn::lua::end, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0xDB);  // LuaObject_Destruct
    word84 = game::exe::var::text::SmokeFireEfx;  // "SmokeFireEfx"
    ecx = entry - 0x70;
    word88 = ecx;
    ecx = edi;
    enter(c, entry - 0x88, game::exe::fn::lua::byName, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0xEC);  // LuaObject_GetByName
    ecx = entry - 0x5C;
    word4 = 2;
    enter(c, entry - 0x80, game::exe::fn::luaObject::construct, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0xFD);  // LuaObject_Construct
    ecx = entry - 0x48;
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x80, game::exe::fn::luaObject::construct, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x10B);  // LuaObject_Construct
    edx = entry - 0x48;
    word84 = edx;
    eax = entry - 0x5C;
    setLow(ebx, 4);
    word88 = eax;
    ecx = entry - 0x70;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x88, game::exe::fn::mission::firstPair, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x127);  // LuaObject_IterateFirst
    ecx = entry - 0x5C;
    word84 = ecx;
    ecx = entry - 0x70;
    enter(c, entry - 0x84, game::exe::fn::mission::pairsOver, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x135);  // LuaObject_IsUnbound
    if (u8(eax) != 0) goto at7493CE;
    word84 = 1;
    ecx = entry - 0x48;
    enter(c, entry - 0x84, game::exe::fn::scriptArgs::toInteger, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x148);  // LuaObject_GetInteger
    edx = eax;
    ecx = entry + 4;
    enter(c, entry - 0x84, game::exe::fn::units::effectByName, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x156);  // EffectHandle_Acquire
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
    enter(c, entry - 0x84, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x17B);
at74938B:
    if (ebp == 0) goto at7493A6;
    edx = ebp + 4;
    word84 = edx;
    enter(c, entry - 0x84, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x189);
    if (eax != 0) goto at7493A6;
    eax = memory<u32>(ebp);
    edx = memory<u32>(eax);
    ecx = ebp;
    enter(c, entry - 0x80, edx, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x196);
at7493A6:
    eax = arg1;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(u8(ebx));
    if (zero) goto at7493CE;
    ebp = eax;
    eax += 4;
    word84 = eax;
    enter(c, entry - 0x84, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x1B1);
    if (eax != 0) goto at7493CE;
    eax = memory<u32>(ebp);
    edx = memory<u32>(eax);
    ecx = ebp;
    enter(c, entry - 0x80, edx, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x1BE);
at7493CE:
    word84 = game::exe::var::text::DamageSmokeEfx;  // "DamageSmokeEfx"
    eax = entry - 0x34;
    word88 = eax;
    ecx = edi;
    enter(c, entry - 0x88, game::exe::fn::lua::byName, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x1CF);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(6);
    enter(c, entry - 0x80, game::exe::fn::mission::isWhole, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x1DB);  // LuaObject_IsInteger
    ecx = entry - 0x34;
    part<u8>(arg1, 0) = u8(u8(eax));
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x80, game::exe::fn::lua::end, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x1EF);  // LuaObject_Destruct
    if (part<u8>(arg1, 0) == 0) goto at749494;
    word84 = game::exe::var::text::DamageSmokeEfx;  // "DamageSmokeEfx"
    ecx = entry - 0x34;
    word88 = ecx;
    ecx = edi;
    enter(c, entry - 0x88, game::exe::fn::lua::byName, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x20E);  // LuaObject_GetByName
    word84 = 1;
    ecx = eax;
    part<u8>(word4, 0) = u8(7);
    enter(c, entry - 0x84, game::exe::fn::scriptArgs::toInteger, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x21F);  // LuaObject_GetInteger
    edx = eax;
    ecx = entry + 4;
    enter(c, entry - 0x84, game::exe::fn::units::effectByName, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x22D);  // EffectHandle_Acquire
    word84 = eax;
    ecx = esi + 0x140;
    part<u8>(word4, 0) = u8(8);
    enter(c, entry - 0x84, game::exe::fn::other::BSP_RefCountedPointerVector_PushBack, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x241);  // RefCountedPointerVector_PushBack
    eax = arg1;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(7);
    if (zero) goto at749485;
    ebp = eax;
    eax += 4;
    word84 = eax;
    enter(c, entry - 0x84, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x25D);
    if (eax != 0) goto at74947A;
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx);
    ecx = ebp;
    enter(c, entry - 0x80, eax, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x26A);
at74947A:
    arg1 = 0;
at749485:
    ecx = entry - 0x34;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x80, game::exe::fn::lua::end, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x282);  // LuaObject_Destruct
    goto at7494A6;
at749494:
    ecx = esi + 0x160;
    word84 = ecx;
    ecx = esi + 0x140;
    enter(c, entry - 0x84, game::exe::fn::other::BSP_RefCountedPointerVector_PushBack, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x296);  // RefCountedPointerVector_PushBack
at7494A6:
    word84 = game::exe::var::text::SmokeFireChanceMul;  // "SmokeFireChanceMul"
    edx = entry - 0x34;
    word88 = edx;
    ecx = edi;
    enter(c, entry - 0x88, game::exe::fn::lua::byName, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x2A7);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(9);
    enter(c, entry - 0x80, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x2B3);  // LuaObject_GetNumber
    memory<float>(esi + 0x164) = float(fpu.pop());
    ecx = entry - 0x34;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x80, game::exe::fn::lua::end, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x2C6);  // LuaObject_Destruct
    word84 = game::exe::var::text::SmokeFireDurationMin;  // "SmokeFireDurationMin"
    eax = entry - 0x34;
    word88 = eax;
    ecx = edi;
    enter(c, entry - 0x88, game::exe::fn::lua::byName, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x2D7);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0xAu);
    enter(c, entry - 0x80, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x2E3);  // LuaObject_GetNumber
    memory<float>(esi + 0x168) = float(fpu.pop());
    ecx = entry - 0x34;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x80, game::exe::fn::lua::end, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x2F6);  // LuaObject_Destruct
    word84 = game::exe::var::text::SmokeFireDurationMax;  // "SmokeFireDurationMax"
    ecx = entry - 0x34;
    word88 = ecx;
    ecx = edi;
    enter(c, entry - 0x88, game::exe::fn::lua::byName, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x307);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0xBu);
    enter(c, entry - 0x80, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x313);  // LuaObject_GetNumber
    memory<float>(esi + 0x16C) = float(fpu.pop());
    ecx = entry - 0x34;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x80, game::exe::fn::lua::end, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x326);  // LuaObject_Destruct
    word84 = game::exe::var::text::CapturePost;  // "CapturePost"
    edx = entry - 0x34;
    word88 = edx;
    ecx = edi;
    enter(c, entry - 0x88, game::exe::fn::lua::byName, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x337);  // LuaObject_GetByName
    word84 = 0;
    ecx = eax;
    part<u8>(word4, 0) = u8(0xCu);
    enter(c, entry - 0x84, game::exe::fn::script::BSP_LuaReference_GetBooleanOrDefault, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x348);  // LuaReference_GetBooleanOrDefault
    ecx = entry - 0x34;
    memory<u8>(esi + 0x174) = u8(u8(eax));
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x80, game::exe::fn::lua::end, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x35B);  // LuaObject_Destruct
    word84 = game::exe::var::text::SecondaryExplosionEfx;  // "SecondaryExplosionEfx"
    eax = entry - 0x34;
    word88 = eax;
    ecx = edi;
    enter(c, entry - 0x88, game::exe::fn::lua::byName, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x36C);  // LuaObject_GetByName
    word84 = eax;
    ecx = entry - 0x70;
    part<u8>(word4, 0) = u8(0xDu);
    enter(c, entry - 0x84, game::exe::fn::mission::valueAssign, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x37E);  // LuaObject_Assign
    ecx = entry - 0x34;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x80, game::exe::fn::lua::end, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x38B);  // LuaObject_Destruct
    ecx = entry - 0x48;
    word84 = ecx;
    edx = entry - 0x5C;
    word88 = edx;
    ecx = entry - 0x70;
    enter(c, entry - 0x88, game::exe::fn::mission::firstPair, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x39E);  // LuaObject_IterateFirst
    eax = entry - 0x5C;
    word84 = eax;
    ecx = entry - 0x70;
    enter(c, entry - 0x84, game::exe::fn::mission::pairsOver, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x3AC);  // LuaObject_IsUnbound
    if (u8(eax) != 0) goto at74962E;
    ebp = esi + 0x150;
    goto at7495D0;
at7495D0:
    word84 = 1;
    ecx = entry - 0x48;
    enter(c, entry - 0x84, game::exe::fn::scriptArgs::toInteger, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x3CB);  // LuaObject_GetInteger
    edx = eax;
    ecx = entry + 4;
    enter(c, entry - 0x84, game::exe::fn::units::effectByName, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x3D9);  // EffectHandle_Acquire
    word84 = eax;
    ecx = ebp;
    part<u8>(word4, 0) = u8(0xEu);
    enter(c, entry - 0x84, game::exe::fn::other::BSP_RefCountedPointerVector_PushBack, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x3E9);  // RefCountedPointerVector_PushBack
    ecx = entry + 4;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x80, game::exe::fn::other::BSP_RefCountedHandle_Release, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x3F9);  // RefCountedHandle_Release
    ecx = entry - 0x48;
    word84 = ecx;
    edx = entry - 0x5C;
    word88 = edx;
    ecx = entry - 0x70;
    enter(c, entry - 0x88, game::exe::fn::mission::nextPair, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x40C);  // LuaObject_IterateNext
    eax = entry - 0x5C;
    word84 = eax;
    ecx = entry - 0x70;
    enter(c, entry - 0x84, game::exe::fn::mission::pairsOver, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x41A);  // LuaObject_IsUnbound
    if (u8(eax) == 0) goto at7495D0;
at74962E:
    word84 = game::exe::var::text::SecondaryExplosionChanceMul;  // "SecondaryExplosionChanceMul"
    ecx = entry - 0x34;
    word88 = ecx;
    ecx = edi;
    enter(c, entry - 0x88, game::exe::fn::lua::byName, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x42F);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0xFu);
    enter(c, entry - 0x80, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x43B);  // LuaObject_GetNumber
    memory<float>(esi + 0x170) = float(fpu.pop());
    ecx = entry - 0x34;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x80, game::exe::fn::lua::end, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x44E);  // LuaObject_Destruct
    word84 = game::exe::var::text::FakedType;  // "FakedType"
    edx = entry - 0x34;
    word88 = edx;
    ecx = edi;
    enter(c, entry - 0x88, game::exe::fn::lua::byName, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x45F);  // LuaObject_GetByName
    edx = 0x1Bu;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x10u);
    enter(c, entry - 0x80, game::exe::fn::other::BSP_UnitTypeName_Resolve, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x470);  // UnitTypeName_Resolve
    ecx = entry - 0x34;
    memory<u32>(esi + 0x178) = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x80, game::exe::fn::lua::end, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x483);  // LuaObject_Destruct
    word84 = game::exe::var::text::MapIcon;  // "MapIcon"
    eax = entry - 0x34;
    word88 = eax;
    ecx = edi;
    enter(c, entry - 0x88, game::exe::fn::lua::byName, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x494);  // LuaObject_GetByName
    word84 = 0;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x11u);
    enter(c, entry - 0x84, game::exe::fn::luaReference::getIntegerOrDefault, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x4A5);  // LuaReference_GetIntegerOrDefault
    ecx = entry - 0x34;
    memory<u32>(esi + 0x17C) = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x80, game::exe::fn::lua::end, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x4B8);  // LuaObject_Destruct
    word84 = game::exe::var::text::Fortress;  // "Fortress"
    ecx = entry - 0x34;
    word88 = ecx;
    ecx = edi;
    enter(c, entry - 0x88, game::exe::fn::lua::byName, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x4C9);  // LuaObject_GetByName
    word84 = 0;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x12u);
    enter(c, entry - 0x84, game::exe::fn::script::BSP_LuaReference_GetBooleanOrDefault, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x4DA);  // LuaReference_GetBooleanOrDefault
    ecx = entry - 0x34;
    memory<u8>(esi + 0x175) = u8(u8(eax));
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x80, game::exe::fn::lua::end, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x4ED);  // LuaObject_Destruct
    word84 = game::exe::var::text::DamageModelChangeDelay;  // "DamageModelChangeDelay"
    edx = entry - 0x20;
    word88 = edx;
    ecx = edi;
    enter(c, entry - 0x88, game::exe::fn::lua::byName, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x4FE);  // LuaObject_GetByName
    fpu.push(0.0);
    word84 = ecx;
    part<float>(word84, 0) = float(fpu.pop());
    ecx = eax;
    part<u8>(word4, 0) = u8(0x13u);
    enter(c, entry - 0x84, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x513);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x138) = float(fpu.pop());
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x80, game::exe::fn::lua::end, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x526);  // LuaObject_Destruct
    ecx = entry - 0x48;
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x80, game::exe::fn::lua::end, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x534);  // LuaObject_Destruct
    ecx = entry - 0x5C;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x80, game::exe::fn::lua::end, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x542);  // LuaObject_Destruct
    ecx = entry - 0x70;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x80, game::exe::fn::lua::end, game::exe::fn::script::BSP_StructureClass_ReadLuaFields + 0x553);  // LuaObject_Destruct
    edi = word80;
    ecx = wordC;
    esi = word7C;
    ebp = word78;
    ebx = word74;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_UnitTypeName_Resolve), "auto_script", "UnitTypeName_Resolve", GAME_REGISTERS(UnitTypeName_Resolve)},
    {EXE_ROW(fn::script::fn_747800), "auto_script", "function_747800", GAME_STDCALL(function_747800)},
    {s32(game::exe::fn::script::BSP_StructureClass_ReadLuaFields), "auto_script", "StructureClass_ReadLuaFields", enter_749210},
};
extern "C" const x32::Fn k3a_00747800 = GAME_STDCALL(function_747800); extern "C" void k3_00747800(x32::Cpu& c) { k3a_00747800(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00749210 = &::game::xscript746b90e::enter_749210; extern "C" void k3_00749210(x32::Cpu& c) { k3a_00749210(c); }   // K3 direct target (batch 6: adapter of this module)
