// xsave7f9540y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsave7f9540y_calls.h"

namespace game::xsave7f9540y {
namespace {
// 836920
// to polish: 14 places without a name, block left with break, long
void WeaponDirector_Step(WeaponDirector* self) {
    exe::WeaponDirector_ReleaseInvalidFireTarget(self);
    u32 value{};
    if (!self->order && exe::WeaponDirector_FilledSlotCount(self) == 0) {
        value = 0x1000000u;
    }
    else {
        value = 0u;
    }
    if (self->field_48 == 1 && (exe::WeaponDirector_FilledSlotCount(self) > 1 || pointer<u8>(self->field_24C)[388] != 0)) {
        exe::WeaponDirector_RaiseCommandStage(self, 2);
    }
    if (self->field_50 == 1) exe::WeaponDirector_RaiseOverrideStage(self, 2);
    const s32 filledSlotCount = exe::WeaponDirector_FilledSlotCount(self);
    Object_14 local{};
    Math math{};
    struct { String part; u8 rest[72]; } string_{};
    String& string = string_.part;
    u32 x{};
    if (filledSlotCount > 1 && self->field_48 < 1) {
        const s32 result = callVirtual<s32>(self->order.get(), 3);
        if (result != 1 && result != 2) {
            const s32 value2 = filledSlotCount - 1;
            Object_17* object = pointer<Object_17>(at<s32>(self, (value2 + 3) * 28));
            if (object) {
                const s32 result2 = callVirtual<s32>(object, 3);
                if (result2 == 1 || result2 == 2) {
                    const s32 resolveObject = exe::CommandTarget_ResolveObject(advance(self, value2 * 28 + 88));
                    if (resolveObject != 0) {
                        auto* worldPositionRefreshed2 = exe::EntityPose_GetWorldPositionRefreshed(resolveObject);
                        const s32 value_24C = self->field_24C;
                        local.field_0 = worldPositionRefreshed2->x;
                        string.length = bitsOf(worldPositionRefreshed2->z);
                        auto* worldPositionRefreshed = exe::EntityPose_GetWorldPositionRefreshed(value_24C);
                        x = bitsOf(worldPositionRefreshed->x);
                        math.field_0 = worldPositionRefreshed->z;
                        local.field_0 = floatOf(x) - local.field_0;
                        string.length = bitsOf(math.field_0 - floatOf(string.length));
                        const float length2 = floatOf(string.length);
                        const float x_0 = local.field_0;
                        string.length = bitsOf(length2 * length2 + x_0 * x_0);
                        if (4e+06f > floatOf(string.length)) exe::WeaponDirector_RaiseCommandStage(self, 2);
                    }
                }
            }
        }
    }
    do {
        if (self->field_48 != 2) {
            Object_18* child_188{};
            do {
                auto* order = self->order.get();
                child_188 = self->field_188.get();
                if (order == pointer<Object_18>(game::exe::var::ai::patrol)) {
                    if (exe::WeaponDirector_FilledSlotCount(self) <= 1) {
                        const s32 value_24C2 = self->field_24C;
                        if (pointer<EntityPose>(value_24C2)->field_184 == 0 && !(pointer<EntityPose>(value_24C2)->field_73C->field_28 >= 0.0f)) break;
                    }
                    exe::WeaponDirector_RaiseCommandStage(self, 2);
                }
                else if (order == pointer<Object_18>(game::exe::var::data::data_E08F60)) {
                    const s32 value_24C3 = self->field_24C;
                    if (pointer<EntityPose>(value_24C3)->field_284 != 0 && exe::Unit_FormationLeader(value_24C3) != 0) {
                        const s32 value_24C4 = self->field_24C;
                        if (exe::Unit_FormationLeader(value_24C4) != value_24C4) {
                            string.length = exe::CommandTarget_ResolveObject(&self->target);
                            const s32 formationLeader = exe::Unit_FormationLeader(value_24C4);
                            if (formationLeader == string.length && exe::WeaponDirector_FilledSlotCount(self) <= 1) break;
                        }
                    }
                    exe::WeaponDirector_RaiseCommandStage(self, 2);
                }
                else if (order == pointer<Object_18>(game::exe::var::attackMoveOrder)) {
                    const s32 resolveObject2 = exe::CommandTarget_ResolveObject(&self->target);
                    if (resolveObject2 != 0) {
                        if (callVirtual<bool>(pointer<void>(resolveObject2), 23, {65})) break;
                        if (!callVirtual<bool>(pointer<void>(resolveObject2), 23, {28})) {
                            if (exe::UnitInstance_IsAliveAndVisible(resolveObject2)) {
                                if (exe::Entity_IsHostileToParty(self->field_24C, pointer<EntityPose>(resolveObject2)->field_54)) break;
                                exe::WeaponDirector_RaiseCommandStage(self, 2);
                                break;
                            }
                        }
                        else {
                            if (pointer<EntityPose>(resolveObject2)->field_5E == 0 && pointer<EntityPose>(resolveObject2)->field_54 != self->field_34->field_54) {
                                break;
                            }
                            exe::WeaponDirector_IssueCommand(self, game::exe::var::ai::moveOrder, exe::CommandTarget_FromEntity(advance(&string, 8), resolveObject2, 0));
                        }
                    }
                    exe::WeaponDirector_RaiseCommandStage(self, 2);
                }
                else if (order == pointer<Object_18>(game::exe::var::ai::followPath)) {
                    if (!self->field_1A4) { exe::WeaponDirector_RaiseCommandStage(self, 2); break; }   // guard by hand: an order "move on path" without a path ends at once; the exe reads address 0x10
                    do {
                        const s32 value_24C5 = self->field_24C;
                        auto* shipClass_538 = pointer<EntityPose>(value_24C5)->shipClass_538.get();
                        string.length = bitsOf(pointer<EntityPose>(value_24C5)->field_9C8 * 2.5f);
                        math.field_0 = exe::ShipClass_GetTurnRadius(shipClass_538) * 1.2f;
                        const float minFloatByRef = exe::Math_MinFloatByRef(&math, &string);
                        const s32 value_24C6 = self->field_24C;
                        math.field_0 = minFloatByRef;
                        auto* worldPositionRefreshed3 = exe::EntityPose_GetWorldPositionRefreshed(value_24C6);
                        auto* child_1A4 = self->field_1A4.get();
                        const float z = worldPositionRefreshed3->z;
                        local.field_0 = worldPositionRefreshed3->x;
                        local.field_4 = z;
                        if (child_1A4) {
                            const bool result3 = callVirtual<bool>(self->field_1A4.get(), 3);
                            x = (x & 0xFFFFFF00u) | 1;
                            if (result3) break;
                        }
                        x &= 0xFFFFFF00u;
                    } while (false);
                    callVirtual(exe::WeaponDirector_CommandPathCursor(self, 0), 1, {advance(&string, 8), -1});
                    Object_25* object2 = pointer<Object_25>(at<s32>(pointer<u8>(self->field_24C), 1856));
                    string.length = bitsOf(at<float>(&string, 8));
                    string.characters.address = bitsOf(at<float>(&string, 16));
                    const s32 result4 = callVirtual<s32>(object2, 18, {&string});
                    const s32 value_24C7 = self->field_24C;
                    part<u8>(string.length, 0) = u8(result4);
                    const s32 length3 = string.length;
                    const float result5 = callVirtualFloat(pointer<void>(value_24C7), 20);
                    const s32 value_0 = bitsOf(math.field_0);
                    if (exe::EntityCommand_PathCursorFollowStep(exe::WeaponDirector_CommandPathCursor(self, 0), &local, value_0, x, result5, 0.5f, length3)) {
                        exe::WeaponDirector_RaiseCommandStage(self, 2);
                        exe::NativeString_Assign(&string, kText_finished);
                        const s32 initializeRawStorage = exe::CommandTarget_InitializeRawStorage(advance(&string, 32));
                        if (g_F8A0C4) exe::MissionEvents_ReportCommand(g_F8A0C4, self->field_24C, initializeRawStorage, &g_E08F80, &string);
                        exe::NativeString_DestroyStorage(&string);
                    }
                }
            } while (false);
            if (child_188 == pointer<Object_18>(game::exe::var::attackMoveOrder)) {
                const s32 resolveObject3 = exe::CommandTarget_ResolveObject(&self->guard);
                if (resolveObject3 != 0 && pointer<EntityPose>(resolveObject3)->field_5C != 0 && pointer<EntityPose>(resolveObject3)->field_5D == 0 && pointer<EntityPose>(resolveObject3)->field_60 == 0 && pointer<EntityPose>(resolveObject3)->field_5E == 0) {
                    const s32 value_54 = pointer<EntityPose>(resolveObject3)->field_54;
                    if ((at<s32>(pointer<u8>(self->field_24C), 84) != value_54 && value_54 != 2) || (callVirtual<bool>(pointer<void>(resolveObject3), 23, {28}) && pointer<EntityPose>(resolveObject3)->field_54 >= 2)) {
                        break;
                    }
                }
                exe::WeaponDirector_RaiseOverrideStage(self, 2);
            }
        }
    } while (false);
    if ((self->field_48 == 2 && exe::WeaponDirector_FilledSlotCount(self) <= 1) || value >> 24 != 0u) {
        const s32 filledSlotCount2 = exe::WeaponDirector_FilledSlotCount(self);
        if (filledSlotCount2 <= (self->field_48 == 2)) {
            callVirtual(self, 27 /* ResetCommandStage */, {1});
            s32 value3{};
            s32 fromEntity{};
            if (!exe::Unit_IsFormationFollower(self->field_24C)) {
                const s32 value_24C8 = self->field_24C;
                if (pointer<EntityPose>(value_24C8)->field_184 == 0 && !(pointer<EntityPose>(value_24C8)->field_73C->field_28 >= 0.0f)) {
                    fromEntity = exe::CommandTarget_FromEntity(advance(&string, 32), value_24C8, 0);
                    value3 = game::exe::var::ai::patrol;
                }
                else {
                    fromEntity = exe::CommandTarget_FromEntity(advance(&string, 56), value_24C8, 0);
                    value3 = game::exe::var::script::setTurnsValue2;
                }
            }
            else {
                fromEntity = exe::CommandTarget_FromEntity(advance(&string, 32), exe::Unit_FormationLeader(self->field_24C), 0);
                value3 = game::exe::var::data::data_E08F60;
            }
            exe::WeaponDirector_IssueCommand(self, value3, fromEntity);
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::WeaponDirector_Step), "auto_weapons", "WeaponDirector_Step", GAME_MEMBER(WeaponDirector_Step)},
};
const bool installed = install(rows);
}  // namespace
}
