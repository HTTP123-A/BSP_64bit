#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h4d87b0_types.h"

namespace game::h4d87b0 {
constexpr u32 kText_notEnoughPlayers = 0xCE7A78;   // "ingame.multi_notenoughplayer"
constexpr u32 kText_empty = 0xCE3A0C;
inline Ref<Game>& g_game = global<Ref<Game>>(0xE188A8);
inline u8& g_surrenderReported = global<u8>(0xE188BD);
inline float& g_endTime = global<float>(0xE18B40);
inline u8& g_endPlanned = global<u8>(0xE18B44);
inline float& g_time = global<float>(0xF876A4);
inline Ref<Session>& g_session = global<Ref<Session>>(0xF8A2FC);
namespace exe {
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return call<MenuPromptScreen*>(0x425D10, self); }
inline bool ParticipantSlot_IsActive(Word self) { return call<bool>(0x4B5530, self); }
inline s32 Game_CountActiveParticipantsBySide(Word self, Word a1, Word a2) { return callVia<s32>(k3_004BB770, 0x4BB770, self, {a1, a2}); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, 0x4BCA50, self); }
inline s32 Game_EndScene(Word self, Word a1) { return call<s32>(0x4D7970, self, {a1}); }
inline s32 MenuPromptScreen_DismissAll(Word self) { return call<s32>(0x530650, self); }
inline s32 NarrativeList_ReplaceAll(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00734E50, 0x734E50, self, {a1, a2, a3}); }
inline s32 WarningManager_DispatchSurrenderChannel(Word self, Word a1) { return call<s32>(0x982990, self, {a1}); }
}
}
