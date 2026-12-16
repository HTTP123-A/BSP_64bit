// xsound872f40y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsound872f40y_types.h"

namespace game::xsound872f40y {
constexpr u32 kText_Numbering = 0xD0E130;   // "Numbering"
namespace exe {
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline s32 ModelInstance_SetNumbering(Word self, Word a1) { return callVia<s32>(k3_00711BE0, 0x711BE0, self, {a1}); }
inline ModelInstance* UnitPartInstance_Construct(Word self, Word a1, Word a2) { return call<ModelInstance*>(0x7135C0, self, {a1, a2}); }
inline s32 UnitOwnerEntity_ActivateAndRegister(Word self) { return callVia<s32>(k3_0077F0E0, 0x77F0E0, self); }
inline s32 UnitInstance_SetModelGroupState(Word self, Word a1) { return call<s32>(0x876EC0, self, {a1}); }
inline s32 STL_UnitPartPointerVector_Resize(Word self, Word a1, Word a2) { return call<s32>(0x87B460, self, {a1, a2}); }
inline Object_14* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_14*>(k3_008F2260, 0x8F2260, self, {a1}); }
}
}
