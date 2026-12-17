// xscene7262a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene7262a0e_types.h"

namespace game::xscene7262a0e {
constexpr u32 kTable_FileStoreFactory = game::exe::vtable::FileStoreFactory;   // table of functions
constexpr u32 kTable_GeomMeshResourceItem = game::exe::var::rdata::rdata_CFDBD8;   // table of functions
constexpr u32 kText_destroyed = game::exe::var::text::destroyed;   // "destroyed"
namespace exe {
inline s32 ResourceItem_ConstructReferenceBase(Word self) { return callVia<s32>(k3_00B868B0, game::exe::fn::physics::startResource, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline u32 function_7227E0(Word self) { return callVia<u32>(k3_007227E0, game::exe::fn::scene::fn_7227E0, self); }
inline u32 function_722840(Word self) { return callVia<u32>(k3_00722840, game::exe::fn::scene::fn_722840, self); }
inline s32 STL_UninitCopy6(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_007237C0, game::exe::fn::app::STL_UninitCopy6_007237c0, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_UninitFillN6(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00724900, game::exe::fn::app::STL_UninitFillN6_00724900, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_DestroyRange_GeomMeshElement(Word a1, Word a2) { return callVia<s32>(k3_00725670, game::exe::fn::models::STL_DestroyRange_GeomMeshElement_00725670, 0, {a1, a2}); }
inline s32 function_725C50() { return callVia<s32>(k3_00725C50, game::exe::fn::scene::fn_725C50, 0); }
inline s32 function_725CC0() { return callVia<s32>(k3_00725CC0, game::exe::fn::scene::fn_725CC0, 0); }
inline s32 STL_Vector_InsertN6(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00725F00, game::exe::fn::other::STL_Vector_InsertN6_00725f00, self, {a1, a2, a3, a4}); }
inline Object_4* function_726490(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_4*>(k3_00726490, game::exe::fn::scene::fn_726490, self, {a1, a2, a3, a4}); }
inline s32 STL_UninitCopy_GeomMeshElements(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(game::exe::fn::models::STL_UninitCopy_GeomMeshElements_00726a80, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_UninitFillN_GeomMeshElements(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00726B10, game::exe::fn::models::STL_UninitFillN_GeomMeshElements_00726b10, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_Vector_InsertN_GeomMeshElements(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00726EB0, game::exe::fn::models::STL_Vector_InsertN_GeomMeshElements_00726eb0, self, {a1, a2, a3, a4}); }
inline s32 SceneNode_ClearFlagsRecursive(Word self, Word a1) { return callVia<s32>(k3_00728340, game::exe::fn::node::clearFlags, self, {a1}); }
inline s32 StringMap_Clear(Word self) { return callVia<s32>(k3_0073C240, game::exe::fn::other::BSP_StringMap_Clear, self); }
}
}
