// xplanes74e440e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/planes/airframe.h"
#include "xplanes74e440e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xplanes74e440e {
namespace {
// 74E440
s32 PlaneUnit_VSlot78_StateAdmitsAi(PlaneUnit* self, u32) {
    const s32 value_900 = game::planes::statusAt(addressOf(self)).state;
    if (value_900 != 7 && value_900 != 6 && value_900 != 4 && value_900 != 5 && value_900 != 2 && value_900 != 3) return 1;
    return 0;
}

// 74E480
s32 MReconPlane_IsKindOf(MReconPlane* self, s32 arg1) {
    if (arg1 != 20 && arg1 != 15 && arg1 != 5 && arg1 != 4 && arg1 != 2 && arg1 != 1 && arg1 != 0 && arg1 != self->field_C4) return 0;
    return 1;
}

// 74E4E0
s32 MLargeReconPlane_IsKindOf(MLargeReconPlane* self, s32 arg1) {
    if (arg1 != 22 && arg1 != 20 && arg1 != 15 && arg1 != 5 && arg1 != 4 && arg1 != 2 && arg1 != 1 && arg1 != 0 && arg1 != self->field_C4) {
        return 0;
    }
    return 1;
}

// 74E540
Unit* LargeReconPlane_Create(VehicleClass* self, s32 arg1) {
    auto* new_ = exe::operator_new(3732);
    std::memset(new_, 0, 3732u);
    Unit* construct{};
    if (!new_) {
        construct = nullptr;
    }
    else {
        construct = exe::LargeReconPlaneUnitInstance_Construct(new_, arg1);
    }
    exe::Unit_SetVehicleClass(construct, self);
    construct->vehicleClass_354.address = addressOf(self);
    return construct;
}

// 74E5D0
// to polish: 2 places without a name
s32 PlaneUnit_RegisterInWorldLists(PlaneUnit* self) {
    exe::GameEntity_RegisterInParentEntityList(self);
    exe::UnitList_PushBack(advance(self->field_30.get(), 48), self);
    exe::UnitList_PushBack(advance(self->field_30.get(), 72), self);
    exe::UnitList_PushBack(&self->field_30->field_54, self);
    return exe::UnitList_PushBack(&self->field_30->field_CC, self);
}

// 74E610
void PlaneUnit_DetachFromWorldLists(PlaneUnit* self) {
    exe::UnitInstance_DetachFromEarlyWorldLists(self);
    auto* child_30 = self->field_30.get();
    auto* child_58 = child_30->field_58.get();
    auto* unitList = &child_30->field_54;
    if (child_58) {
        bool leave{};
        for (;;) {
            leave = false;
            if (child_58->planeUnit_8.get() == self) break;
            child_58 = child_58->field_4.get();
            if (!child_58) {
                leave = true;
                break;
            }
        }
        if (!leave) exe::UnitList_EraseNode(unitList, child_58);
    }
    auto* child_302 = self->field_30.get();
    auto* child_D0 = child_302->field_D0.get();
    auto* unitList2 = &child_302->field_CC;
    while (child_D0) {
        if (child_D0->planeUnit_8.get() == self) {
            exe::UnitList_EraseNode(unitList2, child_D0);
            return;
        }
        child_D0 = child_D0->field_4.get();
    }
}

// 74E670
// to polish: 4 places without a name
s32 ReconPlane_RegisterInWorldLists(ReconPlane* self) {
    exe::GameEntity_RegisterInParentEntityList(self);
    exe::UnitList_PushBack(advance(self->field_30.get(), 48), self);
    exe::UnitList_PushBack(advance(self->field_30.get(), 72), self);
    exe::UnitList_PushBack(advance(self->field_30.get(), 84), self);
    exe::UnitList_PushBack(advance(self->field_30.get(), 204), self);
    return exe::UnitList_PushBack(&self->field_30->field_108, self);
}

// 74E6C0
Object_9* ReconPlane_DetachFromWorldLists(ReconPlane* self) {
    exe::PlaneUnit_DetachFromWorldLists(self);
    auto* child_30 = self->field_30.get();
    auto* child_10C = child_30->field_10C.get();
    auto* unitList = &child_30->field_108;
    while (child_10C) {
        if (addressOf(child_10C->planeUnit_8.get()) == addressOf(self)) {
            auto* eraseNode = exe::UnitList_EraseNode(unitList, child_10C);
            return eraseNode;
        }
        child_10C = child_10C->field_4.get();
    }
    return child_10C;
}

// 74E700
// to polish: 4 places without a name
s32 LargeReconPlane_RegisterInWorldLists(LargeReconPlane* self) {
    exe::GameEntity_RegisterInParentEntityList(self);
    exe::UnitList_PushBack(advance(self->field_30.get(), 48), self);
    exe::UnitList_PushBack(advance(self->field_30.get(), 72), self);
    exe::UnitList_PushBack(advance(self->field_30.get(), 84), self);
    exe::UnitList_PushBack(advance(self->field_30.get(), 204), self);
    return exe::UnitList_PushBack(&self->field_30->field_120, self);
}

// 74E750
Object_9* LargeReconPlane_DetachFromWorldLists(LargeReconPlane* self) {
    exe::PlaneUnit_DetachFromWorldLists(self);
    auto* child_30 = self->field_30.get();
    auto* child_124 = child_30->field_124.get();
    auto* unitList = &child_30->field_120;
    while (child_124) {
        if (addressOf(child_124->planeUnit_8.get()) == addressOf(self)) {
            auto* eraseNode = exe::UnitList_EraseNode(unitList, child_124);
            return eraseNode;
        }
        child_124 = child_124->field_4.get();
    }
    return child_124;
}

// 758090
void AirOpsHolder_Step(AirOpsHolder* self, float x1) {
    const float result = callVirtualFloat(self->field_4->field_7C.get(), 20);
    self->field_88 = result;
    const float x = self->field_94 + x1;
    self->field_94 = x;
    if (!(x > 0.2f)) return;
    const float subtractWrappedAngle = exe::Math_SubtractWrappedAngle(result, self->field_90);
    const float x_94 = self->field_94;
    self->field_94 = 0.0f;
    self->field_8C = subtractWrappedAngle * 0.5f / x_94 + 0.5f * self->field_8C;
    self->field_90 = self->field_88;
}

// 7584B0
u8 AirOpsBlock_HasQueueRecords(AirOpsBlock* self) {
    auto* child_8 = self->field_8.get();
    if (child_8) {
        call(imported(kImport_EnterCriticalSection), 0, {child_8});
        ++child_8->field_18;
    }
    s32 value_A8 = self->field_A8;
    if (value_A8 != 0) {
        const s32 value = (self->field_AC - value_A8) / 20;
        value_A8 = value;
    }
    const bool yes = value_A8 != 0;
    if (child_8) {
        --child_8->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_8});
    }
    return yes;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::PlaneUnit_VSlot78_StateAdmitsAi), "auto_planes", "PlaneUnit_VSlot78_StateAdmitsAi", GAME_MEMBER(PlaneUnit_VSlot78_StateAdmitsAi)},
    {EXE_ROW(fn::planes::MReconPlane_IsKindOf), "auto_planes", "MReconPlane_IsKindOf", GAME_MEMBER(MReconPlane_IsKindOf)},
    {EXE_ROW(fn::planes::MLargeReconPlane_IsKindOf), "auto_planes", "MLargeReconPlane_IsKindOf", GAME_MEMBER(MLargeReconPlane_IsKindOf)},
    {EXE_ROW(fn::planes::LargeReconPlane_Create), "auto_planes", "LargeReconPlane_Create", GAME_MEMBER(LargeReconPlane_Create)},
    {EXE_ROW(fn::planes::PlaneUnit_RegisterInWorldLists), "auto_planes", "PlaneUnit_RegisterInWorldLists", GAME_MEMBER(PlaneUnit_RegisterInWorldLists)},
    {EXE_ROW(fn::plane::leaves), "auto_planes", "PlaneUnit_DetachFromWorldLists", GAME_MEMBER(PlaneUnit_DetachFromWorldLists)},
    {EXE_ROW(fn::planes::ReconPlane_RegisterInWorldLists), "auto_planes", "ReconPlane_RegisterInWorldLists", GAME_MEMBER(ReconPlane_RegisterInWorldLists)},
    {EXE_ROW(fn::planes::ReconPlane_DetachFromWorldLists), "auto_planes", "ReconPlane_DetachFromWorldLists", GAME_MEMBER(ReconPlane_DetachFromWorldLists)},
    {EXE_ROW(fn::planes::LargeReconPlane_RegisterInWorldLists), "auto_planes", "LargeReconPlane_RegisterInWorldLists", GAME_MEMBER(LargeReconPlane_RegisterInWorldLists)},
    {EXE_ROW(fn::planes::LargeReconPlane_DetachFromWorldLists), "auto_planes", "LargeReconPlane_DetachFromWorldLists", GAME_MEMBER(LargeReconPlane_DetachFromWorldLists)},
    {EXE_ROW(fn::runway::move), "auto_planes", "AirOpsHolder_Step", GAME_MEMBER(AirOpsHolder_Step)},
    {EXE_ROW(fn::airOpsBlock::hasQueueRecords), "auto_planes", "AirOpsBlock_HasQueueRecords", GAME_MEMBER(AirOpsBlock_HasQueueRecords)},
};
extern "C" const x32::Fn k3a_0074E610 = GAME_MEMBER(PlaneUnit_DetachFromWorldLists); extern "C" void k3_0074E610(x32::Cpu& c) { k3a_0074E610(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
