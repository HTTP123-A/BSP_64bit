// xeffectsb8d150e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffectsb8d150e_types.h"

namespace game::xeffectsb8d150e {
constexpr u32 kText_flareocclusion_mshd = 0xD63484;   // "flareocclusion.mshd"
constexpr u32 kText_simplecolor2_mvfm = 0xD5EEBC;   // "simplecolor2.mvfm"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Object_11>& g_F8D394 = global<Ref<Object_11>>(0xF8D394);
namespace exe {
inline s32 MeshObject_AllocationContextEntry() { return call<s32>(0xB73B60, 0); }
inline s32 Geometry_SetIndexStream(Word self, Word a1) { return call<s32>(0xB73B70, self, {a1}); }
inline s32 Geometry_SetVertexStream(Word self, Word a1, Word a2) { return call<s32>(0xB73BB0, self, {a1, a2}); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return call<s32>(0xB73C60, self, {a1}); }
inline Geometry* MeshObject_Construct(Word self) { return call<Geometry*>(0xB73D70, self); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xB75170, self, {a1, a2, a3, a4}); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return call<s32>(0xB864C0, self, {a1}); }
inline s32 DrawSection_RebuildVertexLayout(Word self, Word a1) { return call<s32>(0xB865A0, self, {a1}); }
inline s32 FlareGeometry_WriteDiscFan(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B8B980, 0xB8B980, 0, {a1, a2, a3}); }
inline DrawSection* DrawSection_Create() { return call<DrawSection*>(0x533FA0, 0); }
inline Object_3* Material_CreateForEffectName(Word self) { return call<Object_3*>(0x535320, self); }
}
}
