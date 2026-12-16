// xshared45ca40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared45ca40e_types.h"

namespace game::xshared45ca40e {
constexpr u32 kImport_CloseHandle = 0xCE225C;   // import
constexpr u32 kTable_Win32FileWriter = 0xCE4E04;   // table of functions
constexpr u32 kTable_Win32FileWriter_ = 0xCE4DFC;   // table of functions
constexpr u32 kText__0AG = 0xCE5E14;   // "0AG"
namespace exe {
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, 0x428D70, self, {a1}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return call<s32>(0x4290B0, self, {a1}); }
inline s32 BitCursor_ReadNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4293F0, self, {a1, a2, a3, a4, a5}); }
inline s32 BitCursor_WriteNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4295C0, self, {a1, a2, a3, a4, a5}); }
inline s32 CloudEntity_Destruct(Word self) { return call<s32>(0x475990, self); }
inline Object_13* function_47AEC0(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_13*>(0x47AEC0, self, {a1, a2, a3, a4}); }
inline s32 NamedClassBase_Destroy(Word self) { return callVia<s32>(k3_00489E80, 0x489E80, self); }
inline s32 ClassEntity37_SEntityInitBase(Word self) { return callVia<s32>(k3_0048DBD0, 0x48DBD0, self); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B480, 0x75B480, self, {a1}); }
inline s32 SessionMessage_ReadExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B4C0, 0x75B4C0, self, {a1}); }
}
}
