// xnetwork656670e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork656670e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork656670e {
namespace {
// 656670
SessionMessageA9* SessionMessageA9_Construct(SessionMessageA9* self, s32 arg1, s32 arg2) {
    exe::SessionMessage_ConstructBase(self, 169);
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_1C = 0;
    self->field_20 = arg1;
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessageA9;
    self->field_24 = u8(arg2);
    return self;
}

// 6566C0
s32 SessionMessage169_IsType(s32 arg1) {
    if (arg1 != 169 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 67D6B0
void WideString_AssignZ(WideString* self, u16* to) {
    const s32 value = addressOf(to + 1);
    auto* p = to;
    for (;;) {
        auto* p2 = p + 1;
        if (*p == 0) {
            exe::STL_WString_AssignN(self, to, s32(addressOf(p2)) - value >> 1);
            return;
        }
        p = p2;
    }
}

// 687320
void MultiMenu_Deactivate_Thunk(MultiMenu* self) {
    exe::FrontEndManager_Deactivate(self);
}

// 6878D0
s32 InterfaceManager_RequestCount(InterfaceManager* self) {
    const s32 value_5C = self->field_5C;
    if (value_5C != 0) return self->field_60 - value_5C >> 2;
    return 0;
}

// 687C00
void Singleton_Destroy() {
    if (g_F8894C) {
        auto* manager = exe::SingletonLifetime_GetManager();
        auto* child_10 = manager->field_10.get();
        if (child_10) {
            call(imported(kImport_EnterCriticalSection), 0, {child_10});
            ++child_10->field_18;
        }
        if (g_F8894C) {
            auto* manager2 = exe::SingletonLifetime_GetManager();
            exe::SingletonLifetime_Unregister(manager2, g_F8894C);
            auto* object_8 = g_F8894C.get();
            if (object_8) callVirtual(object_8, 0, {1});
            g_F8894C.address = 0;
        }
        if (child_10) {
            --child_10->field_18;
            call(imported(kImport_LeaveCriticalSection), 0, {child_10});
        }
    }
}

// 6882A0
void MultiMenu_ClosePauseInterface(MultiMenu* self) {
    exe::GuiManager_SetEnabled(exe::GuiManager_GetOrCreate(self), 0);
    exe::MultiMenu_PopRequestInterface(self);
    callVirtual(self, 3 /* Thunk */);
    callVirtual(g_E198C4.get(), 2);
}

// 688310
void function_688310() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 6883B0
OnlinePlayerInfo* OnlinePlayerInfo_Assign(OnlinePlayerInfo* self, Object_13* source) {
    exe::LegacySboString_AssignSubstring(self, source, 0, -1);
    self->field_20 = source->field_20;
    self->field_24 = source->field_24;
    self->field_28 = source->field_28;
    self->field_29 = source->field_29;
    self->field_2A = source->field_2A;
    self->field_2B = source->field_2B;
    self->field_2C = source->field_2C;
    self->field_30 = source->field_30;
    self->field_34 = source->field_34;
    self->field_38 = source->field_38;
    self->field_39 = source->field_39;
    self->field_3A = source->field_3A;
    self->field_3B = source->field_3B;
    return self;
}

// 6887E0
MultiMenu* MultiMenu_Construct(MultiMenu* self) {
    exe::FrontEndManager_ConstructBase(self);
    self->table = kTable_MultiMenu;
    self->field_58.field_4 = 0;
    self->field_58.field_8 = 0;
    self->field_64 = 0;
    return self;
}

// 688AD0
void MultiMenu_PushRequestInterfaceLogged(MultiMenu* self, s32 id) {
    Object_14 local{};
    local.field_0 = id;
    const s32 value_0 = local.field_0;
    const s32 entry_E08CD8 = table_E08CD8[value_0];
    exe::function_4254B0(entry_E08CD8, kText_GVMultiMenu_PushRequestInterface_req_s_s, table_E08CD8[self->board], entry_E08CD8);
    local.field_0 = self->board;
    exe::function_688830(&self->field_58, &local);
    exe::FrontEndManager_PushInterfaceRequest(self, value_0, 0);
}

// 688B20
void MultiMenu_PopRequestInterfaceUpTo(MultiMenu* self, s32 arg1) {
    exe::function_4254B0_0(table_E08CD8[arg1]);
    const s32 value_4 = self->field_4;
    exe::function_4254B0_0(table_E08CD8[self->board]);
    Object_14 local{};
    local.field_0 = self->board;
    auto* object = &self->field_58;
    exe::function_688830(object, &local);
    exe::FrontEndManager_PushInterfaceRequest(self, value_4, 0);
    for (;;) {
        const s32 value_42 = object->field_4;
        if (value_42 == 0 || object->field_8 - value_42 >> 2 == 0) break;
        const s32 value_8 = object->field_8;
        local.field_4 = value_8;
        s32* p = pointer<s32>(value_8 - 4);
        if (*p == arg1) break;
        exe::MultiMenu_PopRequestInterface(self);
    }
    const s32 value_43 = object->field_4;
    if (value_43 != 0 && object->field_8 - value_43 >> 2 != 0) {
        exe::MultiMenu_PopRequestInterface(self);
    }
    else {
        exe::FrontEndManager_PushInterfaceRequest(self, 15, 0);
    }
    if (callVirtual<bool>(g_F8A2FC.get(), 36)) callVirtual(g_F8A2FC.get(), 35);
    if (arg1 != 20) {
        if (callVirtual<bool>(g_F8A2FC.get(), 96)) callVirtual(g_F8A2FC.get(), 92, {1});
        exe::Session_SetMode(g_E188A8 + 7920, 0);
    }
    g_E08700 = 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_SessionMessageA9_Construct), "auto_network", "SessionMessageA9_Construct", GAME_MEMBER(SessionMessageA9_Construct)},
    {EXE_ROW(fn::network::SessionMessage169_IsType), "auto_network", "SessionMessage169_IsType", GAME_STDCALL(SessionMessage169_IsType)},
    {EXE_ROW(fn::other::BSP_WideString_AssignZ_0067d6b0), "auto_network", "WideString_AssignZ", GAME_MEMBER(WideString_AssignZ)},
    {EXE_ROW(fn::network::MultiMenu_Deactivate_Thunk), "auto_network", "MultiMenu_Deactivate_Thunk", GAME_MEMBER(MultiMenu_Deactivate_Thunk)},
    {EXE_ROW(fn::other::BSP_InterfaceManager_RequestCount), "auto_network", "InterfaceManager_RequestCount", GAME_MEMBER(InterfaceManager_RequestCount)},
    {EXE_ROW(fn::app::BSP_Singleton_Destroy_00f8894c), "auto_network", "Singleton_Destroy", GAME_STDCALL(Singleton_Destroy)},
    {EXE_ROW(fn::hud::BSP_MultiMenu_ClosePauseInterface), "auto_network", "MultiMenu_ClosePauseInterface", GAME_MEMBER(MultiMenu_ClosePauseInterface)},
    {EXE_ROW(fn::network::fn_688310), "auto_network", "function_688310", GAME_STDCALL(function_688310)},
    {EXE_ROW(fn::other::BSP_OnlinePlayerInfo_Assign), "auto_network", "OnlinePlayerInfo_Assign", GAME_MEMBER(OnlinePlayerInfo_Assign)},
    {EXE_ROW(fn::hud::BSP_MultiMenu_Construct), "auto_network", "MultiMenu_Construct", GAME_MEMBER(MultiMenu_Construct)},
    {EXE_ROW(fn::menu::pushNetworkScreen), "auto_network", "MultiMenu_PushRequestInterfaceLogged", GAME_MEMBER(MultiMenu_PushRequestInterfaceLogged)},
    {EXE_ROW(fn::hud::BSP_MultiMenu_PopRequestInterfaceUpTo), "auto_network", "MultiMenu_PopRequestInterfaceUpTo", GAME_MEMBER(MultiMenu_PopRequestInterfaceUpTo)},
};
extern "C" const x32::Fn k3a_00687C00 = GAME_STDCALL(Singleton_Destroy); extern "C" void k3_00687C00(x32::Cpu& c) { k3a_00687C00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00656670 = GAME_MEMBER(SessionMessageA9_Construct); extern "C" void k3_00656670(x32::Cpu& c) { k3a_00656670(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0067D6B0 = GAME_MEMBER(WideString_AssignZ); extern "C" void k3_0067D6B0(x32::Cpu& c) { k3a_0067D6B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006882A0 = GAME_MEMBER(MultiMenu_ClosePauseInterface); extern "C" void k3_006882A0(x32::Cpu& c) { k3a_006882A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00688310 = GAME_STDCALL(function_688310); extern "C" void k3_00688310(x32::Cpu& c) { k3a_00688310(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006883B0 = GAME_MEMBER(OnlinePlayerInfo_Assign); extern "C" void k3_006883B0(x32::Cpu& c) { k3a_006883B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006887E0 = GAME_MEMBER(MultiMenu_Construct); extern "C" void k3_006887E0(x32::Cpu& c) { k3a_006887E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00688AD0 = GAME_MEMBER(MultiMenu_PushRequestInterfaceLogged); extern "C" void k3_00688AD0(x32::Cpu& c) { k3a_00688AD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00688B20 = GAME_MEMBER(MultiMenu_PopRequestInterfaceUpTo); extern "C" void k3_00688B20(x32::Cpu& c) { k3a_00688B20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006878D0 = GAME_MEMBER(InterfaceManager_RequestCount); extern "C" void k3_006878D0(x32::Cpu& c) { k3a_006878D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
