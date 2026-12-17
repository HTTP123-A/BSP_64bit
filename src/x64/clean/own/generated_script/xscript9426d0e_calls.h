// xscript9426d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript9426d0e_types.h"

namespace game::xscript9426d0e {
constexpr u32 kText_Name = game::exe::var::text::Name;   // "Name"
constexpr u32 kText_Type = game::exe::var::planes::nameType;   // "Type"
inline Ref<World>& g_E188A8 = global<Ref<World>>(game::exe::var::theGame);
namespace exe {
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Vector3f_Length(Word self) { return callFloatVia(k3_00419440, game::exe::fn::other::BSP_Vector3f_Length, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 LuaTable_CopyIntoPropertyBag(Word self, Word edx_) { return callRegistersVia<s32>(k3_0043D8F0, game::exe::fn::luaTable::copyIntoPropertyBag, self, edx_); }
inline s32 World_FirstBoxEdgeCrossing(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_004BC120, game::exe::fn::world::firstBoxEdgeCrossing, self, {a1, a2, a3, a4, a5, a6}); }
inline bool Game_PointOutsideMapBounds(Word self, Word a1) { return callVia<bool>(k3_0071C4F0, game::exe::fn::planes::isOutsideMap, self, {a1}); }
inline s32 SceneProperty_GetStringValue(Word self) { return callVia<s32>(k3_008F0DF0, game::exe::fn::sceneProperty::getStringValue, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline bool World_GroundHeightAt(Word self, Word a1, Word a2) { return callVia<bool>(k3_00903860, game::exe::fn::planes::groundHeight, self, {a1, a2}); }
inline s32 LuaSpawn_ClearMaskInSphere(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00941C20, game::exe::fn::models::BSP_LuaSpawn_ClearMaskInSphere, self, edx_, {a1, a2, a3, a4}); }
inline bool SpawnRequest_MemberPlacementLegal(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<bool>(k3_00941D30, game::exe::fn::spawnRequest::memberPlacementLegal, self, edx_, {a1, a2, a3, a4}); }
inline s32 LuaSpawn_RingPoints(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callRegistersVia<s32>(k3_00941FA0, game::exe::fn::script::BSP_LuaSpawn_RingPoints, self, edx_, {a1, a2, a3, a4, a5, a6}); }
inline s32 VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<s32>(game::exe::fn::unitClass::byNumber, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
