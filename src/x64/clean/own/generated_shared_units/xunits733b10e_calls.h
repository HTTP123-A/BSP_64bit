#pragma once
#include "../generated_shared_layouts/xlayout733b10e_calls.h"

namespace game::xlayout733b10e::exe {
inline SizedStoragePool* SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return callVia<SizedStoragePool*>(k3_00BD1120, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 function_BF97CB(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BF97CB, game::exe::fn::other::fn_BF97CB, 0, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline Object_16* NativeString_ConcatInt(Word self, Word a1, Word a2) { return callVia<Object_16*>(k3_004263B0, game::exe::fn::other::BSP_NativeString_ConcatInt, self, {a1, a2}); }
inline s32 LandConvoy_BuildMemberName(Word self, Word edx_) { return callRegistersVia<s32>(k3_00742A70, game::exe::fn::other::BSP_LandConvoy_BuildMemberName, self, edx_); }
inline s32 MissionEntity_AttachLuaSelfWithResourceUsage(Word self) { return callVia<s32>(k3_0077E830, game::exe::fn::script::BSP_MissionEntity_AttachLuaSelfWithResourceUsage, self); }
inline Object_14* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_14*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline s32 SpawnDescriptorCopy(Word self, Word a1) { return callVia<s32>(k3_00922DE0, game::exe::fn::script::BSP_SpawnDescriptorCopy, self, {a1}); }
inline Object_20* VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<Object_20*>(game::exe::fn::unitClass::byNumber, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
