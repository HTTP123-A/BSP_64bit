#include "own/planes/airframe.h"
// xai99a830e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/shared/attack_trace.h"
#include "xai99a830e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai99a830e {
namespace {
// 99A830
void PilotBot_DeactivateAndDrainTasks(PilotBot* self) {
    self->field_10 = 1;
    self->field_11 = 0;
    exe::PilotBot_RetireAllActiveTasks(self);
    exe::PilotBot_DrainRetiredTasks(self);
}

// 99A870
void PilotBot_RetireTaskThunk(PilotBot* self, BotTask* botTask) {
    exe::PilotBot_RetireTask(self, botTask);
}

// 99A880
PilotBot* PilotBot_Construct(PilotBot* self) {
    exe::GunBot_ConstructBase(self, g_F8A30C);
    self->field_0 = 1.9280892e-38f;
    self->field_1C = kTable_PilotBot;
    self->field_58.address = 0;
    self->field_5C = 0;
    self->field_60 = 0;
    self->field_64 = 0;
    self->field_68 = 0;
    self->field_6C = 0;
    exe::function_BF7CD1(&self->field_84, 28, 2, kFunction_PilotBot_InitObserverNode, kFunction_thunk_BSP_ObserverLink_DestroyBase);
    self->field_70 = 0.0f;
    self->field_78 = g_E0E2EC;
    self->field_80 = 256.0f;
    self->field_7C = 0;
    self->field_74 = -1.0f;
    return self;
}

// 99A9B0
void PilotPlan_SetObservedEndpoint(PilotPlan* self, Observer* observer) {
    auto* headingMode2cc = self->headingMode2cc.get();
    if (observer != headingMode2cc) {
        if (headingMode2cc) exe::Observer_UnregisterPair(headingMode2cc, self);
        self->headingMode2cc.address = addressOf(observer);
        if (observer) exe::Observer_RegisterPair(observer, self);
    }
}

// 99A9E0
void PilotPlan_CopyEndpoint(PilotPlan* self, PilotPlan* pilotPlan) {
    auto* headingMode2cc = self->headingMode2cc.get();
    self->pitchMode2d0 = pilotPlan->pitchMode2d0;
    auto* headingMode2cc2 = pilotPlan->headingMode2cc.get();
    if (headingMode2cc != headingMode2cc2) {
        if (headingMode2cc) exe::Observer_UnregisterPair(headingMode2cc, self);
        self->headingMode2cc.address = addressOf(headingMode2cc2);
        if (headingMode2cc2) exe::Observer_RegisterPair(headingMode2cc2, self);
    }
}

// 99ACD0
// to polish: 15 places without a name, block left with break, long
void PilotBot_Tick(PilotBot* self, float dt) {
    auto* unit_50 = self->unit_50.get();
    if (!unit_50 || unit_50->gone != 0 || unit_50->dying != 0 || unit_50->isInMovie != 0 || unit_50->squadron->isInMovie != 0) return;
    const float x = self->field_70 + dt;
    self->field_70 = x;
    if (0.09f > x) {
        exe::PilotPlan_CopyEndpoint(advance(self, g_E0B6CC * 28 + 132), advance(self, g_F876B8 * 28 + 132));
        return;
    }
    self->field_70 = 0.0f;
    self->field_80 += x;
    callVirtual(unit_50->squadron.get(), 69);
    if (self->field_7C != 0) {
        if (attack_trace::listener) attack_trace::listener->retire(self->unit_50.address, "PilotBot_Tick.InstallCommandTask");
        exe::PilotBot_RetireAllActiveTasks(self);
        exe::PilotBot_DrainRetiredTasks(self);
        exe::Bot_InstallCommandTask(self);
        self->field_7C = 0;
        self->field_74 = -1.0f;
    }
    exe::PilotBot_DrainRetiredTasks(self);
    if (self->field_5C != 0) {
        auto* unit_502 = self->unit_50.get();
        if (unit_502->cannotLaunch != 0 && exe::Unit_IsSquadronFlightLeader(unit_502) && callVirtual<bool>(self->field_58->pilotBot_0.get(), 14 /* SetFireTarget */)) {
            auto* allocate2 = as<Object_10>(allocate(8u));
            if (!allocate2) {
                allocate2 = nullptr;
            }
            else {
                auto* unit_503 = self->unit_50.get();
                allocate2->field_0 = kTable_PilotBot_;
                allocate2->unit_4.address = addressOf(unit_503);
            }
            exe::PilotBot_PrependActiveTask(self, exe::BotTaskLeaveAlone_Create(self, allocate2));
            callVirtual(self->field_58->pilotBot_0.get(), 21);
            self->field_74 = -1.0f;
        }
    }
    if (!exe::PilotBot_PartySlotAiControlled(self, 1)) {
        exe::PilotBot_RetireLeadingTasks(self);
        exe::Plane_ActuatorCExtend(self->unit_50);
    }
    else if (exe::Plane_StateAdmitsAi(self->unit_50)) {
        auto* pilotBot = self->field_5C == 0 ? nullptr : self->field_58->pilotBot_0.get();
        exe::PilotBot_RetireFinishedTasks(self);
        auto* pilotBot2 = self->field_5C == 0 ? nullptr : self->field_58->pilotBot_0.get();
        if (pilotBot != pilotBot2) {
            if (attack_trace::listener) attack_trace::listener->retire(self->unit_50.address, "PilotBot_Tick.RetireFinishedTasks");
            auto* squadron = self->unit_50->squadron.get();
            if (squadron) exe::PlaneSquadron_RefreshTravelSpeed(squadron);
            if (pilotBot2) callVirtual(pilotBot2, 21);
            self->field_74 = -1.0f;
        }
        if (pilotBot2) {
            auto* child_274 = pilotBot2->field_274.get();
            if (child_274 && at<u8>(child_274, g_F876B8 * 8 + 2498) == 0) self->field_74 = -1.0f;
            const u32 value = bitsOf(self->field_74 - x);
            const float x2 = floatOf(value);
            self->field_74 = x2;
            if (0.0f >= x2) {
                bool leave = false;
                do {
                    exe::PilotBot_Update(pilotBot2, x);
                    if (attack_trace::listener) attack_trace::listener->tick(pilotBot2);
                    auto* unit_504 = self->unit_50.get();
                    if (unit_504) {
                        if (at<u8>(unit_504, g_F876B8 * 8 + 2498) != 0) {
                            self->field_74 = 3.0f;
                            leave = true;
                            break;
                        }
                        if (game::planes::bayOf(unit_504).queue.orders > 0) {
                            if (callVirtual<bool>(&unit_504->field_72C, 14)) {
                                auto* unit_505 = self->unit_50.get();
                                if (unit_505->inWorld != 0 && exe::Unit_CanDropOrdnance(unit_505, 0)) {
                                    auto* child_58 = self->field_58.get();
                                    if (child_58 == advance(child_58, self->field_5C * 4)) break;
                                    bool leave2 = false;
                                    for (;;) {
                                        auto* pilotBot_0 = child_58->pilotBot_0.get();
                                        if (pilotBot_0 && callVirtual<bool>(pilotBot_0, 9 /* GetAimBulletThrowMul */)) break;
                                        child_58 = advance(child_58, 4);
                                        if (child_58 == advance(self->field_58.get(), self->field_5C * 4)) {
                                            leave2 = true;
                                            break;
                                        }
                                    }
                                    if (leave2) break;
                                    auto* unit_506 = self->unit_50.get();
                                    --game::planes::bayOf(unit_506).queue.orders;
                                    game::planes::publishQueue(unit_506);
                                    break;
                                }
                            }
                            game::planes::bayOf(self->unit_50.get()).queue.orders = self->unit_50->field_C58 = 0;
                        }
                    }
                } while (false);
                if (!leave) {
                    s32 result{};
                    do {
                        auto* child_582 = self->field_58.get();
                        if (child_582 != advance(child_582, self->field_5C * 4)) {
                            bool leave3 = false;
                            do {
                                result = callVirtual<s32>(child_582->pilotBot_0.get(), 20);
                                if (result != 1) {
                                    leave3 = true;
                                    break;
                                }
                                child_582 = advance(child_582, 4);
                            } while (child_582 != advance(self->field_58.get(), self->field_5C * 4));
                            if (leave3) break;
                        }
                        result = 1;
                    } while (false);
                    game::planes::bayOf(self->unit_50.get()).queue.doorMode = self->unit_50->field_DF8 = result;
                    u32 value2 = (value & 0xFFFFFF00u) | (result == 2);
                    if (result == 1) {
                        auto* unit_507 = self->unit_50.get();
                        auto* squadron2 = unit_507->squadron.get();
                        auto* unit2 = !squadron2 ? nullptr : squadron2->carrier.get();
                        if (unit2 && unit_507 != unit2) value2 = (value2 & 0xFFFFFF00u) | at<u8>(unit2, g_F876B8 * 8 + 2497);
                    }
                    exe::Plane_PublishSlotByteDF0(self->unit_50, value2);
                    auto* pilotBot3 = as<PilotBot>(&pilotBot2->field_4);
                    Object_5 local{};
                    local.field_C = 0.0f;
                    local.field_0 = 0;
                    local.field_4 = 0;
                    local.field_8 = 0;
                    local.field_10 = 0;
                    local.field_14 = 0;
                    local.field_C = 1.0f;
                    exe::PilotBot_EvaluatePlanSlots(pilotBot3, &local, 4.0f, x);
                    exe::PilotBot_RepairCommandBands(pilotBot3, &local);
                    exe::Plane_SetPilotCommandBlock(self->unit_50, &local);
                    auto* unit_508 = self->unit_50.get();
                    if (!call<bool>(u32(at<s32>(pointer<u8>(unit_508->field_72C.table), 56)), &unit_508->field_72C) && callVirtual<bool>(pilotBot2, 14 /* SetFireTarget */)) {
                        auto* unit_509 = self->unit_50.get();
                        if ((exe::Plane_IsOnGround(unit_509) || unit_509->field_900 == 6) && callVirtual<bool>(pilotBot2, 12 /* ClearFireTarget */)) {
                            exe::PilotBot_PrependActiveTask(self, exe::PilotBot_CreateTakeoffTask(self, 0));
                        }
                    }
                }
            }
        }
    }
    if (self->field_5C != 0) {
        auto* child_583 = self->field_58.get();
        if (child_583->pilotBot_0) {
            const s32 global_E0B6CC = g_E0B6CC;
            exe::PilotPlan_SetObservedEndpoint(advance(self, global_E0B6CC * 28 + 132), callVirtual<Observer*>(child_583->pilotBot_0.get(), 18));
            at<float>(self, g_E0B6CC * 28 + 156) = self->field_80;
            return;
        }
    }
    auto* pilotPlan = as<PilotPlan>(advance(self, g_E0B6CC * 28 + 132));
    auto* headingMode2cc = pilotPlan->headingMode2cc.get();
    if (!headingMode2cc) {
        at<float>(self, g_E0B6CC * 28 + 156) = self->field_80;
        return;
    }
    exe::Observer_UnregisterPair(headingMode2cc, pilotPlan);
    pilotPlan->headingMode2cc.address = 0;
    at<float>(self, g_E0B6CC * 28 + 156) = self->field_80;
}

// 99B260
float PilotBot_OverrideOrValue(PilotBot* self) {
    if (self->field_8 == 0) return self->field_0;
    return self->field_4;
}

// 99B650
void BotTask_SetOwner25C(BotTask* self, s32 owner) {
    self->field_25C = owner;
}

// 99B670
PilotBot* PilotBot_AvoidVehicles(PilotBot* self) {
    auto* planeNeighbours_C50 = self->field_2F4->planeNeighbours_C50.get();
    if (!planeNeighbours_C50) return self;
    auto* insertCollisionBands = exe::PlaneNeighbours_InsertCollisionBands(planeNeighbours_C50, self);
    return insertCollisionBands;
}

// 99B690
void BotTask_Retire(BotTask* self) {
    exe::PilotBot_RetireTaskThunk(self->pilotBot_3F4, self);
}

// 99B6A0
bool BotTask_RequestOrdnanceReleaseBase(BotTask* self) {
    if (!self->pilotControl_2FC) return false;
    if (callVirtual<bool>(&self->unit_2F4->field_72C, 14)) exe::Unit_RequestOrdnanceRelease(self->unit_2F4);
    return true;
}

// 99B740
void BotTask_AbandonIfStale(BotTask* self) {
    auto* pilotControl_2FC = self->pilotControl_2FC.get();
    if (pilotControl_2FC) {
        auto* unit_2F4 = self->unit_2F4.get();
        if (unit_2F4 && unit_2F4 == pilotControl_2FC->unit_3D0.get() && callVirtual<bool>(self, 14 /* AttackAuthorised */)) {
            exe::PilotControl_SetAttackMode(self->pilotControl_2FC, 1);
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::PilotBot_DeactivateAndDrainTasks), "auto_ai", "PilotBot_DeactivateAndDrainTasks", GAME_MEMBER(PilotBot_DeactivateAndDrainTasks)},
    {EXE_ROW(fn::planes::BSP_PilotBot_RetireTaskThunk), "auto_ai", "PilotBot_RetireTaskThunk", GAME_MEMBER(PilotBot_RetireTaskThunk)},
    {EXE_ROW(fn::planes::BSP_PilotBot_Construct), "auto_ai", "PilotBot_Construct", GAME_MEMBER(PilotBot_Construct)},
    {EXE_ROW(fn::planes::BSP_PilotPlan_SetObservedEndpoint), "auto_ai", "PilotPlan_SetObservedEndpoint", GAME_MEMBER(PilotPlan_SetObservedEndpoint)},
    {EXE_ROW(fn::planes::BSP_PilotPlan_CopyEndpoint), "auto_ai", "PilotPlan_CopyEndpoint", GAME_MEMBER(PilotPlan_CopyEndpoint)},
    {EXE_ROW(fn::ai::PilotBot_Tick), "auto_ai", "PilotBot_Tick", GAME_MEMBER(PilotBot_Tick)},
    {EXE_ROW(fn::planes::BSP_PilotBot_OverrideOrValue), "auto_ai", "PilotBot_OverrideOrValue", GAME_MEMBER(PilotBot_OverrideOrValue)},
    {EXE_ROW(fn::ai::BSP_BotTask_SetOwner25C), "auto_ai", "BotTask_SetOwner25C", GAME_MEMBER(BotTask_SetOwner25C)},
    {EXE_ROW(fn::planes::BSP_PilotBot_AvoidVehicles), "auto_ai", "PilotBot_AvoidVehicles", GAME_MEMBER(PilotBot_AvoidVehicles)},
    {EXE_ROW(fn::ai::BSP_BotTask_Retire), "auto_ai", "BotTask_Retire", GAME_MEMBER(BotTask_Retire)},
    {EXE_ROW(fn::ai::BSP_BotTask_RequestOrdnanceReleaseBase), "auto_ai", "BotTask_RequestOrdnanceReleaseBase", GAME_MEMBER(BotTask_RequestOrdnanceReleaseBase)},
    {EXE_ROW(fn::ai::BSP_BotTask_AbandonIfStale), "auto_ai", "BotTask_AbandonIfStale", GAME_MEMBER(BotTask_AbandonIfStale)},
};
extern "C" const x32::Fn k3a_0099A870 = GAME_MEMBER(PilotBot_RetireTaskThunk); extern "C" void k3_0099A870(x32::Cpu& c) { k3a_0099A870(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0099A9B0 = GAME_MEMBER(PilotPlan_SetObservedEndpoint); extern "C" void k3_0099A9B0(x32::Cpu& c) { k3a_0099A9B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0099A9E0 = GAME_MEMBER(PilotPlan_CopyEndpoint); extern "C" void k3_0099A9E0(x32::Cpu& c) { k3a_0099A9E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0099B670 = GAME_MEMBER(PilotBot_AvoidVehicles); extern "C" void k3_0099B670(x32::Cpu& c) { k3a_0099B670(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0099B690 = GAME_MEMBER(BotTask_Retire); extern "C" void k3_0099B690(x32::Cpu& c) { k3a_0099B690(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0099B6A0 = GAME_MEMBER(BotTask_RequestOrdnanceReleaseBase); extern "C" void k3_0099B6A0(x32::Cpu& c) { k3a_0099B6A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0099B740 = GAME_MEMBER(BotTask_AbandonIfStale); extern "C" void k3_0099B740(x32::Cpu& c) { k3a_0099B740(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0099B650 = GAME_MEMBER(BotTask_SetOwner25C); extern "C" void k3_0099B650(x32::Cpu& c) { k3a_0099B650(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
