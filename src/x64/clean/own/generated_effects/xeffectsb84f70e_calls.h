// xeffectsb84f70e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffectsb84f70e_types.h"

namespace game::xeffectsb84f70e {
constexpr u32 kTable_SystemFogOwner = game::exe::var::rdata::rdata_D63180;   // table of functions
namespace exe {
inline Object_11* Effect_GetName(Word self) { return callVia<Object_11*>(k3_00B172D0, game::exe::fn::render::effectName, self); }
inline Object_8* Material_GetDiffuseColor(Word self, Word a1) { return callVia<Object_8*>(k3_00B179F0, game::exe::fn::menu::materialColour, self, {a1}); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B189F0, game::exe::fn::material::setTextureSlot, self, {a1, a2}); }
inline u32 MeshObject_GetCount58(Word self) { return callVia<u32>(k3_00B72B40, game::exe::fn::menu::elements, self); }
inline Object_9* MeshObject_GetElement(Word self, Word a1) { return callVia<Object_9*>(k3_00B732C0, game::exe::fn::effects::part, self, {a1}); }
inline s32 GeneratedModel_GetCurrentType() { return callVia<s32>(k3_00B74310, game::exe::fn::render::modelType, 0); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return callVia<MeshObject*>(k3_00B74640, game::exe::fn::effects::geometry, self, {a1}); }
inline u32 GeneratedModel_HasGeometry(Word self) { return callVia<u32>(k3_00B74650, game::exe::fn::menu::hasGeometry, self); }
inline s32 Model_GetDiffuseColorByEffect_Provisional(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00B85200, game::exe::fn::models::BSP_Model_GetDiffuseColorByEffect_Provisional, self, edx_, {a1}); }
inline bool Model_SetTextureSlotByEffect_Provisional(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<bool>(k3_00B85310, game::exe::fn::render::BSP_Model_SetTextureSlotByEffect_Provisional, self, edx_, {a1, a2}); }
inline Object_19* Color32_Scale(Word self, Word a1, Word a2) { return callVia<Object_19*>(k3_00B8C520, game::exe::fn::other::BSP_Color32_Scale, self, {a1, a2}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 strstr(Word a1, Word a2) { return callVia<s32>(k3_00BF9440, game::exe::fn::other::strstr, 0, {a1, a2}); }
}
}
