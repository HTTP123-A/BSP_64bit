// xscenebbaad0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenebbaad0e_types.h"

namespace game::xscenebbaad0e {
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_RawInflateStream = game::exe::var::rdata::rdata_D64400;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText__1_2_1 = game::exe::var::rdata::rdata_D643F8;   // "1.2.1"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
namespace exe {
inline s32 MpakCursor_ReadString(Word self, Word a1) { return callVia<s32>(k3_00BB5630, game::exe::fn::files::BSP_MpakCursor_ReadString, self, {a1}); }
inline s32 MsarProvider_ReadHeader(Word self, Word a1) { return callVia<s32>(k3_00BBA090, game::exe::fn::other::BSP_MsarProvider_ReadHeader, self, {a1}); }
inline s32 STL_Vector_Size(Word self) { return callVia<s32>(k3_00BBA220, game::exe::fn::other::STL_Vector_Size_00bba220, self); }
inline String* function_BBA490(Word self) { return callVia<String*>(k3_00BBA490, game::exe::fn::scene::fn_BBA490, self); }
inline s32 ArchiveEntryRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00BBA950, game::exe::fn::files::BSP_ArchiveEntryRecord_CopyConstruct, self, {a1}); }
inline s32 function_BBAAD0() { return callVia<s32>(k3_00BBAAD0, game::exe::fn::scene::fn_BBAAD0, 0); }
inline s32 function_BBAB40(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BBAB40, game::exe::fn::scene::fn_BBAB40, 0, {a1, a2, a3}); }
inline String* function_BBAC80(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<String*>(k3_00BBAC80, game::exe::fn::scene::fn_BBAC80, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_BBAF40(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00BBAF40, game::exe::fn::scene::fn_BBAF40, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_BBB020(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00BBB020, game::exe::fn::save::fn_BBB020, self, edx_, {a1, a2}); }
inline s32 function_BBB110(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BBB110, game::exe::fn::other::fn_BBB110, 0, {a1, a2, a3}); }
inline String* function_BBB170(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00BBB170, game::exe::fn::scene::fn_BBB170, self, {a1, a2, a3}); }
inline String* function_BBB240(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00BBB240, game::exe::fn::other::fn_BBB240, self, {a1, a2, a3}); }
inline s32 function_BBB7E0(Word self, Word a1) { return callVia<s32>(k3_00BBB7E0, game::exe::fn::other::fn_BBB7E0, self, {a1}); }
inline s32 RawInflateStream_ResetDecoderAndCounters(Word self) { return callVia<s32>(k3_00BBBE10, game::exe::fn::files::BSP_RawInflateStream_ResetDecoderAndCounters, self); }
inline s32 RawInflateStream_RefillOutput(Word self) { return callVia<s32>(k3_00BBBF00, game::exe::fn::files::BSP_RawInflateStream_RefillOutput, self); }
inline s32 inflateReset(Word self) { return callVia<s32>(k3_00BC9650, game::exe::fn::scene::inflateReset, self); }
inline s32 inflateInit2(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00BC96A0, game::exe::fn::scene::inflateInit2, self, edx_, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
}
}
