// xmission947900e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission947900e_types.h"

namespace game::xmission947900e {
constexpr u32 kTable_SessionMessage66 = 0xD03740;   // table of functions
constexpr u32 kText_supportmanager = 0xCF6B78;   // "[supportmanager]"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<Object_8>& g_E198C4 = global<Ref<Object_8>>(0xE198C4);
namespace exe {
inline s32 AiGroup_CreateFromScript(Word self, Word edx_) { return callRegisters<s32>(0xA16EF0, self, edx_); }
inline s32 SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return call<s32>(0xBD1120, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline PlaneSquadronTickableEntity* operator_new(Word a1) { return call<PlaneSquadronTickableEntity*>(0xBF55BE, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<s32>(0x413920, self, {a1, a2}); }
inline u32 function_415450(Word self) { return callVia<u32>(k3_00415450, 0x415450, self); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
inline s32 VehicleClassPartyRows_Resize(Word self, Word a1) { return callVia<s32>(k3_004359E0, 0x4359E0, self, {a1}); }
inline Object_38* VehicleClassRegistry_GetSingleton(Word self) { return call<Object_38*>(0x437F50, self); }
inline s32 STL_CheckedDwordVector_Resize(Word self, Word a1, Word a2) { return call<s32>(0x492210, self, {a1, a2}); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, 0x4BCA50, self); }
inline s32 SceneUnit_DeferHierarchyToProperties(Word self, Word edx_, Word a1) { return callRegisters<s32>(0x4F03C0, self, edx_, {a1}); }
inline s32 function_647A10(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x647A10, self, {a1, a2, a3, a4}); }
inline s32 SpawnRequest_OrderMembers(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0065D070, 0x65D070, self, {a1, a2, a3, a4}); }
inline s32 IntStringIntRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00660540, 0x660540, self, {a1}); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline s32 LuaVariantVector_Resize(Word self, Word a1) { return callVia<s32>(k3_006B88E0, 0x6B88E0, self, {a1}); }
inline s32 LuaVariantVector_PushBack(Word self, Word a1) { return callVia<s32>(k3_006EDF00, 0x6EDF00, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 Entity_RequestJoinFormation(Word self, Word a1) { return call<s32>(0x77C8D0, self, {a1}); }
inline PlaneSquadronTickableEntity* PlaneSquadronTickableEntity_Construct(Word self, Word a1) { return callVia<PlaneSquadronTickableEntity*>(k3_007F2C60, 0x7F2C60, self, {a1}); }
inline s32 variant_construct_entity(Word self, Word a1) { return callVia<s32>(k3_00884A90, 0x884A90, self, {a1}); }
inline s32 variant_destruct(Word self) { return callVia<s32>(k3_00884AF0, 0x884AF0, self); }
inline s32 MissionLuaHost_CallNamedThreadSafe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x887E50, self, {a1, a2, a3, a4, a5}); }
inline s32 ScenePropertyBagRef_Construct(Word self, Word a1) { return callVia<s32>(k3_00922E20, 0x922E20, self, {a1}); }
inline s32 SEntity_InitAll(Word self, Word ebx_) { return callWith<s32>(0x925F20, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline u32 function_941350(Word self) { return call<u32>(0x941350, self); }
inline u32 function_9413B0(Word self) { return call<u32>(0x9413B0, self); }
inline s32 function_9416B0(Word self) { return call<s32>(0x9416B0, self); }
inline Object_37* SpawnList_LinkNode(Word a1, Word a2, Word a3) { return call<Object_37*>(0x943C00, 0, {a1, a2, a3}); }
inline s32 function_9442A0(Word self) { return callVia<s32>(k3_009442A0, 0x9442A0, self); }
inline s32 record_fill(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00945CF0, 0x945CF0, 0, {a1, a2, a3}); }
inline s32 record_uninit_copy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00946480, 0x946480, self, edx_, {a1, a2, a3, a4}); }
inline s32 record_uninit_copy_9466A0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x9466A0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_946A80() { return callVia<s32>(k3_00946A80, 0x946A80, 0); }
inline s32 function_946AF0(Word self, Word a1) { return call<s32>(0x946AF0, self, {a1}); }
inline s32 function_946C00(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00946C00, 0x946C00, 0, {a1, a2, a3}); }
inline s32 record_uninit_fill_n(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00946C80, 0x946C80, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_946D70(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x946D70, self, edx_, {a1, a2}); }
inline s32 function_947810(Word self, Word a1) { return callVia<s32>(k3_00947810, 0x947810, self, {a1}); }
inline s32 function_947900(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00947900, 0x947900, self, {a1, a2, a3}); }
inline s32 SpawnRequest_RunCompletion(Word self) { return callVia<s32>(k3_00947A30, 0x947A30, self); }
inline s32 function_948080(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x948080, self, {a1, a2, a3}); }
inline s32 SpawnRequest_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14) { return call<s32>(0x948CC0, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14}); }
inline s32 VehicleClass_GetRegistryId(Word self) { return call<s32>(0x95B9C0, self); }
}
}
