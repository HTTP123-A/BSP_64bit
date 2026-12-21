// xnetwork993b20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork993b20e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout993b20e {
namespace {
// 993C90
void function_993C90(Object_1* self) {
    auto* xLiveStatsBlock_8 = self->xLiveStatsBlock_8.get();
    auto* xLiveStatsBlock_4 = self->xLiveStatsBlock_4.get();
    XLiveStatsBlock xLiveStatsBlock{};
    exe::function_993B70(self, &xLiveStatsBlock, self, xLiveStatsBlock_4, self, xLiveStatsBlock_8);
}

// 994080
XLiveStatsBlock* XLiveStatsBlock_Construct(XLiveStatsBlock* self) {
    self->vtable00.address = addressOf(pointer<Object_1>(kTable_XLiveStatsBlock));
    self->field_20 = 15u;
    self->field_1C = 0;
    self->field_C = 0;
    self->field_34 = 0;
    self->field_38 = 0;
    self->field_40 = 0;
    self->field_41 = 0;
    self->field_42 = 1;
    self->field_43 = 0;
    self->field_50.sessionRecord_4.address = 0;
    self->field_50.field_8 = 0;
    self->field_50.field_C = 0;
    self->field_64.xLiveStatsBlock_4.address = 0;
    self->field_64.xLiveStatsBlock_8.address = 0;
    self->field_64.xLiveStatsBlock_C.address = 0;
    self->field_4C = 0;
    self->field_4D = 0;
    self->field_60 = 2;
    return self;
}

// 994100
bool XLiveSystem_IsLiveMode(XLiveStatsBlock* self) {
    return self->field_60 == 0;
}

// 994110
bool XLiveSystem_IsSystemLinkMode(XLiveStatsBlock* self) {
    return self->field_60 == 1;
}

// 994120
s32 XLiveSystem_SetNetworkMode(XLiveStatsBlock* self, s32 mode) {
    self->field_60 = mode;
    return mode;
}

// 994130
void XLiveSystemBase_SetString_Slot18(XLiveStatsBlock* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, u32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14, s32 arg15, s32 arg16) {
    Object_9& local = argumentObject<Object_9>(1);
    exe::OnlinePlayerInfo_Assign(&self->field_8, &local);
    if (local.field_18 >= 16u) exe::free(local.field_4);
}

// 994180
void XLiveStatsBlock_Destruct(XLiveStatsBlock* self) {
    self->vtable00.address = addressOf(pointer<Object_1>(kTable_XLiveStatsBlock));
    auto* xLiveStatsBlock_4 = self->field_64.xLiveStatsBlock_4.get();
    auto* object = &self->field_64;
    if (xLiveStatsBlock_4) {
        exe::function_993990(xLiveStatsBlock_4, object->xLiveStatsBlock_8, object, self);
        exe::free(object->xLiveStatsBlock_4);
    }
    object->xLiveStatsBlock_4.address = 0;
    object->xLiveStatsBlock_8.address = 0;
    object->xLiveStatsBlock_C.address = 0;
    auto* sessionRecord_4 = self->field_50.sessionRecord_4.get();
    auto* object2 = &self->field_50;
    if (sessionRecord_4) {
        exe::SessionRecord_DestroyRange(sessionRecord_4, object2->field_8, object2, self);
        exe::free(object2->sessionRecord_4);
    }
    object2->sessionRecord_4.address = 0;
    object2->field_8 = 0;
    object2->field_C = 0;
    if (self->field_20 >= 16u) exe::free(at<s32>(self, 12));
    self->field_1C = 0;
    self->field_20 = 15u;
    self->field_C = 0;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::fn_993C90), "auto_network", "function_993C90", GAME_MEMBER(function_993C90)},
    {EXE_ROW(fn::network::BSP_XLiveStatsBlock_Construct), "auto_network", "XLiveStatsBlock_Construct", GAME_MEMBER(XLiveStatsBlock_Construct)},
    {EXE_ROW(fn::network::XLiveSystem_IsLiveMode), "auto_network", "XLiveSystem_IsLiveMode", GAME_MEMBER(XLiveSystem_IsLiveMode)},
    {EXE_ROW(fn::network::XLiveSystem_IsSystemLinkMode), "auto_network", "XLiveSystem_IsSystemLinkMode", GAME_MEMBER(XLiveSystem_IsSystemLinkMode)},
    {EXE_ROW(fn::network::XLiveSystem_SetNetworkMode), "auto_network", "XLiveSystem_SetNetworkMode", GAME_MEMBER(XLiveSystem_SetNetworkMode)},
    {EXE_ROW(fn::network::XLiveSystemBase_SetString_Slot18), "auto_network", "XLiveSystemBase_SetString_Slot18", GAME_MEMBER(XLiveSystemBase_SetString_Slot18)},
    {EXE_ROW(fn::network::BSP_XLiveStatsBlock_Destruct), "auto_network", "XLiveStatsBlock_Destruct", GAME_MEMBER(XLiveStatsBlock_Destruct)},
};
extern "C" const x32::Fn k3a_00993C90 = GAME_MEMBER(function_993C90); extern "C" void k3_00993C90(x32::Cpu& c) { k3a_00993C90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00994180 = GAME_MEMBER(XLiveStatsBlock_Destruct); extern "C" void k3_00994180(x32::Cpu& c) { k3a_00994180(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00994080 = GAME_MEMBER(XLiveStatsBlock_Construct); extern "C" void k3_00994080(x32::Cpu& c) { k3a_00994080(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
