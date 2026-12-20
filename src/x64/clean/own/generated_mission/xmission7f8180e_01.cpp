// xmission7f8180e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmission7f8180e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmission7f8180e {
namespace {
// 7F8180
void GameParticipant_ReleaseReferences(GameParticipant* self) {
    const s32 global_CE2220 = g_CE2220;
    auto* object = &self->field_104;
    s32 value = 3;
    for (;;) {
        auto* child_0 = object->field_0.get();
        if (child_0) {
            if (call<s32>(u32(global_CE2220), 0, {advance(child_0, 4)}) == 0) callVirtual(child_0, 0);
            object->field_0.address = 0;
        }
        object = advance(object, 4);
        const s32 value2 = value - 1;
        if (value == 1) return;
        value = value2;
    }
}

// 7FF9D0
RaceRecord* RaceRecord_Construct(RaceRecord* self) {
    self->nativeVtable00 = kTable_RaceRecord;
    self->field_8.length = 0;
    self->field_8.characters.address = 0;
    return self;
}

// 7FF9F0
void RaceRecord_Destroy(RaceRecord* self) {
    self->nativeVtable00 = kTable_RaceRecord;
    self->field_8.destroy();
}

// 7FFB10
RaceRecord* RaceRecord_ScalarDelete(RaceRecord* self, u32 arg1) {
    self->nativeVtable00 = kTable_RaceRecord;
    self->field_8.destroy();
    if (arg1 & 1) exe::free(self);
    return self;
}

// 803510
s32 Party_RelativeTo(Party* self, Party* party) {
    if (self == pointer<Party>(0x2)) return party != pointer<Party>(0x2) ? 2 : 0;
    if (self != party) return (party == pointer<Party>(0x2)) + 1;
    return 0;
}

// 805990
s32 Party_FromName(s32 arg1, s32 arg2) {
    s32 value = 0;
    s32 value_0{};
    for (;;) {
        auto* entry_E0B080 = table_E0B080[value].get();
        if (arg2 == 0) {
            if (!entry_E0B080) break;
            auto* object = as<Object_7>(&entry_E0B080->field_1);
            do {
                value_0 = entry_E0B080->field_0;
                entry_E0B080 = advance(entry_E0B080, 1);
            } while (u8(value_0) != 0);
            if (entry_E0B080 == object) break;
        }
        else if (!entry_E0B080) {
            if (arg1 == 0) break;
        }
        else if (exe::stricmp(arg2, entry_E0B080) == 0) break;
        ++value;
        if (value >= 4) {
            if (arg2 != 0) {
                auto* singleton = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, arg2, arg1 + 1, 1);
            }
            return 4;
        }
    }
    if (arg2 != 0) {
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, arg2, arg1 + 1, 1);
    }
    return value;
}

// 811960
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_811960(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    push(c, ecx);
    push(c, esi);
    esi = ecx;
    ecx = memory<u32>(esi + 0x50);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x50);
    enter(c, esp, edx, game::exe::fn::ai::BSP_UnitHeadingCommand_SetLimitedTarget + 0xE);
    memory<float>(esp + 4) = float(fpu.pop());
    eax = memory<u32>(esi + 0x50);
    ecx = memory<u32>(eax + 0x1018);
    enter(c, esp, game::exe::fn::body::axisSpeed, game::exe::fn::ai::BSP_UnitHeadingCommand_SetLimitedTarget + 0x20);  // UnitController_GetBodyAxisSpeed
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); } fpu.drop();
     fpu.drop();
    if (carry) goto at8119A9;
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A264));
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0xC));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::addWrappedAngle, game::exe::fn::ai::BSP_UnitHeadingCommand_SetLimitedTarget + 0x45);  // Math_AddWrappedAngle
    memory<float>(esp + 4) = float(fpu.pop());
at8119A9:
    fpu.push(memory<float>(esp + 0xC));
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0xC));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::turnBetween, game::exe::fn::ai::BSP_UnitHeadingCommand_SetLimitedTarget + 0x60);  // Math_SubtractWrappedAngle
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0xC));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D09448));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at8119DE;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D09440); x0 = {}; x0.u[0] = bits; }
     fpu.drop();
    goto at8119FC;
at8119DE:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CEDCD0));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at8119F6;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEB5A8); x0 = {}; x0.u[0] = bits; }
    goto at8119FC;
at8119F6:
    { const u32 bits = memory<u32>(esp + 0xC); x0 = {}; x0.u[0] = bits; }
at8119FC:
    memory<u32>(esp + 0xC) = x0.u[0];
    fpu.push(memory<float>(esp + 0xC));
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0xC));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::turnBetween, game::exe::fn::ai::BSP_UnitHeadingCommand_SetLimitedTarget + 0xB9);  // Math_SubtractWrappedAngle
    memory<float>(esi + 0x44) = float(fpu.pop());
    memory<u8>(esi + 0x4C) = u8(1);
    esi = pop(c);
    ecx = pop(c);
    c.esp = esp + 8; return;
}

// 815520
void HelmCommand_WriteThrustAndTurn(HelmCommand* self, Object_12* object) {
    callVirtual(object, 4, {0, kText_thrust, 2, self});
    callVirtual(object, 4, {0, kText_toTurn, 2, &self->field_4});
}

// 84D050
bool SupportSite_CanSupplyClass(SupportSite* self, s32 arg1) {
    if (self->field_340 == 0) return false;
    if (self->field_318 != 0) {
        auto* child_0 = self->field_310.field_4->field_0.get();
        auto* object = &self->field_310;
        Object_15 local{};
        local.field_0.address = addressOf(object);
        local.field_4.address = addressOf(child_0);
        for (;;) {
            auto* child_4 = object->field_4.get();
            checked::checkIteratorOwner(local.field_0.address, addressOf(object));
            if (child_0 == child_4) break;
            checked::checkIteratorNode(local.field_0.address, local.field_4.address);
            if (child_0->field_C == arg1) {
                checked::checkIterator(local.field_4.address != at<u32>(local.field_0.address, 4));
                if (child_0->field_10 == 0) return false;
            }
            exe::function_4E6050(&local);
            child_0 = local.field_4.get();
        }
    }
    if (exe::EntityAncestor(self, 1) && !(exe::UnitInstance_GetHealth(exe::EntityAncestor(self, 1)) > 0.0f)) return false;
    return true;
}

// 874640
void MissionClock_ResetState(float x1) {
    g_F876A4 = x1;
    g_F876A8 = x1;
    g_F876B0 = s32(x1 / 0.05f);
    g_F876AC = x1 - float(g_F876B0) * 0.05f;
    g_F876B4 = 0.05f - g_F876AC;
}

// 874D00
void Game_RunExtraFixedStep(Game* self) {
    Object_19* object = pointer<Object_19>(u8(addressOf(self)));
    exe::MissionLuaHost_DrainQueuedCalls(g_E188A8->items_18CC[79]);
    if (u8(addressOf(object)) == 0) exe::EntityThinkList_RunDue(s32(floatBits(0.05f)));
    auto* object_20 = g_E188A8.get();
    if (object_20 && at<u8>(object_20->items_18CC[64], 1196) != 0) {
        const float x = u8(addressOf(object)) == 0 ? 0.05f : 0.0f;
        exe::Session_PumpStep(&object_20->field_1EF0, x);
        exe::Replication_ApplyPendingEntityCreates();
        exe::TickRegistry_FlushPendingGroups();
        exe::SEntity_InitAll(0, object);
        const float x2 = u8(addressOf(object)) == 0 ? 0.05f : 0.0f;
        exe::Session_FlushOutboundStep(&g_E188A8->field_1EF0, x2, u8(addressOf(object)) == 0);
    }
    if (u8(addressOf(object)) == 0) {
        exe::DeferredEntityEventQueue_Drain();
        exe::EntityEventQueues_FlushPending();
        exe::World_ReleaseExpiredObjects(g_E188A8->items_18CC[64]);
    }
}

// 875BB0
// to polish: 13 places without a name, long
void Game_RunFixedSimulationSteps(float scaledDelta) {
    auto* object_20 = g_E188A8.get();
    if (object_20) {
        const s32 value_18CC = object_20->items_18CC[8].address;
        auto* p = &object_20->items_18CC[value_18CC];
        if (object_20->items_18CC[value_18CC] && s16((*p)->field_10) > 0 && (object_20->field_1FE4 != 2 || object_20->field_207C->field_9C >= 8)) {
            const float global_F876AC = g_F876AC;
            g_F876A4 -= global_F876AC;
            g_F876AC = global_F876AC + scaledDelta;
            g_F876A8 = scaledDelta + g_F876A8;
            float global_F876AC2 = g_F876AC;
            if (global_F876AC2 >= 0.05f) {
                s32 value{};
                s32 value2{};
                s32 value3{};
                Object_24* child_8{};
                Object_25* child_82{};
                Object_26* child_28{};
                Object_27* child_282{};
                Object_19* child_83{};
                Object_28* child_283{};
                s32 value4{};
                s32 value5{};
                Object_29* singleton{};
                Object_29* singleton2{};
                Object_29* singleton3{};
                s32 value6{};
                Object_29* singleton4{};
                Object_29* singleton5{};
                Object_29* singleton6{};
                do {
                    ++g_F876B0;
                    g_F876A4 = 0.05f + g_F876A4;
                    g_F876A1 = 1;
                    g_F876B8 = g_E0B6CC;
                    g_E0B6CC = u16(1 - u16(global<s32>(game::exe::var::planes::nextStep)));
                    exe::Recon_ServicePeriodicRefresh(s32(floatBits(0.05f)));
                    auto* object = pointer<Object_24>(game::exe::var::data::data_F876F4);
                    s32 value7 = 5;
                    for (;;) {
                        child_8 = pointer<Object_24>(at<s32>(object, -44));
                        if (child_8 != object) {
                            value4 = 0;
                            do {
                                child_28 = child_8->field_28.get();
                                if (child_28->field_5E == 0 && child_28->field_BD != 0) {
                                    ++value4;
                                    singleton2 = exe::FrameJobPool_GetSingleton(0);
                                    callVirtual(&singleton2->field_4, 1, {exe::StepJobWave1_GetDescriptor(0), child_8});
                                }
                                child_8 = child_8->field_8.get();
                            } while (child_8 != object);
                            if (value4 != 0) {
                                singleton = exe::FrameJobPool_GetSingleton(0);
                                call(u32(at<s32>(pointer<u8>(singleton->field_4.table), 8)), &singleton->field_4, {g_E0B6CE});
                            }
                        }
                        object = advance(object, 104);
                        value = value7 - 1;
                        if (value7 == 1) break;
                        value7 = value;
                    }
                    auto* object2 = pointer<Object_25>(game::exe::var::data::data_F876F4);
                    s32 value8 = 5;
                    for (;;) {
                        child_82 = pointer<Object_25>(at<s32>(object2, -44));
                        if (child_82 != object2) {
                            value5 = 0;
                            do {
                                child_282 = child_82->field_28.get();
                                if (child_282->field_BD != 0 && child_282->field_5E == 0) {
                                    ++value5;
                                    singleton4 = exe::FrameJobPool_GetSingleton(0);
                                    callVirtual(&singleton4->field_4, 1, {exe::StepJobWave2_GetDescriptor(0), child_82});
                                }
                                child_82 = child_82->field_8.get();
                            } while (child_82 != object2);
                            if (value5 != 0) {
                                singleton3 = exe::FrameJobPool_GetSingleton(0);
                                call(u32(at<s32>(pointer<u8>(singleton3->field_4.table), 8)), &singleton3->field_4, {g_E0B6CE});
                            }
                        }
                        object2 = advance(object2, 104);
                        value2 = value8 - 1;
                        if (value8 == 1) break;
                        value8 = value2;
                    }
                    auto* object3 = pointer<Object_19>(game::exe::var::data::data_F876F4);
                    s32 value9 = 5;
                    for (;;) {
                        child_83 = pointer<Object_19>(at<s32>(object3, -44));
                        if (child_83 != object3) {
                            value6 = 0;
                            do {
                                child_283 = child_83->field_28.get();
                                if (child_283->field_5E == 0 && child_283->field_BD != 0) {
                                    ++value6;
                                    singleton6 = exe::FrameJobPool_GetSingleton(0);
                                    callVirtual(&singleton6->field_4, 1, {exe::StepJobWave3_GetDescriptor(0), child_83});
                                }
                                child_83 = child_83->field_8.get();
                            } while (child_83 != object3);
                            if (value6 != 0) {
                                singleton5 = exe::FrameJobPool_GetSingleton(0);
                                call(u32(at<s32>(pointer<u8>(singleton5->field_4.table), 8)), &singleton5->field_4, {g_E0B6CE});
                            }
                        }
                        object3 = advance(object3, 104);
                        value3 = value9 - 1;
                        if (value9 == 1) break;
                        value9 = value3;
                    }
                    exe::DYN_PhysicsWorld_Simulate(g_E188A8->dyn_18, s32(floatBits(0.05f)));
                    exe::GameDynamicsList_ApplyBuoyancyStep(g_E188A8->gameDynamicsList_30, s32(floatBits(0.05f)));
                    exe::SpatialIndex_RefreshMovedNodes(exe::SpatialIndex_GetSingleton(0), object3, s32(floatBits(0.05f)));
                    exe::FixedStepCallbackList_Run();
                    exe::DeferredEntityEventQueue_Drain();
                    exe::MissionLuaHost_DrainQueuedCalls(g_E188A8->items_18CC[79]);
                    exe::EntityThinkList_RunDue(s32(floatBits(0.05f)));
                    auto* object_202 = g_E188A8.get();
                    if (object_202 && at<u8>(object_202->items_18CC[64], 1196) != 0) {
                        exe::Session_PumpStep(&object_202->field_1EF0, s32(floatBits(0.05f)));
                        exe::Replication_ApplyPendingEntityCreates();
                        exe::TickRegistry_FlushPendingGroups();
                        exe::SEntity_InitAll(0, object3);
                        exe::Session_FlushOutboundStep(&g_E188A8->field_1EF0, s32(floatBits(0.05f)), 1);
                    }
                    exe::DeferredEntityEventQueue_Drain();
                    exe::EntityEventQueues_FlushPending();
                    exe::World_ReleaseExpiredObjects(g_E188A8->items_18CC[64]);
                    g_F876B4 = 0.0f;
                    g_F876AC -= 0.05f;
                    global_F876AC2 = g_F876AC;
                } while (global_F876AC2 >= 0.05f);
                g_F876A1 = 0;
            }
            g_F876A4 = global_F876AC2 + g_F876A4;
            if (scaledDelta > 0.0f && g_F876AC > 0.0f) {
                auto* descriptor = exe::StepJobInterpolation_GetDescriptor(0);
                descriptor->field_8 = g_F876AC;
                auto* object4 = pointer<Object_33>(game::exe::var::data::data_F876F4);
                s32 value10 = 5;
                Object_29* singleton7{};
                for (;;) {
                    Object_33* child_84 = pointer<Object_33>(at<s32>(object4, -44));
                    if (child_84 != object4) {
                        s32 value11 = 0;
                        do {
                            if (child_84->field_28->field_5E == 0) {
                                ++value11;
                                singleton7 = exe::FrameJobPool_GetSingleton(0);
                                callVirtual(&singleton7->field_4, 1, {exe::StepJobInterpolation_GetDescriptor(0), child_84});
                            }
                            child_84 = child_84->field_8.get();
                        } while (child_84 != object4);
                        if (value11 != 0) {
                            auto* singleton8 = exe::FrameJobPool_GetSingleton(0);
                            call(u32(at<s32>(pointer<u8>(singleton8->field_4.table), 8)), &singleton8->field_4, {g_E0B6CE});
                        }
                    }
                    object4 = advance(object4, 104);
                    const s32 value12 = value10 - 1;
                    if (value10 == 1) break;
                    value10 = value12;
                }
                g_F876B4 = g_F876AC;
            }
            if (g_F8AB04 != 0) {
                auto* object_35 = g_E198C4.get();
                if (object_35 && object_35->field_54 && object_35->field_54->field_5 != 0) exe::FixedStep_TailHookStub();
            }
            return;
        }
    }
    g_F876AC = 0.0f;
    g_F876A4 = 0.0f;
    g_F876A8 = 0.0f;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mission::GameParticipant_ReleaseReferences), "auto_mission", "GameParticipant_ReleaseReferences", GAME_MEMBER(GameParticipant_ReleaseReferences)},
    {EXE_ROW(fn::mission::RaceRecord_Construct), "auto_mission", "RaceRecord_Construct", GAME_MEMBER(RaceRecord_Construct)},
    {EXE_ROW(fn::mission::RaceRecord_Destroy), "auto_mission", "RaceRecord_Destroy", GAME_MEMBER(RaceRecord_Destroy)},
    {EXE_ROW(fn::mission::RaceRecord_ScalarDelete), "auto_mission", "RaceRecord_ScalarDelete", GAME_MEMBER(RaceRecord_ScalarDelete)},
    {EXE_ROW(fn::entity::areHostile), "auto_mission", "Party_RelativeTo", GAME_REGISTERS(Party_RelativeTo)},
    {EXE_ROW(fn::mission::Party_FromName), "auto_mission", "Party_FromName", GAME_STDCALL(Party_FromName)},
    {EXE_ROW(fn::ai::BSP_UnitHeadingCommand_SetLimitedTarget), "auto_mission", "UnitHeadingCommand_SetLimitedTarget", enter_811960},
    {EXE_ROW(fn::ships::BSP_HelmCommand_WriteThrustAndTurn), "auto_mission", "HelmCommand_WriteThrustAndTurn", GAME_MEMBER(HelmCommand_WriteThrustAndTurn)},
    {EXE_ROW(fn::other::BSP_SupportSite_CanSupplyClass), "auto_mission", "SupportSite_CanSupplyClass", GAME_MEMBER(SupportSite_CanSupplyClass)},
    {EXE_ROW(fn::script::BSP_MissionClock_ResetState), "auto_mission", "MissionClock_ResetState", GAME_STDCALL(MissionClock_ResetState)},
    {EXE_ROW(fn::game::runExtraFixedStep), "auto_mission", "Game_RunExtraFixedStep", GAME_MEMBER(Game_RunExtraFixedStep)},
    {EXE_ROW(fn::mission::Game_RunFixedSimulationSteps), "auto_mission", "Game_RunFixedSimulationSteps", GAME_STDCALL(Game_RunFixedSimulationSteps)},
};
extern "C" const x32::Fn k3a_00815520 = GAME_MEMBER(HelmCommand_WriteThrustAndTurn); extern "C" void k3_00815520(x32::Cpu& c) { k3a_00815520(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00811960 = enter_811960; extern "C" void k3_00811960(x32::Cpu& c) { k3a_00811960(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00874D00 = GAME_MEMBER(Game_RunExtraFixedStep); extern "C" void k3_00874D00(x32::Cpu& c) { k3a_00874D00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00803510 = GAME_REGISTERS(Party_RelativeTo); extern "C" void k3_00803510(x32::Cpu& c) { k3a_00803510(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00874640 = GAME_STDCALL(MissionClock_ResetState); extern "C" void k3_00874640(x32::Cpu& c) { k3a_00874640(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
