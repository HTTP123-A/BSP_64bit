// xsound5b9050e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsound5b9050e_types.h"

namespace game::xsound5b9050e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_VoiceLine = 0xCF0ED4;   // table of functions
constexpr u32 kTable_VoiceLine_ = 0xCF0DD0;   // table of functions
constexpr u32 kText_Message_sound_NOT_FOUND_for_s_d = 0xCF0EAC;   // "Message sound NOT FOUND for: %s (%d)"
constexpr u32 kText_Message_sound_played_for_s_d = 0xCF0E88;   // "Message sound played for: %s (%d)"
inline Ref<Object_8>& g_E198C4 = global<Ref<Object_8>>(0xE198C4);
inline float& g_F876A4 = global<float>(0xF876A4);
inline u8& g_F88989 = global<u8>(0xF88989);
namespace exe {
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<Vec3*>(0xAA6750, self, {a1}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA8240, self, {a1}); }
inline float TextContext_GetNormalizedTextHeight(Word self) { return callFloat(0xAB6BD0, self); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABBE50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 VoiceSlot_Destroy(Word self) { return call<s32>(0x5B7FC0, self); }
inline s32 VoiceSlot_Assign(Word self, Word a1) { return callVia<s32>(k3_005B82C0, 0x5B82C0, self, {a1}); }
inline s32 VoicePanel_ResetRow(Word self, Word a1) { return call<s32>(0x5B8A00, self, {a1}); }
inline s32 VoiceManager_StartClip(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_005B9050, 0x5B9050, self, {a1, a2, a3, a4, a5}); }
inline s32 VoiceManager_StartScheduledRecord(Word self, Word a1) { return callVia<s32>(k3_005B9300, 0x5B9300, self, {a1}); }
inline s32 VoiceManager_AdmitScheduledRecord(Word self, Word a1) { return callVia<s32>(k3_005B93D0, 0x5B93D0, self, {a1}); }
inline bool VoiceManager_PollScheduledPlayback(Word self) { return call<bool>(0x5B9420, self); }
inline s32 VoiceSlot_PollState(Word self) { return call<s32>(0x7027B0, self); }
inline s32 VoiceSlot_ConstructAndStart(Word self, Word a1, Word a2) { return call<s32>(0x702CC0, self, {a1, a2}); }
}
}
