// xnetwork5d4910e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork5d4910e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork5d4910e {
namespace {
// 5D4910
bool LobbySlotSwap_HasPair(LobbySlotSwap* self) {
    if (self->field_2F0 != -1 && self->field_2F4 != -1) return true;
    return false;
}

// 5D49E0
// to polish: 2 places without a name
void LobbySettings_CopyStoredOptions(LobbySettings* self) {
    auto* object = as<Object_3>(advance(self, -0xE1955C));
    auto* object2 = pointer<Object_4>(game::exe::var::data::data_E1955C);
    for (;;) {
        object2->field_0 = at<s32>(object, s32(addressOf(object2)));
        object2 = advance(object2, 4);
        if (s32(addressOf(object2)) >= s32(game::exe::var::data::data_E19594)) return;
    }
}

// 5D50E0
u8 SessionRecord_GetFlag274(SessionRecord* self) {
    return self->field_274;
}

// 5D5160
s32 function_5D5160(Object_6* self) {
    const s32 value_2E4 = self->field_2E4;
    const s32 value_2F0 = self->field_2F0;
    return self->field_2E4 + value_2F0 * 36;
}

// 5D51F0
bool MultiLobby_IsLocalSlotValid() {
    auto* game2 = g_E188A8.get();
    if (game2->localSlot >= 0) {
        const s32 players = game2->players[8].address;
        if (players >= 0 && players <= 7) return true;
    }
    return false;
}

// 5D5220
bool MultiLobby_IsLocalPlayerReady() {
    auto* game2 = g_E188A8.get();
    if (game2->localSlot >= 0) {
        const s32 players = game2->players[8].address;
        if (players >= 0 && players <= 7 && game2->players[players]->field_C != 0) return true;
    }
    return false;
}

// 5D5260
bool Lobby_CountUnreadyPlayers() {
    auto* game2 = g_E188A8.get();
    auto* object = &game2->field_751;
    s32 value = 0;
    s32 value2 = 0;
    do {
        if (at<u8>(object, -1) != 0 && object->field_0 == 0) {
            ++value;
            if (object->field_3 == 0) return false;
        }
        ++value2;
        object = advance(object, 280);
    } while (value2 < 8);
    if (value < 2 && game2->paused == 0) return false;
    if (exe::Game_GetEffectiveGameMode(game2) != 7u) {
        s32 local{};
        s32 local2{};
        exe::Game_CountActiveParticipantsBySide(g_E188A8, &local, &local2);
        if (local <= 0 || local2 <= 0) return false;
    }
    return true;
}

// 5D5340
// to polish: 10 places without a name
void MultiGameLobby_ResetSlotsOnEnter() {
    if (callVirtual<bool>(g_F8A2FC.get(), 102) && g_F8A2FC->field_4D != 0) {
        s32 value = 0;
        do {
            exe::Session_RequestSlotAiEnable(&g_E188A8->session, value, 0);
            ++value;
        } while (value < 8);
    }
    else if (exe::Game_GetEffectiveGameMode(g_E188A8) <= 3u) {
        auto* game2 = g_E188A8.get();
        Object_11 local{};
        at<u16>(&local, 0) = 0;
        local.field_2 = 0;
        auto* object = &game2->field_751;
        s32 value2 = 2;
        for (;;) {
            if (at<u8>(object, -1) != 0 && object->field_0 == 0) at<u8>(&local, object->field_1F) = 1;
            if (object->field_117 != 0 && object->field_118 == 0) at<u8>(&local, object->field_137) = 1;
            if (object->field_22F != 0 && object->field_230 == 0) at<u8>(&local, object->field_24F) = 1;
            if (object->field_347 != 0 && object->field_348 == 0) at<u8>(&local, object->field_367) = 1;
            object = advance(object, 1120);
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
        s32 value4 = 6348;
        s32 value5 = 0;
        for (;;) {
            Object_13* object2 = pointer<Object_13>(at<s32>(game2, value4));
            auto* session = &game2->session;
            if (at<u8>(&local, object2->field_28) == 0) {
                exe::Session_RequestSlotAiEnable(session, value5, 1);
                at<u8>(&local, object2->field_28) = 1;
            }
            else {
                exe::Session_RequestSlotAiEnable(session, value5, 0);
            }
            value4 += 4;
            ++value5;
            if (value4 >= 6380) break;
            game2 = g_E188A8.get();
        }
    }
}

// 5D5490
bool MultiGameLobby_IsSettingsOpen(MultiGameLobby* self) {
    if (callVirtual<bool>(self->field_18.get(), 14) && self->field_228->field_85 != 0) return true;
    return false;
}

// 5D5500
// to polish: 5 places without a name
LobbySettings* LobbySettings_MenuRowForSlot(LobbySettings* self) {
    if (self == pointer<LobbySettings>(0x1)) return nullptr;
    const u32 effectiveGameMode = exe::Game_GetEffectiveGameMode(g_E188A8);
    if (effectiveGameMode > 3u) {
        if (effectiveGameMode == 4u) {
            void* p = as<void>(advance(self, -4));
            switch (s32(addressOf(p))) {
            case 0: {
                return pointer<LobbySettings>(0x1);
            }
            case 2: {
                return pointer<LobbySettings>(0x2);
            }
            case 5: {
                return pointer<LobbySettings>(0x3);
            }
            case 7: {
                return pointer<LobbySettings>(0x4);
            }
            case 8: {
                return pointer<LobbySettings>(0x5);
            }
            case 9:
                break;
            default: {
                return pointer<LobbySettings>(0xFFFFFFFF);
            }
            }
        }
        else {
            if (effectiveGameMode == 5u || effectiveGameMode == 6u) {
                auto* object = as<Object_16>(advance(self, -11));
                if (self == pointer<LobbySettings>(0xB)) return pointer<LobbySettings>(0x1);
                void* p2 = as<void>(advance(object, -1));
                if (object == pointer<Object_16>(0x1)) return pointer<LobbySettings>(0x2);
                if (p2 != pointer<void>(0x1)) return pointer<LobbySettings>(0xFFFFFFFF);
                return pointer<LobbySettings>(0x3);
            }
            if (effectiveGameMode != 7u) return pointer<LobbySettings>(0xFFFFFFFF);
            void* p3 = as<void>(advance(self, -6));
            switch (s32(addressOf(p3))) {
            case 0: {
                return pointer<LobbySettings>(0x1);
            }
            case 2: {
                return pointer<LobbySettings>(0x2);
            }
            case 5: {
                return pointer<LobbySettings>(0x3);
            }
            case 6: {
                return pointer<LobbySettings>(0x4);
            }
            case 7: {
                return pointer<LobbySettings>(0x5);
            }
            default: {
                return pointer<LobbySettings>(0xFFFFFFFF);
            }
            }
        }
    }
    else {
        void* p4 = as<void>(advance(self, -3));
        switch (s32(addressOf(p4))) {
        case 0: {
            return pointer<LobbySettings>(0x1);
        }
        case 2: {
            return pointer<LobbySettings>(0x2);
        }
        case 4: {
            return pointer<LobbySettings>(0x3);
        }
        case 5: {
            return pointer<LobbySettings>(0x4);
        }
        case 7: {
            return pointer<LobbySettings>(0x5);
        }
        case 8:
            break;
        case 9: {
            return pointer<LobbySettings>(0x7);
        }
        case 10: {
            return pointer<LobbySettings>(0x8);
        }
        default: {
            return pointer<LobbySettings>(0xFFFFFFFF);
        }
        }
    }
    return pointer<LobbySettings>(0x6);
}

// 5D5630
LobbySettings* LobbySettings_SlotForMenuRow(LobbySettings* self) {
    LobbySettings* lobbySettings = nullptr;
    for (;;) {
        if (exe::LobbySettings_MenuRowForSlot(lobbySettings) == self) return lobbySettings;
        lobbySettings = advance(lobbySettings, 1);
        if (s32(addressOf(lobbySettings)) >= 14) return pointer<LobbySettings>(0xFFFFFFFF);
    }
}

// 5D5790
// to polish: block left with break
void MultiGameLobbyScreen_RefreshLocalReady(MultiGameLobbyScreen* self) {
    s32 value{};
    do {
        auto* game2 = g_E188A8.get();
        if (game2->localSlot >= 0) {
            const s32 players = game2->players[8].address;
            if (players >= 0 && players <= 7 && game2->players[players]->field_C != 0) {
                value = 1;
                break;
            }
        }
        value = 0;
    } while (false);
    self->field_281 = u8(value);
    if (g_E188A8->sessionMode == 2) self->field_280 = 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_LobbySlotSwap_HasPair), "auto_network", "LobbySlotSwap_HasPair", GAME_MEMBER(LobbySlotSwap_HasPair)},
    {EXE_ROW(fn::network::BSP_LobbySettings_CopyStoredOptions), "auto_network", "LobbySettings_CopyStoredOptions", GAME_MEMBER(LobbySettings_CopyStoredOptions)},
    {EXE_ROW(fn::network::SessionRecord_GetFlag274), "auto_network", "SessionRecord_GetFlag274", GAME_MEMBER(SessionRecord_GetFlag274)},
    {EXE_ROW(fn::network::fn_5D5160), "auto_network", "function_5D5160", GAME_MEMBER(function_5D5160)},
    {EXE_ROW(fn::network::BSP_MultiLobby_IsLocalSlotValid), "auto_network", "MultiLobby_IsLocalSlotValid", GAME_STDCALL(MultiLobby_IsLocalSlotValid)},
    {EXE_ROW(fn::network::BSP_MultiLobby_IsLocalPlayerReady), "auto_network", "MultiLobby_IsLocalPlayerReady", GAME_STDCALL(MultiLobby_IsLocalPlayerReady)},
    {EXE_ROW(fn::network::BSP_Lobby_CountUnreadyPlayers), "auto_network", "Lobby_CountUnreadyPlayers", GAME_STDCALL(Lobby_CountUnreadyPlayers)},
    {EXE_ROW(fn::network::BSP_MultiGameLobby_ResetSlotsOnEnter), "auto_network", "MultiGameLobby_ResetSlotsOnEnter", GAME_STDCALL(MultiGameLobby_ResetSlotsOnEnter)},
    {EXE_ROW(fn::network::BSP_MultiGameLobby_IsSettingsOpen), "auto_network", "MultiGameLobby_IsSettingsOpen", GAME_MEMBER(MultiGameLobby_IsSettingsOpen)},
    {EXE_ROW(fn::hud::BSP_LobbySettings_MenuRowForSlot), "auto_network", "LobbySettings_MenuRowForSlot", GAME_MEMBER(LobbySettings_MenuRowForSlot)},
    {EXE_ROW(fn::hud::BSP_LobbySettings_SlotForMenuRow), "auto_network", "LobbySettings_SlotForMenuRow", GAME_MEMBER(LobbySettings_SlotForMenuRow)},
    {EXE_ROW(fn::network::BSP_MultiGameLobbyScreen_RefreshLocalReady), "auto_network", "MultiGameLobbyScreen_RefreshLocalReady", GAME_MEMBER(MultiGameLobbyScreen_RefreshLocalReady)},
};
extern "C" const x32::Fn k3a_005D5260 = GAME_STDCALL(Lobby_CountUnreadyPlayers); extern "C" void k3_005D5260(x32::Cpu& c) { k3a_005D5260(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005D5160 = GAME_MEMBER(function_5D5160); extern "C" void k3_005D5160(x32::Cpu& c) { k3a_005D5160(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005D5340 = GAME_STDCALL(MultiGameLobby_ResetSlotsOnEnter); extern "C" void k3_005D5340(x32::Cpu& c) { k3a_005D5340(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005D5490 = GAME_MEMBER(MultiGameLobby_IsSettingsOpen); extern "C" void k3_005D5490(x32::Cpu& c) { k3a_005D5490(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005D5500 = GAME_MEMBER(LobbySettings_MenuRowForSlot); extern "C" void k3_005D5500(x32::Cpu& c) { k3a_005D5500(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005D5630 = GAME_MEMBER(LobbySettings_SlotForMenuRow); extern "C" void k3_005D5630(x32::Cpu& c) { k3a_005D5630(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005D4910 = GAME_MEMBER(LobbySlotSwap_HasPair); extern "C" void k3_005D4910(x32::Cpu& c) { k3a_005D4910(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005D49E0 = GAME_MEMBER(LobbySettings_CopyStoredOptions); extern "C" void k3_005D49E0(x32::Cpu& c) { k3a_005D49E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005D51F0 = GAME_STDCALL(MultiLobby_IsLocalSlotValid); extern "C" void k3_005D51F0(x32::Cpu& c) { k3a_005D51F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005D5220 = GAME_STDCALL(MultiLobby_IsLocalPlayerReady); extern "C" void k3_005D5220(x32::Cpu& c) { k3a_005D5220(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005D5790 = GAME_MEMBER(MultiGameLobbyScreen_RefreshLocalReady); extern "C" void k3_005D5790(x32::Cpu& c) { k3a_005D5790(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
