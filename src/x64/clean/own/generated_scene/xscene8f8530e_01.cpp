// xscene8f8530e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene8f8530e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene8f8530e {
namespace {
// 8F8530
SpawnRefFrame* SpawnRefFrame_ConstructFromEntity(SpawnRefFrame* self, Observer* entity) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_0 = kTable_SpawnRefFrame;
    self->observer_14.address = addressOf(entity);
    if (entity) exe::Observer_RegisterPair(entity, self);
    Object_4 local{};
    local.field_0 = 1.0f;
    local.field_4 = 0.0f;
    local.field_8 = 0.0f;
    local.field_C = 0.0f;
    local.field_10 = 0.0f;
    local.field_14 = 1.0f;
    local.field_18 = 0.0f;
    local.field_1C = 0.0f;
    local.field_20 = 0.0f;
    local.field_24 = 0.0f;
    local.field_28 = 1.0f;
    local.field_2C = 0.0f;
    local.field_30 = 0.0f;
    local.field_34 = 0.0f;
    local.field_38 = 0.0f;
    local.field_3C = 1.0f;
    exe::Matrix_Copy4x4X87(&self->field_18, &local);
    return self;
}

// 8F9AC0
Object_6* function_8F9AC0(Object_5* self, Object_5* object, Object_6* object2, u32, u32, u32) {
    const s32 global_CE221C = g_CE221C;
    for (;;) {
        if (self == object) return object2;
        if (object2) {
            object2->field_0 = 0;
            const s32 value_0 = self->field_0;
            if (value_0 != 0) {
                object2->field_0 = value_0;
                call(u32(global_CE221C), 0, {value_0 + 4});
            }
        }
        object2 = advance(object2, 4);
        self = advance(self, 4);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::spawnRefFrame::constructFromEntity), "auto_scene", "SpawnRefFrame_ConstructFromEntity", GAME_MEMBER(SpawnRefFrame_ConstructFromEntity)},
    {EXE_ROW(fn::scene::fn_8F9AC0), "auto_scene", "function_8F9AC0", GAME_REGISTERS(function_8F9AC0)},
};
extern "C" const x32::Fn k3a_008F8530 = GAME_MEMBER(SpawnRefFrame_ConstructFromEntity); extern "C" void k3_008F8530(x32::Cpu& c) { k3a_008F8530(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008F9AC0 = GAME_REGISTERS(function_8F9AC0); extern "C" void k3_008F9AC0(x32::Cpu& c) { k3a_008F9AC0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
