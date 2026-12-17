// xsound5b9050e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsound5b9050e_types.h"

namespace game::xsound5b9050e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_VoiceLine = game::exe::var::rdata::rdata_CF0ED4;   // table of functions
constexpr u32 kTable_VoiceLine_ = game::exe::vtable::Clip;   // table of functions
constexpr u32 kText_Message_sound_NOT_FOUND_for_s_d = game::exe::var::text::Message_sound_NOT_FOUND_for_s_d;   // "Message sound NOT FOUND for: %s (%d)"
constexpr u32 kText_Message_sound_played_for_s_d = game::exe::var::text::Message_sound_played_for_s_d;   // "Message sound played for: %s (%d)"
inline Ref<Object_8>& g_E198C4 = global<Ref<Object_8>>(game::exe::var::view);
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
inline u8& g_F88989 = global<u8>(game::exe::var::data::subtitlesOn);
namespace exe {
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<Vec3*>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA8240, game::exe::fn::widget::setPlace, self, {a1}); }
inline float TextContext_GetNormalizedTextHeight(Word self) { return callFloatVia(k3_00AB6BD0, game::exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight, self); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setText, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 VoiceSlot_Destroy(Word self) { return callVia<s32>(k3_005B7FC0, game::exe::fn::sound::BSP_VoiceSlot_Destroy, self); }
inline s32 VoiceSlot_Assign(Word self, Word a1) { return callVia<s32>(k3_005B82C0, game::exe::fn::sound::BSP_VoiceSlot_Assign, self, {a1}); }
inline s32 VoicePanel_ResetRow(Word self, Word a1) { return callVia<s32>(k3_005B8A00, game::exe::fn::sound::BSP_VoicePanel_ResetRow, self, {a1}); }
inline s32 VoiceManager_StartClip(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_005B9050, game::exe::fn::sound::BSP_VoiceManager_StartClip, self, {a1, a2, a3, a4, a5}); }
inline s32 VoiceManager_StartScheduledRecord(Word self, Word a1) { return callVia<s32>(k3_005B9300, game::exe::fn::sound::BSP_VoiceManager_StartScheduledRecord, self, {a1}); }
inline s32 VoiceManager_AdmitScheduledRecord(Word self, Word a1) { return callVia<s32>(k3_005B93D0, game::exe::fn::sound::BSP_VoiceManager_AdmitScheduledRecord, self, {a1}); }
inline bool VoiceManager_PollScheduledPlayback(Word self) { return callVia<bool>(k3_005B9420, game::exe::fn::sound::BSP_VoiceManager_PollScheduledPlayback, self); }
inline s32 VoiceSlot_PollState(Word self) { return callVia<s32>(k3_007027B0, game::exe::fn::voice::state, self); }
inline s32 VoiceSlot_ConstructAndStart(Word self, Word a1, Word a2) { return callVia<s32>(k3_00702CC0, game::exe::fn::sound::BSP_VoiceSlot_ConstructAndStart, self, {a1, a2}); }
}
}
