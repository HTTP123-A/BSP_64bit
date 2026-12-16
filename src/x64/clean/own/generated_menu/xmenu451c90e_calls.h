// xmenu451c90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu451c90e_types.h"

namespace game::xmenu451c90e {
constexpr u32 kText_E = 0xCE4BC0;   // " 'E"
inline u8& g_E17BFA = global<u8>(0xE17BFA);
inline Ref<Object_13>& g_E188A8 = global<Ref<Object_13>>(0xE188A8);
inline Ref<Object_7>& g_E198C4 = global<Ref<Object_7>>(0xE198C4);
inline Object_33& g_F87574 = global<Object_33>(0xF87574);
inline u8& g_F88989 = global<u8>(0xF88989);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 PanelSequence_RequestVoice(Word a1, Word a2, Word a3) { return call<s32>(0x4483F0, 0, {a1, a2, a3}); }
inline Object_18* PanelCharacterMap_AllocateEmptyNode() { return call<Object_18*>(0x44AB00, 0); }
inline Object_19* PanelPalette_AllocateEmptyNode() { return call<Object_19*>(0x44AB50, 0); }
inline Object_20* PanelSequenceMap_AllocateEmptyNode() { return call<Object_20*>(0x44AC00, 0); }
inline s32* PanelCharacterMap_LookupOrInsert(Word self, Word a1) { return call<s32*>(0x44F220, self, {a1}); }
inline s32 STL_PanelSequenceSlotVector_Resize(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0x450210, self, {a1, a2, a3, a4, a5, a6}); }
inline Object_5* PanelSequenceMap_LookupOrInsert(Word self, Word a1) { return callVia<Object_5*>(k3_00451920, 0x451920, self, {a1}); }
inline s32 PanelSequence_PublishRows(Word self, Word ebx_) { return callWith<s32>(0x451C90, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 PanelSequence_ConsumeCommands(Word self) { return call<s32>(0x452360, self); }
inline s32 ShakeChannel_ShiftAndRedrawKeys(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00454A50, 0x454A50, self, {a1, a2, a3}); }
inline s32 ShakeChannel_CopyConstruct(Word self, Word a1) { return call<s32>(0x455880, self, {a1}); }
inline s32 VoicePanel_HidePublishedRow(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x5B6910, self, {a1, a2, a3, a4}); }
inline s32 VoicePanel_ResetRow(Word self, Word a1) { return call<s32>(0x5B8A00, self, {a1}); }
inline s32 MissionLuaHost_CallNamedThreadSafe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x887E50, self, {a1, a2, a3, a4, a5}); }
}
}
