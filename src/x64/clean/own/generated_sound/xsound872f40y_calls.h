// xsound872f40y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsound872f40y_types.h"

namespace game::xsound872f40y {
constexpr u32 kText_Numbering = game::exe::var::text::Numbering;   // "Numbering"
namespace exe {
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline s32 ModelInstance_SetNumbering(Word self, Word a1) { return callVia<s32>(k3_00711BE0, game::exe::fn::modelInstance::setNumbering, self, {a1}); }
inline ModelInstance* UnitPartInstance_Construct(Word self, Word a1, Word a2) { return callVia<ModelInstance*>(k3_007135C0, game::exe::fn::ship::makeModel, self, {a1, a2}); }
inline s32 UnitOwnerEntity_ActivateAndRegister(Word self) { return callVia<s32>(k3_0077F0E0, game::exe::fn::unitOwnerEntity::activateAndRegister, self); }
inline s32 UnitInstance_SetModelGroupState(Word self, Word a1) { return callVia<s32>(k3_00876EC0, game::exe::fn::unit::setLook, self, {a1}); }
inline s32 STL_UnitPartPointerVector_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0087B460, game::exe::fn::ship::initHealth, self, {a1, a2}); }
inline Object_14* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_14*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
}
}
