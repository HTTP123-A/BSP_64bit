// xsounda782e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda782e0e_types.h"

namespace game::xsounda782e0e {
constexpr u32 kText_MUSIC_NOT_FOUND_d_d = 0xD58EF0;   // "MUSIC NOT FOUND %d %d"
constexpr u32 kText_New_music_requested_s_at_d = 0xD58ED0;   // "New music requested %s at %d"
constexpr u32 kText_Restarting_s = 0xD58E88;   // "Restarting %s"
constexpr u32 kText_StartPending_nothing_to_do = 0xD58E68;   // "StartPending - nothing to do"
constexpr u32 kText_Start_pending_s = 0xD58E98;   // "Start pending %s"
inline s32& g_CE2220 = global<s32>(0xCE2220);
namespace exe {
inline s32 function_4254B0_1(Word eax_, Word a1) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1}); }
inline s32 function_4254B0_3(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 LogicalDialogConfiguration_ClearReferences(Word self) { return callVia<s32>(k3_00A77BB0, 0xA77BB0, self); }
inline String* SoundStream_CopyName(Word self, Word a1) { return call<String*>(0xA77FF0, self, {a1}); }
inline s32 LogicalDialogRecord_Assign(Word self, Word a1) { return callVia<s32>(k3_00A78230, 0xA78230, self, {a1}); }
inline s32 MusicDirector_SelectRowAndStoreName(Word self, Word a1) { return callVia<s32>(k3_00A782E0, 0xA782E0, self, {a1}); }
inline s32 StreamedDialogManager_RequestMusic(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A786F0, 0xA786F0, self, {a1, a2, a3}); }
inline s32 SoundStream_SetGain(Word self, Word a1) { return callVia<s32>(k3_00A864F0, 0xA864F0, self, {a1}); }
inline s32 DialogTable_FindRecordByName(Word self, Word a1) { return callVia<s32>(k3_00A865F0, 0xA865F0, self, {a1}); }
inline s32 SoundStream_SetRowGain(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A86670, 0xA86670, self, {a1, a2}); }
inline s32 SoundStream_SelectRow(Word self, Word a1) { return callVia<s32>(k3_00A86710, 0xA86710, self, {a1}); }
inline s32 SoundStream_Start(Word self, Word a1) { return callVia<s32>(k3_00A867B0, 0xA867B0, self, {a1}); }
inline SoundStream* SoundStream_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<SoundStream*>(k3_00A877D0, 0xA877D0, self, {a1, a2, a3}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 NativeString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00426060, 0x426060, self, {a1}); }
inline bool NativeString_EqualsInsensitive(Word self, Word a1) { return callVia<bool>(k3_00435C40, 0x435C40, self, {a1}); }
}
}
