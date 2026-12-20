// xscript839640_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscript839640_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscript839640 {
namespace {
// 839640
// to polish: 7 places without a name
s32* STL_CopyBackwardSettingsKeyedStrings(Object_1* object, Object_1* object2, s32* to) {
    if (object != object2) {
        auto* string = as<String>(to + 1);
        auto* string2 = as<String>(advance(object2, 4));
        for (;;) {
            auto* object3 = advance(object2, -20);
            string2 = advance(string2, -20);
            to += -5;
            string = advance(string, -20);
            *to = at<s32>(object2, -20);
            string->assign(*string2);
            at<float>(string, 8) = at<float>(string2, 8);
            at<u8>(string, 12) = at<u8>(string2, 12);
            if (object3 == object) break;
            object2 = object3;
        }
    }
    return to;
}

// 839AB0
s32 STL_CopyBackwardSettingsRecords30(s32 arg1, s32 arg2, s32 arg3) {
    const s32 value = (arg2 - arg1) / 48;
    const s32 value2 = arg3 - value * 48;
    if (arg1 != arg2) {
        const s32 value3 = arg3 - arg2;
        do {
            arg2 -= 48;
            exe::SettingsRecord30_Assign(arg2 + value3, arg2);
        } while (arg2 != arg1);
    }
    return value2;
}

// 8429D0
bool function_8429D0() {
    return true;
}

// 8434C0
bool function_8434C0(u32) {
    return false;
}

// 844610
s32 Shipyard_CountAvailableOfClass(Shipyard* self, s32 arg1) {
    auto* object = &self->field_770;
    auto* child_4 = object->field_4.get();
    s32 value = 0;
    checked::checkIteratorRange(addressOf(child_4), object->field_8.address);
    for (;;) {
        auto* child_8 = object->field_8.get();
        checked::checkIteratorRange(object->field_4.address, addressOf(child_8));
        checked::checkIterator(addressOf(object) == addressOf(object));
        if (child_4 == child_8) break;
        checked::checkIterator(addressOf(child_4) < object->field_8.address);
        if (child_4->field_4->field_70 == arg1) value += child_4->field_8;
        checked::checkIterator(addressOf(child_4) < object->field_8.address);
        child_4 = advance(child_4, 32);
    }
    auto* child_42 = self->field_790.field_4.get();
    auto* object2 = &self->field_790;
    checked::checkIteratorRange(addressOf(child_42), object2->field_8.address);
    for (;;) {
        auto* child_82 = object2->field_8.get();
        checked::checkIteratorRange(object2->field_4.address, addressOf(child_82));
        checked::checkIterator(addressOf(object2) == addressOf(object2));
        if (child_42 == child_82) return value;
        checked::checkIterator(addressOf(child_42) < object2->field_8.address);
        auto* child_83 = child_42->field_8.get();
        if (child_83 && child_83->field_70 == arg1 && child_42->field_4 == 1) ++value;
        checked::checkIterator(addressOf(child_42) < object2->field_8.address);
        child_42 = advance(child_42, 76);
    }
}

// 846B40
s32 function_846B40() {
    return 17;
}

// 846B50
s32 function_846B50() {
    return 1;
}

// 846B60
bool function_846B60() {
    return true;
}

// 846B90
void function_846B90(u32) {

}

// 8473F0
// to polish: 8 places without a name
s32 STL_CopyShipyardSlots(Object_10* object, Object_10* object2, s32 arg3) {
    Object_11* object3 = pointer<Object_11>(arg3 + 72);
    for (; object != object2; ++object) {
        at<s32>(object3, -68) = object->field_4;
        at<s32>(object3, -64) = object->field_8;
        at<s32>(object3, -60) = object->field_C;
        exe::LegacySboString_AssignSubstring(advance(object3, -56), &object->field_10, 0, -1);
        at<s32>(object3, -28) = object->field_2C;
        at<s32>(object3, -24) = object->field_30;
        auto* observer_48 = object->observer_48.get();
        auto* observer_0 = object3->observer_0.get();
        if (observer_0 != observer_48) {
            if (observer_0) exe::Observer_UnregisterPair(observer_0, advance(object3, -20));
            object3->observer_0.address = addressOf(observer_48);
            if (observer_48) exe::Observer_RegisterPair(observer_48, advance(object3, -20));
        }
        arg3 += 76;
        object3 = advance(object3, 76);
    }
    return arg3;
}

// 847480
// to polish: 10 places without a name
s32 STL_CopyBackwardShipyardSlots(Object_13* object, Object_13* object2, s32 arg3) {
    if (object != object2) {
        Object_14* object3 = pointer<Object_14>(arg3 + 72);
        for (;;) {
            auto* object4 = advance(object2, -76);
            object3 += -19;
            at<s32>(object3, -68) = at<s32>(object2, -72);
            at<s32>(object3, -64) = object4->field_8;
            arg3 -= 76;
            at<s32>(object3, -60) = object4->field_C;
            exe::LegacySboString_AssignSubstring(advance(object3, -56), &object4->field_10, 0, -1);
            at<s32>(object3, -28) = object4->field_2C;
            at<s32>(object3, -24) = object4->field_30;
            auto* observer_48 = object4->observer_48.get();
            auto* observer_0 = object3->observer_0.get();
            if (observer_0 != observer_48) {
                if (observer_0) exe::Observer_UnregisterPair(observer_0, advance(object3, -20));
                object3->observer_0.address = addressOf(observer_48);
                if (observer_48) exe::Observer_RegisterPair(observer_48, advance(object3, -20));
            }
            if (object4 == object) break;
            object2 = object4;
        }
    }
    return arg3;
}

// 847610
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_847610(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::ships::BSP_Shipyard_Destruct, game::exe::fn::shared::fn_847610 + 0x8);  // Shipyard_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at847628;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::crt::free, game::exe::fn::shared::fn_847610 + 0x15);  // _free_00bf6989
at847628:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 847BD0
s32 STL_UncheckedCopyBackwardShipyardSlots(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_CopyBackwardShipyardSlots(arg1, arg2, arg3);
    const s32 value = (arg2 - arg1) / 76;
    return arg3 - value * 76;
}

// 847E20
s32 STL_UncheckedCopyShipyardSlots(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_CopyShipyardSlots(arg1, arg2, arg3);
    const s32 value = (arg2 - arg1) / 76;
    return value * 76 + arg3;
}

// 849070
// to polish: 2 places without a name
Object_16* STL_CopyBackwardShipyardStock(Object_15* object, Object_15* object2, Object_16* object3) {
    if (object != object2) {
        for (;;) {
            auto* object4 = advance(object2, -32);
            --object3;
            object3->field_4 = at<s32>(object2, -28);
            object3->field_8 = object4->field_8;
            exe::STL_Vector_Assign(&object3->field_C, &object4->field_C);
            object3->field_1C = object4->field_1C;
            if (object4 == object) break;
            object2 = object4;
        }
    }
    return object3;
}

// 84C4E0
bool STGun_FireIfReady(SingleTurningGun* self) {
    if (!exe::Gun_FireIfReady(self)) return false;
    self->field_4D4 = 0;
    return true;
}

// 84C990
s32 small_recon_plane_class_recon_category() {
    return 11;
}

// 84C9B0
PlaneUnitInstance* function_84C9B0(SmallReconPlaneUnitInstance* self, u32 arg1) {
    auto* planeUnitInstance = as<PlaneUnitInstance>(advance(self, -36));
    exe::PlaneUnitInstance_Destruct(planeUnitInstance);
    if (arg1 & 1) exe::free(planeUnitInstance);
    return planeUnitInstance;
}

// 84C9C0
PlaneUnitInstance* function_84C9C0(SmallReconPlaneUnitInstance* self, u32 arg1) {
    auto* planeUnitInstance = as<PlaneUnitInstance>(advance(self, -1836));
    exe::PlaneUnitInstance_Destruct(planeUnitInstance);
    if (arg1 & 1) exe::free(planeUnitInstance);
    return planeUnitInstance;
}

// 84C9D0
PlaneUnitInstance* function_84C9D0(SmallReconPlaneUnitInstance* self, u32 arg1) {
    auto* planeUnitInstance = as<PlaneUnitInstance>(advance(self, -784));
    exe::PlaneUnitInstance_Destruct(planeUnitInstance);
    if (arg1 & 1) exe::free(planeUnitInstance);
    return planeUnitInstance;
}

// 84C9E0
PlaneUnitInstance* function_84C9E0(SmallReconPlaneUnitInstance* self, u32 arg1) {
    auto* planeUnitInstance = as<PlaneUnitInstance>(advance(self, -16));
    exe::PlaneUnitInstance_Destruct(planeUnitInstance);
    if (arg1 & 1) exe::free(planeUnitInstance);
    return planeUnitInstance;
}

// 84D910
s32 PlaneSquadronCommandBlock_AllowsCategory24(s32 category) {
    if (category != 1 && category != 2) return 0;
    return 1;
}

// 84E010
// to polish: block left with break, long
EntityPose* PlaneSquadronCommandBlock_Step(PlaneSquadronCommandBlock* self) {
    EntityPose* entityPose_224{};
    u32 value{};
    do {
        if (!self->entity_0[21]) {
            entityPose_224 = self->entityPose_224.get();
            if (entityPose_224->entityPose_3D0) {
                entityPose_224 = exe::WeaponDirector_FilledSlotCount(self);
                if (!entityPose_224) {
                    value = 256u;
                    break;
                }
            }
        }
        value = 0u;
    } while (false);
    do {
        if (self->entity_0[21].get() == pointer<Entity>(game::exe::var::ai::moveOrder)) {
            entityPose_224 = exe::CommandTarget_ResolveObject(as<CommandTarget>(self->items_58));
            value = (value & 0xFF00FFFFu) | 0x10000u;
            if (entityPose_224 == self->entityPose_224.get()) break;
        }
        value &= 0xFF00FFFFu;
    } while (false);
    auto* entityPose_3D0 = self->entityPose_224->entityPose_3D0.get();
    s32 value2{};
    if (entityPose_3D0 && entityPose_3D0->field_184 != 0) {
        value2 = (addressOf(entityPose_224) & 0xFFFFFF00u) | 1;
    }
    else {
        value2 = addressOf(entityPose_224) & 0xFFFFFF00u;
    }
    Object_22 local{};
    struct { Math part; u8 rest[20]; } math_{};
    Math& math = math_.part;
    u32 z{};
    do {
        s32 value3{};
        if (u8(value >> 16) == 0) {
            if (u8(value2) == 0) break;
        }
        else if (u8(value2) == 0) {
            value3 = 2;
            exe::WeaponDirector_RaiseCommandStage(self, value3);
            break;
        }
        if (self->entity_0[21].get() == pointer<Entity>(game::exe::var::ai::moveOrder) && s32(self->items_58[1]) != 0 && !self->entity_0[18]) {
            if (entityPose_3D0->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_3D0, value2);
            const float x_FC = entityPose_3D0->field_FC;
            local.field_0 = entityPose_3D0->field_104;
            auto* orDefault = exe::OptionalVector3_GetOrDefault(as<CommandTarget>(self->items_58), &math);
            const float x = orDefault->x;
            math.field_0 = orDefault->z;
            z = bitsOf(x_FC - x);
            math.field_0 = local.field_0 - math.field_0;
            const float x2 = floatOf(z);
            const float x_0 = math.field_0;
            math.field_0 = x2 * x2 + x_0 * x_0;
            if (2.25e+04f > math.field_0) {
                value3 = 1;
                exe::WeaponDirector_RaiseCommandStage(self, value3);
            }
        }
    } while (false);
    if (self->entity_0[21].get() == pointer<Entity>(game::exe::var::ai::patrol)) exe::WeaponDirector_RaiseCommandStage(self, 1);
    auto* filledSlotCount = exe::WeaponDirector_FilledSlotCount(self);
    if (s32(addressOf(filledSlotCount)) > 1 && s32(self->entity_0[18].address) < 1) {
        const s32 result = callVirtual<s32>(self->entity_0[21].get(), 3 /* SetName */);
        if (result != 1 && result != 2) {
            auto* object = as<Object_27>(advance(filledSlotCount, -1));
            const s32 value4 = s32(addressOf(&object->field_3)) * 7;
            auto* entity_0 = self->entity_0[value4].get();
            if (entity_0) {
                const s32 result2 = callVirtual<s32>(entity_0, 3 /* SetName */);
                if (result2 == 1 || result2 == 2 || entity_0 == pointer<Entity>(game::exe::var::ai::moveOrder)) {
                    auto* commandTarget = as<CommandTarget>(advance(self, s32(addressOf(object)) * 28 + 88));
                    auto* resolveObject = exe::CommandTarget_ResolveObject(commandTarget);
                    if (resolveObject) {
                        auto* worldPositionRefreshed2 = exe::EntityPose_GetWorldPositionRefreshed(resolveObject);
                        auto* entityPose_2242 = self->entityPose_224.get();
                        local.field_0 = worldPositionRefreshed2->x;
                        const float z2 = worldPositionRefreshed2->z;
                        auto* worldPositionRefreshed = exe::EntityPose_GetWorldPositionRefreshed(entityPose_2242->entityPose_3D0);
                        math.field_0 = worldPositionRefreshed->x;
                        z = bitsOf(worldPositionRefreshed->z);
                        math.field_0 -= local.field_0;
                        local.field_0 = floatOf(z) - z2;
                        const float x_02 = math.field_0;
                        const float x_03 = local.field_0;
                        local.field_0 = x_02 * x_02 + x_03 * x_03;
                        float x_594{};
                        if (!exe::Entity_VKindIs1Or2(entity_0)) {
                            auto* singleton2 = exe::GameTuning_GetSingleton(0);
                            x_594 = singleton2->field_594 * 0.7f;
                        }
                        else {
                            auto* singleton = exe::GameTuning_GetSingleton(0);
                            x_594 = singleton->field_594;
                        }
                        math.field_0 = x_594;
                        const float x_04 = math.field_0;
                        if (x_04 * x_04 > local.field_0) exe::WeaponDirector_RaiseCommandStage(self, 2);
                    }
                }
            }
        }
    }
    if (s32(self->entity_0[18].address) < 2 && self->entity_0[21].get() == pointer<Entity>(game::exe::var::ai::followPath) && self->field_1A4) {
        math.field_0 = self->entityPose_224->field_35C->field_26C * 1.2f;
        float maxFloatByRef = exe::Math_MaxFloatByRef(&math, &exe::GameTuning_GetSingleton(0)->field_370);
        s32 value_1AC = self->entityPose_224->entityPose_3D0->field_1AC;
        if (value_1AC != 8) {
            value_1AC = exe::PartySlot_IsAiHeld(value_1AC);
            if (u8(value_1AC) == 0) maxFloatByRef *= 1.5f;
        }
        auto* entityPose_2243 = self->entityPose_224.get();
        if (entityPose_2243->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_2243, value_1AC);
        do {
            auto* child_1A4 = self->field_1A4.get();
            const float x_104 = entityPose_2243->field_104;
            local.field_0 = entityPose_2243->field_FC;
            local.field_4 = x_104;
            if (child_1A4) {
                const bool result3 = callVirtual<bool>(child_1A4, 3);
                z = (z & 0xFFFFFF00u) | 1;
                if (result3) break;
            }
            z &= 0xFFFFFF00u;
        } while (false);
        const float result4 = callVirtualFloat(self->entityPose_224->entityPose_3D0.get(), 20);
        if (exe::EntityCommand_PathCursorFollowStep(exe::WeaponDirector_CommandPathCursor(self, 0), &local, maxFloatByRef, z, result4, s32(floatBits(0.4f)), 0)) {
            exe::WeaponDirector_RaiseCommandStage(self, 2);
            exe::NativeString_Assign(&math, kText_finished);
            auto* entityPose_2244 = self->entityPose_224.get();
            math.field_14 = g_F87574;
            math.field_18 = g_F87578;
            math.field_1C = g_F8757C;
            part<u16>(math.field_C.entity_0, 0) = 0;
            math.field_10 = 0;
            part<u8>(math.field_C.entity_0, 0) = 0;
            part<u16>(math.field_C.entity_0, 2) = 0;
            math.field_20 = 0.0f;
            exe::MissionEvents_ReportCommand(g_F8A0C4, entityPose_2244, &math.field_C, &g_E08F80, &math);
            as<String>(&math)->destroy();
        }
    }
    do {
        if (self->entity_0[18].get() == pointer<Entity>(0x1)) {
            if (s32(addressOf(exe::WeaponDirector_FilledSlotCount(self))) <= 1) {
                auto* entityPose_3D02 = self->entityPose_224->entityPose_3D0.get();
                if (!entityPose_3D02 || entityPose_3D02->field_184 == 0 || u8(value >> 16) != 0) break;
            }
            exe::WeaponDirector_RaiseCommandStage(self, 2);
        }
    } while (false);
    if (self->entity_0[20].get() == pointer<Entity>(0x1)) exe::WeaponDirector_RaiseOverrideStage(self, 2);
    do {
        if (self->entity_0[18].get() == pointer<Entity>(0x2) && s32(addressOf(exe::WeaponDirector_FilledSlotCount(self))) <= 1) {
            if (at<u8>(self->entity_0[14], 60) == 0) {
                auto* entity_02 = self->entity_0[21].get();
                if (entity_02 != pointer<Entity>(game::exe::var::ai::returnToMap) && entity_02 != pointer<Entity>(game::exe::var::returnToBaseOrder) && entity_02 != pointer<Entity>(game::exe::var::ship::moveCommand)) {
                    value = (value & 0xFFFF00FFu) | 0x100u;
                    break;
                }
            }
            value = (value & 0xFFFFFFu) | 0x1000000u;
        }
    } while (false);
    if (self->entity_0[20].get() == pointer<Entity>(0x2) && at<u8>(self->entity_0[14], 60) != 0) {
        value = (value & 0xFFFFFFu) | 0x1000000u;
    }
    EntityPose* filledSlotCount2{};
    EntityPose* issueCommand{};
    do {
        auto* entityPose_2245 = self->entityPose_224.get();
        if (entityPose_2245->field_369 == 0) {
            if (u8(value >> 8) != 0) break;
            auto* entity_03 = self->entity_0[21].get();
            if (!entity_03) break;
            entityPose_2245 = callVirtual<EntityPose*>(entity_03, 3 /* SetName */);
            if (entityPose_2245 != pointer<EntityPose>(0x1) && entityPose_2245 != pointer<EntityPose>(0x2)) break;
        }
        if (value >> 24 == 0u) {
            if (u8(value >> 8) == 0) return entityPose_2245;
            filledSlotCount2 = exe::WeaponDirector_FilledSlotCount(self);
            if (s32(addressOf(filledSlotCount2)) > (self->entity_0[18].get() == pointer<Entity>(0x2))) return filledSlotCount2;
            issueCommand = exe::WeaponDirector_IssueCommand(self, &g_E08F68, exe::CommandTarget_FromEntity(as<CommandTarget>(math.items_28), self->entityPose_224, 0));
            return issueCommand;
        }
    } while (false);
    auto* entityPose_2246 = self->entityPose_224.get();
    if ((entityPose_2246->field_369 != 0 && g_E17BF2 != 0) || entityPose_2246->field_368 != 0) {
        filledSlotCount2 = exe::WeaponDirector_FilledSlotCount(self);
        if (s32(addressOf(filledSlotCount2)) > (self->entity_0[18].get() == pointer<Entity>(0x2))) return filledSlotCount2;
        issueCommand = exe::WeaponDirector_IssueCommand(self, &g_E08F68, exe::CommandTarget_FromEntity(as<CommandTarget>(math.items_28), self->entityPose_224, 0));
        return issueCommand;
    }
    exe::Plane_ResolveReturnToBase(entityPose_2246, &math.field_C);
    if (math.field_C.entity_0) {
        exe::WeaponDirector_SendClearCommands(self);
        auto* issueCommand2 = exe::WeaponDirector_IssueCommand(self, math.field_C.entity_0, &math.field_10);
        self->field_228 = 1;
        return issueCommand2;
    }
    filledSlotCount2 = exe::WeaponDirector_FilledSlotCount(self);
    if (s32(addressOf(filledSlotCount2)) > (self->entity_0[18].get() == pointer<Entity>(0x2))) return filledSlotCount2;
    issueCommand = exe::WeaponDirector_IssueCommand(self, &g_E08F68, exe::CommandTarget_FromEntity(as<CommandTarget>(math.items_28), self->entityPose_224, 0));
    return issueCommand;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::STL_CopyBackwardSettingsKeyedStrings_00839640), "lanec_script", "STL_CopyBackwardSettingsKeyedStrings", GAME_CDECL(STL_CopyBackwardSettingsKeyedStrings)},
    {EXE_ROW(fn::script::STL_CopyBackwardSettingsRecords30), "lanec_script", "STL_CopyBackwardSettingsRecords30", GAME_CDECL(STL_CopyBackwardSettingsRecords30)},
    {EXE_ROW(fn::script::function_8429D0), "lanec_script", "function_8429D0", GAME_STDCALL(function_8429D0)},
    {EXE_ROW(fn::script::function_8434C0), "lanec_script", "function_8434C0", GAME_STDCALL(function_8434C0)},
    {EXE_ROW(fn::ships::BSP_Shipyard_CountAvailableOfClass), "lanec_script", "Shipyard_CountAvailableOfClass", GAME_MEMBER(Shipyard_CountAvailableOfClass)},
    {EXE_ROW(fn::script::function_846B40), "lanec_script", "function_846B40", GAME_STDCALL(function_846B40)},
    {EXE_ROW(fn::script::function_846B50), "lanec_script", "function_846B50", GAME_STDCALL(function_846B50)},
    {EXE_ROW(fn::script::function_846B60), "lanec_script", "function_846B60", GAME_STDCALL(function_846B60)},
    {EXE_ROW(fn::script::function_846B90), "lanec_script", "function_846B90", GAME_STDCALL(function_846B90)},
    {EXE_ROW(fn::ships::STL_CopyShipyardSlots_008473F0), "lanec_script", "STL_CopyShipyardSlots", GAME_CDECL(STL_CopyShipyardSlots)},
    {EXE_ROW(fn::ships::STL_CopyBackwardShipyardSlots_00847480), "lanec_script", "STL_CopyBackwardShipyardSlots", GAME_CDECL(STL_CopyBackwardShipyardSlots)},
    {s32(game::exe::fn::shared::fn_847610), "lanec_script", "sub_847610", enter_847610},
    {EXE_ROW(fn::script::STL_UncheckedCopyBackwardShipyardSlots), "lanec_script", "STL_UncheckedCopyBackwardShipyardSlots", GAME_CDECL(STL_UncheckedCopyBackwardShipyardSlots)},
    {EXE_ROW(fn::ships::STL_UncheckedCopyShipyardSlots_00847E20), "lanec_script", "STL_UncheckedCopyShipyardSlots", GAME_CDECL(STL_UncheckedCopyShipyardSlots)},
    {EXE_ROW(fn::ships::STL_CopyBackwardShipyardStock_00849070), "lanec_script", "STL_CopyBackwardShipyardStock", GAME_CDECL(STL_CopyBackwardShipyardStock)},
    {EXE_ROW(fn::script::STGun_FireIfReady), "lanec_script", "STGun_FireIfReady", GAME_MEMBER(STGun_FireIfReady)},
    {EXE_ROW(fn::script::small_recon_plane_class_recon_category), "lanec_script", "small_recon_plane_class_recon_category", GAME_STDCALL(small_recon_plane_class_recon_category)},
    {EXE_ROW(fn::script::function_84C9B0), "lanec_script", "function_84C9B0", GAME_MEMBER(function_84C9B0)},
    {EXE_ROW(fn::script::function_84C9C0), "lanec_script", "function_84C9C0", GAME_MEMBER(function_84C9C0)},
    {EXE_ROW(fn::script::function_84C9D0), "lanec_script", "function_84C9D0", GAME_MEMBER(function_84C9D0)},
    {EXE_ROW(fn::script::function_84C9E0), "lanec_script", "function_84C9E0", GAME_MEMBER(function_84C9E0)},
    {EXE_ROW(fn::script::PlaneSquadronCommandBlock_AllowsCategory24), "lanec_script", "PlaneSquadronCommandBlock_AllowsCategory24", GAME_STDCALL(PlaneSquadronCommandBlock_AllowsCategory24)},
    {EXE_ROW(fn::script::PlaneSquadronCommandBlock_Step), "lanec_script", "PlaneSquadronCommandBlock_Step", GAME_MEMBER(PlaneSquadronCommandBlock_Step)},
};
extern "C" const x32::Fn k3a_00847480 = GAME_CDECL(STL_CopyBackwardShipyardSlots); extern "C" void k3_00847480(x32::Cpu& c) { k3a_00847480(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00839640 = GAME_CDECL(STL_CopyBackwardSettingsKeyedStrings); extern "C" void k3_00839640(x32::Cpu& c) { k3a_00839640(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008473F0 = GAME_CDECL(STL_CopyShipyardSlots); extern "C" void k3_008473F0(x32::Cpu& c) { k3a_008473F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00847E20 = GAME_CDECL(STL_UncheckedCopyShipyardSlots); extern "C" void k3_00847E20(x32::Cpu& c) { k3a_00847E20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00849070 = GAME_CDECL(STL_CopyBackwardShipyardStock); extern "C" void k3_00849070(x32::Cpu& c) { k3a_00849070(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
