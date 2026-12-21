// xplanes7ec490e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xplanes7ec490e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xplanes7ec490e {
namespace {
// 7EFA90
s32 PlaneSquadron_GetField1E4(PlaneSquadron* self) {
    return self->field_1E4;
}

// 7EFAD0
PlaneSquadron* function_7EFAD0(PlaneSquadron* self, u32 arg1) {
    auto* planeSquadron = advance(self, -36);
    exe::PlaneSquadron_Destruct(planeSquadron);
    if (arg1 & 1) exe::free_BF6989(planeSquadron);
    return planeSquadron;
}

// 7EFAE0
PlaneSquadron* function_7EFAE0(PlaneSquadron* self, u32 arg1) {
    auto* planeSquadron = advance(self, -784);
    exe::PlaneSquadron_Destruct(planeSquadron);
    if (arg1 & 1) exe::free_BF6989(planeSquadron);
    return planeSquadron;
}

// 7EFAF0
PlaneSquadron* function_7EFAF0(PlaneSquadron* self, u32 arg1) {
    auto* planeSquadron = advance(self, -16);
    exe::PlaneSquadron_Destruct(planeSquadron);
    if (arg1 & 1) exe::free_BF6989(planeSquadron);
    return planeSquadron;
}

// 7F0F80
ObserverMember* ObserverMember_Initialize(ObserverMember* self, Observer* subject) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kText__8e;
    self->observer_14.address = addressOf(subject);
    self->field_10 = 1;
    if (subject) exe::Observer_RegisterPair(subject, self);
    return self;
}

// 7F1DE0
SquadronLaunchTask* SquadronLaunchTask_Construct(SquadronLaunchTask* self, TickSubnode* parentNode, Observer* squadron) {
    self->field_0 = kTable_CommandControllerBase;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_11 = 1;
    self->field_14 = 0;
    self->field_18 = 2;
    exe::TickSubnode_Reparent(parentNode, self);
    auto* observerMember = &self->field_20;
    self->field_0 = kTable_SquadronLaunchTask;
    self->field_1C = 0.0f;
    exe::ObserverMember_Initialize(observerMember, squadron);
    observerMember->field_0 = kTable_AirOps;
    return self;
}

// 7F1E70
void SquadronLaunchTask_Cleanup(SquadronLaunchTask* self) {
    self->field_0 = kTable_SquadronLaunchTask;
    auto* observer_14 = as<ObserverEndpoint>(self->field_20.observer_14.get());
    if (observer_14) exe::ObserverEndpoint_CleanupLiveCount(observer_14);
    exe::ObserverMember_Cleanup(&self->field_20);
    exe::TickSubnode_BaseCleanup(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::PlaneSquadron_GetField1E4), "auto_planes", "PlaneSquadron_GetField1E4", GAME_MEMBER(PlaneSquadron_GetField1E4)},
    {EXE_ROW(fn::planes::function_7EFAD0), "auto_planes", "function_7EFAD0", GAME_MEMBER(function_7EFAD0)},
    {EXE_ROW(fn::planes::function_7EFAE0), "auto_planes", "function_7EFAE0", GAME_MEMBER(function_7EFAE0)},
    {EXE_ROW(fn::planes::function_7EFAF0), "auto_planes", "function_7EFAF0", GAME_MEMBER(function_7EFAF0)},
    {EXE_ROW(fn::app::BSP_ObserverMember_Initialize), "auto_planes", "ObserverMember_Initialize", GAME_MEMBER(ObserverMember_Initialize)},
    {EXE_ROW(fn::ai::BSP_SquadronLaunchTask_Construct), "auto_planes", "SquadronLaunchTask_Construct", GAME_MEMBER(SquadronLaunchTask_Construct)},
    {EXE_ROW(fn::planes::SquadronLaunchTask_Cleanup), "auto_planes", "SquadronLaunchTask_Cleanup", GAME_MEMBER(SquadronLaunchTask_Cleanup)},
};
extern "C" const x32::Fn k3a_007F0F80 = GAME_MEMBER(ObserverMember_Initialize); extern "C" void k3_007F0F80(x32::Cpu& c) { k3a_007F0F80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
