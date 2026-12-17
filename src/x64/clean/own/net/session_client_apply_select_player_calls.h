#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "session_client_apply_select_player_types.h"

namespace game::net_session_client_apply_select_player {
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<Object_4>& g_E198AC = global<Ref<Object_4>>(game::exe::var::menus::main);
inline Ref<MenuManager>& g_E198B4 = global<Ref<MenuManager>>(game::exe::var::menus::network);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD1510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, self, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 Game_SetLocalPlayerSlot(Word self, Word a1) { return callVia<s32>(k3_004B4740, game::exe::fn::other::BSP_Game_SetLocalPlayerSlot, self, {a1}); }
inline s32 Game_BindParticipantRecordToSlot(Word self, Word a1, Word a2) { return callVia<s32>(k3_004BB630, game::exe::fn::other::BSP_Game_BindParticipantRecordToSlot, self, {a1, a2}); }
inline s32 Game_RestoreMissionParticipantRecord(Word self, Word a1) { return callVia<s32>(k3_004BB660, game::exe::fn::script::BSP_Game_RestoreMissionParticipantRecord, self, {a1}); }
inline s32 TacticalLibraryScreen_Leave(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_TacticalLibraryScreen_Leave, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MultiGameLobby_OnLocalSlotChanged(Word self) { return callVia<s32>(k3_005D9D60, game::exe::fn::network::BSP_MultiGameLobby_OnLocalSlotChanged, self); }
inline bool MenuManager_HasScreen(Word self, Word a1, Word a2) { return callVia<bool>(k3_00687860, game::exe::fn::hud::BSP_MenuManager_HasScreen, self, {a1, a2}); }
}
}
