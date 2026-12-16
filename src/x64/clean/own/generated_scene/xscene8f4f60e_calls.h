// xscene8f4f60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene8f4f60e_types.h"

namespace game::xscene8f4f60e {
constexpr u32 kTable_ScenePropertyBag = 0xD16504;   // table of functions
constexpr u32 kTable_ScenePropertyBag_ = 0xD162C4;   // table of functions
inline s32& g_34 = global<s32>(0x34);
namespace exe {
inline Object_4* ScenePropertyRecord_ConstructType0(Word self, Word a1) { return callVia<Object_4*>(k3_008EF140, 0x8EF140, self, {a1}); }
inline Object_4* SceneFloatProperty_Construct(Word self, Word a1) { return callVia<Object_4*>(k3_008EF170, 0x8EF170, self, {a1}); }
inline Object_4* SceneProperty_ConstructType2StringRawStorage(Word self, Word a1) { return callVia<Object_4*>(k3_008EF1B0, 0x8EF1B0, self, {a1}); }
inline Object_4* ScenePropertyRecord_ConstructType3Byte(Word self, Word a1) { return callVia<Object_4*>(k3_008EF1F0, 0x8EF1F0, self, {a1}); }
inline Object_4* SceneProperty_ConstructType4RawStorage(Word self, Word a1, Word a2) { return callVia<Object_4*>(k3_008EF230, 0x8EF230, self, {a1, a2}); }
inline Object_4* SceneProperty_ConstructType7RawStorage(Word self, Word a1) { return callVia<Object_4*>(k3_008EF270, 0x8EF270, self, {a1}); }
inline Object_4* SceneProperty_ConstructType5RawStorage(Word self, Word a1, Word a2, Word a3) { return callVia<Object_4*>(k3_008EF2B0, 0x8EF2B0, self, {a1, a2, a3}); }
inline Object_4* SceneProperty_ConstructType8RawStorage(Word self, Word a1, Word a2, Word a3) { return callVia<Object_4*>(k3_008EF2F0, 0x8EF2F0, self, {a1, a2, a3}); }
inline Object_4* SceneProperty_ConstructFourByteArrayRawStorage(Word self, Word a1, Word a2, Word a3) { return callVia<Object_4*>(k3_008EF360, 0x8EF360, self, {a1, a2, a3}); }
inline Object_4* SceneProperty_ConstructType10RawStorage(Word self, Word a1, Word a2, Word a3) { return callVia<Object_4*>(k3_008EF3E0, 0x8EF3E0, self, {a1, a2, a3}); }
inline Object_4* SceneProperty_ConstructType11RawStorage(Word self, Word a1, Word a2, Word a3) { return call<Object_4*>(0x8EF460, self, {a1, a2, a3}); }
inline Object_4* ScenePropertyRecord_Type6ConstructRawStorage(Word self, Word a1) { return callVia<Object_4*>(k3_008EF780, 0x8EF780, self, {a1}); }
inline s32 SceneProperty_ArrayElementCount(Word self) { return callVia<s32>(k3_008EF7F0, 0x8EF7F0, self); }
inline s32 ScenePropertyRecordMap_ClearOwnedValues(Word self) { return call<s32>(0x8F3F30, self); }
inline s32 ScenePropertyBag_Clone(Word self) { return call<s32>(0x8F41F0, self); }
}
}
