// xnetwork4bb8a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork4bb8a0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout4bb8a0e {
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


x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_Game_SessionLocalSideCheck), "auto_network", "Game_SessionLocalSideCheck", GAME_MEMBER(Game_SessionLocalSideCheck)},
    {EXE_ROW(fn::network::BSP_MultiplayerInterface_ApplyPendingSize), "auto_network", "MultiplayerInterface_ApplyPendingSize", GAME_MEMBER(MultiplayerInterface_ApplyPendingSize)},
    {EXE_ROW(fn::render::BSP_Game_ReleaseSessionRenderResources), "auto_network", "Game_ReleaseSessionRenderResources", GAME_MEMBER(Game_ReleaseSessionRenderResources)},
    {EXE_ROW(fn::app::BSP_GameSingleton_00f87440_Destroy), "auto_network", "GameSingleton_00f87440_Destroy", GAME_STDCALL(GameSingleton_00f87440_Destroy)},
    {EXE_ROW(fn::app::BSP_Singleton_Destroy_00f8753c), "auto_network", "Singleton_Destroy", GAME_STDCALL(Singleton_Destroy)},
};
extern "C" const x32::Fn k3a_004BDF50 = GAME_MEMBER(MultiplayerInterface_ApplyPendingSize); extern "C" void k3_004BDF50(x32::Cpu& c) { k3a_004BDF50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C0EF0 = GAME_STDCALL(Singleton_Destroy); extern "C" void k3_004C0EF0(x32::Cpu& c) { k3a_004C0EF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004BB8A0 = GAME_MEMBER(Game_SessionLocalSideCheck); extern "C" void k3_004BB8A0(x32::Cpu& c) { k3a_004BB8A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004BFD70 = GAME_MEMBER(Game_ReleaseSessionRenderResources); extern "C" void k3_004BFD70(x32::Cpu& c) { k3a_004BFD70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C0E40 = GAME_STDCALL(GameSingleton_00f87440_Destroy); extern "C" void k3_004C0E40(x32::Cpu& c) { k3a_004C0E40(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
