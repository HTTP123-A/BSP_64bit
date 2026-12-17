// xshared74d210_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared74d210_types.h"

namespace game::xshared74d210 {
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kTable_ZMemoryPooledObject_iostdnet = game::exe::var::rdata::rdata_D24F84;   // table of functions
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(game::exe::var::theGame);
namespace exe {
inline s32 function_A51E70(Word a1) { return call<s32>(game::exe::fn::other::fn_A51E70, 0, {a1}); }
inline s32 function_A529D0(Word self, Word a1) { return call<s32>(game::exe::fn::other::fn_A529D0, self, {a1}); }
inline bool function_A53210(Word self) { return call<bool>(game::exe::fn::other::fn_A53210, self); }
inline s32 function_A53330(Word self, Word a1) { return call<s32>(game::exe::fn::other::fn_A53330, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428C70, game::exe::fn::other::BSP_BitCursor_ReadUnsignedByte, self, {a1, a2}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, game::exe::fn::other::BSP_BitCursor_WriteByteBits, self, {a1, a2}); }
inline s32 BitCursor_WriteOwnedString(Word self, Word a1) { return callVia<s32>(k3_00429AC0, game::exe::fn::other::BSP_BitCursor_WriteOwnedString, self, {a1}); }
inline s32 BitCursor_ReadOwnedString(Word self, Word a1) { return callVia<s32>(k3_00429F20, game::exe::fn::other::BSP_BitCursor_ReadOwnedString, self, {a1}); }
inline s32 STL_Vector_Size(Word self) { return callVia<s32>(k3_00750A70, game::exe::fn::other::STL_Vector_Size_00750a70, self); }
inline s32 STL_allocator_allocate(Word self) { return callVia<s32>(k3_00750F90, game::exe::fn::other::STL_allocator_allocate_00750f90, self); }
inline s32 STL_inst(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00751240, game::exe::fn::other::STL_inst_00751240, 0, {a1, a2, a3}); }
inline s32 STL_inst_751A80(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00751A80, game::exe::fn::other::STL_inst_00751a80, 0, {a1, a2, a3}); }
inline s32 STL_inst_7522A0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_007522A0, game::exe::fn::other::STL_inst_007522a0, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_inst_7528A0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_007528A0, game::exe::fn::other::STL_inst_007528a0, 0, {a1, a2, a3}); }
inline s32 STL_inst_752900(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(game::exe::fn::other::STL_inst_00752900, self, edx_, {a1, a2}); }
inline s32 STL_inst_752970(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00752970, game::exe::fn::other::STL_inst_00752970, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_inst_752CE0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00752CE0, game::exe::fn::other::STL_inst_00752ce0, self, {a1, a2, a3}); }
inline s32 STL_inst_752D20(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00752D20, game::exe::fn::other::STL_inst_00752d20, self, {a1, a2, a3}); }
inline s32 STL_xlen_throw() { return callVia<s32>(k3_00754260, game::exe::fn::other::STL_xlen_throw_00754260, 0); }
inline s32 STL_inst_754380(Word self, Word a1) { return callVia<s32>(k3_00754380, game::exe::fn::other::STL_inst_00754380, self, {a1}); }
inline bool function_8DDF00(Word self, Word a1) { return callVia<bool>(k3_008DDF00, game::exe::fn::other::fn_8DDF00, self, {a1}); }
inline s32 GameEntity_PlaceInWorld(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00928860, game::exe::fn::other::BSP_GameEntity_PlaceInWorld_00928860, self, {a1, a2, a3}); }
inline Object_3* VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<Object_3*>(game::exe::fn::unitClass::byNumber, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
