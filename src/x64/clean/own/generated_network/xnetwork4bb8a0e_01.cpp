// xnetwork4bb8a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork4bb8a0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork4bb8a0e {
namespace {
// 4BB8A0
u8 Game_SessionLocalSideCheck(Game* self) {
    const s32 players = self->players[454];
    if (players != 0) {
        if (players == 1) return u8(players);
        if (g_E198C4 != 0 && players == 2) return exe::Game_ParticipantSideHasRoom(self, self->players[self->players[8]]);
    }
    return 0;
}

// 4BC6D0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_4BC6D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg7 = memory<u32>(entry + 0x1C), &arg6 = memory<u32>(entry + 0x18), &arg5 = memory<u32>(entry + 0x14), &arg4 = memory<u32>(entry + 0x10);
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word84 = memory<u32>(entry - 0x84);
    u32 &word88 = memory<u32>(entry - 0x88), &word8C = memory<u32>(entry - 0x8C), &word90 = memory<u32>(entry - 0x90), &word94 = memory<u32>(entry - 0x94);
    u32 &word98 = memory<u32>(entry - 0x98), &word9C = memory<u32>(entry - 0x9C), &wordA0 = memory<u32>(entry - 0xA0), &wordA4 = memory<u32>(entry - 0xA4);
    u32 &wordA8 = memory<u32>(entry - 0xA8), &wordAC = memory<u32>(entry - 0xAC), &wordB0 = memory<u32>(entry - 0xB0), &wordB4 = memory<u32>(entry - 0xB4);
    { const u8 left = part<u8>(arg7, 0), right = 0, result = u8(left - right); zero = result == 0; }
    word94 = esi;
    esi = ecx;
    if (zero) goto at4BC711;
    enter(c, entry - 0x94, game::exe::fn::other::BSP_Game_CreateFriendsEnumerator, game::exe::fn::network::Game_BeginLeaderboardRead + 0x18);  // Game_CreateFriendsEnumerator
    eax = arg6;
    ecx = arg5;
    edx = arg4;
    word98 = eax;
    word9C = ecx;
    wordA0 = edx;
    ecx = esi;
    enter(c, entry - 0xA0, game::exe::fn::other::BSP_Game_BeginFriendsLeaderboardRead, game::exe::fn::network::Game_BeginLeaderboardRead + 0x37);  // Game_BeginFriendsLeaderboardRead
    esi = word94;
    c.esp = entry + 0x20; return;
at4BC711:
    eax = memory<u32>(esi + 0x7054);
    if (eax == 0) goto at4BC72E;
    word98 = eax;
    enter(c, entry - 0x98, game::exe::fn::crt::free, game::exe::fn::network::Game_BeginLeaderboardRead + 0x51);  // _free_00bf6989
    memory<u32>(esi + 0x7054) = 0;
at4BC72E:
    eax = arg4;
    word88 = eax;
    eax = arg1;
    { const u32 result = u32(eax); zero = result == 0; }
    word84 = 0;
    if (zero) goto at4BC769;
    ecx = entry - 0x8C;
    word98 = ecx;
    edx = entry - 0x90;
    word9C = edx;
    ecx = entry - 0x88;
    wordA0 = ecx;
    wordA4 = 1;
    wordA8 = 0x11u;
    wordAC = eax;
    wordB0 = 0;
    enter(c, entry - 0xB0, game::exe::fn::network::fn_A4D410, game::exe::fn::network::Game_BeginLeaderboardRead + 0x97);
    goto at4BC793;
at4BC769:
    edx = entry - 0x8C;
    word98 = edx;
    edx = arg3;
    eax = entry - 0x90;
    word9C = eax;
    eax = arg2;
    ecx = entry - 0x88;
    wordA0 = ecx;
    wordA4 = 1;
    wordA8 = 0x11u;
    wordAC = edx;
    wordB0 = eax;
    wordB4 = 0;
    enter(c, entry - 0xB4, game::exe::fn::network::fn_A4D40A, game::exe::fn::network::Game_BeginLeaderboardRead + 0xC3);
at4BC793:
    ecx = word90;
    word98 = ecx;
    enter(c, entry - 0x98, game::exe::fn::memory::takeBytes, game::exe::fn::network::Game_BeginLeaderboardRead + 0xCD);  // operator_new
    edx = word90;
    memory<u32>(esi + 0x7054) = eax;
    ecx = 0;
    eax = esi + 0x7038;
    memory<u32>(eax) = ecx;
    memory<u32>(eax + 4) = ecx;
    memory<u32>(eax + 8) = ecx;
    memory<u32>(eax + 0xC) = ecx;
    word98 = eax;
    memory<u32>(eax + 0x10) = ecx;
    word9C = ecx;
    memory<u32>(eax + 0x14) = ecx;
    memory<u32>(eax + 0x18) = ecx;
    eax = memory<u32>(esi + 0x7054);
    ecx = word8C;
    wordA0 = edx;
    wordA4 = eax;
    wordA8 = ecx;
    enter(c, entry - 0xA8, game::exe::fn::mission::fn_A4D3F8, game::exe::fn::network::Game_BeginLeaderboardRead + 0x10A);
    memory<u32>(esi + 0x7058) = 2;
    esi = word94;
    c.esp = entry + 0x20; return;
}


// 4BC7F0
void Game_CancelLeaderboardRead(Game* self) {
    exe::function_A4D416(&self->field_7038);
    const s32 value_7054 = self->field_7054;
    if (value_7054 != 0) {
        exe::free(value_7054);
        self->field_7054 = 0;
    }
    self->request = 0;
}

// 4BCD20
s32 function_4BCD20(Object_4* self, s32 arg1) {
    const s32 value_4 = self->field_4;
    return arg1 * 96 + self->field_4;
}

// 4BDF50
void MultiplayerInterface_ApplyPendingSize(MultiplayerInterface* self) {
    const s32 value_20 = self->field_20;
    if (self->field_4 != value_20 || self->field_1C != self->field_38) callVirtual(self, 4, {value_20, self->field_38});
}

// 4BFD70
// to polish: 2 places without a name
void Game_ReleaseSessionRenderResources(Game* self) {
    exe::RenderResources_ResetRemapTextures(g_F8D39C);
    callVirtual(g_F8D394.get(), 73);
    if (self->mission) {
        s32 value = 3420;
        do {
            auto* mission = self->mission.get();
            Object_7* object = pointer<Object_7>(at<s32>(mission, value));
            auto* p = as<s32>(&mission->items_0[value]);
            if (object) {
                letGo(object);
                *p = 0;
            }
            value += 20;
            *p = 0;
        } while (value < 3480);
    }
}

// 4C04C0
// to polish: 7 places without a name, block left with break
void OnlineStats_WriteSessionStats(OnlineStats* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 result, s32 arg7, s32 arg8, s32 arg9, u32, s32 arg11, s32 arg12) {
    if (self->field_22DD == 0) {
        Object_11 local{};
        local.items_0[0] = 13;
        local.items_0[1] = 14;
        Object_12 local2{};
        local2.field_0 = 0x2000008e;
        local2.field_4 = 15;
        local2.field_8 = 16;
        local2.field_C = 0x2000009d;
        local2.field_10 = 17;
        local2.field_14 = 18;
        local2.field_18 = 0x20000081;
        local2.field_1C = 0;
        local2.field_20 = 0;
        local2.field_24 = 0;
        local2.field_28 = 11;
        local2.field_2C = 12;
        local2.field_30 = 0x20000091;
        local2.field_34 = 9;
        local2.field_38 = 10;
        local2.field_3C = 0x20000092;
        local2.field_40 = 7;
        local2.field_44 = 8;
        local2.field_48 = 0x20000083;
        local2.field_4C = 5;
        local2.field_50 = 6;
        local2.field_54 = 0x20000082;
        const u64 activeXuid = exe::XenonSystemManager_GetActiveXuid(g_F8ABE8);
        auto* global_E19458 = g_E19458.get();
        u32 i = 0u;
        s32 value = 0;
        for (; global_E19458 && i < u32(g_E1945C - s32(addressOf(global_E19458)) >> 2); ++i) {
            if (global_E19458[i] == arg4) value = 1;
        }
        s32 value2{};
        do {
            if (u8(value) != 0) {
                auto* object_13 = g_F8A2FC.get();
                if (object_13 && callVirtual<bool>(object_13, 102)) {
                    if (u8(result) == 0) {
                        if (arg2 != s32(u32(activeXuid)) || arg3 != s32(u32(activeXuid >> 32))) {
                            value2 = 0;
                            break;
                        }
                        value2 = 0;
                    }
                    else {
                        auto* p = &self->field_2270;
                        *p = 0x1000800a;
                        self->field_2280 = arg9;
                        self->field_2278 = 1;
                        self->field_2288 = 0x1000800b;
                        self->field_2298 = arg8;
                        self->field_2290 = 1;
                        self->field_22A4 = 2;
                        self->field_22A0 = -65536;
                        self->field_22A8.address = addressOf(p);
                        value2 = 1;
                    }
                    if (arg11 > 0) {
                        self->field_2258 = at<s32>(&local2, arg5 * 12);
                        self->field_226C = arg11 >> 31;
                        self->field_2268 = arg11;
                        self->field_2260 = 2;
                        at<s32>(self, (value2 * 3 + 2217) * 4) = 1;
                        auto* object = as<Object_10>(advance(self, value2 * 12));
                        object->field_22A8.address = addressOf(&self->field_2258);
                        const s32 value_0 = local.items_0[(u8(result) != 0) + arg5 * 3];
                        object->field_22A0 = value_0;
                        ++value2;
                    }
                    if (arg12 > 0) {
                        self->field_2238 = arg12;
                        self->field_223C = arg12 >> 31;
                        auto* p2 = &self->field_2228;
                        *p2 = 0x20000084;
                        self->field_2230 = 2;
                        at<s32>(self, (value2 * 3 + 2217) * 4) = 1;
                        auto* object2 = as<Object_10>(advance(self, value2 * 12));
                        object2->field_22A0 = 4;
                        object2->field_22A8.address = addressOf(p2);
                        ++value2;
                    }
                    if (arg7 <= 0) break;
                    self->field_2220 = arg7;
                    self->field_2224 = arg7 >> 31;
                    auto* p3 = &self->field_2210;
                    *p3 = 0x200000bc;
                    self->field_2218 = 2;
                    at<s32>(self, (value2 * 3 + 2217) * 4) = 1;
                    auto* object3 = as<Object_10>(advance(self, value2 * 12));
                    object3->field_22A8.address = addressOf(p3);
                    object3->field_22A0 = 1;
                    ++value2;
                    break;
                }
            }
            const bool yes = u32(arg4 - 1) <= 13u;
            if (arg11 == 0) {
                value2 = 0;
            }
            else {
                auto* p4 = &self->field_2240;
                self->field_2248 = 2;
                *p4 = (yes ? -15 : 0) + 0x2000008f;
                self->field_2250 = arg11;
                self->field_2254 = arg11 >> 31;
                self->field_22A8.address = addressOf(p4);
                self->field_22A4 = 1;
                self->field_22A0 = (yes ? -1 : 0) + 3;
                value2 = 1;
            }
        } while (false);
        auto* object4 = &self->field_7038;
        object4->field_0 = 0;
        object4->field_4 = 0;
        object4->field_8 = 0;
        object4->field_C = 0;
        object4->field_10 = 0;
        object4->field_14 = 0;
        object4->field_18 = 0;
        if (value2 == 0) {
            object4->field_0 = 0;
        }
        else {
            result = exe::function_A4D428(arg1, arg2, arg3, value2, &self->field_22A0, part<s32>(self->items_0, 8164) != 0 ? object4 : nullptr);
        }
        if (result != 997) exe::function_A4D422(0);
        if (part<s32>(self->items_0, 8164) != 0) self->field_22DD = 1;
    }
}

// 4C0E40
void GameSingleton_00f87440_Destroy() {
    if (g_F87440) {
        auto* manager = exe::SingletonLifetime_GetManager();
        auto* child_10 = manager->field_10.get();
        if (child_10) {
            call(imported(kImport_EnterCriticalSection), 0, {child_10});
            ++child_10->field_18;
        }
        if (g_F87440) {
            auto* manager2 = exe::SingletonLifetime_GetManager();
            exe::SingletonLifetime_Unregister(manager2, g_F87440);
            auto* object_16 = g_F87440.get();
            if (object_16) callVirtual(object_16, 0, {1});
            g_F87440.address = 0;
        }
        if (child_10) {
            --child_10->field_18;
            call(imported(kImport_LeaveCriticalSection), 0, {child_10});
        }
    }
}

// 4C0EF0
void Singleton_Destroy() {
    if (g_F8753C) {
        auto* manager = exe::SingletonLifetime_GetManager();
        auto* child_10 = manager->field_10.get();
        if (child_10) {
            call(imported(kImport_EnterCriticalSection), 0, {child_10});
            ++child_10->field_18;
        }
        if (g_F8753C) {
            auto* manager2 = exe::SingletonLifetime_GetManager();
            exe::SingletonLifetime_Unregister(manager2, g_F8753C);
            auto* object_16 = g_F8753C.get();
            if (object_16) callVirtual(object_16, 0, {1});
            g_F8753C.address = 0;
        }
        if (child_10) {
            --child_10->field_18;
            call(imported(kImport_LeaveCriticalSection), 0, {child_10});
        }
    }
}

// 4C0FD0
void function_4C0FD0(Object_17* self) {
    auto* child_4 = self->field_4.get();
    auto* child_0 = child_4->field_0.get();
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    self->field_8 = 0;
    if (child_0 != self->field_4.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            exe::free_BF65AC(child_0);
            if (child_02 == self->field_4.get()) break;
            child_0 = child_02;
        }
    }
}

// 4C3430
Object_20* TMPL_RefPtrRange_Copy(Ref<Object_19>* to, Ref<Object_19>* to2, Object_20* object) {
    for (; to != to2; ++to) {
        auto* to3 = (*to).get();
        auto* child_0 = object->field_0.get();
        if (child_0 != to3) {
            object->field_0.address = addressOf(to3);
            hold(to3);
            if (child_0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_0->field_4}) == 0) callVirtual(child_0, 0);
        }
        object = advance(object, 4);
    }
    return object;
}

// 4C5E20
WideString* WideString_Assign(WideString* self, WideString* src) {
    if (self != src) {
        exe::WideString_Resize(self, src->length, 1);
        if (src->length != 0) {
            auto* text2 = src->text.get();
            auto* text3 = self->text.get();
            s32 value_0{};
            do {
                value_0 = text2->field_0;
                text3->field_0 = u16(value_0);
                text2 = advance(text2, 2);
                text3 = advance(text3, 2);
            } while (u16(value_0) != 0);
        }
    }
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_Game_SessionLocalSideCheck), "auto_network", "Game_SessionLocalSideCheck", GAME_MEMBER(Game_SessionLocalSideCheck)},
    {EXE_ROW(fn::network::Game_BeginLeaderboardRead), "auto_network", "Game_BeginLeaderboardRead", enter_4BC6D0},
    {EXE_ROW(fn::other::BSP_Game_CancelLeaderboardRead), "auto_network", "Game_CancelLeaderboardRead", GAME_MEMBER(Game_CancelLeaderboardRead)},
    {EXE_ROW(fn::network::fn_4BCD20), "auto_network", "function_4BCD20", GAME_MEMBER(function_4BCD20)},
    {EXE_ROW(fn::network::BSP_MultiplayerInterface_ApplyPendingSize), "auto_network", "MultiplayerInterface_ApplyPendingSize", GAME_MEMBER(MultiplayerInterface_ApplyPendingSize)},
    {EXE_ROW(fn::render::BSP_Game_ReleaseSessionRenderResources), "auto_network", "Game_ReleaseSessionRenderResources", GAME_MEMBER(Game_ReleaseSessionRenderResources)},
    {EXE_ROW(fn::network::BSP_OnlineStats_WriteSessionStats), "auto_network", "OnlineStats_WriteSessionStats", GAME_MEMBER(OnlineStats_WriteSessionStats)},
    {EXE_ROW(fn::app::BSP_GameSingleton_00f87440_Destroy), "auto_network", "GameSingleton_00f87440_Destroy", GAME_STDCALL(GameSingleton_00f87440_Destroy)},
    {EXE_ROW(fn::app::BSP_Singleton_Destroy_00f8753c), "auto_network", "Singleton_Destroy", GAME_STDCALL(Singleton_Destroy)},
    {EXE_ROW(fn::network::fn_4C0FD0), "auto_network", "function_4C0FD0", GAME_MEMBER(function_4C0FD0)},
    {EXE_ROW(fn::other::TMPL_RefPtrRange_Copy), "auto_network", "TMPL_RefPtrRange_Copy", GAME_CDECL(TMPL_RefPtrRange_Copy)},
    {EXE_ROW(fn::menu::assignWide), "auto_network", "WideString_Assign", GAME_MEMBER(WideString_Assign)},
};
extern "C" const x32::Fn k3a_004BDF50 = GAME_MEMBER(MultiplayerInterface_ApplyPendingSize); extern "C" void k3_004BDF50(x32::Cpu& c) { k3a_004BDF50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C04C0 = GAME_MEMBER(OnlineStats_WriteSessionStats); extern "C" void k3_004C04C0(x32::Cpu& c) { k3a_004C04C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C0EF0 = GAME_STDCALL(Singleton_Destroy); extern "C" void k3_004C0EF0(x32::Cpu& c) { k3a_004C0EF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004BB8A0 = GAME_MEMBER(Game_SessionLocalSideCheck); extern "C" void k3_004BB8A0(x32::Cpu& c) { k3a_004BB8A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004BC7F0 = GAME_MEMBER(Game_CancelLeaderboardRead); extern "C" void k3_004BC7F0(x32::Cpu& c) { k3a_004BC7F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004BCD20 = GAME_MEMBER(function_4BCD20); extern "C" void k3_004BCD20(x32::Cpu& c) { k3a_004BCD20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004BFD70 = GAME_MEMBER(Game_ReleaseSessionRenderResources); extern "C" void k3_004BFD70(x32::Cpu& c) { k3a_004BFD70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C0E40 = GAME_STDCALL(GameSingleton_00f87440_Destroy); extern "C" void k3_004C0E40(x32::Cpu& c) { k3a_004C0E40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C0FD0 = GAME_MEMBER(function_4C0FD0); extern "C" void k3_004C0FD0(x32::Cpu& c) { k3a_004C0FD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C3430 = GAME_CDECL(TMPL_RefPtrRange_Copy); extern "C" void k3_004C3430(x32::Cpu& c) { k3a_004C3430(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C5E20 = GAME_MEMBER(WideString_Assign); extern "C" void k3_004C5E20(x32::Cpu& c) { k3a_004C5E20(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
