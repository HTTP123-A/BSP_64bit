// xscene7b32b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene7b32b0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout7b32b0e {
namespace {
// 7B32B0
s32 NetPath_GetClassName() {
    return kText_NetPath;
}

// 7B3370
s32 NetPath_RegisterInWorldLists(NetPath* self) {
    exe::GameEntity_RegisterInParentEntityList(self);
    exe::UnitList_PushBack(&self->field_30->field_30, self);
    return exe::UnitList_PushBack(&self->field_30->field_384, self);
}

// 7B33A0
Object_5* NetPath_UnregisterFromWorldLists(NetPath* self) {
    exe::game_entity_unlink_from_parent_list(self);
    auto* child_30 = self->field_30.get();
    auto* child_34 = child_30->field_34.get();
    auto* unitList = &child_30->field_30;
    if (child_34) {
        bool leave{};
        for (;;) {
            leave = false;
            if (child_34->netPath_8.get() == self) break;
            child_34 = child_34->field_4.get();
            if (!child_34) {
                leave = true;
                break;
            }
        }
        if (!leave) exe::UnitList_EraseNode(unitList, child_34);
    }
    auto* child_302 = self->field_30.get();
    auto* child_388 = child_302->field_388.get();
    auto* unitList2 = &child_302->field_384;
    while (child_388) {
        if (child_388->netPath_8.get() == self) {
            auto* eraseNode = exe::UnitList_EraseNode(unitList2, child_388);
            return eraseNode;
        }
        child_388 = child_388->field_4.get();
    }
    return child_388;
}

// 7B3940
void NetPath_ActivateLoadPoints(NetPath* self) {
    exe::UnitOwnerEntity_ActivateAndRegister(self);
    exe::ScenePath_LoadSourceHolder(&self->field_310, self->field_C0);
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::NetPath_GetClassName), "auto_shared_scene", "NetPath_GetClassName", GAME_STDCALL(NetPath_GetClassName)},
    {EXE_ROW(fn::network::NetPath_RegisterInWorldLists), "auto_shared_scene", "NetPath_RegisterInWorldLists", GAME_MEMBER(NetPath_RegisterInWorldLists)},
    {EXE_ROW(fn::network::NetPath_UnregisterFromWorldLists), "auto_shared_scene", "NetPath_UnregisterFromWorldLists", GAME_MEMBER(NetPath_UnregisterFromWorldLists)},
    {EXE_ROW(fn::network::NetPath_ActivateLoadPoints), "auto_shared_scene", "NetPath_ActivateLoadPoints", GAME_MEMBER(NetPath_ActivateLoadPoints)},
};
const bool installed = install(rows);
}  // namespace
}
