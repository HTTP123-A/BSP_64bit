// xships42f6c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships42f6c0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships42f6c0e {
namespace {
// 42F6C0
// to polish: block left with break
void SubmarineCamera_Setup(SubmarineCamera* self, EntityPose* entityPose, s32 arg2, Vec3* to) {
    do {
        self->field_405 = 0;
        const s32 setTarget = exe::CameraMover_SetTarget(self, entityPose);
        if (entityPose->field_1268 == 0 || entityPose->field_1281 != 0) {
            if (entityPose->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose, setTarget);
            if (entityPose->field_100 > -8.0f) {
                self->field_40C = 0;
                break;
            }
        }
        self->field_40C = 1;
    } while (false);
    self->field_3F4 = arg2;
    if (self->field_3E8 == 0) {
        self->field_3F8 = to->x;
        self->field_3FC = to->y;
        self->field_400 = to->z;
    }
    self->field_404 = 1;
}

// 465060
Unit* Unit_CastToSubmarine(Unit* self) {
    if (self && callVirtual<bool>(self, 23, {8})) return self;
    return nullptr;
}

// 474220
void BuoyClassRegistry_ClearSingletonPointer(BuoyClassRegistry* self) {
    g_E18698 = 0;
    self->field_0 = kText_A;
}

// 475540
BuoyClassRegistry* BuoyClassRegistry_Construct(BuoyClassRegistry* self) {
    auto* object = &self->field_4;
    self->field_0 = kText_VG;
    auto* result = exe::function_474650();
    object->field_4.address = addressOf(result);
    result->field_19 = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    return self;
}

// 4755B0
void BuoyClassRegistry_DestructBody(BuoyClassRegistry* self) {
    auto* child_4 = self->field_4.field_4.get();
    auto* object = &self->field_4;
    u32 local[2]{};
    exe::function_475090(object, local, object, child_4->field_0, object, child_4);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    g_E18698 = 0;
    self->field_0 = kText_A;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_SubmarineCamera_Setup), "auto_ships", "SubmarineCamera_Setup", GAME_MEMBER(SubmarineCamera_Setup)},
    {EXE_ROW(fn::entity::castSubmarine), "auto_ships", "Unit_CastToSubmarine", GAME_MEMBER(Unit_CastToSubmarine)},
    {EXE_ROW(fn::ships::BuoyClassRegistry_ClearSingletonPointer), "auto_ships", "BuoyClassRegistry_ClearSingletonPointer", GAME_MEMBER(BuoyClassRegistry_ClearSingletonPointer)},
    {EXE_ROW(fn::ships::BuoyClassRegistry_Construct), "auto_ships", "BuoyClassRegistry_Construct", GAME_MEMBER(BuoyClassRegistry_Construct)},
    {EXE_ROW(fn::ships::BuoyClassRegistry_DestructBody), "auto_ships", "BuoyClassRegistry_DestructBody", GAME_MEMBER(BuoyClassRegistry_DestructBody)},
};
extern "C" const x32::Fn k3a_0042F6C0 = GAME_MEMBER(SubmarineCamera_Setup); extern "C" void k3_0042F6C0(x32::Cpu& c) { k3a_0042F6C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
