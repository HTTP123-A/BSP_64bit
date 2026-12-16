// xsounda78ce0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda78ce0e_types.h"

namespace game::xsounda78ce0e {
constexpr u32 kFunction_52E020 = 0x52E020;
constexpr u32 kFunction_StreamedDialogPhysicalPair_Construct = 0xA77D00;
constexpr u32 kFunction_StreamedDialogPhysicalPair_Destroy = 0xA77D10;
constexpr u32 kFunction_StreamedDialogRecord_Construct = 0x4C87D0;
constexpr u32 kFunction_StreamedDialogRecord_Destroy = 0x4C87F0;
constexpr u32 kFunction_StreamedDialogReference_Construct = 0xA778C0;
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_SoundStreamTable = 0xD58F80;   // table of functions
constexpr u32 kTable_StreamedDialogManager = 0xD58F78;   // table of functions
constexpr u32 kText_sound_streamed_dialogs_def = 0xD58F88;   // "sound/streamed_dialogs.def"
namespace exe {
inline s32 StreamedDialogManager_ConstructBase(Word self) { return call<s32>(0xA778D0, self); }
inline s32 StreamedDialogLogicalProfileA_Construct(Word self, Word a1) { return callVia<s32>(k3_00A78150, 0xA78150, self, {a1}); }
inline StreamedDialogManager* StreamedDialogLogicalProfileB_Construct(Word self, Word a1) { return callVia<StreamedDialogManager*>(k3_00A781C0, 0xA781C0, self, {a1}); }
inline s32 StreamedDialogManager_RequestMusic(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A786F0, 0xA786F0, self, {a1, a2, a3}); }
inline s32 DialogStreamTable_Parse(Word self, Word a1) { return call<s32>(0xA87060, self, {a1}); }
inline s32* operator_new(Word a1) { return call<s32*>(0xBF55BE, 0, {a1}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 StreamedDialogRecord_Destroy(Word self) { return callVia<s32>(k3_004C87F0, 0x4C87F0, self); }
}
}
