// xscript83a980e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript83a980e_types.h"

namespace game::xscript83a980e {
constexpr u32 kTable_Shipyard = 0xD0B6A0;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 CountedRecord_Destruct(Word self) { return callVia<s32>(k3_0041E7A0, 0x41E7A0, self); }
inline s32 function_421470(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00421470, 0x421470, self, edx_, {a1, a2}); }
inline CountedRecord* STL_UncheckedCopySettingsRecords30(Word a1, Word a2, Word a3) { return call<CountedRecord*>(0x839960, 0, {a1, a2, a3}); }
inline s32 function_839C40(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00839C40, 0x839C40, 0, {a1, a2, a3}); }
inline Object_2* function_83A980(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<Object_2*>(k3_0083A980, 0x83A980, self, {a1, a2, a3, a4, a5}); }
inline Object_4* function_83A9E0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<Object_4*>(k3_0083A9E0, 0x83A9E0, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_Vector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x83AB40, self, {a1, a2, a3, a4}); }
inline s32 STL_Vector_InsertN_83AE40(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x83AE40, self, {a1, a2, a3, a4}); }
inline s32 VehicleClass_ReadLuaFields(Word self, Word a1) { return call<s32>(0x960230, self, {a1}); }
}
}
