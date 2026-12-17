// xmenu46a400_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu46a400_types.h"

namespace game::xmenu46a400 {
constexpr u32 kImport_xlive_5262 = game::exe::var::import::xlive_ordinal_5262;   // import
constexpr u32 kTable_PhysicalStream = game::exe::vtable::CountedObject;   // table of functions
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline u8& g_108D6DC = global<u8>(game::exe::var::render::guardFlag);
namespace exe {
inline Object_39* STL_xlen_throw(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_39*>(k3_00AA41B0, game::exe::fn::other::STL_xlen_throw_00aa41b0, self, {a1, a2, a3, a4}); }
inline u8 Renderer_EnterOptionalGuard(Word self) { return callVia<u8>(k3_00B33AD0, game::exe::fn::renderer::enterOptionalGuard, self); }
inline s32 Renderer_LeaveOptionalGuard(Word self, Word a1) { return callVia<s32>(k3_00B33B00, game::exe::fn::renderer::leaveOptionalGuard, self, {a1}); }
inline s32 PostprocessItemPointers_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B76830, game::exe::fn::other::BSP_PostprocessItemPointers_Reserve, self, {a1}); }
inline s32 PostprocessItemPointers_Resize(Word self, Word a1) { return callVia<s32>(k3_00B76C40, game::exe::fn::other::BSP_PostprocessItemPointers_Resize, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline Object_15* operator_new(Word a1) { return call<Object_15*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, 0, {a1, a2}); }
inline s32 STL_InputDeviceRecord_Destroy(Word self) { return callVia<s32>(k3_0055B690, game::exe::fn::camera::STL_InputDeviceRecord_Destroy_0055B690, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 STL_InputDeviceTree_DestroySubtree(Word self, Word a1) { return callVia<s32>(k3_006A7540, game::exe::fn::camera::STL_InputDeviceTree_DestroySubtree_006A7540, self, {a1}); }
inline s32 MessageRecordMap_LowerBound(Word self, Word a1) { return callVia<s32>(k3_00702300, game::exe::fn::other::BSP_MessageRecordMap_LowerBound, self, {a1}); }
}
}
