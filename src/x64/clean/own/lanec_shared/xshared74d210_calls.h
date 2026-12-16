// xshared74d210_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared74d210_types.h"

namespace game::xshared74d210 {
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
constexpr u32 kTable_ZMemoryPooledObject_iostdnet = 0xD24F84;   // table of functions
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(0xE188A8);
namespace exe {
inline s32 function_A51E70(Word a1) { return call<s32>(0xA51E70, 0, {a1}); }
inline s32 function_A529D0(Word self, Word a1) { return call<s32>(0xA529D0, self, {a1}); }
inline bool function_A53210(Word self) { return call<bool>(0xA53210, self); }
inline s32 function_A53330(Word self, Word a1) { return call<s32>(0xA53330, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428C70, 0x428C70, self, {a1, a2}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, 0x428FF0, self, {a1, a2}); }
inline s32 BitCursor_WriteOwnedString(Word self, Word a1) { return callVia<s32>(k3_00429AC0, 0x429AC0, self, {a1}); }
inline s32 BitCursor_ReadOwnedString(Word self, Word a1) { return call<s32>(0x429F20, self, {a1}); }
inline s32 STL_Vector_Size(Word self) { return call<s32>(0x750A70, self); }
inline s32 STL_allocator_allocate(Word self) { return call<s32>(0x750F90, self); }
inline s32 STL_inst(Word a1, Word a2, Word a3) { return call<s32>(0x751240, 0, {a1, a2, a3}); }
inline s32 STL_inst_751A80(Word a1, Word a2, Word a3) { return call<s32>(0x751A80, 0, {a1, a2, a3}); }
inline s32 STL_inst_7522A0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x7522A0, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_inst_7528A0(Word a1, Word a2, Word a3) { return call<s32>(0x7528A0, 0, {a1, a2, a3}); }
inline s32 STL_inst_752900(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x752900, self, edx_, {a1, a2}); }
inline s32 STL_inst_752970(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x752970, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_inst_752CE0(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x752CE0, self, {a1, a2, a3}); }
inline s32 STL_inst_752D20(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x752D20, self, {a1, a2, a3}); }
inline s32 STL_xlen_throw() { return call<s32>(0x754260, 0); }
inline s32 STL_inst_754380(Word self, Word a1) { return call<s32>(0x754380, self, {a1}); }
inline bool function_8DDF00(Word self, Word a1) { return callVia<bool>(k3_008DDF00, 0x8DDF00, self, {a1}); }
inline s32 GameEntity_PlaceInWorld(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00928860, 0x928860, self, {a1, a2, a3}); }
inline Object_3* VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<Object_3*>(0x964790, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
