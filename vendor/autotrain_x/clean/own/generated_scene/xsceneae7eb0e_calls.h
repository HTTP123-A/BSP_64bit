// xsceneae7eb0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsceneae7eb0e_types.h"

namespace game::xsceneae7eb0e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_TerrainWeakLink = 0xD5D660;   // table of functions
namespace exe {
inline FoliageTypeRecordVector* STL_Allocate18hElements(Word self) { return call<FoliageTypeRecordVector*>(0xAD5CE0, self); }
inline s32 function_AD83D0() { return call<s32>(0xAD83D0, 0); }
inline s32 FoliageTypeRecordVector_Destroy(Word self) { return call<s32>(0xAD97D0, self); }
inline s32 FoliageTypeRecordVector_EraseAll(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xAD9880, self, edx_, {a1, a2}); }
inline s32 function_ADAC30(Word self) { return call<s32>(0xADAC30, self); }
inline s32 function_ADAC40(Word self) { return call<s32>(0xADAC40, self); }
inline s32 function_AE5DE0(Word self) { return call<s32>(0xAE5DE0, self); }
inline s32 FoliageTypeGroup_CopyConstruct(Word self, Word a1) { return call<s32>(0xAE7470, self, {a1}); }
inline s32 function_AE7A20(Word a1, Word a2, Word a3) { return call<s32>(0xAE7A20, 0, {a1, a2, a3}); }
inline FoliageTypeRecordVector* function_AE7AE0(Word a1, Word a2, Word a3) { return call<FoliageTypeRecordVector*>(0xAE7AE0, 0, {a1, a2, a3}); }
inline FoliageTypeRecordVector* function_AE7C00(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<FoliageTypeRecordVector*>(0xAE7C00, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_AE7C90(Word a1, Word a2, Word a3) { return call<s32>(0xAE7C90, 0, {a1, a2, a3}); }
inline FoliageTypeRecordVector* function_AE7E40(Word self, Word a1, Word a2, Word a3) { return call<FoliageTypeRecordVector*>(0xAE7E40, self, {a1, a2, a3}); }
inline FoliageTypeRecordVector* function_AE7F10(Word self, Word a1, Word a2, Word a3) { return call<FoliageTypeRecordVector*>(0xAE7F10, self, {a1, a2, a3}); }
inline s32 vsub_iter_step_xz(Word self) { return call<s32>(0xAEB0B0, self); }
inline s32 vsub_iter_step_x(Word self) { return call<s32>(0xAEB1F0, self); }
inline s32 vsub_iter_step_z(Word self) { return call<s32>(0xAEB310, self); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline float Vector2f_ReciprocalLength(Word self) { return callFloat(0x419260, self); }
inline s32 WeakOwner_Construct(Word self) { return call<s32>(0x925490, self); }
inline s32 WeakOwner_Destroy(Word self) { return call<s32>(0x925540, self); }
}
}
