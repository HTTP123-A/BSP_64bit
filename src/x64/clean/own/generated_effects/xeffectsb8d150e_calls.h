// xeffectsb8d150e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffectsb8d150e_types.h"

namespace game::xeffectsb8d150e {
constexpr u32 kText_flareocclusion_mshd = game::exe::var::text::flareocclusion_mshd;   // "flareocclusion.mshd"
constexpr u32 kText_simplecolor2_mvfm = game::exe::var::text::simplecolor2_mvfm;   // "simplecolor2.mvfm"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Object_11>& g_F8D394 = global<Ref<Object_11>>(game::exe::var::mission::renderer);
namespace exe {
inline s32 MeshObject_AllocationContextEntry() { return callVia<s32>(k3_00B73B60, game::exe::fn::menu::allocateMesh, 0); }
inline s32 Geometry_SetIndexStream(Word self, Word a1) { return callVia<s32>(k3_00B73B70, game::exe::fn::menu::setNumbers, self, {a1}); }
inline s32 Geometry_SetVertexStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B73BB0, game::exe::fn::menu::setCorners, self, {a1, a2}); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return callVia<s32>(k3_00B73C60, game::exe::fn::menu::appendSection, self, {a1}); }
inline Geometry* MeshObject_Construct(Word self) { return callVia<Geometry*>(k3_00B73D70, game::exe::fn::menu::constructMesh, self); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00B75170, game::exe::fn::menu::setMesh, self, {a1, a2, a3, a4}); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return callVia<s32>(k3_00B864C0, game::exe::fn::section::setMaterial, self, {a1}); }
inline s32 DrawSection_RebuildVertexLayout(Word self, Word a1) { return callVia<s32>(k3_00B865A0, game::exe::fn::menu::rebuildLayout, self, {a1}); }
inline s32 FlareGeometry_WriteDiscFan(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B8B980, game::exe::fn::other::BSP_FlareGeometry_WriteDiscFan, 0, {a1, a2, a3}); }
inline DrawSection* DrawSection_Create() { return callVia<DrawSection*>(k3_00533FA0, game::exe::fn::menu::createSection, 0); }
inline Object_3* Material_CreateForEffectName(Word self) { return callVia<Object_3*>(k3_00535320, game::exe::fn::menu::createMaterial, self); }
}
}
