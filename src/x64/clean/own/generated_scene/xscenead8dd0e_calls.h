// xscenead8dd0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenead8dd0e_types.h"

namespace game::xscenead8dd0e {
constexpr u32 kTable_FoliageSystem = game::exe::var::rdata::rdata_D5D270;   // table of functions
constexpr u32 kTable_FoliageTypeTable = game::exe::var::rdata::rdata_D5D274;   // table of functions
constexpr u32 kText_bushes_pc_dat = game::exe::var::text::bushes_pc_dat;   // "_bushes_pc.dat"
constexpr u32 kText_terrain = game::exe::var::text::terrain;   // "terrain/"
constexpr u32 kText_trees_pc_dat = game::exe::var::text::trees_pc_dat;   // "_trees_pc.dat"
inline u8& g_F8C20C = global<u8>(game::exe::var::data::data_F8C20C);
inline Ref<FoliageSystem>& g_F8C264 = global<Ref<FoliageSystem>>(game::exe::var::data::data_F8C264);
inline Ref<Object_20>& g_109CEEC = global<Ref<Object_20>>(game::exe::var::mission::fileSystem);
namespace exe {
inline s32 PointerArray_Resize(Word self, Word a1) { return callVia<s32>(k3_00AD64D0, game::exe::fn::other::BSP_PointerArray_Resize_00ad64d0, self, {a1}); }
inline s32 FoliageTypeTable_ConstructBase(Word self) { return callVia<s32>(k3_00AD6810, game::exe::fn::ocean::BSP_FoliageTypeTable_ConstructBase, self); }
inline s32 FoliageTypeTable_DestroyBase(Word self) { return callVia<s32>(k3_00AD68B0, game::exe::fn::ocean::BSP_FoliageTypeTable_DestroyBase, self); }
inline s32 FoliageSystem_ConstructBase(Word self) { return callVia<s32>(k3_00AD6950, game::exe::fn::ocean::BSP_FoliageSystem_ConstructBase, self); }
inline s32 FoliageSystem_DestroyBase(Word self) { return callVia<s32>(k3_00AD69F0, game::exe::fn::ocean::BSP_FoliageSystem_DestroyBase, self); }
inline s32 PointerArray_Resize_AD6DB0(Word self, Word a1) { return callVia<s32>(k3_00AD6DB0, game::exe::fn::other::BSP_PointerArray_Resize_00ad6db0, self, {a1}); }
inline s32 PointerArray_Resize_AD6E00(Word self, Word a1) { return callVia<s32>(k3_00AD6E00, game::exe::fn::other::BSP_PointerArray_Resize_00ad6e00, self, {a1}); }
inline s32 FoliageSystem_FindOrCreateTreeGroupType(Word self, Word a1) { return callVia<s32>(k3_00AD7030, game::exe::fn::ocean::BSP_FoliageSystem_FindOrCreateTreeGroupType, self, {a1}); }
inline s32 FoliageSystem_SetBushDiffuseFactor(Word self, Word a1) { return callVia<s32>(k3_00AD7140, game::exe::fn::ocean::BSP_FoliageSystem_SetBushDiffuseFactor, self, {a1}); }
inline s32 FoliageTypeRecord_Destroy(Word self) { return callVia<s32>(k3_00AD77E0, game::exe::fn::ocean::BSP_FoliageTypeRecord_Destroy, self); }
inline s32 FoliageRefObject_Destroy_Provisional(Word self) { return callVia<s32>(k3_00AD7880, game::exe::fn::ocean::BSP_FoliageRefObject_Destroy_Provisional, self); }
inline s32 STL_BushGroupVector_InsertAt(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00AD8A00, game::exe::fn::other::STL_BushGroupVector_InsertAt, self, {a1, a2, a3, a4}); }
inline TreeGroup* FoliageSystem_FindOrCreateTreeGroup(Word self, Word a1, Word a2, Word a3) { return callVia<TreeGroup*>(k3_00AD8C60, game::exe::fn::ocean::BSP_FoliageSystem_FindOrCreateTreeGroup, self, {a1, a2, a3}); }
inline BushGroup* FoliageSystem_FindOrCreateBushGroup(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<BushGroup*>(k3_00AD8DD0, game::exe::fn::ocean::BSP_FoliageSystem_FindOrCreateBushGroup, self, {a1, a2, a3, a4, a5}); }
inline s32 FoliageSystem_LoadBushes(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AD9050, game::exe::fn::ocean::BSP_FoliageSystem_LoadBushes, self, {a1, a2}); }
inline s32 FoliageSystem_LoadTrees(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AD91C0, game::exe::fn::ocean::BSP_FoliageSystem_LoadTrees, self, {a1, a2}); }
inline s32 FoliageTypeRecordVector_DestroyElements(Word self) { return callVia<s32>(k3_00AD9520, game::exe::fn::ocean::BSP_FoliageTypeRecordVector_DestroyElements, self); }
inline s32 FoliageTypeRecordVector_EraseAll(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00AD9880, game::exe::fn::ocean::BSP_FoliageTypeRecordVector_EraseAll, self, edx_, {a1, a2}); }
inline BushGroup* BushGroupType_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<BushGroup*>(k3_00AE1E10, game::exe::fn::other::BSP_BushGroupType_Construct, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 BushGroup_Initialise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00AE2450, game::exe::fn::app::BSP_BushGroup_Initialise, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 TreeGroup_Initialise(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AE5870, game::exe::fn::app::BSP_TreeGroup_Initialise, self, {a1, a2}); }
inline s32 FoliageSystem_ParseTypeTable(Word self) { return callVia<s32>(k3_00AE84E0, game::exe::fn::ocean::BSP_FoliageSystem_ParseTypeTable, self); }
inline s32 Node_UnlinkAndRelease(Word self) { return callVia<s32>(k3_00B6DFA0, game::exe::fn::effects::endNode, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00426060, game::exe::fn::other::BSP_NativeString_CopyConstruct, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00432050, game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, self, edx_, {a1, a2}); }
}
}
