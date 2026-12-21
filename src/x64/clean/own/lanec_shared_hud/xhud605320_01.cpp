// xhud605320_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xhud605320_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xlayout605320 {
namespace {
// 606230
void HudPlaneEffectsScreen_CollectChildrenNoOp(u32) {

}

// 60C750
void HudScreenSlot40_Register(HudScreenSlot40* self) {
    exe::FrontEndScreen_Register(self);
}

// 60C760
void HudScreenSlot40_UpdateNoOp(u32) {

}

// 60C770
void HudScreenSlot40_EnterNoOp() {

}

// 60C780
Object_9* HudScreenSlot40_Exit(HudScreenSlot40* self) {
    auto* observer_20 = self->observer_20.get();
    if (observer_20) {
        exe::Observer_UnregisterPair(observer_20, &self->field_8);
        self->observer_20.address = 0;
    }
    auto* child_24 = self->field_24.get();
    if (child_24) {
        child_24 = exe::Observer_UnregisterPair(child_24->observer_7C, &self->field_8);
        self->field_24.address = 0;
    }
    auto* observer_1C = self->observer_1C.get();
    if (!observer_1C) return child_24;
    auto* unregisterPair = exe::Observer_UnregisterPair(observer_1C, &self->field_8);
    self->observer_1C.address = 0;
    return unregisterPair;
}

// 60D2C0
bool PleaseWaitScreen_IsSelfManaged() {
    return true;
}

// 60D560
s32 PleaseWaitScreen_CollectChildren(PleaseWaitScreen* self, s32 arg1) {
    return exe::function_4D6790(arg1, &self->background0c);
}

// 60D9F0
s32 HudScoringScreen_OnWidgetFocus0C(Object_11* object) {
    const s32 result = callVirtual<s32>(object, 23);
    if (result != 3) return result;
    const float x = object->field_D4 == 0 ? 1.0f : 0.5f;
    const s32 result2 = callVirtual<s32>(object, 19, {x});
    return result2;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::HudPlaneEffectsScreen_CollectChildrenNoOp), "lanec_shared_hud", "HudPlaneEffectsScreen_CollectChildrenNoOp", GAME_STDCALL(HudPlaneEffectsScreen_CollectChildrenNoOp)},
    {EXE_ROW(fn::network::HudScreenSlot40_Register), "lanec_shared_hud", "HudScreenSlot40_Register", GAME_MEMBER(HudScreenSlot40_Register)},
    {EXE_ROW(fn::network::HudScreenSlot40_UpdateNoOp), "lanec_shared_hud", "HudScreenSlot40_UpdateNoOp", GAME_STDCALL(HudScreenSlot40_UpdateNoOp)},
    {EXE_ROW(fn::network::HudScreenSlot40_EnterNoOp), "lanec_shared_hud", "HudScreenSlot40_EnterNoOp", GAME_STDCALL(HudScreenSlot40_EnterNoOp)},
    {EXE_ROW(fn::network::HudScreenSlot40_Exit), "lanec_shared_hud", "HudScreenSlot40_Exit", GAME_MEMBER(HudScreenSlot40_Exit)},
    {EXE_ROW(fn::network::PleaseWaitScreen_IsSelfManaged), "lanec_shared_hud", "PleaseWaitScreen_IsSelfManaged", GAME_STDCALL(PleaseWaitScreen_IsSelfManaged)},
    {EXE_ROW(fn::network::PleaseWaitScreen_CollectChildren), "lanec_shared_hud", "PleaseWaitScreen_CollectChildren", GAME_MEMBER(PleaseWaitScreen_CollectChildren)},
    {EXE_ROW(fn::network::HudScoringScreen_OnWidgetFocus0C), "lanec_shared_hud", "HudScoringScreen_OnWidgetFocus0C", GAME_STDCALL(HudScoringScreen_OnWidgetFocus0C)},
};
const bool installed = install(rows);
}  // namespace
}
