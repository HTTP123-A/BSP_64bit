// xscript95e5b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript95e5b0e_calls.h"
#include "own/ships/unit_state.h"
#include "own/ships/role_state.h"   // the visibility of a unit lives in the owner of the role owner layer
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript95e5b0e {
namespace {
// 95E5B0
void Unit_ReadCommonLuaProperties(UnitGameObject* self) {
    auto* skillLevel = &self->field_38C;
    call(u32(*self->field_38C.field_0.get()), skillLevel, {self->field_390});
    exe::Unit_AttachFlagNode(self);
    exe::UnitTickableEntity_SEntityInitSlotA4(self);
    exe::Unit_RebuildWeaponCategoryIndex(self);
    auto* child_C0 = self->field_C0.get();
    OnGameStack<Object_3, 20> local_;
    Object_3& local = *local_.get();
    struct { Object_5 part; u8 rest[16]; } local2_{};
    Object_5& local2 = local2_.part;
    if (child_C0) {
        if (child_C0->field_4 == 3) {
            exe::SEntity_GetSavedEntityLuaData(self, &local);
            exe::LuaReader_Construct_placed(&local2.field_4, &local);
            exe::LuaReader_EnterKey(&local2.field_4, 0, kText_vehicle);
            exe::LuaReader_EnterKey(&local2.field_4, 0, kText_botLevelHandler);
            exe::SkillLevel_Read(skillLevel, &local2.field_4);
            exe::LuaReader_LeaveKeyThunk(&local2.field_4);
            const struct { u32 name; float otherwise; } saved[::units::kSavedTimes] = {{u32(kText_exitTimer), 9e+01f}, {u32(kText_lastFireTime), -1e+10f}, {u32(kText_lastSmokeTime), -1e+10f}};
            auto& times = ::units::stateOf(self);
            for (int i = 0; i < ::units::kSavedTimes; ++i) {
                const OnGameStack<float, 4> value;                               // the reader writes to an address of the game
                *value.get() = ::units::savedTime(times, i);
                local.field_10 = bitsOf(saved[i].otherwise);
                exe::LuaReader_ReadFieldOrDefault(&local2.field_4, 0, saved[i].name, 2, value.get(), 2, local.field_10);
                ::units::savedTime(times, i) = *value.get();
            }
            local.field_C = 3;
            local.field_10 = addressOf(&self->field_6C8);
            local2.field_0 = addressOf(&local.field_4);
            exe::LuaReader_ReadField(&local2.field_4, 0, kText_enablePlayerSteer, local.field_C, local.field_10);
            callVirtual(&local2.field_4, 4, {0, kText_fireState, 1, &local2});
            self->field_6E4 = local2.field_0;
            exe::LuaReader_ReadField(&local2.field_4, 0, kText_torpedoDeviation, 2, &self->field_6D4);
            if (exe::LuaReader_HasKey(&local2.field_4, 0, kText_weaponDirector)) {
                const s32 allocate2 = addressOf(allocate(1368u));
                local2.field_0 = allocate2;
                Object_8* construct{};
                if (allocate2 == 0) {
                    construct = nullptr;
                }
                else {
                    construct = exe::UnitGunneryAi_Construct(allocate2);
                }
                self->field_6DC.address = addressOf(construct);
                callVirtual(construct, 1, {&self->field_310});
            }
            exe::LuaReader_LeaveKeyThunk(&local2.field_4);
            exe::LuaReader_DestroyStackInstance(&local2.field_4);
        }
        else if (child_C0->field_4 == 1) {
            auto* find = exe::ScenePropertyBag_Find(child_C0->scenePropertyBag_8, kText_DummyObjectID);
            if (find && find->field_4 == 0) callVirtual(self, 111 /* BindDummyObjectId */, {find->field_C});
            auto* find2 = exe::ScenePropertyBag_Find(self->field_C0->scenePropertyBag_8, kText_LaunchClassID);
            if (find2 && find2->field_4 == 0) self->field_530 = find2->field_C;
            auto* find3 = exe::ScenePropertyBag_Find(self->field_C0->scenePropertyBag_8, kText_LaunchEquipment);
            if (find3) self->field_534 = find3->field_C;
        }
    }
    self->field_638 = self->field_538->field_C8;
    exe::unit_gather_gun_ranges(self);
    call(u32(self->field_310->field_C), &self->field_310);
    callVirtual(self, 54 /* RefreshSceneNodeMatrix */);
    float x_2F4{};
    if (g_F87152 == 0 && ::units::roleOf(self).forcedVisible == 0) {
        x_2F4 = ::units::roleOf(self).visibility;
    }
    else {
        x_2F4 = 1.0f;
    }
    local2.field_0 = bitsOf(x_2F4);
    auto* sceneNode_4A4 = self->sceneNode_4A4.get();
    local.field_C = local2.field_0;
    exe::SceneNode_SetVisibilityFactor(sceneNode_4A4, local.field_C, 0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::readUnitProperties), "auto_script", "Unit_ReadCommonLuaProperties", GAME_MEMBER(Unit_ReadCommonLuaProperties)},
};
extern "C" const x32::Fn k3a_0095E5B0 = GAME_MEMBER(Unit_ReadCommonLuaProperties); extern "C" void k3_0095E5B0(x32::Cpu& c) { k3a_0095E5B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
