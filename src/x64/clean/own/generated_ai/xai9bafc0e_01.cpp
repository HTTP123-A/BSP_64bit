// xai9bafc0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9bafc0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9bafc0e {
namespace {
// 9BAFC0
BotTaskPullUp* BotTaskPullUp_Construct(BotTaskPullUp* self, s32 arg1, s32 arg2) {
    const s32 constructBase = exe::BotTask_ConstructBase(self, arg1, 15);
    self->field_3F8 = arg2;
    auto* entityPose_2F4 = self->entityPose_2F4.get();
    self->field_0 = kTable_BotTaskPullUp;
    if (entityPose_2F4->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_2F4, constructBase);
    const float x = entityPose_2F4->field_100 - 2.5e+02f;
    if (x > 0.0f) {
        const float x2 = x / 1e+01f / callVirtualFloat(self->entityPose_2F4.get(), 14);
        const float x3 = !(x2 > 1.0f) ? (!(-1.0f > x2) ? std::acos(x2) : 3.1415927f) : 0.0f;
        self->field_400 = -0.0f - x3;
    }
    else {
        self->field_400 = self->field_2F8->field_1EC;
    }
    auto* entityPose_2F42 = self->entityPose_2F4.get();
    const float x_C64 = entityPose_2F42->field_C64;
    float x_400 = self->field_400;
    if (x_C64 > x_400) x_400 = x_C64;
    self->field_3FC = x_400;
    const bool yes = entityPose_2F42->field_C64 > self->field_400;
    self->field_404 = yes;
    return self;
}

// 9BB150
s32 BotTaskPullUp_GetName() {
    return kText_pullup;
}

// 9BB170
void BotTaskConditioned_DestructBodyThunk(BotTaskConditioned* self) {
    exe::BotTaskConditioned_DestructBody(self);
}

// 9BB180
BotTaskPullUp* BotTaskPullUp_ConstructFromStream(BotTaskPullUp* self, s32 arg1, Object_5* object) {
    exe::BotTaskConditioned_ConstructFromStream(self, arg1, object);
    self->field_0 = kTable_BotTaskPullUp;
    callVirtual(object, 4, {0, kText_safePitch, 2, &self->field_400});
    callVirtual(object, 4, {0, kText_refPitch, 2, &self->field_3FC});
    callVirtual(object, 4, {0, kText_started, 3, &self->field_404});
    return self;
}

// 9BB2C0
s32 BotTaskTightTurn_GetRobotsRow() {
    return s32(game::exe::var::data::data_F8A4B8);
}

// 9BB2D0
s32 BotTaskTightTurn_GetName() {
    return kText_tightturn;
}

// 9BB2F0
BotTaskTightTurn* BotTaskTightTurn_ConstructFromStream(BotTaskTightTurn* self, s32 arg1, Object_5* object) {
    exe::BotTaskPullUp_ConstructFromStream(self, arg1, object);
    self->field_0 = kTable_BotTaskTightTurn;
    callVirtual(object, 4, {0, kText_left, 3, &self->field_408});
    return self;
}

// 9BB640
BotTaskLeaveAlone* BotTaskLeaveAlone_Construct(BotTaskLeaveAlone* self, s32 arg1, s32 arg2) {
    exe::BotTask_ConstructBase(self, arg1, 15);
    self->field_3F8 = arg2;
    self->field_0 = kTable_BotTaskLeaveAlone;
    self->field_3FC = 0;
    self->field_400 = 0;
    self->field_404 = 0;
    self->field_40C = 0;
    self->field_410 = 0;
    self->field_408 = 1.0f;
    self->field_414 = 0;
    return self;
}

// 9BB6A0
s32 BotTaskLeaveAlone_Slot5C() {
    return s32(game::exe::var::data::data_F8A4A8);
}

// 9BB6C0
bool BotTaskLeaveAlone_VSlot38_CountAbove10(BotTaskLeaveAlone* self) {
    return s16(self->field_414) > 10;
}

// 9BB6F0
s32 BotTaskLeaveAlone_GetName() {
    return kText_leavealone;
}

// 9BB710
BotTaskLeaveAlone* BotTaskLeaveAlone_ConstructFromStream(BotTaskLeaveAlone* self, s32 arg1, Object_5* object) {
    exe::BotTaskConditioned_ConstructFromStream(self, arg1, object);
    self->field_0 = kTable_BotTaskLeaveAlone;
    self->field_3FC = 0;
    self->field_400 = 0;
    self->field_404 = 0;
    self->field_40C = 0;
    self->field_410 = 0;
    self->field_408 = 1.0f;
    self->field_414 = 0;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BSP_BotTaskPullUp_Construct), "auto_ai", "BotTaskPullUp_Construct", GAME_MEMBER(BotTaskPullUp_Construct)},
    {EXE_ROW(fn::ai::BotTaskPullUp_GetName), "auto_ai", "BotTaskPullUp_GetName", GAME_STDCALL(BotTaskPullUp_GetName)},
    {EXE_ROW(fn::ai::BotTaskConditioned_DestructBodyThunk), "auto_ai", "BotTaskConditioned_DestructBodyThunk", GAME_MEMBER(BotTaskConditioned_DestructBodyThunk)},
    {EXE_ROW(fn::ai::BSP_BotTaskPullUp_ConstructFromStream), "auto_ai", "BotTaskPullUp_ConstructFromStream", GAME_MEMBER(BotTaskPullUp_ConstructFromStream)},
    {EXE_ROW(fn::ai::BotTaskTightTurn_GetRobotsRow), "auto_ai", "BotTaskTightTurn_GetRobotsRow", GAME_STDCALL(BotTaskTightTurn_GetRobotsRow)},
    {EXE_ROW(fn::ai::BotTaskTightTurn_GetName), "auto_ai", "BotTaskTightTurn_GetName", GAME_STDCALL(BotTaskTightTurn_GetName)},
    {EXE_ROW(fn::ai::BSP_BotTaskTightTurn_ConstructFromStream), "auto_ai", "BotTaskTightTurn_ConstructFromStream", GAME_MEMBER(BotTaskTightTurn_ConstructFromStream)},
    {EXE_ROW(fn::ai::BotTaskLeaveAlone_Construct), "auto_ai", "BotTaskLeaveAlone_Construct", GAME_MEMBER(BotTaskLeaveAlone_Construct)},
    {EXE_ROW(fn::ai::BotTaskLeaveAlone_Slot5C), "auto_ai", "BotTaskLeaveAlone_Slot5C", GAME_STDCALL(BotTaskLeaveAlone_Slot5C)},
    {EXE_ROW(fn::ai::BotTaskLeaveAlone_VSlot38_CountAbove10), "auto_ai", "BotTaskLeaveAlone_VSlot38_CountAbove10", GAME_MEMBER(BotTaskLeaveAlone_VSlot38_CountAbove10)},
    {EXE_ROW(fn::ai::BotTaskLeaveAlone_GetName), "auto_ai", "BotTaskLeaveAlone_GetName", GAME_STDCALL(BotTaskLeaveAlone_GetName)},
    {EXE_ROW(fn::ai::BSP_BotTaskLeaveAlone_ConstructFromStream), "auto_ai", "BotTaskLeaveAlone_ConstructFromStream", GAME_MEMBER(BotTaskLeaveAlone_ConstructFromStream)},
};
extern "C" const x32::Fn k3a_009BAFC0 = GAME_MEMBER(BotTaskPullUp_Construct); extern "C" void k3_009BAFC0(x32::Cpu& c) { k3a_009BAFC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009BB180 = GAME_MEMBER(BotTaskPullUp_ConstructFromStream); extern "C" void k3_009BB180(x32::Cpu& c) { k3a_009BB180(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009BB2F0 = GAME_MEMBER(BotTaskTightTurn_ConstructFromStream); extern "C" void k3_009BB2F0(x32::Cpu& c) { k3a_009BB2F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009BB710 = GAME_MEMBER(BotTaskLeaveAlone_ConstructFromStream); extern "C" void k3_009BB710(x32::Cpu& c) { k3a_009BB710(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
