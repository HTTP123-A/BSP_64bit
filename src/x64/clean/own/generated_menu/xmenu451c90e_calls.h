// xmenu451c90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu451c90e_types.h"

namespace game::xmenu451c90e {
constexpr u32 kText_E = game::exe::var::rdata::rdata_CE4BC0;   // " 'E"
inline u8& g_E17BFA = global<u8>(game::exe::var::data::data_E17BFA);
inline Ref<Object_13>& g_E188A8 = global<Ref<Object_13>>(game::exe::var::theGame);
inline Ref<Object_7>& g_E198C4 = global<Ref<Object_7>>(game::exe::var::view);
inline Object_33& g_F87574 = global<Object_33>(game::exe::var::nowhere);
inline u8& g_F88989 = global<u8>(game::exe::var::data::subtitlesOn);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 PanelSequence_RequestVoice(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004483F0, game::exe::fn::sound::BSP_PanelSequence_RequestVoice, 0, {a1, a2, a3}); }
inline Object_18* PanelCharacterMap_AllocateEmptyNode() { return callVia<Object_18*>(k3_0044AB00, game::exe::fn::other::BSP_PanelCharacterMap_AllocateEmptyNode, 0); }
inline Object_19* PanelPalette_AllocateEmptyNode() { return callVia<Object_19*>(k3_0044AB50, game::exe::fn::other::BSP_PanelPalette_AllocateEmptyNode, 0); }
inline Object_20* PanelSequenceMap_AllocateEmptyNode() { return callVia<Object_20*>(k3_0044AC00, game::exe::fn::other::BSP_PanelSequenceMap_AllocateEmptyNode, 0); }
inline s32* PanelCharacterMap_LookupOrInsert(Word self, Word a1) { return callVia<s32*>(k3_0044F220, game::exe::fn::other::BSP_PanelCharacterMap_LookupOrInsert, self, {a1}); }
inline s32 STL_PanelSequenceSlotVector_Resize(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00450210, game::exe::fn::other::STL_PanelSequenceSlotVector_Resize_00450210, self, {a1, a2, a3, a4, a5, a6}); }
inline Object_5* PanelSequenceMap_LookupOrInsert(Word self, Word a1) { return callVia<Object_5*>(k3_00451920, game::exe::fn::other::BSP_PanelSequenceMap_LookupOrInsert, self, {a1}); }
inline s32 PanelSequence_PublishRows(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_PanelSequence_PublishRows, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 PanelSequence_ConsumeCommands(Word self) { return callVia<s32>(k3_00452360, game::exe::fn::other::BSP_PanelSequence_ConsumeCommands, self); }
inline s32 ShakeChannel_ShiftAndRedrawKeys(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00454A50, game::exe::fn::render::BSP_ShakeChannel_ShiftAndRedrawKeys, self, {a1, a2, a3}); }
inline s32 ShakeChannel_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00455880, game::exe::fn::other::BSP_ShakeChannel_CopyConstruct, self, {a1}); }
inline s32 VoicePanel_HidePublishedRow(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_005B6910, game::exe::fn::sound::BSP_VoicePanel_HidePublishedRow, self, {a1, a2, a3, a4}); }
inline s32 VoicePanel_ResetRow(Word self, Word a1) { return callVia<s32>(k3_005B8A00, game::exe::fn::sound::BSP_VoicePanel_ResetRow, self, {a1}); }
inline s32 MissionLuaHost_CallNamedThreadSafe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00887E50, game::exe::fn::menu::callLua, self, {a1, a2, a3, a4, a5}); }
}
}
