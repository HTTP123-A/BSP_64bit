#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h5d73a0_types.h"

namespace game::h5d73a0 {
constexpr u32 kText_globals_newplayer = game::exe::var::text::globals_newplayer_CF20CC;   // ".globals.newplayer"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<char>& g_E088F8 = global<Ref<char>>(game::exe::var::data::data_E088F8);                 // names of an open slot and of one that was just left
inline Ref<char>& g_E088FC = global<Ref<char>>(game::exe::var::data::data_E088FC);
inline Ref<char>* const table_E08940 = &global<Ref<char>>(game::exe::var::data::data_E08940);      // names of the skill levels
inline s32& g_E08958 = global<s32>(game::exe::var::data::data_E08958);
inline String& g_E195D4 = global<String>(game::exe::var::data::data_E195D4);
inline Color& g_E195DC = global<Color>(game::exe::var::data::data_E195DC);
inline u32& g_E195EC = global<u32>(game::exe::var::data::data_E195EC);
inline Color& g_E195F0 = global<Color>(game::exe::var::data::data_E195F0);
inline u32& g_E19600 = global<u32>(game::exe::var::data::data_E19600);
namespace exe {
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiWidget*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word text, Word resolve) { return callVia<s32>(k3_00ABAED0, game::exe::fn::widget::setTextSource, self, {text, resolve}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 FrontEnd_SetPlayerRankIconFrame(Word self, Word edx_) { return callRegistersVia<s32>(k3_00517CB0, game::exe::fn::hud::BSP_FrontEnd_SetPlayerRankIconFrame, self, edx_); }
inline s32 FrontEndFrame_SetFlag(Word side) { return callVia<s32>(k3_00518B90, game::exe::fn::app::BSP_FrontEndFrame_SetFlag, side); }
inline s32 SessionBrowserRow_UpdatePingIcons(Word self, Word a1) { return callVia<s32>(k3_00578580, game::exe::fn::hud::BSP_SessionBrowserRow_UpdatePingIcons, self, {a1}); }
inline bool VoiceMuteTable_IsMutedOneWay(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<bool>(k3_00778740, game::exe::fn::sound::BSP_VoiceMuteTable_IsMutedOneWay, self, {a1, a2, a3, a4}); }
inline float GamePeerRows_GetRowQuality(Word self, Word a1) { return callFloatVia(k3_00786010, game::exe::fn::network::BSP_GamePeerRows_GetRowQuality, self, {a1}); }
inline bool PlayerRecord_IsTalking(Word self) { return callVia<bool>(k3_007F74B0, game::exe::fn::other::BSP_PlayerRecord_IsTalking, self); }
}
}
