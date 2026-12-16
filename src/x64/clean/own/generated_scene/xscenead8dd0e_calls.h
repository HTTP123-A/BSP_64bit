// xscenead8dd0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenead8dd0e_types.h"

namespace game::xscenead8dd0e {
constexpr u32 kTable_FoliageSystem = 0xD5D270;   // table of functions
constexpr u32 kTable_FoliageTypeTable = 0xD5D274;   // table of functions
constexpr u32 kText_bushes_pc_dat = 0xD5D260;   // "_bushes_pc.dat"
constexpr u32 kText_terrain = 0xD0E69C;   // "terrain/"
constexpr u32 kText_trees_pc_dat = 0xD5D250;   // "_trees_pc.dat"
inline u8& g_F8C20C = global<u8>(0xF8C20C);
inline Ref<FoliageSystem>& g_F8C264 = global<Ref<FoliageSystem>>(0xF8C264);
inline Ref<Object_20>& g_109CEEC = global<Ref<Object_20>>(0x109CEEC);
namespace exe {
inline s32 PointerArray_Resize(Word self, Word a1) { return call<s32>(0xAD64D0, self, {a1}); }
inline s32 FoliageTypeTable_ConstructBase(Word self) { return call<s32>(0xAD6810, self); }
inline s32 FoliageTypeTable_DestroyBase(Word self) { return call<s32>(0xAD68B0, self); }
inline s32 FoliageSystem_ConstructBase(Word self) { return call<s32>(0xAD6950, self); }
inline s32 FoliageSystem_DestroyBase(Word self) { return call<s32>(0xAD69F0, self); }
inline s32 PointerArray_Resize_AD6DB0(Word self, Word a1) { return call<s32>(0xAD6DB0, self, {a1}); }
inline s32 PointerArray_Resize_AD6E00(Word self, Word a1) { return call<s32>(0xAD6E00, self, {a1}); }
inline s32 FoliageSystem_FindOrCreateTreeGroupType(Word self, Word a1) { return callVia<s32>(k3_00AD7030, 0xAD7030, self, {a1}); }
inline s32 FoliageSystem_SetBushDiffuseFactor(Word self, Word a1) { return call<s32>(0xAD7140, self, {a1}); }
inline s32 FoliageTypeRecord_Destroy(Word self) { return call<s32>(0xAD77E0, self); }
inline s32 FoliageRefObject_Destroy_Provisional(Word self) { return callVia<s32>(k3_00AD7880, 0xAD7880, self); }
inline s32 STL_BushGroupVector_InsertAt(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xAD8A00, self, {a1, a2, a3, a4}); }
inline TreeGroup* FoliageSystem_FindOrCreateTreeGroup(Word self, Word a1, Word a2, Word a3) { return callVia<TreeGroup*>(k3_00AD8C60, 0xAD8C60, self, {a1, a2, a3}); }
inline BushGroup* FoliageSystem_FindOrCreateBushGroup(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<BushGroup*>(0xAD8DD0, self, {a1, a2, a3, a4, a5}); }
inline s32 FoliageSystem_LoadBushes(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AD9050, 0xAD9050, self, {a1, a2}); }
inline s32 FoliageSystem_LoadTrees(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AD91C0, 0xAD91C0, self, {a1, a2}); }
inline s32 FoliageTypeRecordVector_DestroyElements(Word self) { return callVia<s32>(k3_00AD9520, 0xAD9520, self); }
inline s32 FoliageTypeRecordVector_EraseAll(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00AD9880, 0xAD9880, self, edx_, {a1, a2}); }
inline BushGroup* BushGroupType_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<BushGroup*>(k3_00AE1E10, 0xAE1E10, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 BushGroup_Initialise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00AE2450, 0xAE2450, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 TreeGroup_Initialise(Word self, Word a1, Word a2) { return call<s32>(0xAE5870, self, {a1, a2}); }
inline s32 FoliageSystem_ParseTypeTable(Word self) { return call<s32>(0xAE84E0, self); }
inline s32 Node_UnlinkAndRelease(Word self) { return call<s32>(0xB6DFA0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00426060, 0x426060, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x432050, self, edx_, {a1, a2}); }
}
}
