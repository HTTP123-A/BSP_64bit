// xmenu523130y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu523130y_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu523130y {
namespace {
// 523130
// to polish: 5 places without a name, block left with break
EntityPose* HudUnitPickScreen_FindCommandTarget(Ref<Object_1>* to) {
    auto* unit2 = g_E188D8.get();
    if (!callVirtual<bool>(unit2, 23, {5})) {
        if (!callVirtual<bool>(unit2, 23, {24})) {
            unit2 = nullptr;
        }
        else {
            unit2 = unit2->planes.get();
        }
    }
    auto* object_3 = g_E188A8.get();
    auto* child_19BC = object_3->field_19BC.get();
    if (!child_19BC) return nullptr;
    EntityPose* entityPose = nullptr;
    float x = 1e+10f;
    Unit* unit3{};
    Object_1* object{};
    for (;;) {
        auto* entityPose_8 = child_19BC->entityPose_8.get();
        const s32 value = at<s32>(pointer<u8>(at<s32>(object_3, object_3->field_18EC * 4 + 6348)), 40) * 52;
        auto* object2 = as<Object_6>(advance(entityPose_8, value + 488));
        s32 value_4{};
        if (entityPose_8->items_1F8[value] == 0) {
            value_4 = object2->field_4;
        }
        else {
            value_4 = object2->field_8;
        }
        if (value_4 >= 2 && exe::Unit_SensorsDetectUnit(unit2, entityPose_8, 5)) {
            do {
                unit3 = g_E188D8.get();
                if (g_E188A8->field_19C4 != 0) {
                    if (callVirtual<bool>(unit3, 23, {6}) && callVirtual<bool>(unit3, 91, {kText_attackmove, entityPose_8})) {
                        unit3 = g_E188D8.get();
                        object = pointer<Object_1>(game::exe::var::attackMoveOrder);
                        break;
                    }
                    unit3 = g_E188D8.get();
                }
                object = pointer<Object_1>(game::exe::var::orders);
            } while (false);
            s32* p = pointer<s32>(unit3->table + 364);
            const s32 result = callVirtual<s32>(object, 1);
            const s32 result2 = call<s32>(u32(*p), g_E188D8, {result, entityPose_8});
            if (u8(result2) != 0) {
                if (entityPose_8->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_8, result2);
                const float screenCentreDistanceSq = exe::HudUnitPickScreen_ScreenCentreDistanceSq(&entityPose_8->field_FC);
                if (x > screenCentreDistanceSq && exe::HudUnitPick_UnitInLineOfSight(entityPose_8)) {
                    (*to).address = addressOf(object);
                    entityPose = entityPose_8;
                    x = screenCentreDistanceSq;
                }
            }
        }
        child_19BC = child_19BC->field_4.get();
        if (!child_19BC) return entityPose;
        object_3 = g_E188A8.get();
    }
}

// 526720
// to polish: block left with break
void HudUnitPickScreen_CycleTarget(HudUnitPickScreen* self) {
    s32 local[2]{};
    Object_9 local2{};
    do {
        if (exe::Unit_DirectorFlagsAllow(2, g_E188D8)) {
            auto* unit2 = g_E188D8.get();
            auto* p = &self->field_C0;
            if (self->field_C0.get() == unit2 && exe::ControlledTarget(unit2) != 0) {
                exe::HudUnitPickScreen_RefreshCycleList(self);
            }
            else {
                exe::function_525170(p);
                (*p).address = g_E188D8.address;
                exe::HudUnitPickScreen_CollectCandidates(self);
            }
            auto* child_4 = self->field_C4.field_4.get();
            s32 value{};
            if (!child_4) {
                value = 0;
            }
            else {
                const s32 value2 = (self->field_C4.field_8 - s32(addressOf(child_4))) / 24;
                value = value2;
            }
            *local = 0;
            if (value <= 0) {
                if (*local != value) break;
            }
            else {
                bool leave = false;
                Unit* unit3{};
                Object_11* object{};
                Object_12* object2{};
                for (;;) {
                    auto* child_42 = self->field_C4.field_4.get();
                    u32 value4{};
                    if (!child_42) {
                        value4 = 0u;
                    }
                    else {
                        const u32 value5 = (self->field_C4.field_8 - s32(addressOf(child_42))) / 24;
                        value4 = value5;
                    }
                    const s32 value3 = u32(self->field_D4 + 1) % value4;
                    self->field_D4 = value3;
                    checked::checkIndex<24>(&self->field_C4, value3);
                    object = pointer<Object_11>(at<s32>(self->field_C4.field_4, value3 * 24 + 20));
                    if (object) {
                        do {
                            unit3 = g_E188D8.get();
                            if (g_E188A8->field_19C4 != 0) {
                                if (callVirtual<bool>(unit3, 23, {6}) && callVirtual<bool>(unit3, 91, {kText_attackmove, object})) {
                                    unit3 = g_E188D8.get();
                                    object2 = pointer<Object_12>(game::exe::var::attackMoveOrder);
                                    break;
                                }
                                unit3 = g_E188D8.get();
                            }
                            object2 = pointer<Object_12>(game::exe::var::orders);
                        } while (false);
                        s32* p2 = pointer<s32>(unit3->table + 364);
                        const s32 result = callVirtual<s32>(object2, 1);
                        if (call<bool>(u32(*p2), g_E188D8, {result, object})) break;
                    }
                    const s32 value6 = *local + 1;
                    *local = value6;
                    if (value6 >= value) {
                        leave = true;
                        break;
                    }
                }
                if (!leave) {
                    local2.field_8 = g_F87574;
                    local2.field_C = g_F87578;
                    local2.field_0 = 0;
                    local2.field_10 = g_F8757C;
                    local2.field_4.address = addressOf(object);
                    part<u8>(local2.field_0, 0) = 1;
                    local2.field_2 = object->field_174;
                    local2.field_14 = 0.0f;
                    const s32 result2 = callVirtual<s32>(g_E188D8.get(), 23, {24});
                    exe::Entity_IssueCommand(g_E188D8, object2, &local2, result2);
                    self->field_D8 = 1;
                    if (*local != value) break;
                }
                else if (*local != value) break;
            }
            auto* object3 = &self->field_C4;
            self->field_C0.address = 0;
            const s32 value_8 = object3->field_8;
            checked::checkIteratorRange(at<u32>(object3, 4), value_8);
            auto* child_44 = object3->field_4.get();
            checked::checkIteratorRange(addressOf(child_44), at<u32>(object3, 8));
            exe::function_524DC0(object3, local, object3, child_44, object3, value_8);
            self->field_D4 = -1;
        }
    } while (false);
    s32 result3{};
    do {
        auto* child_45 = self->field_C4.field_4.get();
        if (child_45) {
            const s32 value7 = (self->field_C4.field_8 - s32(addressOf(child_45))) / 24;
            if (value7 != 0) {
                const s32 value_D4 = self->field_D4;
                checked::checkIndex<24>(&self->field_C4, value_D4);
                const s32 unit = value_D4 >= 0 && value_D4 < value7 ? at<s32>(self->field_C4.field_4, value_D4 * 24 + 20) : 0;
                if (unit == 0) {                                            // memreview: the unit of the entry died
                    result3 = kText_N_A;
                    break;
                }
                result3 = callVirtual<s32>(pointer<void>(unit), 4);
                break;
            }
        }
        result3 = kText_N_A;
    } while (false);
    auto* child_47 = self->field_C4.field_4.get();
    if (child_47) {
        Object_10* object4 = pointer<Object_10>((self->field_C4.field_8 - s32(addressOf(child_47))) / 24);
        child_47 = object4;
    }
    exe::function_4254B0(child_47, kText_target_cycle_d_d_s, self->field_D4, child_47, result3);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BSP_HudUnitPickScreen_FindCommandTarget), "auto_menu", "HudUnitPickScreen_FindCommandTarget", GAME_STDCALL(HudUnitPickScreen_FindCommandTarget)},
    {EXE_ROW(fn::unitPick::cycleTarget), "auto_menu", "HudUnitPickScreen_CycleTarget", GAME_MEMBER(HudUnitPickScreen_CycleTarget)},
};
extern "C" const x32::Fn k3a_00523130 = GAME_STDCALL(HudUnitPickScreen_FindCommandTarget); extern "C" void k3_00523130(x32::Cpu& c) { k3a_00523130(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
