// xscenead8dd0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenead8dd0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscenead8dd0e {
namespace {
// AD8DD0
BushGroup* FoliageSystem_FindOrCreateBushGroup(FoliageSystem* self, BushGroup* bushGroup, s32 arg2, char* to, s32 arg4, char* to2) {
    Object_7& local2 = argumentObject<Object_7>(1);
    auto* object = &self->field_54;
    u32 value = 0u;
    bool leave{};
    for (;;) {
        auto* child_4 = object->field_4.get();
        leave = false;
        if (!child_4 || value >= u32(s32(object->field_8.address - addressOf(child_4)) >> 2)) break;
        auto* child_42 = object->field_4.get();
        if (child_42[s32(value)]->bushGroup_0.get() == local2.bushGroup_0.get()) {
            leave = true;
            break;
        }
        ++value;
    }
    if (leave) {
        auto* bushGroup2 = object->field_4.get()[s32(value)].get();
        local2.field_4.destroy();
        local2.field_C.destroy();
        return bushGroup2;
    }
    auto* allocate2 = as<BushGroupType>(allocate(112u));
    String string{};
    struct { String part; u8 rest[4]; } string2_{};
    String& string2 = string2_.part;
    Ref<String> local[2]{};
    BushGroup* construct{};
    if (!allocate2) {
        construct = nullptr;
    }
    else {
        at<s32>(&string2, 8) = self->field_3C;
        string2.length = 0;
        string2.characters.address = 0;
        string2.assign(local2.field_C);
        (*local).address = addressOf(&string);
        string.length = 0;
        string.characters.address = 0;
        string.assign(local2.field_4);
        construct = exe::BushGroupType_Construct(allocate2, local2.bushGroup_0, string.length, string.characters, string2.length, string2.characters, at<s32>(&string2, 8));
    }
    auto* child_43 = object->field_4.get();
    local2.bushGroup_0.address = addressOf(construct);
    const u32 value2 = child_43 ? u32(s32(object->field_8.address - addressOf(child_43)) >> 2) : 0u;
    if (child_43 && value2 < u32(object->field_C - s32(addressOf(child_43)) >> 2)) {
        auto* child_8 = object->field_8.get();
        child_8->bushGroup_0.address = addressOf(construct);
        object->field_8.address = addressOf(&child_8->field_4);
    }
    else {
        auto* child_82 = object->field_8.get();
        exe::STL_BushGroupVector_InsertAt(object, local, object, child_82, &local2);
    }
    local2.field_4.destroy();
    local2.field_C.destroy();
    return construct;
}

// AD9050
// to polish: 4 places without a name
void FoliageSystem_LoadBushes(FoliageSystem* self, BushGroup* bushGroup, String* string) {
    auto* result = callVirtual<Object_10*>(g_109CEEC.get(), 1, {string, 2});
    const s32 result2 = callVirtual<s32>(result, 14, {0});
    if (result2 != 0) {
        struct { String part; u8 rest[8]; } string6_{};
        String& string6 = string6_.part;
        callVirtual(result, 18, {advance(&string6, 8), 0});
        callVirtual(result, 18, {&string6, 0});
        String string5{};
        exe::NativeString_CopyConstruct(&string5, &string6);
        String string4{};
        exe::NativeString_CopyConstruct(&string4, advance(&string6, 8));
        String string3{};
        exe::NativeString_CopyConstruct(&string3, &string6);
        String string2{};
        exe::NativeString_CopyConstruct(&string2, advance(&string6, 8));
        auto* orCreateBushGroup = exe::FoliageSystem_FindOrCreateBushGroup(self, bushGroup, string2.length, string2.characters, string3.length, string3.characters);
        exe::BushGroup_Initialise(orCreateBushGroup, result, result2, string4.length, string4.characters, string5.length, string5.characters);
        string6.destroy();
        advance(&string6, 8)->destroy();
    }
    letGo(result);
}

// AD91C0
void FoliageSystem_LoadTrees(FoliageSystem* self, BushGroup* bushGroup, String* string) {
    auto* result = callVirtual<Object_11*>(g_109CEEC.get(), 1, {string, 2});
    s32 result2 = callVirtual<s32>(result, 14, {0});
    struct { String part; u8 rest[4]; } string2_{};
    String& string2 = string2_.part;
    while (result2 != 0) {
        const s32 result3 = callVirtual<s32>(result, 14, {0});
        callVirtual(result, 18, {&string2, 0});
        exe::TreeGroup_Initialise(exe::FoliageSystem_FindOrCreateTreeGroup(self, bushGroup, exe::FoliageSystem_FindOrCreateTreeGroupType(self, &string2), result3), result, result2);
        string2.destroy();
        result2 = callVirtual<s32>(result, 14, {0});
    }
    letGo(result);
}

// AD92C0
// to polish: 19 places without a name
void FoliageSystem_LoadLandscapeFoliage(FoliageSystem* self, BushGroup* bushGroup) {
    if (g_F8C20C != 0) {
        struct { String part; u8 rest[48]; } string_{};
        String& string = string_.part;
        exe::NativeString_Assign(advance(&string, 16), kText_bushes_pc_dat);
        auto* assign = exe::NativeString_Assign(advance(&string, 32), kText_terrain);
        auto* string2 = as<String>(advance(bushGroup, 32));
        exe::NativeString_Concat(exe::NativeString_Concat(assign, advance(&string, 24), string2), advance(&string, 8), advance(&string, 16));
        advance(&string, 24)->destroy();
        advance(&string, 32)->destroy();
        advance(&string, 16)->destroy();
        if (callVirtual<bool>(g_109CEEC.get(), 2, {advance(&string, 8)})) {
            exe::FoliageSystem_LoadBushes(self, bushGroup, advance(&string, 8));
        }
        exe::NativeString_Assign(advance(&string, 16), kText_trees_pc_dat);
        exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Assign(advance(&string, 48), kText_terrain), advance(&string, 40), string2), &string, advance(&string, 16));
        advance(&string, 40)->destroy();
        advance(&string, 48)->destroy();
        advance(&string, 16)->destroy();
        if (callVirtual<bool>(g_109CEEC.get(), 2, {&string})) exe::FoliageSystem_LoadTrees(self, bushGroup, &string);
        string.destroy();
        advance(&string, 8)->destroy();
    }
    exe::FoliageSystem_SetBushDiffuseFactor(self, self->field_78);
}

// AD9520
void FoliageTypeRecordVector_DestroyElements(FoliageTypeRecordVector* self) {
    auto* foliageTypeRecord_4 = self->foliageTypeRecord_4.get();
    if (foliageTypeRecord_4) {
        auto* foliageTypeRecord_8 = self->foliageTypeRecord_8.get();
        for (; foliageTypeRecord_4 != foliageTypeRecord_8; foliageTypeRecord_4 += 12) exe::FoliageTypeRecord_Destroy(foliageTypeRecord_4);
        exe::free(self->foliageTypeRecord_4);
    }
    self->foliageTypeRecord_4.address = 0;
    self->foliageTypeRecord_8.address = 0;
    self->foliageTypeRecord_C.address = 0;
}

// AD9570
void FoliageSystem_Destroy(FoliageSystem* self) {
    self->table = kTable_FoliageSystem;
    auto* child_A4 = self->field_A4.get();
    if (child_A4) {
        letGo(child_A4);
        self->field_A4.address = 0;
    }
    auto* block = self->field_48.block.get();
    auto* pointerArray = &self->field_48;
    if (block != advance(block, self->field_48.count * 4)) {
        do {
            auto* foliageRefObject_0 = block->foliageRefObject_0.get();
            if (foliageRefObject_0) {
                exe::FoliageRefObject_Destroy_Provisional(foliageRefObject_0);
                exe::free(foliageRefObject_0);
                block->foliageRefObject_0.address = 0;
            }
            block = advance(block, 4);
        } while (block != advance(pointerArray->block.get(), pointerArray->count * 4));
    }
    auto* node_40 = self->node_40.get();
    if (node_40) {
        exe::Node_UnlinkAndRelease(node_40);
        self->node_40.address = 0;
    }
    auto* foliageSystem = g_F8C264.get();
    if (foliageSystem) callVirtual(foliageSystem, 0 /* ScalarDeletingDestructor */, {1});
    self->field_94.destroy();
    self->field_8C.destroy();
    self->field_84.destroy();
    self->field_7C.destroy();
    const s32 value_68 = self->field_68;
    if (value_68 != 0) exe::free(value_68);
    self->field_68 = 0;
    self->field_6C = 0;
    self->field_70 = 0;
    auto* child_4 = self->field_54.field_4.get();
    if (child_4) exe::free(child_4);
    self->field_54.field_4.address = 0;
    self->field_54.field_8.address = 0;
    self->field_54.field_C = 0;
    exe::PointerArray_Resize(pointerArray, 0);
    exe::free_BF6989(pointerArray->block);
    auto* pointerArray2 = &self->field_30;
    exe::PointerArray_Resize_AD6E00(pointerArray2, 0);
    exe::free_BF6989(pointerArray2->block);
    auto* pointerArray3 = &self->field_24;
    exe::PointerArray_Resize_AD6DB0(pointerArray3, 0);
    exe::free_BF6989(pointerArray3->block);
    const s32 value_4 = self->field_14.field_4;
    auto* object = &self->field_14;
    if (value_4 != 0) {
        exe::STL_NativeStringRange_Destroy(value_4, object->field_8, object, self);
        exe::free(object->field_4);
    }
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    exe::FoliageSystem_DestroyBase(self);
}

// AD97D0
void FoliageTypeRecordVector_Destroy(FoliageTypeRecordVector* self) {
    exe::FoliageTypeRecordVector_DestroyElements(&self->foliageTypeRecord_8);
    as<String>(self)->destroy();
}

// AD9880
void FoliageTypeRecordVector_EraseAll(FoliageTypeRecordVector* self, FoliageTypeRecordVector* foliageTypeRecordVector, u32, u32) {
    for (; self != foliageTypeRecordVector; self = advance(self, 24)) {
        auto* foliageTypeRecord_C = self->foliageTypeRecord_C.get();
        if (foliageTypeRecord_C) {
            auto* foliageTypeRecord_10 = self->foliageTypeRecord_10.get();
            for (; foliageTypeRecord_C != foliageTypeRecord_10; foliageTypeRecord_C += 12) {
                exe::FoliageTypeRecord_Destroy(foliageTypeRecord_C);
            }
            exe::free(self->foliageTypeRecord_C);
        }
        self->foliageTypeRecord_C.address = 0;
        self->foliageTypeRecord_10.address = 0;
        self->field_14 = 0;
        as<String>(self)->destroy();
    }
}

// AD9950
void FoliageTypeRecordVector_EraseAll_Thunk(FoliageTypeRecordVector* self, FoliageTypeRecordVector* foliageTypeRecordVector, FoliageTypeRecordVector* foliageTypeRecordVector2) {
    exe::FoliageTypeRecordVector_EraseAll(foliageTypeRecordVector, foliageTypeRecordVector2, self, foliageTypeRecordVector2);
}

// AD9970
void FoliageTypeRecordVector_Clear(FoliageTypeRecordVector* self) {
    auto* foliageTypeRecord_4 = self->foliageTypeRecord_4.get();
    if (foliageTypeRecord_4) {
        exe::FoliageTypeRecordVector_EraseAll(foliageTypeRecord_4, self->foliageTypeRecord_8, self, self);
        exe::free(self->foliageTypeRecord_4);
    }
    self->foliageTypeRecord_4.address = 0;
    self->foliageTypeRecord_8.address = 0;
    self->foliageTypeRecord_C.address = 0;
}

// AD9A40
void FoliageTypeTable_Destroy(FoliageTypeTable* self) {
    auto* foliageTypeRecord_4 = as<FoliageTypeRecordVector>(self->field_4.foliageTypeRecord_4.get());
    auto* foliageTypeRecordVector = &self->field_4;
    if (foliageTypeRecord_4) {
        exe::FoliageTypeRecordVector_EraseAll(foliageTypeRecord_4, foliageTypeRecordVector->foliageTypeRecord_8, foliageTypeRecordVector, self);
        exe::free(foliageTypeRecordVector->foliageTypeRecord_4);
    }
    foliageTypeRecordVector->foliageTypeRecord_4.address = 0;
    foliageTypeRecordVector->foliageTypeRecord_8.address = 0;
    foliageTypeRecordVector->foliageTypeRecord_C.address = 0;
    exe::FoliageTypeTable_DestroyBase(self);
}

// AD9AC0
FoliageSystem* FoliageSystem_LoadTypes(FoliageSystem* self) {
    exe::FoliageSystem_ConstructBase(self);
    self->table = kTable_FoliageSystem;
    self->field_14.field_4 = 0;
    self->field_14.field_8 = 0;
    self->field_14.field_C = 0;
    self->field_24.block.address = 0;
    self->field_24.count = 0;
    self->field_2C = 0;
    self->field_30.block.address = 0;
    self->field_30.count = 0;
    self->field_38 = 0;
    self->field_3C = 0;
    self->node_40.address = 0;
    self->field_48.block.address = 0;
    self->field_48.count = 0;
    self->field_50 = 0;
    self->field_54.field_4.address = 0;
    self->field_54.field_8.address = 0;
    self->field_54.field_C = 0;
    self->field_68 = 0;
    self->field_6C = 0;
    self->field_70 = 0;
    self->field_7C.length = 0;
    self->field_7C.characters.address = 0;
    self->field_84.length = 0;
    self->field_84.characters.address = 0;
    self->field_8C.length = 0;
    self->field_8C.characters.address = 0;
    self->field_94.length = 0;
    self->field_94.characters.address = 0;
    self->field_5 = 0;
    self->field_6 = 1;
    auto* allocate2 = as<FoliageTypeTable>(allocate(20u));
    if (allocate2) {
        exe::FoliageTypeTable_ConstructBase(allocate2);
        allocate2->field_0 = kTable_FoliageTypeTable;
        allocate2->field_4.foliageTypeRecord_4.address = 0;
        allocate2->field_4.foliageTypeRecord_8.address = 0;
        allocate2->field_4.foliageTypeRecord_C.address = 0;
    }
    exe::FoliageSystem_ParseTypeTable(g_F8C264);
    self->field_9C = 0;
    self->field_A0 = 0;
    self->field_A4.address = 0;
    self->foliage = 0;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::BSP_FoliageSystem_FindOrCreateBushGroup), "auto_scene", "FoliageSystem_FindOrCreateBushGroup", GAME_MEMBER(FoliageSystem_FindOrCreateBushGroup)},
    {EXE_ROW(fn::ocean::BSP_FoliageSystem_LoadBushes), "auto_scene", "FoliageSystem_LoadBushes", GAME_MEMBER(FoliageSystem_LoadBushes)},
    {EXE_ROW(fn::ocean::BSP_FoliageSystem_LoadTrees), "auto_scene", "FoliageSystem_LoadTrees", GAME_MEMBER(FoliageSystem_LoadTrees)},
    {EXE_ROW(fn::ocean::BSP_FoliageSystem_LoadLandscapeFoliage), "auto_scene", "FoliageSystem_LoadLandscapeFoliage", GAME_MEMBER(FoliageSystem_LoadLandscapeFoliage)},
    {EXE_ROW(fn::ocean::BSP_FoliageTypeRecordVector_DestroyElements), "auto_scene", "FoliageTypeRecordVector_DestroyElements", GAME_MEMBER(FoliageTypeRecordVector_DestroyElements)},
    {EXE_ROW(fn::scene::FoliageSystem_Destroy), "auto_scene", "FoliageSystem_Destroy", GAME_MEMBER(FoliageSystem_Destroy)},
    {EXE_ROW(fn::ocean::BSP_FoliageTypeRecordVector_Destroy), "auto_scene", "FoliageTypeRecordVector_Destroy", GAME_MEMBER(FoliageTypeRecordVector_Destroy)},
    {EXE_ROW(fn::ocean::BSP_FoliageTypeRecordVector_EraseAll), "auto_scene", "FoliageTypeRecordVector_EraseAll", GAME_REGISTERS(FoliageTypeRecordVector_EraseAll)},
    {EXE_ROW(fn::scene::FoliageTypeRecordVector_EraseAll_Thunk), "auto_scene", "FoliageTypeRecordVector_EraseAll_Thunk", GAME_MEMBER(FoliageTypeRecordVector_EraseAll_Thunk)},
    {EXE_ROW(fn::scene::FoliageTypeRecordVector_Clear), "auto_scene", "FoliageTypeRecordVector_Clear", GAME_MEMBER(FoliageTypeRecordVector_Clear)},
    {EXE_ROW(fn::scene::FoliageTypeTable_Destroy), "auto_scene", "FoliageTypeTable_Destroy", GAME_MEMBER(FoliageTypeTable_Destroy)},
    {EXE_ROW(fn::ocean::BSP_FoliageSystem_LoadTypes), "auto_scene", "FoliageSystem_LoadTypes", GAME_MEMBER(FoliageSystem_LoadTypes)},
};
extern "C" const x32::Fn k3a_00AD8DD0 = GAME_MEMBER(FoliageSystem_FindOrCreateBushGroup); extern "C" void k3_00AD8DD0(x32::Cpu& c) { k3a_00AD8DD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AD97D0 = GAME_MEMBER(FoliageTypeRecordVector_Destroy); extern "C" void k3_00AD97D0(x32::Cpu& c) { k3a_00AD97D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AD9050 = GAME_MEMBER(FoliageSystem_LoadBushes); extern "C" void k3_00AD9050(x32::Cpu& c) { k3a_00AD9050(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AD91C0 = GAME_MEMBER(FoliageSystem_LoadTrees); extern "C" void k3_00AD91C0(x32::Cpu& c) { k3a_00AD91C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AD9520 = GAME_MEMBER(FoliageTypeRecordVector_DestroyElements); extern "C" void k3_00AD9520(x32::Cpu& c) { k3a_00AD9520(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AD9880 = GAME_REGISTERS(FoliageTypeRecordVector_EraseAll); extern "C" void k3_00AD9880(x32::Cpu& c) { k3a_00AD9880(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AD9AC0 = GAME_MEMBER(FoliageSystem_LoadTypes); extern "C" void k3_00AD9AC0(x32::Cpu& c) { k3a_00AD9AC0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
