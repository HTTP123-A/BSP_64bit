// xmenu475df0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu475df0_types.h"

namespace game::xmenu475df0 {
constexpr u32 kTable_PhysicalStream = game::exe::vtable::CountedObject;   // table of functions
constexpr u32 kText_EngineJam = game::exe::var::text::EngineJam;   // "EngineJam"
constexpr u32 kText_SRCH = game::exe::var::text::SRCH;   // "<SRCH><"
constexpr u32 kText_error_in_error_handling = game::exe::var::text::error_in_error_handling;   // "error in error handling"
constexpr u32 kText_not_enough_memory = game::exe::var::text::not_enough_memory;   // "not enough memory"
inline s32& g_109CEE8 = global<s32>(game::exe::var::data::data_109CEE8);
namespace exe {
inline s32 luaD_seterrorobj(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A68AF0, game::exe::fn::script::luaD_seterrorobj, self, edx_, {a1}); }
inline s32 function_A68B80(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A68B80, game::exe::fn::other::fn_A68B80, self, edx_, {a1}); }
inline s32 luaD_reallocCI(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A68CD0, game::exe::fn::script::luaD_reallocCI, self, edx_); }
inline s32 function_A6FD10(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A6FD10, game::exe::fn::script::fn_A6FD10, self, edx_, {a1}); }
inline s32 luaF_close(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A70070, game::exe::fn::script::luaF_close, self, edx_); }
inline StringBuilder* StringBuilder_AppendHeader(Word self, Word a1) { return callVia<StringBuilder*>(k3_00BD1A20, game::exe::fn::other::BSP_StringBuilder_AppendHeader, self, {a1}); }
inline StringBuilder* StringBuilder_AppendCString(Word self, Word ebx_, Word a1) { return callWith<StringBuilder*>(game::exe::fn::other::BSP_StringBuilder_AppendCString, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline s32 FileStore_LowerBoundNativeName(Word self, Word a1) { return callVia<s32>(k3_00BE54D0, game::exe::fn::files::BSP_FileStore_LowerBoundNativeName, self, {a1}); }
inline Object_47* operator_new(Word a1) { return call<Object_47*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 StringBuilder_Destroy(Word self) { return callVia<s32>(k3_00425F80, game::exe::fn::other::BSP_StringBuilder_Destroy, self); }
inline StringBuilder* StringBuilder_Construct(Word self) { return callVia<StringBuilder*>(k3_00426500, game::exe::fn::other::BSP_StringBuilder_Construct, self); }
inline s32 STL_allocator_allocate(Word self) { return callVia<s32>(k3_0042BF40, game::exe::fn::other::STL_allocator_allocate_0042bf40, self); }
inline s32 STL_xlen_throw() { return callVia<s32>(k3_00431F70, game::exe::fn::other::STL_xlen_throw_00431f70, 0); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, 0, {a1, a2}); }
inline s32 NativeString_ConstructCopy(Word self, Word edx_) { return callRegistersVia<s32>(k3_0044BCB0, game::exe::fn::other::BSP_NativeString_ConstructCopy, self, edx_); }
inline s32 function_535110(Word self) { return callVia<s32>(k3_00535110, game::exe::fn::other::fn_535110, self); }
inline s32 STL_NativeStringRange_UninitializedCopy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00556B10, game::exe::fn::app::STL_NativeStringRange_UninitializedCopy_00556b10, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_63AD70(Word self, Word a1) { return callVia<s32>(k3_0063AD70, game::exe::fn::other::fn_63AD70, self, {a1}); }
inline s32 AirField_FindUsableHangarObject(Word self) { return callVia<s32>(k3_006D2730, game::exe::fn::planes::BSP_AirField_FindUsableHangarObject, self); }
template <class... A> Unit* Unit_FormationLeader(Word self, A... a) { return callVia<Unit*>(k3_007788D0, game::exe::fn::entity::leaderOf, self, {Word(a)...}); }
inline s32 Shipyard_FirstLiveHangarObject(Word self) { return callVia<s32>(k3_00845750, game::exe::fn::shipyard::firstLiveHangarObject, self); }
}
}
