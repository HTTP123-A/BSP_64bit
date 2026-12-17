// xscene7fd1c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene7fd1c0e_types.h"

namespace game::xscene7fd1c0e {
constexpr u32 kTable_EntityPath = game::exe::var::rdata::rdata_D093D0;   // table of functions
constexpr u32 kTable_EntityPath_ = game::exe::var::rdata::rdata_D092B8;   // table of functions
constexpr u32 kTable_EntityPath__ = game::exe::var::rdata::rdata_D092A0;   // table of functions
constexpr u32 kTable_EntityPath___ = game::exe::var::rdata::rdata_D09298;   // table of functions
constexpr u32 kTable_ParticleResourceCache = game::exe::vtable::LoadedFiles;   // table of functions
constexpr u32 kTable_out_of_range_std = game::exe::var::rdata::logicErrorVtable;   // table of functions
constexpr u32 kText_invalid_map_set_T_iterator = game::exe::var::text::invalid_map_set_T_iterator;   // "invalid map/set<T> iterator"
inline Ref<Object_31>& g_E188A8 = global<Ref<Object_31>>(game::exe::var::theGame);
inline Ref<Object_9>& g_F87464 = global<Ref<Object_9>>(game::exe::var::data::data_F87464);
inline Ref<Object_9>& g_F87468 = global<Ref<Object_9>>(game::exe::var::data::data_F87468);
namespace exe {
inline s32 Node_UnlinkAndRelease(Word self) { return callVia<s32>(k3_00B6DFA0, game::exe::fn::effects::endNode, self); }
inline s32 Camera_SetClearColorWord(Word self, Word a1) { return callVia<s32>(k3_00B6FE50, game::exe::fn::render::clearColour, self, {a1}); }
inline s32 SystemFogOwner_SetColor08(Word self, Word a1) { return callVia<s32>(k3_00B84C40, game::exe::fn::ocean::fogColour, self, {a1}); }
inline s32 SystemFogOwner_SetScalar68(Word self, Word a1) { return callVia<s32>(k3_00B84D00, game::exe::fn::ocean::fog68, self, {a1}); }
inline s32 SystemFogOwner_SetScalar6C(Word self, Word a1) { return callVia<s32>(k3_00B84D10, game::exe::fn::ocean::fog6C, self, {a1}); }
inline s32 SystemFogOwner_SetScalar70(Word self, Word a1) { return callVia<s32>(k3_00B84D20, game::exe::fn::ocean::fog70, self, {a1}); }
inline s32 SystemFogOwner_SetScalar74(Word self, Word a1) { return callVia<s32>(k3_00B84D30, game::exe::fn::ocean::fog74, self, {a1}); }
inline s32 SystemFogOwner_SetScalar78(Word self, Word a1) { return callVia<s32>(k3_00B84D40, game::exe::fn::ocean::fog78, self, {a1}); }
inline s32 SystemFogOwner_SetDirectionalColor28(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B84FA0, game::exe::fn::ocean::fogDirection, self, {a1, a2}); }
inline s32 CloudManager_SetWindEnabled(Word self, Word a1) { return callVia<s32>(k3_00BBCE60, game::exe::fn::ocean::BSP_CloudManager_SetWindEnabled, self, {a1}); }
inline CloudManager* Atmosphere_GetCloudManager(Word self) { return callVia<CloudManager*>(k3_00BBDDF0, game::exe::fn::ocean::BSP_Atmosphere_GetCloudManager, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline Object_3* NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<Object_3*>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 STL_StringScalarTree_EraseRange_N1C(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00444B10, game::exe::fn::stl::stringScalarTreeEraseRangeN1C, self, {a1, a2, a3, a4, a5}); }
inline s32 function_48D080(Word self, Word a1) { return callVia<s32>(k3_0048D080, game::exe::fn::other::fn_48D080, self, {a1}); }
inline s32 function_492A00(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00492A00, game::exe::fn::other::fn_492A00, self, {a1, a2, a3, a4, a5}); }
inline s32 function_499680(Word self, Word a1) { return callVia<s32>(k3_00499680, game::exe::fn::other::fn_499680, self, {a1}); }
inline s32* Color_ConvertFloatRgbaToArgb(Word self, Word a1) { return callVia<s32*>(k3_004FB850, game::exe::fn::ocean::packColour, self, {a1}); }
inline s32 CommandTarget_ResolveObject(Word self) { return callVia<s32>(k3_00521EA0, game::exe::fn::crew::orderedTarget, self); }
inline s32 function_57DEC0(Word self, Word a1) { return callVia<s32>(k3_0057DEC0, game::exe::fn::other::fn_57DEC0, self, {a1}); }
inline Object_3* STL_Tree_Max_IsNil29D(Word self) { return callVia<Object_3*>(k3_0057EFD0, game::exe::fn::other::STL_Tree_Max_IsNil29D_0057efd0, self); }
inline Object_3* STL_Tree_Min_IsNil29D(Word self) { return callVia<Object_3*>(k3_0057EFF0, game::exe::fn::other::STL_Tree_Min_IsNil29D_0057eff0, self); }
inline s32 function_581010(Word self, Word a1) { return callVia<s32>(k3_00581010, game::exe::fn::other::fn_581010, self, {a1}); }
inline s32 function_581290(Word self) { return callVia<s32>(k3_00581290, game::exe::fn::shared::fn_581290, self); }
inline s32 MissionScorePair_Destroy(Word self) { return callVia<s32>(k3_005942A0, game::exe::fn::script::BSP_MissionScorePair_Destroy, self); }
inline s32 EntityOrderMessage_CommandFromOrdinal(Word self) { return callVia<s32>(k3_0077A050, game::exe::fn::planes::orderOfMessage, self); }
inline s32 PathComponent_Destruct(Word self) { return callVia<s32>(k3_007B1BD0, game::exe::fn::other::BSP_PathComponent_Destruct_007b1bd0, self); }
inline s32 PathComponent_Construct(Word self, Word a1) { return callVia<s32>(k3_007B28C0, game::exe::fn::other::BSP_PathComponent_Construct, self, {a1}); }
inline Node* RainEmitter_Build(Word self) { return callVia<Node*>(k3_008023B0, game::exe::fn::effects::BSP_RainEmitter_Build, self); }
inline s32 WeaponDirector_SetFireTarget(Word self, Word a1, Word a2) { return callVia<s32>(k3_00835860, game::exe::fn::weaponDirector::setFireTarget, self, {a1, a2}); }
inline s32 Entity_DestructBase(Word self) { return callVia<s32>(k3_00925780, game::exe::fn::ship::destructProp, self); }
inline s32 SceneNode_Construct(Word self) { return callVia<s32>(k3_00925CE0, game::exe::fn::other::BSP_SceneNode_Construct, self); }
}
}
