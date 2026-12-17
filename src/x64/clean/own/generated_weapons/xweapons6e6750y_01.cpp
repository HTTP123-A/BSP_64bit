// xweapons6e6750y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons6e6750y_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xweapons6e6750y {
namespace {
// 6E6750
// to polish: 8 places without a name
s32 Projectile_PlaceStepPose(ProjectileTickableEntity* self, float x1) {
    const float x = at<float>(pointer<u8>(at<s32>(self, -208)), 92) * x1;
    const s32 result = call<s32>(u32(at<s32>(pointer<u8>(at<s32>(self, -212)), 44)), advance(self, -212));
    Object_2* object = pointer<Object_2>(at<s32>(self, -580));
    auto* entityPose = as<EntityPose>(advance(self, -580));
    const s32 value = result == 0 ? object->field_114 : object->field_118;
    const s32 result2 = call<s32>(u32(value), entityPose, {x});
    auto* child_3C = self->field_3C.get();
    if (!child_3C) return result2;
    auto* child_C = child_3C->field_C.get();
    if (entityPose->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose, result2);
    const s32 result3 = callVirtual<s32>(child_C, 13, {&entityPose->world});
    return result3;
}

// 71F600
u8 WeaponDirector_BeginCommandBase(CommandControllerBase* self, s32 flag) {
    Object_8 local{};
    EntityPathSource entityPathSource{};
    s32 value{};
    if (u8(flag) == 0) {
        auto* child_188 = self->field_188.get();
        if (!child_188) {
            self->field_4C = 0;
            value = 1;
        }
        else {
            const bool commandAcceptsTarget = exe::WeaponDirector_CommandAcceptsTarget(child_188, as<CommandTarget>(self->items_18C));
            self->field_4C = commandAcceptsTarget;
            value = commandAcceptsTarget;
        }
        if (self->field_4C != 0) {
            exe::NativeString_Assign(&entityPathSource.field_8, kText_start);
            auto* commandTarget = as<CommandTarget>(self->items_18C);
            exe::MissionEvents_ReportCommand(g_F8A0C4, self->entityPose_34, commandTarget, self->field_188, &entityPathSource.field_8);
            entityPathSource.field_8.destroy();
            if (exe::CommandTarget_ResolveObject(commandTarget)) {
                auto* entityPose_34 = self->entityPose_34.get();
                auto* resolveObject = exe::CommandTarget_ResolveObject(commandTarget);
                exe::MissionEvents_ReportTarget(g_F8A0C4, entityPose_34, resolveObject);
            }
        }
    }
    else {
        auto* child_54 = self->field_54.get();
        u32 value2{};
        if (!child_54) {
            self->field_44 = 0;
            value2 = 0x1000000u;
            value = 1;
        }
        else {
            auto* commandTarget2 = as<CommandTarget>(self->items_58);
            auto* resolveObject2 = exe::CommandTarget_ResolveObject(commandTarget2);
            if (resolveObject2 && callVirtual<bool>(resolveObject2, 23 /* IsKindOf */, {28})) {
                const s32 result = callVirtual<s32>(child_54, 3);
                if ((result == 1 || result == 2) && resolveObject2->side == self->entityPose_34->field_54) {
                    self->field_54.address = addressOf(pointer<Object_11>(game::exe::var::ai::moveOrder));
                }
            }
            const bool commandAcceptsTarget2 = exe::WeaponDirector_CommandAcceptsTarget(self->field_54, commandTarget2);
            self->field_44 = commandAcceptsTarget2;
            value2 = commandAcceptsTarget2 * 0x1000000;
            value = commandAcceptsTarget2;
        }
        const s32 value_44 = self->field_44;
        auto* child_542 = self->field_54.get();
        entityPathSource.field_8.length = addressOf(child_542);
        if (value_44 != 0) {
            if (child_542 == pointer<Object_11>(game::exe::var::ai::followPath)) {
                auto* commandTarget3 = as<CommandTarget>(self->items_58);
                Object_8* object{};
                EntityCommand* entityCommand{};
                s32 forSlot{};
                void* p{};
                float result2{};
                if (s32(self->items_58[0]) == 0) {
                    auto* child_1A4 = self->field_1A4.get();
                    auto* entityPose_342 = self->entityPose_34.get();
                    local.field_0 = 1;
                    local.field_4 = 5;
                    forSlot = exe::EntityPathSource_CreateForSlot(&entityPathSource, callVirtual<s32>(child_1A4, 2));
                    auto* entityPose_343 = self->entityPose_34.get();
                    if (entityPose_343->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_343, forSlot);
                    entityCommand = &self->field_1A4->field_10;
                    result2 = callVirtualFloat(entityPose_342, 20);
                    p = &entityPose_343->field_FC;
                    object = &local;
                }
                else {
                    object = &self->field_1A4->field_8;
                    const s32 pathInterfaceForKind = exe::Entity_PathInterfaceForKind(exe::CommandTarget_ResolveObject(commandTarget3));
                    auto* entityPose_344 = self->entityPose_34.get();
                    const s32 forEntity = exe::EntityPathSource_CreateForEntity(&entityPathSource, pathInterfaceForKind);
                    local.field_0 = forEntity;
                    auto* entityPose_345 = self->entityPose_34.get();
                    if (entityPose_345->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_345, forEntity);
                    entityCommand = &self->field_1A4->field_10;
                    result2 = callVirtualFloat(entityPose_344, 20);
                    forSlot = local.field_0;
                    p = &entityPose_345->field_FC;
                }
                exe::EntityCommand_PathCursorStartThunk(entityCommand, forSlot, p, result2, object);
                exe::RefCountedPtr_Release(&entityPathSource);
                value = value2 >> 24;
            }
            if (g_F8A0C4) {
                exe::NativeString_Assign(&entityPathSource, kText_start);
                auto* commandTarget4 = as<CommandTarget>(self->items_58);
                exe::MissionEvents_ReportCommand(g_F8A0C4, self->entityPose_34, commandTarget4, entityPathSource.field_8.length, &entityPathSource);
                as<String>(&entityPathSource)->destroy();
                if (exe::CommandTarget_ResolveObject(commandTarget4)) {
                    auto* entityPose_346 = self->entityPose_34.get();
                    auto* resolveObject3 = exe::CommandTarget_ResolveObject(commandTarget4);
                    exe::MissionEvents_ReportTarget(g_F8A0C4, entityPose_346, resolveObject3);
                }
            }
        }
    }
    return u8(value);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::Projectile_PlaceStepPose), "auto_weapons", "Projectile_PlaceStepPose", GAME_MEMBER(Projectile_PlaceStepPose)},
    {EXE_ROW(fn::weapons::BSP_WeaponDirector_BeginCommandBase), "auto_weapons", "WeaponDirector_BeginCommandBase", GAME_MEMBER(WeaponDirector_BeginCommandBase)},
};
extern "C" const x32::Fn k3a_0071F600 = GAME_MEMBER(WeaponDirector_BeginCommandBase); extern "C" void k3_0071F600(x32::Cpu& c) { k3a_0071F600(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
