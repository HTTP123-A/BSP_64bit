// xplanes84ca50e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xplanes84ca50e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xplanes84ca50e {
namespace {
// 84CA50
Unit* SmallReconPlaneClass_CreateUnitInstance(VehicleClass* self, s32 arg1) {
    auto* new_ = exe::operator_new(3732);
    std::memset(new_, 0, 3732u);
    Unit* construct{};
    if (!new_) {
        construct = nullptr;
    }
    else {
        construct = exe::SmallReconPlaneUnitInstance_Construct(new_, arg1);
    }
    exe::Unit_SetVehicleClass(construct, self);
    construct->vehicleClass_354.address = addressOf(self);
    return construct;
}

// 84CAE0
// to polish: 4 places without a name
s32 SmallReconPlane_RegisterInWorldLists(SmallReconPlane* self) {
    exe::GameEntity_RegisterInParentEntityList(self);
    exe::UnitList_PushBack(advance(self->field_30.get(), 48), self);
    exe::UnitList_PushBack(advance(self->field_30.get(), 72), self);
    exe::UnitList_PushBack(advance(self->field_30.get(), 84), self);
    exe::UnitList_PushBack(advance(self->field_30.get(), 204), self);
    return exe::UnitList_PushBack(&self->field_30->field_114, self);
}

// 84CB30
Object_7* SmallReconPlane_UnlinkFromWorldLists(SmallReconPlane* self) {
    exe::PlaneUnit_DetachFromWorldLists(self);
    auto* child_30 = self->field_30.get();
    auto* child_118 = child_30->field_118.get();
    auto* unitList = &child_30->field_114;
    while (child_118) {
        if (child_118->smallReconPlane_8.get() == self) {
            auto* eraseNode = exe::UnitList_EraseNode(unitList, child_118);
            return eraseNode;
        }
        child_118 = child_118->field_4.get();
    }
    return child_118;
}

// 84D810
// to polish: block left with break
PlaneSquadronCommandBlock* PlaneSquadronCommandBlock_Construct(PlaneSquadronCommandBlock* self, PlaneSquadron* squadron) {
    const s32 value = !squadron ? 0 : s32(addressOf(advance(squadron, 784)));
    do {
        exe::CommandControllerBase_Construct(self, value);
        self->table = kTable_PlaneSquadronCommandBlock;
        self->field_1C = game::exe::var::rdata::rdata_D0BD7C;
        self->planeSquadron_224.address = addressOf(squadron);
        self->field_228 = 0;
        const bool result = callVirtual<bool>(squadron->field_35C.get(), 6, {19});
        const s32 value_364 = self->planeSquadron_224->field_364;
        if (value_364 >= 0 && value_364 == 0) {
            self->field_3D = 1;
        }
        else {
            if (!result) {
                self->field_3C = 0;
                self->field_3D = 1;
                break;
            }
            self->field_3D = 0;
        }
        self->field_3C = 1;
    } while (false);
    auto* allocate2 = as<SquadronAutoTarget>(allocate(64u));
    if (!allocate2) {
        self->squadronAutoTarget_38.address = 0;
        return self;
    }
    self->squadronAutoTarget_38.address = addressOf(exe::SquadronAutoTarget_Construct(allocate2, self, squadron));
    return self;
}

// 84D8F0
s32 PlaneSquadronCommandBlock_AllowsCategory48(s32 category) {
    if (category != 1 && category != 0) return 0;
    return 1;
}

// 84D930
s32 PlaneSquadronCommandBlock_AllowsCategory28(s32 category) {
    if (category != 0 && category != 3 && category != 2) return 0;
    return 1;
}

// 84D960
s32 PlaneSquadronCommandBlock_Slot50(PlaneSquadronCommandBlock* self) {
    if (self->field_3D != 0 && self->field_3C != 0) return 0;
    return 1;
}

// 84D980
// to polish: 4 places without a name
PlaneSquadron* function_84D980(PlaneSquadronCommandBlock* self, s32 arg1) {
    auto* planeSquadron_224 = self->planeSquadron_224.get();
    if (planeSquadron_224) {
        auto* carrier = planeSquadron_224->carrier.get();
        if (carrier) {
            if (callVirtual<bool>(carrier, 23, {23}) && carrier->field_C24 == 0) arg1 = 0;
            s32 value{};
            if (!callVirtual<bool>(carrier, 23, {19})) {
                if (arg1 == 1) {
                    callVirtual(self, 16 /* SendSubKind0Message */, {0});
                    return callVirtual<PlaneSquadron*>(self, 17 /* SendSubKind1Message */, {arg1});
                }
                callVirtual(self, 16 /* SendSubKind0Message */, {1});
                value = at<s32>(pointer<u8>(self->table), 68);
            }
            else {
                callVirtual(self, 16 /* SendSubKind0Message */, {1});
                value = at<s32>(pointer<u8>(self->table), 68);
                if (arg1 == 1) return callVirtual<PlaneSquadron*>(self, 17 /* SendSubKind1Message */, {0});
            }
            auto* result = call<PlaneSquadron*>(u32(value), self, {1});
            return result;
        }
    }
    return planeSquadron_224;
}

// 84DA60
// to polish: block left with break
bool function_84DA60(PlaneSquadronCommandBlock* self, CommandTarget* commandTarget, s32 arg2) {
    s32 value{};
    do {
        auto* resolveObject = exe::CommandTarget_ResolveObject(commandTarget);
        if (u8(arg2) == 0) {
            if (exe::CommandTarget_ResolveObject(&self->field_18C) != resolveObject) {
                value = 0;
                break;
            }
        }
        else if (exe::CommandTarget_ResolveObject(&self->field_58) != resolveObject) {
            value = 0;
            break;
        }
        value = 1;
    } while (false);
    if (exe::WeaponDirector_TargetStillValid(self, commandTarget, arg2)) {
        if (u8(value) == 0) return true;
        if (g_E188A8->field_1FE4 != 2) self->squadronAutoTarget_38->field_3E = 1;
    }
    return false;
}

// 84DAE0
bool PlaneSquadronCommandBlock_SlotOrderStillValid(PlaneSquadronCommandBlock* self, s32 arg1) {
    if (!exe::WeaponDirector_SlotHasActiveOrder(self, arg1)) return false;
    if (arg1 == 0 && self->entity_54.get() == pointer<Entity>(game::exe::var::ai::moveOrder)) {
        auto* commandTarget = &self->field_58;
        if (exe::CommandTarget_ResolveObject(commandTarget)) {
            auto* resolveObject = exe::CommandTarget_ResolveObject(commandTarget);
            const s32 result = callVirtual<s32>(self->planeSquadron_224.get(), 79);
            if (callVirtual<s32>(resolveObject, 79) == result) return false;
        }
    }
    return true;
}

// 84DB50
void PilotOrder_ApplyAndRaiseAttackMode(PlaneSquadronCommandBlock* self, s32 arg1) {
    exe::WeaponDirector_ResetCompletionState(self, arg1);
    if (self->entity_16C.get() == pointer<Entity>(game::exe::var::ship::moveCommand)) exe::PlaneSquadron_EndLandingAndRequestLeader(self->planeSquadron_224);
    exe::SquadronAutoTarget_ClearLatches(self->squadronAutoTarget_38, arg1);
    exe::PilotControl_SetAttackMode(self->planeSquadron_224, 1);
}

// 84DB90
// to polish: 3 places without a name
u8 PlaneSquadronCommandBlock_AcceptsQueuedCommand(PlaneSquadronCommandBlock* self, Entity* entity) {
    const bool hasFreeCommandSlot = exe::WeaponDirector_HasFreeCommandSlot(self, entity);
    if (!hasFreeCommandSlot) return hasFreeCommandSlot;
    const s32 filledSlotCount = exe::WeaponDirector_FilledSlotCount(self);
    if (filledSlotCount <= 0) return 1;
    const s32 value = filledSlotCount - 1;
    Entity* entity2 = pointer<Entity>(at<s32>(self, (value + 3) * 28));
    if (entity2 != pointer<Entity>(game::exe::var::ship::moveCommand) && entity2 != pointer<Entity>(game::exe::var::returnToBaseOrder) && entity2 != pointer<Entity>(game::exe::var::ai::returnToMap)) {
        if (entity2 != pointer<Entity>(game::exe::var::ai::moveOrder) || !exe::CommandTarget_ResolveObject(advance(self, value * 28 + 88))) {
            if (exe::Entity_VKindIs1Or2(entity2) == 0) return 1;
            return exe::Entity_VKindIs1Or2(entity);
        }
        if (exe::Entity_VKindIs1Or2(entity) != 0 || entity == pointer<Entity>(game::exe::var::ai::moveOrder) || entity == pointer<Entity>(game::exe::var::ai::followPath)) return 1;
    }
    return 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::SmallReconPlaneClass_CreateUnitInstance), "auto_planes", "SmallReconPlaneClass_CreateUnitInstance", GAME_MEMBER(SmallReconPlaneClass_CreateUnitInstance)},
    {EXE_ROW(fn::planes::SmallReconPlane_RegisterInWorldLists), "auto_planes", "SmallReconPlane_RegisterInWorldLists", GAME_MEMBER(SmallReconPlane_RegisterInWorldLists)},
    {EXE_ROW(fn::planes::SmallReconPlane_UnlinkFromWorldLists), "auto_planes", "SmallReconPlane_UnlinkFromWorldLists", GAME_MEMBER(SmallReconPlane_UnlinkFromWorldLists)},
    {EXE_ROW(fn::planes::BSP_PlaneSquadronCommandBlock_Construct), "auto_planes", "PlaneSquadronCommandBlock_Construct", GAME_MEMBER(PlaneSquadronCommandBlock_Construct)},
    {EXE_ROW(fn::planes::PlaneSquadronCommandBlock_AllowsCategory48), "auto_planes", "PlaneSquadronCommandBlock_AllowsCategory48", GAME_STDCALL(PlaneSquadronCommandBlock_AllowsCategory48)},
    {EXE_ROW(fn::planes::PlaneSquadronCommandBlock_AllowsCategory28), "auto_planes", "PlaneSquadronCommandBlock_AllowsCategory28", GAME_STDCALL(PlaneSquadronCommandBlock_AllowsCategory28)},
    {EXE_ROW(fn::planes::PlaneSquadronCommandBlock_Slot50), "auto_planes", "PlaneSquadronCommandBlock_Slot50", GAME_MEMBER(PlaneSquadronCommandBlock_Slot50)},
    {EXE_ROW(fn::planes::function_84D980), "auto_planes", "function_84D980", GAME_MEMBER(function_84D980)},
    {EXE_ROW(fn::planes::function_84DA60), "auto_planes", "function_84DA60", GAME_MEMBER(function_84DA60)},
    {EXE_ROW(fn::planes::PlaneSquadronCommandBlock_SlotOrderStillValid), "auto_planes", "PlaneSquadronCommandBlock_SlotOrderStillValid", GAME_MEMBER(PlaneSquadronCommandBlock_SlotOrderStillValid)},
    {EXE_ROW(fn::planes::PilotOrder_ApplyAndRaiseAttackMode), "auto_planes", "PilotOrder_ApplyAndRaiseAttackMode", GAME_MEMBER(PilotOrder_ApplyAndRaiseAttackMode)},
    {EXE_ROW(fn::planes::PlaneSquadronCommandBlock_AcceptsQueuedCommand), "auto_planes", "PlaneSquadronCommandBlock_AcceptsQueuedCommand", GAME_MEMBER(PlaneSquadronCommandBlock_AcceptsQueuedCommand)},
};
extern "C" const x32::Fn k3a_0084D810 = GAME_MEMBER(PlaneSquadronCommandBlock_Construct); extern "C" void k3_0084D810(x32::Cpu& c) { k3a_0084D810(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
