#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h4d87b0_types.h"

namespace game::h4d87b0 {
constexpr u32 kText_notEnoughPlayers = game::exe::var::text::ingame_multi_notenoughplayer;   // "ingame.multi_notenoughplayer"
constexpr u32 kText_empty = game::exe::var::strings::empty;
inline Ref<Game>& g_game = global<Ref<Game>>(game::exe::var::theGame);
inline u8& g_surrenderReported = global<u8>(game::exe::var::data::data_E188BD);
inline float& g_endTime = global<float>(game::exe::var::data::data_E18B40);
inline u8& g_endPlanned = global<u8>(game::exe::var::data::data_E18B44);
inline float& g_time = global<float>(game::exe::var::gameTime);
inline Ref<Session>& g_session = global<Ref<Session>>(game::exe::var::networkSession);
namespace exe {
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return callVia<MenuPromptScreen*>(k3_00425D10, game::exe::fn::mission::promptScreen, self); }
inline bool ParticipantSlot_IsActive(Word self) { return callVia<bool>(k3_004B5530, game::exe::fn::other::BSP_ParticipantSlot_IsActive, self); }
inline s32 Game_CountActiveParticipantsBySide(Word self, Word a1, Word a2) { return callVia<s32>(k3_004BB770, game::exe::fn::other::BSP_Game_CountActiveParticipantsBySide, self, {a1, a2}); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, game::exe::fn::session::gameMode, self); }
inline s32 Game_EndScene(Word self, Word a1) { return callVia<s32>(k3_004D7970, game::exe::fn::units::endScene, self, {a1}); }
inline s32 MenuPromptScreen_DismissAll(Word self) { return callVia<s32>(k3_00530650, game::exe::fn::hud::BSP_MenuPromptScreen_DismissAll, self); }
inline s32 NarrativeList_ReplaceAll(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00734E50, game::exe::fn::narrativeList::replaceAll, self, {a1, a2, a3}); }
inline s32 WarningManager_DispatchSurrenderChannel(Word self, Word a1) { return callVia<s32>(k3_00982990, game::exe::fn::render::BSP_WarningManager_DispatchSurrenderChannel, self, {a1}); }
}
}
