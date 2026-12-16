// xscene7262a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene7262a0e_types.h"

namespace game::xscene7262a0e {
constexpr u32 kTable_FileStoreFactory = 0xCFE9F4;   // table of functions
constexpr u32 kTable_GeomMeshResourceItem = 0xCFDBD8;   // table of functions
constexpr u32 kText_destroyed = 0xCE44D0;   // "destroyed"
namespace exe {
inline s32 ResourceItem_ConstructReferenceBase(Word self) { return call<s32>(0xB868B0, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline u32 function_7227E0(Word self) { return call<u32>(0x7227E0, self); }
inline u32 function_722840(Word self) { return callVia<u32>(k3_00722840, 0x722840, self); }
inline s32 STL_UninitCopy6(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x7237C0, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_UninitFillN6(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x724900, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_DestroyRange_GeomMeshElement(Word a1, Word a2) { return call<s32>(0x725670, 0, {a1, a2}); }
inline s32 function_725C50() { return callVia<s32>(k3_00725C50, 0x725C50, 0); }
inline s32 function_725CC0() { return callVia<s32>(k3_00725CC0, 0x725CC0, 0); }
inline s32 STL_Vector_InsertN6(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x725F00, self, {a1, a2, a3, a4}); }
inline Object_4* function_726490(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_4*>(k3_00726490, 0x726490, self, {a1, a2, a3, a4}); }
inline s32 STL_UninitCopy_GeomMeshElements(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x726A80, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_UninitFillN_GeomMeshElements(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x726B10, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_Vector_InsertN_GeomMeshElements(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x726EB0, self, {a1, a2, a3, a4}); }
inline s32 SceneNode_ClearFlagsRecursive(Word self, Word a1) { return callVia<s32>(k3_00728340, 0x728340, self, {a1}); }
inline s32 StringMap_Clear(Word self) { return callVia<s32>(k3_0073C240, 0x73C240, self); }
}
}
