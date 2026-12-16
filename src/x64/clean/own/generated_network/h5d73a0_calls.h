#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h5d73a0_types.h"

namespace game::h5d73a0 {
constexpr u32 kText_globals_newplayer = 0xCF20CC;   // ".globals.newplayer"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<char>& g_E088F8 = global<Ref<char>>(0xE088F8);                 // names of an open slot and of one that was just left
inline Ref<char>& g_E088FC = global<Ref<char>>(0xE088FC);
inline Ref<char>* const table_E08940 = &global<Ref<char>>(0xE08940);      // names of the skill levels
inline s32& g_E08958 = global<s32>(0xE08958);
inline String& g_E195D4 = global<String>(0xE195D4);
inline Color& g_E195DC = global<Color>(0xE195DC);
inline u32& g_E195EC = global<u32>(0xE195EC);
inline Color& g_E195F0 = global<Color>(0xE195F0);
inline u32& g_E19600 = global<u32>(0xE19600);
namespace exe {
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiWidget*>(0xAA7E00, self, {a1, a2}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word text, Word resolve) { return call<s32>(0xABAED0, self, {text, resolve}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline s32 FrontEnd_SetPlayerRankIconFrame(Word self, Word edx_) { return callRegisters<s32>(0x517CB0, self, edx_); }
inline s32 FrontEndFrame_SetFlag(Word side) { return callVia<s32>(k3_00518B90, 0x518B90, side); }
inline s32 SessionBrowserRow_UpdatePingIcons(Word self, Word a1) { return callVia<s32>(k3_00578580, 0x578580, self, {a1}); }
inline bool VoiceMuteTable_IsMutedOneWay(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<bool>(k3_00778740, 0x778740, self, {a1, a2, a3, a4}); }
inline float GamePeerRows_GetRowQuality(Word self, Word a1) { return callFloatVia(k3_00786010, 0x786010, self, {a1}); }
inline bool PlayerRecord_IsTalking(Word self) { return call<bool>(0x7F74B0, self); }
}
}
