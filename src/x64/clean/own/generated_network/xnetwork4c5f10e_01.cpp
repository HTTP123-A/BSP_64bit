// xnetwork4c5f10e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork4c5f10e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork4c5f10e {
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

// 4C6090
Object_3* function_4C6090(s32 arg1, s32 arg2, s32 arg3) {
    auto* allocate2 = as<Object_3>(allocate(64u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    void* p2 = &allocate2->field_8;
    if (p2) std::memcpy(p2, pointer<void>(arg3), 56u);
    return allocate2;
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

// 4CAA90
// to polish: block left with break
void OnlineStats_UpdateWrite(OnlineStats* self) {
    if (self->field_22DD != 0) {
        auto* p = &self->field_7038;
        if (self->field_7038 != 997) {
            struct { Object_8 part; u8 rest[4]; } local_{};
            Object_8& local = local_.part;
            Object_9* object_9{};
            do {
                exe::function_A4D42E(p, &local, 0);
                const s32 result = exe::function_A4D422(p);
                exe::function_4254B0(result, kText_ONLINE_Update_Stats_Write_Status_code_x, local.field_0, result);
                const s32 value_0 = local.field_0;
                self->field_22DD = 0;
                object_9 = g_F8A2FC.get();
                if (value_0 == 0) {
                    if (object_9->field_2208 == 0) break;
                    auto* object = &object_9->field_2200;
                    exe::function_4C4CC0(object, &local.field_4, object, object->field_4->field_0);
                    object_9 = g_F8A2FC.get();
                }
                if (object_9->field_2208 != 0) {
                    auto* child_4 = object_9->field_2200.field_4.get();
                    auto* child_0 = child_4->field_0.get();
                    if (child_0 == child_4) object_9 = g_F8A2FC.get();
                    const s32 value_2208 = object_9->field_2208;
                    std::memcpy(&local.field_34, &child_0->field_8, 56u);
                    exe::function_4254B0_2(object_9, kText_ONLINE_WriteStats_userleft_d, value_2208);
                    const s32 value_50 = local.field_50;
                    const s32 value_54 = local.field_54;
                    const s32 value_5C = local.field_5C;
                    const s32 value_4C = local.field_4C;
                    const s32 value_48 = local.field_48;
                    const s32 value_44 = local.field_44;
                    const s32 value_40 = local.field_40;
                    const s32 value_3C = local.field_3C;
                    const s32 value_34 = local.field_34;
                    exe::OnlineStats_WriteSessionStats(self, value_34, value_3C, value_40, value_44, value_48, value_4C, value_5C, value_54, value_50, local.field_58, local.field_60, local.field_64);
                    return;
                }
            } while (false);
            exe::function_4254B0_1(object_9, kText_ONLINE_WriteStats_kaput);
            if (self->field_1FE4 == 2) {
                exe::Session_SendMessageToSecondaryFirstPeer(&self->field_1EF0, exe::SessionMessageE4_BuildSessionManager(&local.field_C, g_E188A8->field_18C8, 4));
                exe::SessionMessageE4_Destruct(&local.field_C);
            }
        }
    }
}

// 4CC390
LocalisedEntry* LocalisedEntry_CopyConstruct(LocalisedEntry* self, Object_15* object) {
    self->flag00 = object->field_0;
    self->field_4 = object->field_4;
    exe::WideString_CopyConstruct(&self->length, &object->field_8);
    self->values = object->field_10;
    self->field_14 = object->field_14;
    std::memcpy(&self->field_18, &object->field_18, 32u);
    std::memcpy(&self->field_38, &object->field_38, 32u);
    self->field_58 = object->field_58;
    self->field_5C = object->field_5C;
    return self;
}

// 4CC7A0
s32 function_4CC7A0(s32 i, s32 arg2, s32 arg3) {
    const s32 value = (arg2 - i) / 96;
    const s32 value2 = value * 96 + arg3;
    const s32 value3 = arg3 - i;
    for (; i != arg2; i += 96) exe::LocalisedEntry_Assign(i + value3, i);
    return value2;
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

// 4CE210
void function_4CE210(LocalisedEntry* localisedEntry, LocalisedEntry* localisedEntry2, s32 arg3) {
    for (; localisedEntry != localisedEntry2; ++localisedEntry) exe::LocalisedEntry_Assign(localisedEntry, arg3);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_SessionMessageE4_Destruct), "auto_network", "SessionMessageE4_Destruct", enter_4C5F10},
    {EXE_ROW(fn::network::SessionMessageE4_IsId), "auto_network", "SessionMessageE4_IsId", GAME_STDCALL(SessionMessageE4_IsId)},
    {EXE_ROW(fn::network::fn_4C6090), "auto_network", "function_4C6090", GAME_STDCALL(function_4C6090)},
    {EXE_ROW(fn::network::SessionMessageE4_Write), "auto_network", "SessionMessageE4_Write", GAME_MEMBER(SessionMessageE4_Write)},
    {EXE_ROW(fn::network::BSP_SessionMessageE4_BuildSessionManager), "auto_network", "SessionMessageE4_BuildSessionManager", GAME_MEMBER(SessionMessageE4_BuildSessionManager)},
    {EXE_ROW(fn::other::BSP_OnlineStats_UpdateWrite), "auto_network", "OnlineStats_UpdateWrite", GAME_MEMBER(OnlineStats_UpdateWrite)},
    {EXE_ROW(fn::other::BSP_LocalisedEntry_CopyConstruct), "auto_network", "LocalisedEntry_CopyConstruct", GAME_MEMBER(LocalisedEntry_CopyConstruct)},
    {EXE_ROW(fn::network::fn_4CC7A0), "auto_network", "function_4CC7A0", GAME_CDECL(function_4CC7A0)},
    {EXE_ROW(fn::mission::leaveSession), "auto_network", "Game_LeaveSession", GAME_MEMBER(Game_LeaveSession)},
    {EXE_ROW(fn::network::fn_4CE1E0), "auto_network", "function_4CE1E0", GAME_CDECL(function_4CE1E0)},
    {EXE_ROW(fn::network::fn_4CE210), "auto_network", "function_4CE210", GAME_CDECL(function_4CE210)},
};
extern "C" const x32::Fn k3a_004C5F10 = enter_4C5F10; extern "C" void k3_004C5F10(x32::Cpu& c) { k3a_004C5F10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C6090 = GAME_STDCALL(function_4C6090); extern "C" void k3_004C6090(x32::Cpu& c) { k3a_004C6090(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C9780 = GAME_MEMBER(SessionMessageE4_BuildSessionManager); extern "C" void k3_004C9780(x32::Cpu& c) { k3a_004C9780(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CAA90 = GAME_MEMBER(OnlineStats_UpdateWrite); extern "C" void k3_004CAA90(x32::Cpu& c) { k3a_004CAA90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CC390 = GAME_MEMBER(LocalisedEntry_CopyConstruct); extern "C" void k3_004CC390(x32::Cpu& c) { k3a_004CC390(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CC7A0 = GAME_CDECL(function_4CC7A0); extern "C" void k3_004CC7A0(x32::Cpu& c) { k3a_004CC7A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CCCC0 = GAME_MEMBER(Game_LeaveSession); extern "C" void k3_004CCCC0(x32::Cpu& c) { k3a_004CCCC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CE1E0 = GAME_CDECL(function_4CE1E0); extern "C" void k3_004CE1E0(x32::Cpu& c) { k3a_004CE1E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CE210 = GAME_CDECL(function_4CE210); extern "C" void k3_004CE210(x32::Cpu& c) { k3a_004CE210(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
