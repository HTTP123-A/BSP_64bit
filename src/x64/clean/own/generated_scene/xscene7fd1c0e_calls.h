// xscene7fd1c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene7fd1c0e_types.h"

namespace game::xscene7fd1c0e {
constexpr u32 kTable_EntityPath = 0xD093D0;   // table of functions
constexpr u32 kTable_EntityPath_ = 0xD092B8;   // table of functions
constexpr u32 kTable_EntityPath__ = 0xD092A0;   // table of functions
constexpr u32 kTable_EntityPath___ = 0xD09298;   // table of functions
constexpr u32 kTable_ParticleResourceCache = 0xD0DAF0;   // table of functions
constexpr u32 kTable_out_of_range_std = 0xD6926C;   // table of functions
constexpr u32 kText_invalid_map_set_T_iterator = 0xCE44E0;   // "invalid map/set<T> iterator"
inline Ref<Object_31>& g_E188A8 = global<Ref<Object_31>>(0xE188A8);
inline Ref<Object_9>& g_F87464 = global<Ref<Object_9>>(0xF87464);
inline Ref<Object_9>& g_F87468 = global<Ref<Object_9>>(0xF87468);
namespace exe {
inline s32 Node_UnlinkAndRelease(Word self) { return call<s32>(0xB6DFA0, self); }
inline s32 Camera_SetClearColorWord(Word self, Word a1) { return callVia<s32>(k3_00B6FE50, 0xB6FE50, self, {a1}); }
inline s32 SystemFogOwner_SetColor08(Word self, Word a1) { return call<s32>(0xB84C40, self, {a1}); }
inline s32 SystemFogOwner_SetScalar68(Word self, Word a1) { return callVia<s32>(k3_00B84D00, 0xB84D00, self, {a1}); }
inline s32 SystemFogOwner_SetScalar6C(Word self, Word a1) { return callVia<s32>(k3_00B84D10, 0xB84D10, self, {a1}); }
inline s32 SystemFogOwner_SetScalar70(Word self, Word a1) { return callVia<s32>(k3_00B84D20, 0xB84D20, self, {a1}); }
inline s32 SystemFogOwner_SetScalar74(Word self, Word a1) { return callVia<s32>(k3_00B84D30, 0xB84D30, self, {a1}); }
inline s32 SystemFogOwner_SetScalar78(Word self, Word a1) { return callVia<s32>(k3_00B84D40, 0xB84D40, self, {a1}); }
inline s32 SystemFogOwner_SetDirectionalColor28(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B84FA0, 0xB84FA0, self, {a1, a2}); }
inline s32 CloudManager_SetWindEnabled(Word self, Word a1) { return callVia<s32>(k3_00BBCE60, 0xBBCE60, self, {a1}); }
inline CloudManager* Atmosphere_GetCloudManager(Word self) { return call<CloudManager*>(0xBBDDF0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline Object_3* NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<Object_3*>(k3_00411700, 0x411700, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 STL_StringScalarTree_EraseRange_N1C(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x444B10, self, {a1, a2, a3, a4, a5}); }
inline s32 function_48D080(Word self, Word a1) { return call<s32>(0x48D080, self, {a1}); }
inline s32 function_492A00(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x492A00, self, {a1, a2, a3, a4, a5}); }
inline s32 function_499680(Word self, Word a1) { return call<s32>(0x499680, self, {a1}); }
inline s32* Color_ConvertFloatRgbaToArgb(Word self, Word a1) { return call<s32*>(0x4FB850, self, {a1}); }
inline s32 CommandTarget_ResolveObject(Word self) { return callVia<s32>(k3_00521EA0, 0x521EA0, self); }
inline s32 function_57DEC0(Word self, Word a1) { return call<s32>(0x57DEC0, self, {a1}); }
inline Object_3* STL_Tree_Max_IsNil29D(Word self) { return call<Object_3*>(0x57EFD0, self); }
inline Object_3* STL_Tree_Min_IsNil29D(Word self) { return call<Object_3*>(0x57EFF0, self); }
inline s32 function_581010(Word self, Word a1) { return call<s32>(0x581010, self, {a1}); }
inline s32 function_581290(Word self) { return callVia<s32>(k3_00581290, 0x581290, self); }
inline s32 MissionScorePair_Destroy(Word self) { return callVia<s32>(k3_005942A0, 0x5942A0, self); }
inline s32 EntityOrderMessage_CommandFromOrdinal(Word self) { return callVia<s32>(k3_0077A050, 0x77A050, self); }
inline s32 PathComponent_Destruct(Word self) { return call<s32>(0x7B1BD0, self); }
inline s32 PathComponent_Construct(Word self, Word a1) { return callVia<s32>(k3_007B28C0, 0x7B28C0, self, {a1}); }
inline Node* RainEmitter_Build(Word self) { return call<Node*>(0x8023B0, self); }
inline s32 WeaponDirector_SetFireTarget(Word self, Word a1, Word a2) { return callVia<s32>(k3_00835860, 0x835860, self, {a1, a2}); }
inline s32 Entity_DestructBase(Word self) { return call<s32>(0x925780, self); }
inline s32 SceneNode_Construct(Word self) { return call<s32>(0x925CE0, self); }
}
}
