// xshared793560e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared793560e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xshared793560e {
namespace {
// 799580
void KeyframeEvent_DestructBase(KeyframeEvent* self) {
    self->kind = kTable_KeyframeEvent;
    self->field_4.destroy();
}

// 799680
KeyframeEvent* function_799680(KeyframeEvent* self, u32 arg1) {
    self->kind = kTable_KeyframeEvent;
    self->field_4.destroy();
    if (arg1 & 1) exe::free(self);
    return self;
}

// 799F30
void KeyframeEventNoParent_Destruct(KeyframeEventNoParent* self) {
    exe::TargetObserver_Destruct(&self->field_10);
    self->field_0 = kTable_KeyframeEvent;
    self->field_4.destroy();
}

// 79A120
void KeyframeEventSunk_Destruct(KeyframeEventSunk* self) {
    exe::TargetObserver_Destruct(&self->field_10);
    self->field_0 = kTable_KeyframeEvent;
    self->field_4.destroy();
}

// 79A340
s32 function_79A340(HudMovieCamera* self, s32 arg1) {
    self->field_3B8 = arg1;
    return arg1;
}

// 79A350
HudMovieCamera* function_79A350(HudMovieCamera* self, u32 arg1) {
    auto* hudMovieCamera = advance(self, -16);
    exe::HudMovieCamera_Destruct(hudMovieCamera);
    if (arg1 & 1) exe::free_BF6989(hudMovieCamera);
    return hudMovieCamera;
}

// 79A360
HudMovieCamera* function_79A360(HudMovieCamera* self, u32 arg1) {
    auto* hudMovieCamera = advance(self, -368);
    exe::HudMovieCamera_Destruct(hudMovieCamera);
    if (arg1 & 1) exe::free_BF6989(hudMovieCamera);
    return hudMovieCamera;
}

// 79A370
HudMovieCamera* function_79A370(HudMovieCamera* self, u32 arg1) {
    auto* hudMovieCamera = advance(self, -36);
    exe::HudMovieCamera_Destruct(hudMovieCamera);
    if (arg1 & 1) exe::free_BF6989(hudMovieCamera);
    return hudMovieCamera;
}

// 7AB9F0
s32 Paratrooper_GetTypeName() {
    return kText_Paratrooper;
}

// 7B05E0
float function_7B05E0(Object_7* self, s32 index) {
    return self->field_8.get()[index]->field_18;
}

// 7B32F0
UnitOwnerEntity* function_7B32F0(NetPath* self, u32 arg1) {
    auto* unitOwnerEntity = as<UnitOwnerEntity>(advance(self, -784));
    auto* point3PtrArray = &unitOwnerEntity->field_310;
    unitOwnerEntity->field_0 = kText_P4;
    unitOwnerEntity->field_10 = kTable_NetPath;
    unitOwnerEntity->field_24 = kTable_NetPath_;
    unitOwnerEntity->field_170 = kTable_NetPath__;
    unitOwnerEntity->field_1E4 = kTable_NetPath___;
    point3PtrArray->field_0 = kTable_NetPath____;
    point3PtrArray->field_0 = kText_x;
    exe::Point3PtrArray_Destruct(point3PtrArray);
    exe::UnitOwnerEntity_Destruct(unitOwnerEntity);
    if (arg1 & 1) exe::free_BF6989(unitOwnerEntity);
    return unitOwnerEntity;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::KeyframeEvent_DestructBase), "auto_mixed", "KeyframeEvent_DestructBase", GAME_MEMBER(KeyframeEvent_DestructBase)},
    {EXE_ROW(fn::mixed::function_799680), "auto_mixed", "function_799680", GAME_MEMBER(function_799680)},
    {EXE_ROW(fn::mixed::KeyframeEventNoParent_Destruct), "auto_mixed", "KeyframeEventNoParent_Destruct", GAME_MEMBER(KeyframeEventNoParent_Destruct)},
    {EXE_ROW(fn::mixed::KeyframeEventSunk_Destruct), "auto_mixed", "KeyframeEventSunk_Destruct", GAME_MEMBER(KeyframeEventSunk_Destruct)},
    {EXE_ROW(fn::mixed::function_79A340), "auto_mixed", "function_79A340", GAME_MEMBER(function_79A340)},
    {EXE_ROW(fn::mixed::function_79A350), "auto_mixed", "function_79A350", GAME_MEMBER(function_79A350)},
    {EXE_ROW(fn::mixed::function_79A360), "auto_mixed", "function_79A360", GAME_MEMBER(function_79A360)},
    {EXE_ROW(fn::mixed::function_79A370), "auto_mixed", "function_79A370", GAME_MEMBER(function_79A370)},
    {EXE_ROW(fn::mixed::Paratrooper_GetTypeName), "auto_mixed", "Paratrooper_GetTypeName", GAME_STDCALL(Paratrooper_GetTypeName)},
    {EXE_ROW(fn::shared::fn_7B05E0), "auto_mixed", "function_7B05E0", GAME_MEMBER(function_7B05E0)},
    {EXE_ROW(fn::mixed::function_7B32F0), "auto_mixed", "function_7B32F0", GAME_MEMBER(function_7B32F0)},
};
extern "C" const x32::Fn k3a_007B05E0 = GAME_MEMBER(function_7B05E0); extern "C" void k3_007B05E0(x32::Cpu& c) { k3a_007B05E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
