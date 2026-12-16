// xships853030e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships853030e_types.h"

namespace game::xships853030e {
constexpr u32 kText_Dive = 0xD0B6A4;   // "Dive"
constexpr u32 kText_TargetDive = 0xCFCCF0;   // "TargetDive"
constexpr u32 kText_cFade = 0xD0C1FC;   // "cFade"
constexpr u32 kText_cFadeIn = 0xD0C228;   // "cFadeIn"
constexpr u32 kText_cStartHeight = 0xD0C230;   // "cStartHeight"
constexpr u32 kText_periscope_sight = 0xD0C1E0;   // "periscope_sight"
constexpr u32 kText_periszkop = 0xD0C1F0;   // "periszkop"
constexpr u32 kText_waterdistortion = 0xD0C218;   // "waterdistortion"
constexpr u32 kText_waterflow = 0xD0C240;   // "waterflow"
constexpr u32 kText_waterflowdist_mshd = 0xD0C204;   // "waterflowdist.mshd"
inline Ref<Object_10>& g_E188A8 = global<Ref<Object_10>>(0xE188A8);
namespace exe {
inline s32 Material_RegisterFloatParameter(Word self, Word a1, Word a2) { return call<s32>(0xB18B20, self, {a1, a2}); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(0xB6D890, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return call<s32>(0xB6DA70, self, {a1, a2}); }
inline Object_9* Node_GetLocalMatrix(Word self) { return call<Object_9*>(0xB6DB60, self); }
inline s32 Node_SetParent(Word self, Word a1) { return call<s32>(0xB6E680, self, {a1}); }
inline s32 Node_CollectDescendantsMatching(Word self, Word a1, Word a2) { return call<s32>(0xB6F9A0, self, {a1, a2}); }
inline DrawSection* MeshObject_GetElement(Word self, Word a1) { return call<DrawSection*>(0xB732C0, self, {a1}); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return call<MeshObject*>(0xB74640, self, {a1}); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return call<s32>(0xB864C0, self, {a1}); }
inline s32 TaggedLeaf_ReadDword0030(Word self) { return call<s32>(0xBA7180, self); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 SceneNode_InvalidateSubtreePose(Word self) { return call<s32>(0x42ED50, self); }
inline s32 Material_CreateForEffectName(Word self) { return call<s32>(0x535320, self); }
inline Object_21* GameResource_LookupNamedPointGroup(Word self, Word a1, Word a2) { return callVia<Object_21*>(k3_00718870, 0x718870, self, {a1, a2}); }
inline Node* Model_FindNoteNode(Word self, Word a1) { return call<Node*>(0x71AD50, self, {a1}); }
inline s32 UnitInstance_SEntityInit(Word self) { return call<s32>(0x822C20, self); }
inline s32 SubmarineUnit_Destruct(Word self) { return callVia<s32>(k3_00853110, 0x853110, self); }
inline s32 SubmarinePeriscopeDebris_Init(Word self, Word ebx_, Word a1) { return callWith<s32>(0x8533E0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline Object_16* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_16*>(k3_008F2260, 0x8F2260, self, {a1}); }
}
}
