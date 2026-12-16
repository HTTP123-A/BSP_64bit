// xscript886b50e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript886b50e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript886b50e {
namespace {
// 886B50
void variant_set_map(Object_1* self, Object_2* object) {
    exe::variant_clear(self);
    self->field_4 = 5;
    auto* allocate2 = as<Object_2>(allocate(12u));
    Ref<Object_2> local[2]{};
    (*local).address = addressOf(allocate2);
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        auto* allocateLinkRecord = exe::MissionLuaVariant_AllocateLinkRecord();
        allocate2->field_4.address = addressOf(allocateLinkRecord);
        allocateLinkRecord->field_31 = 1;
        auto* child_4 = allocate2->field_4.get();
        child_4->field_4.address = addressOf(child_4);
        auto* child_42 = allocate2->field_4.get();
        child_42->field_0.address = addressOf(child_42);
        auto* child_43 = allocate2->field_4.get();
        child_43->field_8.address = addressOf(child_43);
        allocate2->field_8 = 0;
    }
    self->field_8.address = addressOf(allocate2);
    if (allocate2 != object) {
        auto* child_44 = allocate2->field_4.get();
        exe::function_6EE960(allocate2, local, allocate2, child_44->field_0, allocate2, child_44);
        exe::function_781890(allocate2, object);
    }
}

// 886DA0
MissionLua* variant_copy_construct(MissionLua* self, s32 arg1) {
    self->vptr = kTable_MissionLua;
    self->tag.address = addressOf(pointer<LuaMachine>(0xFFFFFFFF));
    self->cleanup = 0;
    self->profile = 0;
    exe::variant_assign(self, arg1);
    return self;
}

// 887220
void MissionLua_CollectStackResults(MissionLua* self, s32 arg1, s32 arg2) {
    Object_9 local2{};
    local2.field_0 = kTable_MissionLua;
    local2.field_4 = -1;
    local2.field_8 = 0;
    local2.field_C.length = 0;
    local2.field_C.characters.address = 0;
    const s32 top = exe::LuaMachine_GetTop(self->tag);
    auto* luaVariantVector = &self->numVal;
    Object_7 local{};
    for (s32 i = arg1 <= 0 ? 1 : top - arg1 + 1; i <= top; ++i) {
        local.field_0 = kTable_MissionLua;
        local.field_4 = -1;
        local.field_8 = 0;
        local.field_C.length = 0;
        local.field_C.characters.address = 0;
        exe::MissionLua_BuildVariantFromStack(self, &local, i, 0, arg2);
        exe::LuaVariantVector_PushBack(luaVariantVector, &local);
        local.field_0 = kTable_MissionLua;
        exe::variant_clear(&local);
        local.field_C.destroy();
    }
    local2.field_0 = kTable_MissionLua;
    exe::variant_clear(&local2);
    local2.field_C.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::variant_set_map_00886b50), "auto_script", "variant_set_map", GAME_MEMBER(variant_set_map)},
    {EXE_ROW(fn::other::variant_copy_construct_00886da0), "auto_script", "variant_copy_construct", GAME_MEMBER(variant_copy_construct)},
    {EXE_ROW(fn::script::BSP_MissionLua_CollectStackResults), "auto_script", "MissionLua_CollectStackResults", GAME_MEMBER(MissionLua_CollectStackResults)},
};
extern "C" const x32::Fn k3a_00886B50 = GAME_MEMBER(variant_set_map); extern "C" void k3_00886B50(x32::Cpu& c) { k3a_00886B50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00886DA0 = GAME_MEMBER(variant_copy_construct); extern "C" void k3_00886DA0(x32::Cpu& c) { k3a_00886DA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00887220 = GAME_MEMBER(MissionLua_CollectStackResults); extern "C" void k3_00887220(x32::Cpu& c) { k3a_00887220(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
