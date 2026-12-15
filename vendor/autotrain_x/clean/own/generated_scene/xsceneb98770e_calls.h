// xsceneb98770e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsceneb98770e_types.h"

namespace game::xsceneb98770e {
constexpr u32 kTable_FileProviderBase = 0xD641A0;   // table of functions
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
namespace exe {
inline s32 Vector14_Assign(Word self, Word a1) { return call<s32>(0xB976A0, self, {a1}); }
inline s32 Vector20_Reserve(Word self, Word a1) { return call<s32>(0xB985D0, self, {a1}); }
inline s32 Vector20_Resize(Word self, Word a1) { return call<s32>(0xB986F0, self, {a1}); }
inline s32 Vector20_PushBack(Word self, Word a1) { return call<s32>(0xB98770, self, {a1}); }
inline Vector20* Vector20_Assign(Word self, Word a1) { return call<Vector20*>(0xB98830, self, {a1}); }
inline s32 Vector0C_Reserve(Word self, Word a1) { return call<s32>(0xB988F0, self, {a1}); }
inline s32 MpakProvider_FindFileIndex(Word self, Word a1) { return call<s32>(0xBB4A60, self, {a1}); }
inline s32 RefCounted_DestroyBase(Word self) { return call<s32>(0xBD30F0, self); }
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return call<s32>(0x41E870, self, {a1}); }
inline s32 NativeStringVector_FindCaseInsensitive(Word self, Word a1) { return call<s32>(0x5EFBA0, self, {a1}); }
}
}
