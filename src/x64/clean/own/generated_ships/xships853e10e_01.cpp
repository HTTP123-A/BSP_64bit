// xships853e10e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships853e10e_calls.h"

namespace game::xships853e10e {
namespace {
// 853E10
void SubmarineUnit_ActivateLoadState(SubmarineUnit* self) {
    exe::ShipUnit_BindSectionPoints_Provisional(self);
    auto* child_C0 = self->field_C0.get();
    OnGameStack<Object_2, 20> local_;
    Object_2& local = *local_.get();
    Object_3 local2{};
    if (child_C0) {
        if (child_C0->field_4 == 3) {
            exe::SEntity_GetSavedEntityLuaData(self, &local);
            exe::LuaReader_Construct_placed(&local2.field_4, &local);
            exe::LuaReader_EnterKey(&local2.field_4, 0, kText_submarine);
            exe::LuaReader_EnterKey(&local2.field_4, 0, kText_airSupply);
            exe::LuaReader_ReadField(&local2.field_4, 0, kText_air, 2, &self->field_127C);
            exe::LuaReader_ReadField(&local2.field_4, 0, kText_needAir, 3, advance(&self->field_1280, 1));
            exe::LuaReader_ReadField(&local2.field_4, 0, kText_unlimitedAir, 3, &self->field_1280);
            exe::LuaReader_LeaveKeyThunk(&local2.field_4);
            local.field_C = 1;
            local.field_10 = addressOf(&self->field_1268);
            local2.field_0 = floatOf(addressOf(&local.field_4));
            exe::LuaReader_ReadField(&local2.field_4, 0, kText_depthLevel, local.field_C, local.field_10);
            callVirtual(&local2.field_4, 4, {0, kText_periscopeState, 1, &local2});
            self->field_122C = bitsOf(local2.field_0);
            exe::LuaReader_ReadField(&local2.field_4, 0, kText_periscopeY, 2, &self->field_1230);
            exe::LuaReader_ReadField(&local2.field_4, 0, kText_periscopeOut, 3, &self->field_1234);
            exe::LuaReader_ReadField(&local2.field_4, 0, kText_sullyesztoEro, 2, &self->field_1270);
            exe::LuaReader_LeaveKeyThunk(&local2.field_4);
            exe::LuaReader_DestroyStackInstance(&local2.field_4);
        }
        else if (child_C0->field_4 == 1) {
            auto* find = exe::ScenePropertyBag_Find(child_C0->scenePropertyBag_8, kText_AutoAttackTarget);
            if (find && find->field_4 == 0) {
                auto* entityHandleTable_C = find->entityHandleTable_C.get();
                if (s32(addressOf(entityHandleTable_C)) >= 0) {
                    local.field_C = bitsOf(0.0f);
                    const s32 resolve = exe::EntityHandleTable_Resolve(entityHandleTable_C);
                    exe::Entity_IssueCommand(self, game::exe::var::attackMoveOrder, exe::CommandTarget_FromEntity(&local2.field_4, resolve, local.field_C), 1);
                }
            }
        }
    }
    if (g_E188A8->field_1FE4 != 2 && self->field_6B8 >= 0) {
        const float result = callVirtualFloat(self, 20 /* GetHullHeading */);
        local.field_10 = bitsOf(1.0f);
        local.field_C = bitsOf(0.0f);
        float x{};
        if (0.5f > exe::Random_UniformFloatRange(1, local.field_C, local.field_10)) {
            x = -0.3f;
        }
        else {
            x = 0.3f;
        }
        local2.field_0 = x;
        local.field_10 = bitsOf(local2.field_0);
        local.field_C = bitsOf(result);
        local.field_10 = bitsOf(exe::Math_AddWrappedAngle(local.field_C, local.field_10));
        const s32 headingToDirectionXZ = exe::Math_HeadingToDirectionXZ(&local2.field_4, local.field_10);
        const s32 value_C8 = self->field_C8;
        local2.field_4.vtable *= 2.5e+02f;
        local2.field_C = 2.5e+02f * local2.field_C;
        if (value_C8 == 0) exe::EntityPose_RefreshWorld(self, headingToDirectionXZ);
        const float x_1204 = self->field_1204;
        local2.field_4.vtable += self->field_FC;
        local2.field_1C.field_0 = 0;
        const float x_104 = self->field_104;
        local2.field_28 = x_1204;
        local2.field_C = x_104 + local2.field_C;
        part<u8>(local2.field_1C.field_0, 1) = 1;
        local2.field_20 = 0;
        local2.field_24 = local2.field_4.vtable;
        part<u8>(local2.field_1C.field_0, 0) = 0;
        local2.field_1C.field_2 = 0;
        local2.field_2C = local2.field_C;
        local2.field_30 = 0.0f;
        exe::Entity_IssueCommand(self, game::exe::var::ai::moveOrder, &local2.field_1C, 1);
    }
    auto* child_48 = self->field_48.get();
    self->field_1279 = 0;
    while (child_48) {
        if (callVirtual<bool>(child_48, 23, {40})) {
            self->field_1279 = 1;
            return;
        }
        child_48 = child_48->field_44.get();
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::SubmarineUnit_ActivateLoadState), "auto_ships", "SubmarineUnit_ActivateLoadState", GAME_MEMBER(SubmarineUnit_ActivateLoadState)},
};
const bool installed = install(rows);
}  // namespace
}
