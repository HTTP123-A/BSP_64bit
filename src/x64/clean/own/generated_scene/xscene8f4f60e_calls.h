// xscene8f4f60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene8f4f60e_types.h"

namespace game::xscene8f4f60e {
constexpr u32 kTable_ScenePropertyBag = game::exe::var::rdata::rdata_D16504;   // table of functions
constexpr u32 kTable_ScenePropertyBag_ = game::exe::vtable::ScenePropertyBag;   // table of functions
inline s32& g_34 = global<s32>(0x34);
namespace exe {
inline Object_4* ScenePropertyRecord_ConstructType0(Word self, Word a1) { return callVia<Object_4*>(k3_008EF140, game::exe::fn::other::BSP_ScenePropertyRecord_ConstructType0, self, {a1}); }
inline Object_4* SceneFloatProperty_Construct(Word self, Word a1) { return callVia<Object_4*>(k3_008EF170, game::exe::fn::other::BSP_SceneFloatProperty_Construct, self, {a1}); }
inline Object_4* SceneProperty_ConstructType2StringRawStorage(Word self, Word a1) { return callVia<Object_4*>(k3_008EF1B0, game::exe::fn::other::BSP_SceneProperty_ConstructType2StringRawStorage, self, {a1}); }
inline Object_4* ScenePropertyRecord_ConstructType3Byte(Word self, Word a1) { return callVia<Object_4*>(k3_008EF1F0, game::exe::fn::other::BSP_ScenePropertyRecord_ConstructType3Byte, self, {a1}); }
inline Object_4* SceneProperty_ConstructType4RawStorage(Word self, Word a1, Word a2) { return callVia<Object_4*>(k3_008EF230, game::exe::fn::other::BSP_SceneProperty_ConstructType4RawStorage, self, {a1, a2}); }
inline Object_4* SceneProperty_ConstructType7RawStorage(Word self, Word a1) { return callVia<Object_4*>(k3_008EF270, game::exe::fn::other::BSP_SceneProperty_ConstructType7RawStorage, self, {a1}); }
inline Object_4* SceneProperty_ConstructType5RawStorage(Word self, Word a1, Word a2, Word a3) { return callVia<Object_4*>(k3_008EF2B0, game::exe::fn::other::BSP_SceneProperty_ConstructType5RawStorage, self, {a1, a2, a3}); }
inline Object_4* SceneProperty_ConstructType8RawStorage(Word self, Word a1, Word a2, Word a3) { return callVia<Object_4*>(k3_008EF2F0, game::exe::fn::other::BSP_SceneProperty_ConstructType8RawStorage, self, {a1, a2, a3}); }
inline Object_4* SceneProperty_ConstructFourByteArrayRawStorage(Word self, Word a1, Word a2, Word a3) { return callVia<Object_4*>(k3_008EF360, game::exe::fn::other::BSP_SceneProperty_ConstructFourByteArrayRawStora, self, {a1, a2, a3}); }
inline Object_4* SceneProperty_ConstructType10RawStorage(Word self, Word a1, Word a2, Word a3) { return callVia<Object_4*>(k3_008EF3E0, game::exe::fn::other::BSP_SceneProperty_ConstructType10RawStorage, self, {a1, a2, a3}); }
inline Object_4* SceneProperty_ConstructType11RawStorage(Word self, Word a1, Word a2, Word a3) { return callVia<Object_4*>(k3_008EF460, game::exe::fn::other::BSP_SceneProperty_ConstructType11RawStorage, self, {a1, a2, a3}); }
inline Object_4* ScenePropertyRecord_Type6ConstructRawStorage(Word self, Word a1) { return callVia<Object_4*>(k3_008EF780, game::exe::fn::other::BSP_ScenePropertyRecord_Type6ConstructRawStorage, self, {a1}); }
inline s32 SceneProperty_ArrayElementCount(Word self) { return callVia<s32>(k3_008EF7F0, game::exe::fn::other::BSP_SceneProperty_ArrayElementCount, self); }
inline s32 ScenePropertyRecordMap_ClearOwnedValues(Word self) { return callVia<s32>(k3_008F3F30, game::exe::fn::scenePropertyRecordMap::clearOwnedValues, self); }
inline s32 ScenePropertyBag_Clone(Word self) { return callVia<s32>(k3_008F41F0, game::exe::fn::scenePropertyBag::clone, self); }
}
}
