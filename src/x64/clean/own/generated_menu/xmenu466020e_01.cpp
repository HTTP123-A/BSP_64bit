// xmenu466020e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu466020e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu466020e {
namespace {
// 466020
MovieAction* MovieAction_FOV_Construct(MovieAction* self, float x1) {
    exe::MovieAction_ConstructBase(self, x1);
    self->vtable = kTable_MovieAction;
    self->type = 18;
    return self;
}

// 466050
MovieAction* MovieAction_FOVNow_Construct(MovieAction* self, float x1) {
    exe::MovieAction_ConstructBase(self, x1);
    self->vtable = kTable_MovieAction_;
    self->type = 22;
    return self;
}

// 466080
MovieAction* MovieAction_BlackOut_Construct(MovieAction* self, float x1) {
    exe::MovieAction_ConstructBase(self, x1);
    self->vtable = kTable_MovieAction__;
    self->type = 19;
    return self;
}

// 4660B0
void MovieAction_BlackOut_Run(MovieAction* self, u32) {
    String string{};
    string.construct(pointer<char>(game::exe::var::strings::empty));
    exe::HudNarrativeScreen_ArmBlackoutFade(g_E198C4->hudNarrativeScreen_A4, self->num, self->field_24, &string);
    string.destroy();
}

// 4661C0
MovieAction* MovieAction_DontMove_Construct(MovieAction* self, float x1) {
    exe::MovieAction_ConstructBase(self, x1);
    self->vtable = kTable_MovieAction___;
    self->type = 21;
    return self;
}

// 4661F0
MovieAction* MovieAction_SetGear_Construct(MovieAction* self, float x1) {
    exe::MovieAction_ConstructBase(self, x1);
    self->vtable = kText__0JF;
    self->type = 23;
    return self;
}

// 466220
MovieAction* MovieAction_CameraShake_Construct(MovieAction* self, float x1) {
    exe::MovieAction_ConstructBase(self, x1);
    self->vtable = kTable_MovieAction____;
    self->type = 24;
    return self;
}

// 466250
MovieAction* MovieAction_Binocular_Construct(MovieAction* self, float x1) {
    exe::MovieAction_ConstructBase(self, x1);
    self->vtable = kText_LF;
    self->type = 25;
    return self;
}

// 466280
MovieAction* MovieAction_TakeOffHack_Construct(MovieAction* self, float x1) {
    exe::MovieAction_ConstructBase(self, x1);
    self->vtable = kText_pMF;
    self->type = 26;
    return self;
}

// 4662E0
MovieAction* MovieAction_MoveToPoint_Construct(MovieAction* self, float x1) {
    exe::MovieAction_ConstructBase(self, x1);
    self->vtable = kTable_MovieAction_____;
    self->type = 28;
    return self;
}

// 466310
MovieAction* MovieAction_WideBlackBars_Construct(MovieAction* self, float x1) {
    exe::MovieAction_ConstructBase(self, x1);
    self->vtable = kTable_MovieAction______;
    self->type = 29;
    return self;
}

// 4B46B0
void AllocatorList_TrimAll() {
    auto* object_4 = g_E188B4.get();
    while (object_4) {
        callVirtual(object_4, 0);
        object_4 = object_4->field_8.get();
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_MovieAction_FOV_Construct), "auto_menu", "MovieAction_FOV_Construct", GAME_MEMBER(MovieAction_FOV_Construct)},
    {EXE_ROW(fn::menu::MovieAction_FOVNow_Construct), "auto_menu", "MovieAction_FOVNow_Construct", GAME_MEMBER(MovieAction_FOVNow_Construct)},
    {EXE_ROW(fn::menu::MovieAction_BlackOut_Construct), "auto_menu", "MovieAction_BlackOut_Construct", GAME_MEMBER(MovieAction_BlackOut_Construct)},
    {EXE_ROW(fn::menu::MovieAction_BlackOut_Run), "auto_menu", "MovieAction_BlackOut_Run", GAME_MEMBER(MovieAction_BlackOut_Run)},
    {EXE_ROW(fn::menu::MovieAction_DontMove_Construct), "auto_menu", "MovieAction_DontMove_Construct", GAME_MEMBER(MovieAction_DontMove_Construct)},
    {EXE_ROW(fn::menu::MovieAction_SetGear_Construct), "auto_menu", "MovieAction_SetGear_Construct", GAME_MEMBER(MovieAction_SetGear_Construct)},
    {EXE_ROW(fn::menu::MovieAction_CameraShake_Construct), "auto_menu", "MovieAction_CameraShake_Construct", GAME_MEMBER(MovieAction_CameraShake_Construct)},
    {EXE_ROW(fn::menu::MovieAction_Binocular_Construct), "auto_menu", "MovieAction_Binocular_Construct", GAME_MEMBER(MovieAction_Binocular_Construct)},
    {EXE_ROW(fn::menu::MovieAction_TakeOffHack_Construct), "auto_menu", "MovieAction_TakeOffHack_Construct", GAME_MEMBER(MovieAction_TakeOffHack_Construct)},
    {EXE_ROW(fn::menu::MovieAction_MoveToPoint_Construct), "auto_menu", "MovieAction_MoveToPoint_Construct", GAME_MEMBER(MovieAction_MoveToPoint_Construct)},
    {EXE_ROW(fn::menu::MovieAction_WideBlackBars_Construct), "auto_menu", "MovieAction_WideBlackBars_Construct", GAME_MEMBER(MovieAction_WideBlackBars_Construct)},
    {EXE_ROW(fn::other::BSP_AllocatorList_TrimAll), "auto_menu", "AllocatorList_TrimAll", GAME_STDCALL(AllocatorList_TrimAll)},
};
extern "C" const x32::Fn k3a_004B46B0 = GAME_STDCALL(AllocatorList_TrimAll); extern "C" void k3_004B46B0(x32::Cpu& c) { k3a_004B46B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
