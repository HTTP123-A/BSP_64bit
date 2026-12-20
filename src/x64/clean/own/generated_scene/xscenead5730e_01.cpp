// xscenead5730e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscenead5730e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscenead5730e {
namespace {
// AD5730
void FoliageSystem_SetBushNormalAllowed(FoliageSystem* self, s32 arg1) {
    self->field_11 = u8(arg1);
}

// AD5750
void FoliageOwner_SetRawByte(FoliageOwner* self, s32 arg1) {
    self->field_10 = u8(arg1);
}

// AD7030
Object_8* FoliageSystem_FindOrCreateTreeGroupType(FoliageSystem* self, Object_7* model) {
    for (s32 i = 0; i < self->field_48.count; ++i) {
        const s32 value_0 = model->field_0;
        auto* object = self->field_48.block.get()[i].get();
        const s32 value_02 = object->field_38.field_0;
        auto* object2 = &object->field_38;
        if (value_02 == value_0) {
            s32 stricmp{};
            if (value_02 == 0) {
                stricmp = value_0 != 0 ? -1 : 0;
            }
            else if (value_0 == 0) {
                stricmp = value_0 + 1;
            }
            else {
                stricmp = exe::stricmp(object2->field_4, model->field_4);
            }
            if (stricmp == 0) return self->field_48.block.get()[i].get();
        }
    }
    auto* allocate2 = as<TreeGroupType>(allocate(72u));
    Object_8* construct{};
    if (!allocate2) {
        construct = nullptr;
    }
    else {
        construct = exe::TreeGroupType_Construct(allocate2, model);
    }
    const s32 value_50 = self->field_50;
    auto* pointerArray = &self->field_48;
    if (self->field_48.count == value_50) {
        s32 value = value_50 * 2;
        if (value <= 1) value = 1;
        exe::PointerArray_SetCapacity(pointerArray, value);
    }
    auto* p = pointerArray->block.get() + pointerArray->count;
    if (p) (*p).address = addressOf(construct);
    ++pointerArray->count;
    return construct;
}

// AD71C0
void FoliageSystem_SetEnabled(FoliageSystem* self, s32 arg1) {
    auto* object = &self->field_54;
    g_F8C20C = u8(arg1);
    auto* child_4 = object->field_4.get();
    ::game::checked::checkIteratorRange(addressOf(child_4), object->field_8.address);
    for (;;) {
        auto* child_8 = object->field_8.get();
        ::game::checked::checkIteratorRange(object->field_4.address, addressOf(child_8));
        ::game::checked::checkIteratorOwner(addressOf(object), addressOf(object));
        if (child_4 == child_8) break;
        ::game::checked::checkIterator(addressOf(object) != 0);
        ::game::checked::checkIterator(addressOf(child_4) < object->field_8.address);
        exe::TerrainRenderObject_SetFlag40(child_4->terrainRenderObject_0, g_F8C20C);
        ::game::checked::checkIterator(addressOf(child_4) < object->field_8.address);
        child_4 = advance(child_4, 4);
    }
    auto* child_42 = self->field_64.field_4.get();
    auto* object2 = &self->field_64;
    ::game::checked::checkIteratorRange(addressOf(child_42), object2->field_8.address);
    for (;;) {
        auto* child_82 = object2->field_8.get();
        ::game::checked::checkIteratorRange(object2->field_4.address, addressOf(child_82));
        ::game::checked::checkIteratorOwner(addressOf(object2), addressOf(object2));
        if (child_42 == child_82) return;
        ::game::checked::checkIterator(addressOf(object2) != 0);
        ::game::checked::checkIterator(addressOf(child_42) < object2->field_8.address);
        exe::TerrainRenderObject_SetFlag38(child_42->treeGroupInstance_0[0], g_F8C20C);
        ::game::checked::checkIterator(addressOf(child_42) < object2->field_8.address);
        child_42 = advance(child_42, 4);
    }
}

// AD77E0
void FoliageTypeRecord_Destroy(FoliageTypeRecord* self) {
    self->field_1C.destroy();
    self->field_14.destroy();
    self->field_C.destroy();
}

// AD7880
// to polish: 3 places without a name
void FoliageRefObject_Destroy_Provisional(FoliageRefObject* self) {
    auto* child_4 = self->field_4.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_4) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_4, 4)}) == 0) callVirtual(child_4, 0);
        self->field_4.address = 0;
    }
    auto* child_0 = self->field_0.get();
    if (child_0) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_0, 4)}) == 0) callVirtual(child_0, 0);
        self->field_0.address = 0;
    }
    auto* child_40 = self->field_40.get();
    if (child_40) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_40, 4)}) == 0) callVirtual(child_40, 0);
        self->field_40.address = 0;
    }
    self->field_38.destroy();
    self->field_30.destroy();
    self->field_28.destroy();
}

// AD83D0
void function_AD83D0() {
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

// AD8440
void function_AD8440() {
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

// AD84B0
void function_AD84B0() {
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

// AD8C30
void FoliageTypeRecord_DestroyRange(FoliageTypeRecord* foliageTypeRecord, FoliageTypeRecord* foliageTypeRecord2) {
    for (; foliageTypeRecord != foliageTypeRecord2; foliageTypeRecord = advance(foliageTypeRecord, 48)) {
        exe::FoliageTypeRecord_Destroy(foliageTypeRecord);
    }
}

// AD8C60
// to polish: 5 places without a name
TreeGroupInstance* FoliageSystem_FindOrCreateTreeGroup(FoliageSystem* self, s32 arg1, TreeGroupInstance* treeGroupInstance, s32 arg3) {
    Object_22& local2 = argumentObject<Object_22>(2);
    auto* treeGroupInstance_0 = local2.treeGroupInstance_0.get();
    Ref<FoliageSystem> local[2]{};
    (*local).address = addressOf(self);
    auto* object = &self->field_64;
    u32 value = 0u;
    for (;;) {
        auto* child_4 = object->field_4.get();
        if (!child_4 || value >= u32(s32(object->field_8.address - addressOf(child_4)) >> 2)) break;
        ::game::checked::checkIndex<4>(object, value);
        auto* child_42 = object->field_4.get();
        if (at<s32>(pointer<u8>(at<s32>(child_42, s32(value * 4))), 0) == arg1) {
            ::game::checked::checkIndex<4>(object, value);
            auto* child_43 = object->field_4.get();
            if (at<s32>(pointer<u8>(at<s32>(child_43, s32(value * 4))), 4) == s32(addressOf(treeGroupInstance_0))) {
                ::game::checked::checkIndex<4>(object, value);
                return pointer<TreeGroupInstance>(at<s32>(object->field_4, s32(value * 4)));
            }
        }
        ++value;
    }
    auto* allocate2 = as<TreeGroupInstance>(allocate(60u));
    local2.treeGroupInstance_0.address = addressOf(allocate2);
    TreeGroupInstance* construct{};
    if (!allocate2) {
        construct = nullptr;
    }
    else {
        construct = exe::TreeGroupInstance_Construct(allocate2, arg1, treeGroupInstance_0, (*local)->field_3C, local2.field_4);
    }
    auto* child_44 = object->field_4.get();
    local2.treeGroupInstance_0.address = addressOf(construct);
    const u32 value2 = child_44 ? u32(s32(object->field_8.address - addressOf(child_44)) >> 2) : 0u;
    if (!child_44 || value2 >= u32(object->field_C - s32(addressOf(child_44)) >> 2)) {
        auto* child_8 = object->field_8.get();
        ::game::checked::checkIteratorRange(addressOf(child_44), addressOf(child_8));
        exe::STL_TreeGroupVector_InsertAt(object, local, object, child_8, &local2);
        return construct;
    }
    auto* child_82 = object->field_8.get();
    child_82->treeGroupInstance_0[0].address = addressOf(construct);
    object->field_8.address = addressOf(&child_82->field_4);
    return construct;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::BSP_FoliageSystem_SetBushNormalAllowed), "auto_scene", "FoliageSystem_SetBushNormalAllowed", GAME_MEMBER(FoliageSystem_SetBushNormalAllowed)},
    {EXE_ROW(fn::scene::FoliageOwner_SetRawByte), "auto_scene", "FoliageOwner_SetRawByte", GAME_MEMBER(FoliageOwner_SetRawByte)},
    {EXE_ROW(fn::ocean::BSP_FoliageSystem_FindOrCreateTreeGroupType), "auto_scene", "FoliageSystem_FindOrCreateTreeGroupType", GAME_MEMBER(FoliageSystem_FindOrCreateTreeGroupType)},
    {EXE_ROW(fn::ocean::BSP_FoliageSystem_SetEnabled), "auto_scene", "FoliageSystem_SetEnabled", GAME_MEMBER(FoliageSystem_SetEnabled)},
    {EXE_ROW(fn::ocean::BSP_FoliageTypeRecord_Destroy), "auto_scene", "FoliageTypeRecord_Destroy", GAME_MEMBER(FoliageTypeRecord_Destroy)},
    {EXE_ROW(fn::ocean::BSP_FoliageRefObject_Destroy_Provisional), "auto_scene", "FoliageRefObject_Destroy_Provisional", GAME_MEMBER(FoliageRefObject_Destroy_Provisional)},
    {EXE_ROW(fn::scene::fn_AD83D0), "auto_scene", "function_AD83D0", GAME_STDCALL(function_AD83D0)},
    {EXE_ROW(fn::scene::function_AD8440), "auto_scene", "function_AD8440", GAME_STDCALL(function_AD8440)},
    {EXE_ROW(fn::scene::function_AD84B0), "auto_scene", "function_AD84B0", GAME_STDCALL(function_AD84B0)},
    {EXE_ROW(fn::ocean::BSP_FoliageTypeRecord_DestroyRange), "auto_scene", "FoliageTypeRecord_DestroyRange", GAME_STDCALL(FoliageTypeRecord_DestroyRange)},
    {EXE_ROW(fn::ocean::BSP_FoliageSystem_FindOrCreateTreeGroup), "auto_scene", "FoliageSystem_FindOrCreateTreeGroup", GAME_MEMBER(FoliageSystem_FindOrCreateTreeGroup)},
};
extern "C" const x32::Fn k3a_00AD77E0 = GAME_MEMBER(FoliageTypeRecord_Destroy); extern "C" void k3_00AD77E0(x32::Cpu& c) { k3a_00AD77E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AD7030 = GAME_MEMBER(FoliageSystem_FindOrCreateTreeGroupType); extern "C" void k3_00AD7030(x32::Cpu& c) { k3a_00AD7030(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AD71C0 = GAME_MEMBER(FoliageSystem_SetEnabled); extern "C" void k3_00AD71C0(x32::Cpu& c) { k3a_00AD71C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AD7880 = GAME_MEMBER(FoliageRefObject_Destroy_Provisional); extern "C" void k3_00AD7880(x32::Cpu& c) { k3a_00AD7880(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AD83D0 = GAME_STDCALL(function_AD83D0); extern "C" void k3_00AD83D0(x32::Cpu& c) { k3a_00AD83D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AD8C30 = GAME_STDCALL(FoliageTypeRecord_DestroyRange); extern "C" void k3_00AD8C30(x32::Cpu& c) { k3a_00AD8C30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AD8C60 = GAME_MEMBER(FoliageSystem_FindOrCreateTreeGroup); extern "C" void k3_00AD8C60(x32::Cpu& c) { k3a_00AD8C60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AD5730 = GAME_MEMBER(FoliageSystem_SetBushNormalAllowed); extern "C" void k3_00AD5730(x32::Cpu& c) { k3a_00AD5730(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
