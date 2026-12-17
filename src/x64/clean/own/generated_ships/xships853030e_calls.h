// xships853030e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships853030e_types.h"

namespace game::xships853030e {
constexpr u32 kText_Dive = game::exe::var::text::Dive;   // "Dive"
constexpr u32 kText_TargetDive = game::exe::var::text::TargetDive;   // "TargetDive"
constexpr u32 kText_cFade = game::exe::var::text::cFade;   // "cFade"
constexpr u32 kText_cFadeIn = game::exe::var::text::cFadeIn;   // "cFadeIn"
constexpr u32 kText_cStartHeight = game::exe::var::text::cStartHeight;   // "cStartHeight"
constexpr u32 kText_periscope_sight = game::exe::var::text::periscope_sight;   // "periscope_sight"
constexpr u32 kText_periszkop = game::exe::var::text::periszkop;   // "periszkop"
constexpr u32 kText_waterdistortion = game::exe::var::text::waterdistortion;   // "waterdistortion"
constexpr u32 kText_waterflow = game::exe::var::text::waterflow;   // "waterflow"
constexpr u32 kText_waterflowdist_mshd = game::exe::var::text::waterflowdist_mshd;   // "waterflowdist.mshd"
inline Ref<Object_10>& g_E188A8 = global<Ref<Object_10>>(game::exe::var::theGame);
namespace exe {
inline s32 Material_RegisterFloatParameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18B20, game::exe::fn::effects::numberOfMaterial, self, {a1, a2}); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(game::exe::fn::ship::initModel, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B6DA70, game::exe::fn::node::setVisibility, self, {a1, a2}); }
inline Object_9* Node_GetLocalMatrix(Word self) { return callVia<Object_9*>(k3_00B6DB60, game::exe::fn::ship::movePeriscope, self); }
inline s32 Node_SetParent(Word self, Word a1) { return callVia<s32>(k3_00B6E680, game::exe::fn::node::putBelow, self, {a1}); }
inline s32 Node_CollectDescendantsMatching(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B6F9A0, game::exe::fn::other::BSP_Node_CollectDescendantsMatching, self, {a1, a2}); }
inline DrawSection* MeshObject_GetElement(Word self, Word a1) { return callVia<DrawSection*>(k3_00B732C0, game::exe::fn::effects::part, self, {a1}); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return callVia<MeshObject*>(k3_00B74640, game::exe::fn::effects::geometry, self, {a1}); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return callVia<s32>(k3_00B864C0, game::exe::fn::section::setMaterial, self, {a1}); }
inline s32 TaggedLeaf_ReadDword0030(Word self) { return callVia<s32>(k3_00BA7180, game::exe::fn::other::BSP_TaggedLeaf_ReadDword0030_00ba7180, self); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 SceneNode_InvalidateSubtreePose(Word self) { return callVia<s32>(k3_0042ED50, game::exe::fn::entity::forgetWorld, self); }
inline s32 Material_CreateForEffectName(Word self) { return callVia<s32>(k3_00535320, game::exe::fn::menu::createMaterial, self); }
inline Object_21* GameResource_LookupNamedPointGroup(Word self, Word a1, Word a2) { return callVia<Object_21*>(k3_00718870, game::exe::fn::files::BSP_GameResource_LookupNamedPointGroup, self, {a1, a2}); }
inline Node* Model_FindNoteNode(Word self, Word a1) { return callVia<Node*>(k3_0071AD50, game::exe::fn::node::find, self, {a1}); }
inline s32 UnitInstance_SEntityInit(Word self) { return callVia<s32>(k3_00822C20, game::exe::fn::ship::init, self); }
inline s32 SubmarineUnit_Destruct(Word self) { return callVia<s32>(k3_00853110, game::exe::fn::ships::BSP_SubmarineUnit_Destruct, self); }
inline s32 SubmarinePeriscopeDebris_Init(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::ships::BSP_SubmarinePeriscopeDebris_Init, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline Object_16* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_16*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
}
}
