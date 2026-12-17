// xsounda78ce0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda78ce0e_types.h"

namespace game::xsounda78ce0e {
constexpr u32 kFunction_52E020 = game::exe::fn::other::fn_52E020;
constexpr u32 kFunction_StreamedDialogPhysicalPair_Construct = game::exe::fn::files::BSP_StreamedDialogPhysicalPair_Construct;
constexpr u32 kFunction_StreamedDialogPhysicalPair_Destroy = game::exe::fn::files::BSP_StreamedDialogPhysicalPair_Destroy;
constexpr u32 kFunction_StreamedDialogRecord_Construct = game::exe::fn::files::BSP_StreamedDialogRecord_Construct;
constexpr u32 kFunction_StreamedDialogRecord_Destroy = game::exe::fn::files::BSP_StreamedDialogRecord_Destroy;
constexpr u32 kFunction_StreamedDialogReference_Construct = game::exe::fn::files::BSP_StreamedDialogReference_Construct;
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_SoundStreamTable = game::exe::var::rdata::rdata_D58F80;   // table of functions
constexpr u32 kTable_StreamedDialogManager = game::exe::var::rdata::rdata_D58F78;   // table of functions
constexpr u32 kText_sound_streamed_dialogs_def = game::exe::var::text::sound_streamed_dialogs_def;   // "sound/streamed_dialogs.def"
namespace exe {
inline s32 StreamedDialogManager_ConstructBase(Word self) { return callVia<s32>(k3_00A778D0, game::exe::fn::files::BSP_StreamedDialogManager_ConstructBase, self); }
inline s32 StreamedDialogLogicalProfileA_Construct(Word self, Word a1) { return callVia<s32>(k3_00A78150, game::exe::fn::files::BSP_StreamedDialogLogicalProfileA_Construct, self, {a1}); }
inline StreamedDialogManager* StreamedDialogLogicalProfileB_Construct(Word self, Word a1) { return callVia<StreamedDialogManager*>(k3_00A781C0, game::exe::fn::files::BSP_StreamedDialogLogicalProfileB_Construct, self, {a1}); }
inline s32 StreamedDialogManager_RequestMusic(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A786F0, game::exe::fn::files::BSP_StreamedDialogManager_RequestMusic, self, {a1, a2, a3}); }
inline s32 DialogStreamTable_Parse(Word self, Word a1) { return callVia<s32>(k3_00A87060, game::exe::fn::files::BSP_DialogStreamTable_Parse, self, {a1}); }
inline s32* operator_new(Word a1) { return call<s32*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 StreamedDialogRecord_Destroy(Word self) { return callVia<s32>(k3_004C87F0, game::exe::fn::files::BSP_StreamedDialogRecord_Destroy, self); }
}
}
