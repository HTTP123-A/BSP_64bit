// xai9f3ba0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/ai/driver_state.h"
#include "own/ships/role_state.h"   // the unit group of a unit lives in the owner of the role owner layer
#include "xai9f3ba0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xai9f3ba0e {
namespace {
// 9F3BA0
ShipAiGunBot* ShipAiGunBot_Construct(ShipAiGunBot* self, ShipAi* shipAi) {
    exe::GunBot_ConstructBase(self, 0);
    self->field_0 = kTable_ShipAiGunBot;
    self->field_1C = kTable_ShipAiGunBot_;
    auto* shipAi2 = as<ShipAi>(self->items_58);
    exe::ShipAi_BrainConstruct(shipAi2, shipAi);
    self->field_0 = game::exe::var::rdata::rdata_D21AE8;
    self->field_1C = kTable_ShipAiGunBot__;
    shipAi2->turnBudget08 = kTable_ShipAiGunBot___;
    self->field_BB4.profileWord00 = kTable_ShipAiGunBot____;
    auto* object = &self->field_BC8;
    self->field_2260 = kText_x;
    self->field_2264.address = addressOf(object);
    callVirtual(object, 1);
    self->field_11 = 1;
    const s32 value = !shipAi ? 0 : s32(addressOf(advance(shipAi, 784)));
    exe::GunBot_Attach(self, value);
    part<float>(self->items_58, 2752) = 0.0f;
    part<float>(self->items_58, 2748) = 0.0f;
    return self;
}

// 9F3C80
s32 function_9F3C80(Object_6* self) {
    return self->field_1C4;
}

// 9F3CC0
s32 ShipAiGunBot_SubStateName(ShipAiGunBot* self) {
    auto* child_2264 = self->field_2264.get();
    if (!child_2264) return s32(game::exe::var::strings::empty);
    return exe::BotStateRegistry_NameOrUndefined(&self->field_BB4, child_2264);
}

// 9F3CE0
// to be polished: plain form, because: jump at the end, arguments unknown
void enter_9F3CE0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = memory<u32>(ecx + 0x2264);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x2C);
    { leaveTo(c, entry, eax); return; }
}

// 9F3D00
// to polish: block left with break
void Bot_SubControllerForCommand(Bot* self, s32 arg1) {
    Object_8* object{};
    do {
        if (arg1 == game::exe::var::ai::moveOrder) {
            object = &self->field_C5C;
        }
        else if (arg1 == game::exe::var::ship::moveCommand) {
            object = &self->field_C38;
        }
        else if (arg1 == game::exe::var::ai::patrol) {
            object = &self->field_BD8;
        }
        else if (arg1 == game::exe::var::ai::followPath) {
            object = &self->field_C64;
        }
        else if (arg1 == game::exe::var::data::data_E08F60) {
            object = &self->field_BE4;
        }
        else if (arg1 != game::exe::var::data::orderRecords && arg1 != game::exe::var::attackMoveOrder) {
            if (arg1 != game::exe::var::script::setTurnsValue2) {
                object = &self->field_BD8;
                break;
            }
            object = &self->field_BC8;
        }
        else {
            auto* unit_B0C = self->unit_B0C.get();
            if (!unit_B0C) {
                object = &self->field_C70;
            }
            else if (!exe::Unit_ClassHasAttackSlot(unit_B0C)) {
                object = &self->field_217C;
            }
            else {
                object = &self->field_2254;
            }
        }
        if (!object) object = &self->field_BD8;
    } while (false);
    auto* child_2264 = self->field_2264.get();
    if (object != child_2264) {
        if (child_2264) callVirtual(child_2264, 2);
        self->field_2264.address = addressOf(object);
        callVirtual(object, 1);
    }
}

// 9F3E30
void ShipAi_OnPassSideMessage(ShipAi* self, Object_10* object, s32 arg2) {
    if (object) {
        auto* neighbourNode = exe::ShipAi_FindNeighbourNode(advance(self, 96), object);
        if (neighbourNode) {
            const s32 value_740 = object->field_740;
            if (value_740 != 0) {
                exe::ShipAi_PredictTrackCrossing(neighbourNode, arg2, exe::ShipAi_FindNeighbourNode(value_740 + 96, self->field_B00));
            }
        }
    }
}

// 9F3E80
void ShipAiGunBot_DestructBody(ShipAiGunBot* self) {
    auto* child_2264 = self->field_2264.get();
    self->field_2260 = kText_x;
    if (child_2264) callVirtual(child_2264, 2);
    auto* shipAi = !self ? nullptr : as<ShipAi>(self->items_58);
    exe::ShipAiBrain_Destruct(shipAi);
    exe::TickSubnodeOwner_DestructBase(self);
}

// 9F3F20
ShipAiGunBot* ShipAi_AllocateBrain(ShipAi* self) {
    auto* allocate2 = as<ShipAiGunBot>(allocate(8808u));
    if (!allocate2) return nullptr;
    return exe::ShipAiGunBot_Construct(allocate2, self);
}

// 9F4D10
void ShipAi_PublishOrderSlot(ShipAi* self, float x1) {
    auto* child_3FC = self->field_3FC.get();
    self->field_33C = -1.0f;
    UnitHeadingCommand* unitHeadingCommand = pointer<UnitHeadingCommand>(s32(addressOf(child_3FC)) - child_3FC->field_B40 * 84 + 2796);
    exe::UnitHeadingCommand_SetLimitedTarget(unitHeadingCommand, self->field_324);
    unitHeadingCommand->field_40 = self->field_32C;
    unitHeadingCommand->field_4C = 1;
    unitHeadingCommand->field_48 = self->field_330;
    unitHeadingCommand->field_4C = 1;
    exe::ShipAi_OrderTailNeighbourPass(self, x1);
    exe::ShipAi_NeighbourPassSideWindow(self);
    exe::ShipAi_RefreshTurnClearance(self, x1);
}

// 9F4DA0
// to polish: block left with break
void ShipAi_ThrottleCeilingStep(ShipAi* self, float x1) {
    const s32 value_B38 = self->field_B38;
    auto* math2 = &self->field_350;
    part<float>(math2->field_0, 0) = float(1.0);
    if (value_B38 == 0) {
        float local{};
        local = self->field_34C;
        float local2{};
        local2 = self->mostThrottle;
        const double value = !(local2 > local) ? local2 : local;
        self->field_34C = float(value);
        Math math{};
        if (!exe::UnitInstance_IsOccupantOwner(self->ship)) {
            if (exe::Unit_IsFormationFollower(self->ship)) {
                exe::UnitGunneryAi_SetFlag7DClearGunTargets(self->ship->unitGunneryAi_6DC, 1);
                auto* ship = self->ship.get();
                auto* unitGroup_284 = pointer<UnitGroup>(::units::roleOf(ship).group);
                local2 = float(1.25);
                local = float(1.0);
                math.field_0 = exe::UnitGroup_GetSpeedCeiling(unitGroup_284) + 6.70421028137207;
                const double referenceSpeed = exe::UnitInstance_GetReferenceSpeed(ship);
                part<float>(math.field_0, 0) = float(math.field_0 / referenceSpeed);
                local2 = exe::Math_ClampFloatByRef(&math, &local, &local2);
                if (const game::ai::Station& station = game::ai::stationOf(advance(self, 8)); station.isKept != 0) {
                    do {
                        const double value_3A4 = station.throttle;
                        if (self->field_364 == 1) {
                            if (!(0.0 > value_3A4)) {
                                self->field_374 = 0;
                                self->field_34C = float(value_3A4);
                                break;
                            }
                            self->field_34C = float(-0.0 - value_3A4);
                        }
                        else {
                            if (0.0 >= value_3A4) {
                                self->field_374 = 0;
                                self->field_34C = float(-0.0 - value_3A4);
                                break;
                            }
                            self->field_34C = float(value_3A4);
                        }
                        self->field_374 = 1;
                    } while (false);
                    if (self->field_34C > local2) self->field_34C = local2;
                }
                auto* type = self->type.get();
                math.field_0 = exe::UnitGroup_GetMaxFollowerTurnRadius(pointer<UnitGroup>(::units::roleOf(self->ship.get()).group)) * 1.25;
                const double turnRadius = exe::ShipClass_GetTurnRadius(type);
                auto* type2 = self->type.get();
                local = float(math.field_0 / turnRadius);
                local2 = float(exe::ShipClass_GetTurnRadius(type2) / 200.0);
                const double value2 = !(local > local2) ? local : local2;
                part<float>(math2->field_0, 0) = float(value2);
                part<float>(math.field_0, 0) = float(1.25);
                local2 = float(1.0);
                exe::Math_ClampInPlace(math2, &local2, &math);
            }
        }
        else {
            local = exe::UnitGroup_ReduceMemberSpeeds(pointer<UnitGroup>(::units::roleOf(self->ship.get()).group));
            local2 = exe::UnitGroup_GetSpeedCeiling(pointer<UnitGroup>(::units::roleOf(self->ship.get()).group));
            const double value3 = !(local > local2) ? local : local2;
            auto* ship2 = self->ship.get();
            local2 = float(value3);
            math.field_0 = local2;
            const double referenceSpeed2 = exe::UnitInstance_GetReferenceSpeed(ship2);
            local2 = float(math.field_0 / referenceSpeed2);
            if (self->field_34C > local2) self->field_34C = local2;
            auto* unitGroup_2842 = pointer<UnitGroup>(::units::roleOf(self->ship.get()).group);
            math.field_0 = exe::ShipClass_GetTurnRadius(self->type);
            const double maxFollowerTurnRadius = exe::UnitGroup_GetMaxFollowerTurnRadius(unitGroup_2842);
            local2 = float(math.field_0 / (maxFollowerTurnRadius * 1.2000000476837158));
            if (0.75 > local2) {
                part<float>(math2->field_0, 0) = float(0.75);
            }
            else {
                double local22 = local2;
                if (local22 > 1.0) local22 = 1.0;
                part<float>(math2->field_0, 0) = float(local22);
            }
        }
    }
    exe::ShipAi_DriveOrderRing(advance(self, 8), x1);
}

// 9F5290
AutoTargetBase* function_9F5290(AutoTargetBase* self, u32 arg1) {
    self->field_0 = kTable_AutoTargetBase;
    if (arg1 & 1) exe::free(self);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BSP_ShipAiGunBot_Construct), "auto_ai", "ShipAiGunBot_Construct", GAME_MEMBER(ShipAiGunBot_Construct)},
    {EXE_ROW(fn::ai::function_9F3C80), "auto_ai", "function_9F3C80", GAME_MEMBER(function_9F3C80)},
    {EXE_ROW(fn::ai::ShipAiGunBot_SubStateName), "auto_ai", "ShipAiGunBot_SubStateName", GAME_MEMBER(ShipAiGunBot_SubStateName)},
    {s32(game::exe::fn::ships::BSP_ShipAiController_GoalReachedDispatch), "auto_ai", "ShipAiController_GoalReachedDispatch", enter_9F3CE0},
    {EXE_ROW(fn::ai::BSP_Bot_SubControllerForCommand), "auto_ai", "Bot_SubControllerForCommand", GAME_MEMBER(Bot_SubControllerForCommand)},
    {EXE_ROW(fn::ai::ShipAi_OnPassSideMessage), "auto_ai", "ShipAi_OnPassSideMessage", GAME_MEMBER(ShipAi_OnPassSideMessage)},
    {EXE_ROW(fn::weapons::BSP_ShipAiGunBot_DestructBody), "auto_ai", "ShipAiGunBot_DestructBody", GAME_MEMBER(ShipAiGunBot_DestructBody)},
    {EXE_ROW(fn::ships::BSP_ShipAi_AllocateBrain), "auto_ai", "ShipAi_AllocateBrain", GAME_MEMBER(ShipAi_AllocateBrain)},
    {EXE_ROW(fn::ships::BSP_ShipAi_PublishOrderSlot), "auto_ai", "ShipAi_PublishOrderSlot", GAME_MEMBER(ShipAi_PublishOrderSlot)},
    {EXE_ROW(fn::planes::BSP_ShipAi_ThrottleCeilingStep), "auto_ai", "ShipAi_ThrottleCeilingStep", GAME_MEMBER(ShipAi_ThrottleCeilingStep)},
    {EXE_ROW(fn::ai::function_9F5290), "auto_ai", "function_9F5290", GAME_MEMBER(function_9F5290)},
};
extern "C" const x32::Fn k3a_009F4DA0 = GAME_MEMBER(ShipAi_ThrottleCeilingStep); extern "C" void k3_009F4DA0(x32::Cpu& c) { k3a_009F4DA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009F3BA0 = GAME_MEMBER(ShipAiGunBot_Construct); extern "C" void k3_009F3BA0(x32::Cpu& c) { k3a_009F3BA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009F3D00 = GAME_MEMBER(Bot_SubControllerForCommand); extern "C" void k3_009F3D00(x32::Cpu& c) { k3a_009F3D00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009F3F20 = GAME_MEMBER(ShipAi_AllocateBrain); extern "C" void k3_009F3F20(x32::Cpu& c) { k3a_009F3F20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009F4D10 = GAME_MEMBER(ShipAi_PublishOrderSlot); extern "C" void k3_009F4D10(x32::Cpu& c) { k3a_009F4D10(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
