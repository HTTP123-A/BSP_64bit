// xshared96f240e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared96f240e_types.h"

namespace game::xshared96f240e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_SystemOptions = 0xD1D208;   // table of functions
constexpr u32 kTable_vtable_D1D20C = 0xD1D20C;   // table of functions
namespace exe {
inline s32 function_98F0C0(Word self) { return callVia<s32>(k3_0098F0C0, 0x98F0C0, self); }
inline Object_25* function_98F490(Word self, Word a1) { return callVia<Object_25*>(k3_0098F490, 0x98F490, self, {a1}); }
inline s32 function_98F9A0(Word self, Word a1, Word a2) { return call<s32>(0x98F9A0, self, {a1, a2}); }
inline s32 function_BF5EC3(Word a1) { return call<s32>(0xBF5EC3, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 function_BF672C(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF672C, 0, {a1, a2, a3, a4}); }
inline s32 function_BFC5F7(Word a1) { return call<s32>(0xBFC5F7, 0, {a1}); }
inline s32 function_BFCC1B(Word a1, Word a2) { return call<s32>(0xBFCC1B, 0, {a1, a2}); }
inline s32 LegacySboString_Destroy(Word self) { return callVia<s32>(k3_004072D0, 0x4072D0, self); }
inline s32 LegacySboString_Erase(Word self, Word a1, Word a2) { return call<s32>(0x4087F0, self, {a1, a2}); }
inline Object_20* NativeStringSet_Find(Word self, Word a1, Word a2) { return callVia<Object_20*>(k3_004C7F10, 0x4C7F10, self, {a1, a2}); }
inline Object_5* function_973410(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_5*>(0x973410, self, {a1, a2, a3, a4}); }
inline Object_8* function_9792B0(Word self, Word a1, Word a2) { return callVia<Object_8*>(k3_009792B0, 0x9792B0, self, {a1, a2}); }
inline Object_13* function_979490(Word self, Word a1, Word a2) { return callVia<Object_13*>(k3_00979490, 0x979490, self, {a1, a2}); }
}
}
