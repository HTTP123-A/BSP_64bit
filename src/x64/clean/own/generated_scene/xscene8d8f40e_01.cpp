// xscene8d8f40e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene8d8f40e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscene8d8f40e {
namespace {
// 8DF9B0
void ObjectiveSet_AddUnitExpandingGroups(ObjectiveSet* self, s32 arg1, Shipyard* shipyard) {
    auto* object_18 = g_E188A8.get();
    struct { Object_16 part; u8 rest[32]; } local_{};
    Object_16& local = local_.part;
    if (object_18->field_1FE4 == 1) {
        const s32 value_50 = object_18->items_18CC[self->side]->field_50;
        if (value_50 != 0) {
            const s32 constructObjAddEntity = exe::SessionMessage57_ConstructObjAddEntity(&local.field_10, arg1, shipyard);
            auto* object_182 = g_E188A8.get();
            const s32 value_502 = object_182->items_18CC[self->side]->field_50;
            exe::Session_SendMessageToNonlocalPeer(&object_182->field_1EF0, value_502, constructObjAddEntity);
            exe::SessionMessage57_Destroy(&local.field_10);
        }
    }
    if (callVirtual<bool>(shipyard, 23, {5})) {
        exe::ObjectiveSet_AddUnitToNamedObjective(self, arg1, shipyard);
        return;
    }
    if (callVirtual<bool>(shipyard, 23, {24})) {
        if (shipyard->field_3CC <= 0) return;
        auto* object = &shipyard->field_3D0;
        s32 value = 0;
        for (;;) {
            auto* shipyard2 = u32(value) > 4u ? nullptr : object->shipyard_0.get();
            exe::ObjectiveSet_AddUnitToNamedObjective(self, arg1, shipyard2);
            ++value;
            object = advance(object, 4);
            if (value >= shipyard->field_3CC) return;
        }
    }
    if (callVirtual<bool>(shipyard, 23, {26})) {
        auto* child_4 = shipyard->field_394.field_4.get();
        auto* object2 = &shipyard->field_394;
        ::game::checked::checkIteratorRange(addressOf(child_4), object2->field_8.address);
        for (;;) {
            auto* child_8 = object2->field_8.get();
            ::game::checked::checkIteratorRange(object2->field_4.address, addressOf(child_8));
            ::game::checked::checkIterator(addressOf(object2) == addressOf(object2));
            if (child_4 == child_8) return;
            ::game::checked::checkIterator(addressOf(child_4) < object2->field_8.address);
            exe::ObjectiveSet_AddUnitToNamedObjective(self, arg1, child_4->shipyard_0);
            ::game::checked::checkIterator(addressOf(child_4) < object2->field_8.address);
            child_4 = advance(child_4, 4);
        }
    }
    Ref<Shipyard>* child_42{};
    if (!callVirtual<bool>(shipyard, 23, {69})) {
        if (!callVirtual<bool>(shipyard, 23, {70})) return;
        local.field_4.address = 0;
        local.field_8 = 0;
        local.field_C = 0;
        exe::Shipyard_CollectLiveHangarObjects(shipyard, &local);
        u32 value2 = 0u;
        for (;;) {
            child_42 = local.field_4.get();
            if (!child_42) return;
            if (value2 >= u32(local.field_8 - s32(addressOf(child_42)) >> 2)) break;
            exe::ObjectiveSet_AddUnitToNamedObjective(self, arg1, child_42[s32(value2)]);
            ++value2;
        }
    }
    else {
        local.field_4.address = 0;
        local.field_8 = 0;
        local.field_C = 0;
        exe::MarkerGroupVector_Clear(shipyard, &local);
        u32 value3 = 0u;
        for (;;) {
            child_42 = local.field_4.get();
            if (!child_42) return;
            if (value3 >= u32(local.field_8 - s32(addressOf(child_42)) >> 2)) break;
            exe::ObjectiveSet_AddUnitToNamedObjective(self, arg1, child_42[s32(value3)]);
            ++value3;
        }
    }
    exe::free_BF65AC(child_42);
}


x32::Rep rows[] = {
    {EXE_ROW(fn::mission::addUnitOrGroup), "auto_scene", "ObjectiveSet_AddUnitExpandingGroups", GAME_MEMBER(ObjectiveSet_AddUnitExpandingGroups)},
};
extern "C" const x32::Fn k3a_008DF9B0 = GAME_MEMBER(ObjectiveSet_AddUnitExpandingGroups); extern "C" void k3_008DF9B0(x32::Cpu& c) { k3a_008DF9B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
