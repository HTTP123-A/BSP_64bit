// xscene95ba30e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene95ba30e_calls.h"
#include "own/shared/limits.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscene95ba30e {
namespace {
// 95BA30
// to polish: 2 places without a name
void VehicleClassRegistry_Clear(VehicleClassRegistry* self) {
    exe::VehicleClassRegistry_ResizeCache(advance(exe::VehicleClassRegistry_GetSingleton(self), 4), 0);
    exe::VehicleClassPartyRows_Resize(advance(exe::VehicleClassRegistry_GetSingleton(0), 16400), 0);
}

// 95BF50
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_95BF50(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24);
    word4 = ecx;
    word8 = ebx;
    wordC = ebp;
    ebp = arg3;
    word10 = esi;
    esi = ecx;
    word14 = edi;
    edi = memory<u32>(esi + 4);
    if (edi == 0) goto at95BF7C;
    ebx = memory<u32>(esi + 8);
    ecx = ebx;
    ecx -= edi;
    eax = 0x78787879u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 5);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (eax != 0) goto at95BF84;
at95BF7C:
    ebx = arg2;
    edi = 0;
    goto at95BFB3;
at95BF84:
    if (edi <= ebx) goto at95BF8D;
    enter(c, entry - 0x14, game::exe::fn::crt::invalidParameter, game::exe::fn::scene::function_95BF50 + 0x3D);  // LIBCRT_unmatched_00bf6713
at95BF8D:
    ebx = arg2;
    if (ebx == 0) goto at95BF99;
    if (ebx == esi) goto at95BF9E;
at95BF99:
    enter(c, entry - 0x14, game::exe::fn::crt::invalidParameter, game::exe::fn::scene::function_95BF50 + 0x4E);  // LIBCRT_unmatched_00bf6713
at95BF9E:
    ecx = ebp;
    ecx -= edi;
    eax = 0x78787879u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 5);
    edi = edx;
    edi = edi >> 31;
    edi += edx;
at95BFB3:
    ecx = arg4;
    word18 = ecx;
    word1C = 1;
    word20 = ebp;
    word24 = ebx;
    ecx = esi;
    enter(c, entry - 0x24, game::exe::fn::effects::ElementVector_InsertCopies, game::exe::fn::scene::function_95BF50 + 0x73);
    ebx = memory<u32>(esi + 4);
    if (ebx <= memory<u32>(esi + 8)) goto at95BFD0;
    enter(c, entry - 0x14, game::exe::fn::crt::invalidParameter, game::exe::fn::scene::function_95BF50 + 0x80);  // LIBCRT_unmatched_00bf6713
at95BFD0:
    edx = edi;
    edx = edx << 4;
    edx += edi;
    edi = ebx + edx * 4;
    { const u32 left = edi, right = memory<u32>(esi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    arg3 = ebx;
    if (!carry && !zero) goto at95BFE8;
    if (edi >= memory<u32>(esi + 4)) goto at95BFED;
at95BFE8:
    enter(c, entry - 0x14, game::exe::fn::crt::invalidParameter, game::exe::fn::scene::function_95BF50 + 0x9D);  // LIBCRT_unmatched_00bf6713
at95BFED:
    eax = arg1;
    memory<u32>(eax + 4) = edi;
    edi = word14;
    memory<u32>(eax) = esi;
    esi = word10;
    ebp = wordC;
    ebx = word8;
    ecx = word4;
    c.esp = entry + 0x14; return;
}


// 95C4D0
void VehicleClassStockQueue_Append(VehicleClassStockQueue* self) {
    if (addressOf(self) >= u32(::game::limits::kUnitClasses)) {               // memreview: Type of a stock in a scene
        x32::glog("scene: a stock asks for the unit class %d, there is none", s32(addressOf(self)));
        return;
    }
    auto* singleton = exe::VehicleClassRegistry_GetSingleton(self);
    auto* vehicleClass_10 = advance(&singleton->vehicleClass_10[0], s32(addressOf(self) * 4))->get();
    auto* object_7 = g_F8A0B0.get();
    auto* child_0 = object_7->field_0.get();
    Ref<VehicleClass> local{};
    local.address = addressOf(vehicleClass_10);
    bool yes = false;
    while (child_0 != object_7) {
        yes = child_0->vehicleClass_8.get() == vehicleClass_10;
        ::game::checked::checkIterator(child_0 != object_7);
        child_0 = child_0->field_0.get();
        if (yes) return;
    }
    if (!yes) {
        auto* result = exe::function_4857F0(object_7, object_7->field_4, &local);
        exe::function_48FC80(game::exe::var::data::data_F8A0AC, 1);
        object_7->field_4.address = addressOf(result);
        (*result->field_4.get()).address = addressOf(result);
    }
}

// 95C550
void VehicleClassCensus_Append(VehicleClassCensus* self) {
    auto* object_11 = g_F8A0A4.get();
    auto* object_112 = g_F8A0A0.get();
    struct { Object_10 part; u8 rest[4]; } local_{};
    Object_10& local = local_.part;
    local.vehicleClassCensus_0.address = addressOf(self);
    bool yes{};
    ::game::checked::checkIteratorRange(addressOf(object_112), addressOf(object_11));
    Object_11* object_113{};
    for (;;) {
        object_113 = object_11;
        ::game::checked::checkIteratorRange(g_F8A0A0.address, addressOf(object_113));
        if (object_112 == object_11) break;
        ::game::checked::checkIterator(addressOf(object_112) < addressOf(object_113));
        yes = object_112->vehicleClassCensus_0.get() == self;
        ::game::checked::checkIterator(addressOf(object_112) < addressOf(object_113));
        object_112 = advance(object_112, 4);
        if (yes) return;
    }
    if (!yes) {
        auto* object_114 = g_F8A0A0.get();
        if (!object_114 || u32(s32(addressOf(object_113) - addressOf(object_114)) >> 2) >= u32(g_F8A0A8 - s32(g_F8A0A0.address) >> 2)) {
            ::game::checked::checkIteratorRange(g_F8A0A0.address, addressOf(object_113));
            exe::function_441F30(game::exe::var::data::data_F8A09C, &local.field_4, game::exe::var::data::data_F8A09C, object_113, &local);
            return;
        }
        object_113->vehicleClassCensus_0.address = addressOf(self);
        g_F8A0A4.address = addressOf(&object_113->field_4);
    }
}

// 95C640
// to be polished: plain form, because: plain form asked for
void enter_95C640(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    const u32 aligned = (entry - 4) & 0xFFFFFFF8u;
    u32 &word4 = memory<u32>(entry - 4), &low4 = memory<u32>(aligned - 4), &low8 = memory<u32>(aligned - 8), &lowC = memory<u32>(aligned - 0xC);
    u32 &low8C = memory<u32>(aligned - 0x8C), &low90 = memory<u32>(aligned - 0x90), &low94 = memory<u32>(aligned - 0x94), &low98 = memory<u32>(aligned - 0x98);
    u32 &low9C = memory<u32>(aligned - 0x9C), &lowA0 = memory<u32>(aligned - 0xA0), &lowA4 = memory<u32>(aligned - 0xA4), &lowA8 = memory<u32>(aligned - 0xA8);
    u32 &lowAC = memory<u32>(aligned - 0xAC), &lowB0 = memory<u32>(aligned - 0xB0), &lowB8 = memory<u32>(aligned - 0xB8), &lowBC = memory<u32>(aligned - 0xBC);
    u32 &lowC4 = memory<u32>(aligned - 0xC4), &lowC8 = memory<u32>(aligned - 0xC8), &lowCC = memory<u32>(aligned - 0xCC), &lowD0 = memory<u32>(aligned - 0xD0);
    u32 &lowD4 = memory<u32>(aligned - 0xD4);
    word4 = ebp;
    ebp = (entry - 4);
    eax = memory<u32>(x32::g_fs);
    low4 = 0xFFFFFFFFu;
    low8 = game::exe::fn::eh::BSP_VehicleClass_RegisterPreload;
    lowC = eax;
    memory<u32>(x32::g_fs) = (aligned - 0xC);
    lowC4 = esi;
    lowC8 = edi;
    esi = ecx;
    enter(c, aligned - 0xC8, game::exe::fn::mission::unitClasses, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0x2A);  // VehicleClassRegistry_GetSingleton
    esi = memory<u32>(eax + esi * 4 + 0x10);
    if (esi == 0x2ACu) goto at95C9EE;
    ecx = memory<u32>(game::exe::var::theGame);
    eax = aligned - 0x4C;
    ecx += 0x1A0Cu;
    lowCC = eax;
    enter(c, aligned - 0xCC, game::exe::fn::lua::globals, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0x50);  // LuaStateOwner_GetGlobals
    lowCC = game::exe::var::text::VehicleClass;  // "VehicleClass"
    ecx = aligned - 0x60;
    lowD0 = ecx;
    ecx = eax;
    low4 = 0;
    enter(c, aligned - 0xD0, game::exe::fn::lua::byName, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0x6C);  // LuaObject_GetByName
    ecx = aligned - 0x4C;
    part<u8>(low4, 0) = u8(2);
    enter(c, aligned - 0xC8, game::exe::fn::lua::end, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0x7D);  // LuaObject_Destruct
    lowCC = esi;
    edx = aligned - 0x74;
    lowD0 = edx;
    ecx = aligned - 0x60;
    enter(c, aligned - 0xD0, game::exe::fn::lua::byIndex, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0x8C);  // LuaObject_GetByIndex
    lowCC = game::exe::var::planes::nameType;  // "Type"
    eax = aligned - 0x38;
    lowD0 = eax;
    ecx = aligned - 0x74;
    part<u8>(low4, 0) = u8(3);
    enter(c, aligned - 0xD0, game::exe::fn::lua::byName, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0xAA);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(low4, 0) = u8(4);
    enter(c, aligned - 0xC8, game::exe::fn::lua::text, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0xB9);  // LuaObject_GetString
    lowCC = eax;
    ecx = aligned - 0xBC;
    enter(c, aligned - 0xCC, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0xC3);  // NativeString_Assign
    ecx = aligned - 0x38;
    part<u8>(low4, 0) = u8(6);
    enter(c, aligned - 0xC8, game::exe::fn::lua::end, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0xD7);  // LuaObject_Destruct
    lowCC = game::exe::var::text::LandingShip;  // "LandingShip"
    ecx = aligned - 0x88;
    lowD0 = ecx;
    ecx = aligned - 0x74;
    enter(c, aligned - 0xD0, game::exe::fn::lua::byName, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0xEA);  // LuaObject_GetByName
    lowCC = 0;
    ecx = eax;
    part<u8>(low4, 0) = u8(7);
    enter(c, aligned - 0xCC, game::exe::fn::luaReference::getIntegerOrDefault, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0xFB);  // LuaReference_GetIntegerOrDefault
    ecx = aligned - 0x88;
    edi = eax;
    part<u8>(low4, 0) = u8(6);
    enter(c, aligned - 0xC8, game::exe::fn::lua::end, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0x10E);  // LuaObject_Destruct
    if (edi == 0) goto at95C759;
    ecx = edi;
    enter(c, aligned - 0xC8, game::exe::fn::other::BSP_VehicleClassCensus_Append, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0x119);  // VehicleClassCensus_Append
at95C759:
    ecx = esi;
    enter(c, aligned - 0xC8, game::exe::fn::other::BSP_VehicleClassCensus_Append, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0x120);  // VehicleClassCensus_Append
    lowCC = game::exe::var::text::Destroyer;  // "Destroyer"
    ecx = aligned - 0xBC;
    enter(c, aligned - 0xCC, game::exe::fn::nativeString::equalsCStringInsensitive, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0x12E);  // NativeString_EqualsCStringInsensitive
    if (u8(eax) != 0) goto at95C7F8;
    lowCC = game::exe::var::text::Cruiser;  // "Cruiser"
    ecx = aligned - 0xBC;
    enter(c, aligned - 0xCC, game::exe::fn::nativeString::equalsCStringInsensitive, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0x144);  // NativeString_EqualsCStringInsensitive
    if (u8(eax) != 0) goto at95C7F8;
    lowCC = game::exe::var::text::LandingShip;  // "LandingShip"
    ecx = aligned - 0xBC;
    enter(c, aligned - 0xCC, game::exe::fn::nativeString::equalsCStringInsensitive, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0x156);  // NativeString_EqualsCStringInsensitive
    if (u8(eax) != 0) goto at95C7F8;
    lowCC = game::exe::var::text::Cargo;  // "Cargo"
    ecx = aligned - 0xBC;
    enter(c, aligned - 0xCC, game::exe::fn::nativeString::equalsCStringInsensitive, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0x168);  // NativeString_EqualsCStringInsensitive
    if (u8(eax) != 0) goto at95C7F8;
    lowCC = game::exe::var::text::BattleShip;  // "BattleShip"
    ecx = aligned - 0xBC;
    enter(c, aligned - 0xCC, game::exe::fn::nativeString::equalsCStringInsensitive, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0x17A);  // NativeString_EqualsCStringInsensitive
    if (u8(eax) != 0) goto at95C7F8;
    lowCC = game::exe::var::text::Submarine;  // "Submarine"
    ecx = aligned - 0xBC;
    enter(c, aligned - 0xCC, game::exe::fn::nativeString::equalsCStringInsensitive, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0x18C);  // NativeString_EqualsCStringInsensitive
    if (u8(eax) != 0) goto at95C7F8;
    lowCC = game::exe::var::text::TorpedoBoat;  // "TorpedoBoat"
    ecx = aligned - 0xBC;
    enter(c, aligned - 0xCC, game::exe::fn::nativeString::equalsCStringInsensitive, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0x19E);  // NativeString_EqualsCStringInsensitive
    if (u8(eax) != 0) goto at95C7F8;
    lowCC = game::exe::var::text::MotherShip;  // "MotherShip"
    ecx = aligned - 0xBC;
    enter(c, aligned - 0xCC, game::exe::fn::nativeString::equalsCStringInsensitive, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0x1B0);  // NativeString_EqualsCStringInsensitive
    if (u8(eax) == 0) goto at95C9A2;
at95C7F8:
    lowCC = game::exe::var::text::Catapult_LaunchedClass;  // ".Catapult.LaunchedClass"
    ecx = aligned - 0xB0;
    enter(c, aligned - 0xCC, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0x1C6);  // NativeString_Assign
    lowCC = esi;
    ecx = aligned - 0xA8;
    part<u8>(low4, 0) = u8(8);
    enter(c, aligned - 0xCC, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0x1D8);  // NativeString_FromInt
    esi = eax;
    lowCC = game::exe::var::text::VehicleClass_CE9248;  // "VehicleClass."
    ecx = aligned - 0x90;
    part<u8>(low4, 0) = u8(9);
    enter(c, aligned - 0xCC, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0x1F0);  // NativeString_Assign
    lowCC = esi;
    edx = aligned - 0x98;
    lowD0 = edx;
    ecx = eax;
    part<u8>(low4, 0) = u8(0xAu);
    enter(c, aligned - 0xD0, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0x205);  // NativeString_Concat
    ecx = aligned - 0xB0;
    lowCC = ecx;
    edx = aligned - 0xA0;
    lowD0 = edx;
    ecx = eax;
    part<u8>(low4, 0) = u8(0xBu);
    enter(c, aligned - 0xD0, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0x21E);  // NativeString_Concat
    esi = eax;
    ecx = memory<u32>(game::exe::var::theGame);
    eax = aligned - 0x24;
    ecx += 0x1A0Cu;
    lowCC = eax;
    part<u8>(low4, 0) = u8(0xCu);
    enter(c, aligned - 0xCC, game::exe::fn::lua::globals, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0x241);  // LuaStateOwner_GetGlobals
    ecx = aligned - 0xB1;
    lowCC = ecx;
    lowD0 = esi;
    edx = aligned - 0x88;
    lowD4 = edx;
    ecx = eax;
    part<u8>(low4, 0) = u8(0xDu);
    enter(c, aligned - 0xD4, game::exe::fn::script::BSP_LuaObject_ResolveDotPath, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0x25B);  // LuaObject_ResolveDotPath
    lowCC = 0xFFFFFFFFu;
    ecx = eax;
    part<u8>(low4, 0) = u8(0xEu);
    enter(c, aligned - 0xCC, game::exe::fn::luaReference::getIntegerOrDefault, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0x26C);  // LuaReference_GetIntegerOrDefault
    ecx = aligned - 0x88;
    esi = eax;
    part<u8>(low4, 0) = u8(0xDu);
    enter(c, aligned - 0xC8, game::exe::fn::lua::end, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0x27F);  // LuaObject_Destruct
    ecx = aligned - 0x24;
    part<u8>(low4, 0) = u8(0xCu);
    enter(c, aligned - 0xC8, game::exe::fn::lua::end, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0x293);  // LuaObject_Destruct
    eax = low9C;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(low4, 0) = u8(0xBu);
    if (zero) goto at95C8FA;
    ecx = lowA0;
    lowCC = 1;
    ecx += 1;
    lowD0 = ecx;
    lowD4 = eax;
    enter(c, aligned - 0xD4, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0x2B3);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, aligned - 0xD4, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0x2BA);  // SizedStoragePool_ReturnBlock
at95C8FA:
    ecx = low94;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(low4, 0) = u8(0xAu);
    if (zero) goto at95C921;
    eax = low98;
    lowCC = 1;
    eax += 1;
    lowD0 = eax;
    lowD4 = ecx;
    enter(c, aligned - 0xD4, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0x2DA);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, aligned - 0xD4, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0x2E1);  // SizedStoragePool_ReturnBlock
at95C921:
    ecx = low8C;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(low4, 0) = u8(9);
    if (zero) goto at95C948;
    eax = low90;
    lowCC = 1;
    eax += 1;
    lowD0 = eax;
    lowD4 = ecx;
    enter(c, aligned - 0xD4, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0x301);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, aligned - 0xD4, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0x308);  // SizedStoragePool_ReturnBlock
at95C948:
    ecx = lowA4;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(low4, 0) = u8(8);
    if (zero) goto at95C96F;
    eax = lowA8;
    lowCC = 1;
    eax += 1;
    lowD0 = eax;
    lowD4 = ecx;
    enter(c, aligned - 0xD4, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0x328);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, aligned - 0xD4, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0x32F);  // SizedStoragePool_ReturnBlock
at95C96F:
    ecx = lowAC;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(low4, 0) = u8(6);
    if (zero) goto at95C996;
    eax = lowB0;
    lowCC = 1;
    eax += 1;
    lowD0 = eax;
    lowD4 = ecx;
    enter(c, aligned - 0xD4, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0x34F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, aligned - 0xD4, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0x356);  // SizedStoragePool_ReturnBlock
at95C996:
    if (s32(esi) <= -1) goto at95C9A2;
    ecx = esi;
    enter(c, aligned - 0xC8, game::exe::fn::other::BSP_VehicleClassCensus_Append, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0x362);  // VehicleClassCensus_Append
at95C9A2:
    ecx = lowB8;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(low4, 0) = u8(3);
    if (zero) goto at95C9C9;
    eax = lowBC;
    lowCC = 1;
    eax += 1;
    lowD0 = eax;
    lowD4 = ecx;
    enter(c, aligned - 0xD4, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0x382);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, aligned - 0xD4, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0x389);  // SizedStoragePool_ReturnBlock
at95C9C9:
    ecx = aligned - 0x74;
    part<u8>(low4, 0) = u8(2);
    enter(c, aligned - 0xC8, game::exe::fn::lua::end, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0x39A);  // LuaObject_Destruct
    ecx = aligned - 0x60;
    low4 = 0xFFFFFFFFu;
    enter(c, aligned - 0xC8, game::exe::fn::lua::end, game::exe::fn::other::BSP_VehicleClass_RegisterPreload + 0x3AE);  // LuaObject_Destruct
at95C9EE:
    ecx = lowC;
    edi = lowC8;
    memory<u32>(x32::g_fs) = ecx;
    esi = lowC4;
    ebp = word4;
    c.esp = entry + 4; return;
}

// 95CA10
void SceneFile_DrainStockClassQueue(s32 extra) {
    auto* child_0 = g_F8A0B0->field_0.get();
    for (;;) {
        if (child_0 == g_F8A0B0.get()) return;
        exe::VehicleClass_RegisterPreload(child_0->vehicleClass_8, extra);
        ::game::checked::checkIterator(child_0 != g_F8A0B0.get());
        child_0 = child_0->field_0.get();
    }
}

// 95D3C0
void unit_clear_vector660(s32 value) {
    s32 local2[17]{};
    *local2 = 0;
    Object_12 local{};
    std::memcpy(&local, local2, 68u);
    const s32 value2 = value + 1632;
    const s32 value_0 = local.field_0;
    const s32 value_4 = local.field_4;
    const s32 value_8 = local.field_8;
    const s32 value_C = local.field_C;
    const s32 value_10 = local.field_10;
    const s32 value_14 = local.field_14;
    const s32 value_18 = local.field_18;
    const s32 value_1C = local.field_1C;
    const s32 value_20 = local.field_20;
    const s32 value_24 = local.field_24;
    const s32 value_28 = local.field_28;
    const s32 value_2C = local.field_2C;
    const s32 value_30 = local.field_30;
    const s32 value_34 = local.field_34;
    const s32 value_38 = local.field_38;
    const s32 value_3C = local.field_3C;
    const s32 value_40 = local.field_40;
    exe::function_95BE70(value2, 0, value_0, value_4, value_8, value_C, value_10, value_14, value_18, value_1C, value_20, value_24, value_28, value_2C, value_30, value_34, value_38, value_3C, value_40);
}

// 95DB40
void VehicleClassModelData_Destruct(VehicleClassModelData* self, s32 data) {
    auto* child_4 = self->field_C.field_4.get();
    auto* object = &self->field_C;
    u32 local[2]{};
    exe::function_95D2C0(object, local, object, *child_4, object, child_4);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    exe::VehicleCameraArray_Resize(self, data, 0);
    exe::free_BF6989(self->field_0);
}

// 95F500
// to polish: block left with break, long
void VehicleClass_BindModelData(VehicleClassCFF790* self) {
    exe::DamageableClass_BindModelPoints(self);
    auto* gameResource_50 = self->gameResource_50.get();
    auto* child_68 = gameResource_50->field_68.get();
    const u32 owner = addressOf(gameResource_50) + 0x64;
    ::game::checked::checkIteratorRange(addressOf(child_68), at<u32>(owner, 8));
    s32 value = -1;
    struct { Matrix part; u8 rest[8]; } matrix_{};
    Matrix& matrix = matrix_.part;
    for (;;) {
        auto* gameResource_502 = self->gameResource_50.get();
        auto* child_6C = gameResource_502->field_6C.get();
        ::game::checked::checkIteratorRange(gameResource_502->field_68.address, addressOf(child_6C));
        ::game::checked::checkIterator(owner == addressOf(gameResource_502) + 0x64);
        if (child_68 == child_6C) break;
        ::game::checked::checkIterator(addressOf(child_68) < at<u32>(owner, 8));
        auto* child_0 = child_68->field_0.get();
        const u32 value_1C = child_0->field_1C;
        const u32 value2 = value_1C < 6u ? value_1C : 6u;
        auto* object = child_0->field_20 < 16u ? &child_0->field_C : child_0->field_C.field_0.get();
        if (exe::STL_UnsignedByteSequence_Compare(object, kText_camera, value2) == 0 && value_1C >= 6u && value_1C == 6u) {
            auto* child_48 = child_0->field_48.get();
            if (child_48) {
                const s32 value3 = (child_0->field_4C - s32(addressOf(child_48))) / 12;
                if (value3 > 2) {
                    const s32 value4 = child_0->field_24 - 1;
                    if (value <= value4) value = value4;
                    matrix.field_64 = 1.0f;
                    matrix.field_68 = 0.0f;
                    matrix.field_6C = 0.0f;
                    matrix.field_70 = 0.0f;
                    matrix.field_74 = 0.0f;
                    matrix.field_78 = 1.0f;
                    matrix.field_7C = 0.0f;
                    matrix.field_80 = 0.0f;
                    matrix.field_84 = 0.0f;
                    matrix.field_88 = 0.0f;
                    matrix.field_8C = 1.0f;
                    matrix.field_90 = 0.0f;
                    matrix.field_94 = 0.0f;
                    matrix.field_98 = 0.0f;
                    matrix.field_9C = 0.0f;
                    matrix.field_A0 = 1.0f;
                    ::game::checked::checkIndex<12>(advance(child_0, 0x44), 0);
                    auto* child_483 = child_0->field_48.get();
                    const float x_4 = child_483->field_4;
                    const float x_8 = child_483->field_8;
                    matrix.field_94 = child_483->field_0;
                    matrix.field_98 = x_4;
                    matrix.field_9C = x_8;
                    ::game::checked::checkIndex<12>(advance(child_0, 0x44), 0);
                    auto* child_484 = child_0->field_48.get();
                    matrix.field_4C = child_484->field_0;
                    matrix.field_50 = child_484->field_4;
                    matrix.field_54 = child_484->field_8;
                    ::game::checked::checkIndex<12>(advance(child_0, 0x44), 2);
                    auto* child_485 = child_0->field_48.get();
                    auto* p = &child_485->field_18;
                    matrix.field_40 = child_485->field_18.x;
                    matrix.field_44 = p->y;
                    matrix.field_48 = p->z;
                    matrix.field_58 = matrix.field_40 - matrix.field_4C;
                    matrix.field_5C = matrix.field_44 - matrix.field_50;
                    matrix.field_60 = matrix.field_48 - matrix.field_54;
                    matrix.field_84 = matrix.field_58;
                    matrix.field_88 = matrix.field_5C;
                    matrix.field_8C = matrix.field_60;
                    ::game::checked::checkIndex<12>(advance(child_0, 0x44), 0);
                    auto* child_487 = child_0->field_48.get();
                    const float x_0 = child_487->field_0;
                    const float x_42 = child_487->field_4;
                    const float x_82 = child_487->field_8;
                    ::game::checked::checkIndex<12>(advance(child_0, 0x44), 1);
                    auto* child_488 = child_0->field_48.get();
                    auto* p2 = &child_488->field_C;
                    const float y = p2->y;
                    const float z = p2->z;
                    matrix.field_CC = child_488->field_C.x - x_0;
                    matrix.field_D0 = y - x_42;
                    matrix.field_D4 = z - x_82;
                    ::game::checked::checkIndex<12>(advance(child_0, 0x44), 0);
                    auto* child_4810 = child_0->field_48.get();
                    const float x_02 = child_4810->field_0;
                    const float x_43 = child_4810->field_4;
                    const float x_83 = child_4810->field_8;
                    ::game::checked::checkIndex<12>(advance(child_0, 0x44), 2);
                    auto* child_4811 = child_0->field_48.get();
                    auto* p3 = &child_4811->field_18;
                    const float y2 = p3->y;
                    const float z2 = p3->z;
                    matrix.field_C0 = child_4811->field_18.x - x_02;
                    matrix.field_C4 = y2 - x_43;
                    matrix.field_C8 = z2 - x_83;
                    auto* cross2 = exe::Vector3f_Cross(&matrix.field_D8, &matrix.field_C0, &matrix.field_CC);
                    const float y3 = cross2->y;
                    const float z3 = cross2->z;
                    matrix.field_74 = cross2->x;
                    matrix.field_78 = y3;
                    matrix.field_7C = z3;
                    exe::Matrix_OrthonormalizeBasisRows(&matrix.field_64);
                    auto* vehicleClassModelData_BC = self->vehicleClassModelData_BC.get();
                    if (vehicleClassModelData_BC && value4 >= 0 && value4 < vehicleClassModelData_BC->field_4) {
                        exe::Matrix_Copy4x4X87(s32(u32(value4) * 92 + u32(vehicleClassModelData_BC->field_0) + 8), &matrix.field_64);
                    }
                }
            }
        }
        ::game::checked::checkIterator(addressOf(child_68) < at<u32>(owner, 8));
        child_68 = advance(child_68, 4);
    }
    s32 value5{};
    do {
        auto* vehicleClassModelData_BC2 = self->vehicleClassModelData_BC.get();
        if (vehicleClassModelData_BC2) {
            value5 = vehicleClassModelData_BC2->field_4 - 1;
            if (value >= value5) break;
        }
        value5 = value;
    } while (false);
    if (value5 <= -1) {
        auto* vehicleClassModelData_BC3 = self->vehicleClassModelData_BC.get();
        if (vehicleClassModelData_BC3) {
            exe::VehicleClassModelData_Destruct(vehicleClassModelData_BC3, 0);
            exe::free(vehicleClassModelData_BC3);
            self->vehicleClassModelData_BC.address = 0;
        }
    }
    for (s32 i = 0; i < self->field_94.field_4; ++i) {
        auto* refCountedPointerArray = &self->field_94;
        if (i >= self->field_94.field_4) exe::RefCountedPointerArray_Resize(refCountedPointerArray, i + 1);
        const s32 value6 = i * 4;
        if (at<s32>(refCountedPointerArray->field_0, value6) != 0) {
            if (i >= refCountedPointerArray->field_4) exe::RefCountedPointerArray_Resize(refCountedPointerArray, i + 1);
            auto* p4 = as<s32>(advance(self->field_94.field_0.get(), value6));
            matrix.field_BC = 15u;
            matrix.field_B8 = 0;
            matrix.field_A8 = 0;
            exe::CharacterString_AssignCounted(&matrix.field_A4, kText_slot, 4);
            auto* lastNamedPointGroup = exe::GameResource_FindLastNamedPointGroup(self->gameResource_50, &matrix.field_A4, i);
            if (matrix.field_BC >= 16u) exe::free(at<s32>(&matrix, 168));
            matrix.field_BC = 15u;
            matrix.field_B8 = 0;
            matrix.field_A8 = 0;
            if (lastNamedPointGroup) {
                auto* child_4812 = lastNamedPointGroup->field_48.get();
                if (child_4812) {
                    const s32 value7 = (lastNamedPointGroup->field_4C - s32(addressOf(child_4812))) / 12;
                    if (value7 > 2) {
                        matrix.row = 1.0f;
                        matrix.field_4 = 0.0f;
                        matrix.field_8 = 0.0f;
                        matrix.w0 = 0.0f;
                        matrix.up = 0.0f;
                        matrix.field_14 = 1.0f;
                        matrix.field_18 = 0.0f;
                        matrix.w1 = 0.0f;
                        matrix.forward = 0.0f;
                        matrix.field_24 = 0.0f;
                        matrix.field_28 = 1.0f;
                        matrix.w2 = 0.0f;
                        matrix.place = 0.0f;
                        matrix.field_34 = 0.0f;
                        matrix.field_38 = 0.0f;
                        matrix.one = 1.0f;
                        ::game::checked::checkIndex<12>(advance(lastNamedPointGroup, 0x44), 0);
                        auto* child_4814 = lastNamedPointGroup->field_48.get();
                        matrix.place = child_4814->field_0;
                        matrix.field_34 = child_4814->field_4;
                        matrix.field_38 = child_4814->field_8;
                        ::game::checked::checkIndex<12>(advance(lastNamedPointGroup, 0x44), 0);
                        auto* child_4815 = lastNamedPointGroup->field_48.get();
                        ::game::checked::checkIndex<12>(advance(lastNamedPointGroup, 0x44), 2);
                        auto* child_4816 = lastNamedPointGroup->field_48.get();
                        const float x = child_4816->field_18.y - child_4815->field_4;
                        const float x2 = child_4816->field_18.z - child_4815->field_8;
                        matrix.forward = child_4816->field_18.x - child_4815->field_0;
                        matrix.field_24 = x;
                        matrix.field_28 = x2;
                        ::game::checked::checkIndex<12>(advance(lastNamedPointGroup, 0x44), 0);
                        auto* child_4817 = lastNamedPointGroup->field_48.get();
                        ::game::checked::checkIndex<12>(advance(lastNamedPointGroup, 0x44), 1);
                        auto* child_4818 = lastNamedPointGroup->field_48.get();
                        const float x3 = child_4818->field_C - child_4817->field_0;
                        const float x4 = child_4818->field_10 - child_4817->field_4;
                        const float x5 = child_4818->field_14 - child_4817->field_8;
                        ::game::checked::checkIndex<12>(advance(lastNamedPointGroup, 0x44), 0);
                        auto* child_4819 = lastNamedPointGroup->field_48.get();
                        ::game::checked::checkIndex<12>(advance(lastNamedPointGroup, 0x44), 2);
                        auto* child_4820 = lastNamedPointGroup->field_48.get();
                        auto* p5 = &child_4820->field_18;
                        const float x6 = child_4820->field_18.x - child_4819->field_0;
                        const float x7 = p5->y - child_4819->field_4;
                        const float x8 = p5->z - child_4819->field_8;
                        matrix.up = x7 * x5 - x8 * x4;
                        matrix.field_14 = x8 * x3 - x5 * x6;
                        matrix.field_18 = x4 * x6 - x7 * x3;
                        exe::Matrix_OrthonormalizeBasisRows(&matrix);
                        Object_28* object2 = pointer<Object_28>(*p4 + 76);
                        object2->field_0 = matrix.row;
                        object2->field_4 = matrix.field_4;
                        object2->field_8 = matrix.field_8;
                        object2->field_C = matrix.w0;
                        object2->field_10 = matrix.up;
                        object2->field_14 = matrix.field_14;
                        object2->field_18 = matrix.field_18;
                        object2->field_1C = matrix.w1;
                        object2->field_20 = matrix.forward;
                        object2->field_24 = matrix.field_24;
                        object2->field_28 = matrix.field_28;
                        object2->field_2C = matrix.w2;
                        object2->field_30 = matrix.place;
                        object2->field_34 = matrix.field_34;
                        object2->field_38 = matrix.field_38;
                        object2->field_3C = matrix.one;
                    }
                }
            }
        }
    }
}

// 968370
// to polish: 4 places without a name
s32 Entity_LocalRelation(Entity* self) {
    if (!self) return 3;
    auto* object_30 = g_E188A8.get();
    Recon* recon = pointer<Recon>(at<s32>(pointer<u8>(at<s32>(object_30, object_30->field_18EC * 4 + 6348)), 40));
    return exe::Recon_RelationIfIdentified(recon, self);
}

// 968400
// to polish: 4 places without a name
bool Entity_IsLocalSide(Entity* self) {
    if (self) {
        auto* object_30 = g_E188A8.get();
        Recon* recon = pointer<Recon>(at<s32>(pointer<u8>(at<s32>(object_30, object_30->field_18EC * 4 + 6348)), 40));
        if (self->side.get() == recon) return true;
    }
    return false;
}

// 96F270
void EntityWarning_Destruct(EntityWarning* self) {
    auto* callbackOwner = !self ? nullptr : &self->field_6C;
    exe::CallbackOwner_Destroy(callbackOwner);
    exe::Warning_Destruct(self);
}

// ---- functions whose arguments come in registers
void enter_95CA10(Cpu& c) { enterPrivate(c, 0, [&] { return SceneFile_DrainStockClassQueue(incoming<s32>(c.ebx)); }); }
void enter_95DB40(Cpu& c) { enterPrivate(c, 0, [&] { return VehicleClassModelData_Destruct(incoming<VehicleClassModelData*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_VehicleClassRegistry_Clear), "auto_scene", "VehicleClassRegistry_Clear", GAME_MEMBER(VehicleClassRegistry_Clear)},
    {EXE_ROW(fn::scene::function_95BF50), "auto_scene", "function_95BF50", enter_95BF50},
    {EXE_ROW(fn::other::BSP_VehicleClassStockQueue_Append), "auto_scene", "VehicleClassStockQueue_Append", GAME_MEMBER(VehicleClassStockQueue_Append)},
    {EXE_ROW(fn::other::BSP_VehicleClassCensus_Append), "auto_scene", "VehicleClassCensus_Append", GAME_MEMBER(VehicleClassCensus_Append)},
    {s32(game::exe::fn::other::BSP_VehicleClass_RegisterPreload), "auto_scene", "VehicleClass_RegisterPreload", enter_95C640},
    {s32(game::exe::fn::files::BSP_SceneFile_DrainStockClassQueue), "auto_scene", "SceneFile_DrainStockClassQueue", enter_95CA10},
    {EXE_ROW(fn::other::unit_clear_vector660_0095d3c0), "auto_scene", "unit_clear_vector660", GAME_MEMBER(unit_clear_vector660)},
    {s32(game::exe::fn::models::BSP_VehicleClassModelData_Destruct), "auto_scene", "VehicleClassModelData_Destruct", enter_95DB40},
    {EXE_ROW(fn::models::BSP_VehicleClass_BindModelData), "auto_scene", "VehicleClass_BindModelData", GAME_MEMBER(VehicleClass_BindModelData)},
    {EXE_ROW(fn::scene::Entity_LocalRelation), "auto_scene", "Entity_LocalRelation", GAME_MEMBER(Entity_LocalRelation)},
    {EXE_ROW(fn::scene::Entity_IsLocalSide), "auto_scene", "Entity_IsLocalSide", GAME_MEMBER(Entity_IsLocalSide)},
    {EXE_ROW(fn::other::BSP_EntityWarning_Destruct), "auto_scene", "EntityWarning_Destruct", GAME_MEMBER(EntityWarning_Destruct)},
};
extern "C" const x32::Fn k3a_0095F500 = GAME_MEMBER(VehicleClass_BindModelData); extern "C" void k3_0095F500(x32::Cpu& c) { k3a_0095F500(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0095C4D0 = GAME_MEMBER(VehicleClassStockQueue_Append); extern "C" void k3_0095C4D0(x32::Cpu& c) { k3a_0095C4D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0095D3C0 = GAME_MEMBER(unit_clear_vector660); extern "C" void k3_0095D3C0(x32::Cpu& c) { k3a_0095D3C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
