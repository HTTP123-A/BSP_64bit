// xnetwork4c5f10e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork4c5f10e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout4c5f10e {
namespace {
// 4C5F10
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_4C5F10(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = esi;
    esi = ecx;
    { const u8 left = memory<u8>(esi + 0x18), right = 3, result = u8(left - right); zero = result == 0; }
    memory<u32>(esi) = game::exe::var::text::bL;  // "`bL"
    if (!zero) goto at4C5F27;
    ecx = esi + 0x1C;
    enter(c, entry - 4, game::exe::fn::network::fn_4C0FD0, game::exe::fn::network::BSP_SessionMessageE4_Destruct + 0x17);
at4C5F27:
    ecx = esi + 0x1C;
    enter(c, entry - 4, game::exe::fn::other::fn_4C1F70, game::exe::fn::network::BSP_SessionMessageE4_Destruct + 0x1F);
    memory<u32>(esi) = game::exe::vtable::Message;
    esi = word4;
    c.esp = entry + 4; return;
}

// 4C5F10 typed name kept for callers in this unit
void SessionMessageE4_Destruct(SessionMessageE4* self) { callVia<u32>(enter_4C5F10, ::game::exe::fn::network::BSP_SessionMessageE4_Destruct, self, {}); }   // lane F 17.12: forwards to the plain form at 4C5F10 (direct), one path; typed text in tools/_retired/laneF_gen

// 4C5F40
bool SessionMessageE4_IsId(s32 id) {
    return id == 228;
}

// 4C60E0
void SessionMessageE4_Write(SessionMessageE4* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteByteBits(bitCursor, self->field_18, 3);
    if (self->field_18 != 3) {
        exe::BitCursor_WriteByteBits(bitCursor, self->field_19, 4);
        return;
    }
    exe::BitCursor_WriteByteBits(bitCursor, part<u8>(self->field_1C.field_8, 0), 8);
    auto* object = &self->field_1C;
    auto* child_0 = self->field_1C.field_4->field_0.get();
    for (;;) {
        auto* child_4 = object->field_4.get();
        if (child_0 == child_4) return;
        exe::BitCursor_WriteQword(bitCursor, child_0->field_10, child_0->field_14);
        exe::BitCursor_WriteSignedDwordBits(bitCursor, child_0->field_18, 32);
        exe::BitCursor_WriteSignedDwordBits(bitCursor, child_0->field_1C, 32);
        exe::BitCursor_WriteBoolean(bitCursor, child_0->field_20);
        exe::BitCursor_WriteSignedDwordBits(bitCursor, child_0->field_24, 32);
        exe::BitCursor_WriteSignedDwordBits(bitCursor, child_0->field_28, 32);
        exe::BitCursor_WriteSignedDwordBits(bitCursor, child_0->field_2C, 32);
        exe::BitCursor_WriteSignedDwordBits(bitCursor, child_0->field_30, 32);
        exe::BitCursor_WriteSignedDwordBits(bitCursor, child_0->field_34, 32);
        exe::BitCursor_WriteSignedDwordBits(bitCursor, child_0->field_38, 32);
        child_0 = child_0->field_0.get();
    }
}

// 4C9780
SessionMessageE4* SessionMessageE4_BuildSessionManager(SessionMessageE4* self, s32 arg1, s32 arg2) {
    exe::SessionMessage_ConstructBase(self, 228);
    self->field_4 = 1;
    self->field_19 = u8(arg1);
    auto* object = &self->field_1C;
    self->field_0 = kText_bL;
    self->field_18 = u8(arg2);
    object->field_4.address = addressOf(exe::function_4C1F50());
    object->field_8 = 0;
    return self;
}

// 4CCCC0
void Game_LeaveSession(Game* self) {
    if (self->sessionMode != 0) exe::Session_SetMode(&self->session, 0);
    auto* object_17 = g_E18678.get();
    if (object_17) {
        callVirtual(object_17, 0, {1});
        g_E18678.address = 0;
    }
    auto* object_18 = g_E1867C.get();
    if (object_18) {
        callVirtual(object_18, 0, {1});
        g_E1867C.address = 0;
    }
    exe::GameClassRegistry_ClearGlobals();
    auto* child_19C8 = self->field_19C8.get();
    if (child_19C8) {
        callVirtual(child_19C8, 3, {1});
        self->field_19C8.address = 0;
    }
    auto* awardRegistry = g_E19900.get();
    if (awardRegistry) {
        exe::AwardRegistry_DestroyActualStorage(awardRegistry);
        exe::free(awardRegistry);
        g_E19900.address = 0;
    }
    auto* object_21 = g_E18DB0.get();
    if (object_21) {
        callVirtual(object_21, 3, {1});
        g_E18DB0.address = 0;
    }
    auto* object_22 = g_E19698.get();
    if (object_22) {
        callVirtual(object_22, 3, {1});
        g_E19698.address = 0;
    }
    auto* object_23 = g_E1930C.get();
    if (object_23) {
        callVirtual(object_23, 3, {1});
        g_E1930C.address = 0;
    }
    auto* scoring = self->scoring.get();
    if (scoring) {
        callVirtual(scoring, 0, {1});
        self->scoring.address = 0;
    }
    auto* child_21D8 = self->field_21D8.get();
    if (child_21D8) {
        callVirtual(child_21D8, 0, {1});
        self->field_21D8.address = 0;
    }
    const s32 value_7188 = self->field_7188;
    if (value_7188 != 0) {
        as<String>(pointer<void>(value_7188 + 20))->destroy();
        exe::free(value_7188);
        self->field_7188 = 0;
    }
    exe::GameSingleton_00f87440_Destroy(0);
    exe::Singleton_Destroy(0);
    self->field_719C = 0;
    auto* manager = exe::SingletonLifetime_GetManager();
    exe::SingletonLifetime_Unregister(manager, g_F8A304);
    auto* object_27 = g_F8A304.get();
    if (object_27) {
        callVirtual(object_27, 0, {1});
        g_F8A304.address = 0;
    }
    exe::AllocationStats_LogStartupReport(kText_After_GGame_deinit);
}

// 4CE1E0
void function_4CE1E0(s32 arg1, s32 arg2, s32 arg3) {
    exe::function_4CC7A0(arg1, arg2, arg3);
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_SessionMessageE4_Destruct), "auto_network", "SessionMessageE4_Destruct", enter_4C5F10},
    {EXE_ROW(fn::network::SessionMessageE4_IsId), "auto_network", "SessionMessageE4_IsId", GAME_STDCALL(SessionMessageE4_IsId)},
    {EXE_ROW(fn::network::SessionMessageE4_Write), "auto_network", "SessionMessageE4_Write", GAME_MEMBER(SessionMessageE4_Write)},
    {EXE_ROW(fn::network::BSP_SessionMessageE4_BuildSessionManager), "auto_network", "SessionMessageE4_BuildSessionManager", GAME_MEMBER(SessionMessageE4_BuildSessionManager)},
    {EXE_ROW(fn::mission::leaveSession), "auto_network", "Game_LeaveSession", GAME_MEMBER(Game_LeaveSession)},
    {EXE_ROW(fn::network::fn_4CE1E0), "auto_network", "function_4CE1E0", GAME_CDECL(function_4CE1E0)},
};
extern "C" const x32::Fn k3a_004C5F10 = enter_4C5F10; extern "C" void k3_004C5F10(x32::Cpu& c) { k3a_004C5F10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C9780 = GAME_MEMBER(SessionMessageE4_BuildSessionManager); extern "C" void k3_004C9780(x32::Cpu& c) { k3a_004C9780(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CCCC0 = GAME_MEMBER(Game_LeaveSession); extern "C" void k3_004CCCC0(x32::Cpu& c) { k3a_004CCCC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CE1E0 = GAME_CDECL(function_4CE1E0); extern "C" void k3_004CE1E0(x32::Cpu& c) { k3a_004CE1E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
