// xscenebbaad0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenebbaad0e_types.h"

namespace game::xscenebbaad0e {
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_RawInflateStream = 0xD64400;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText__1_2_1 = 0xD643F8;   // "1.2.1"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
namespace exe {
inline s32 MpakCursor_ReadString(Word self, Word a1) { return callVia<s32>(k3_00BB5630, 0xBB5630, self, {a1}); }
inline s32 MsarProvider_ReadHeader(Word self, Word a1) { return callVia<s32>(k3_00BBA090, 0xBBA090, self, {a1}); }
inline s32 STL_Vector_Size(Word self) { return call<s32>(0xBBA220, self); }
inline String* function_BBA490(Word self) { return call<String*>(0xBBA490, self); }
inline s32 ArchiveEntryRecord_CopyConstruct(Word self, Word a1) { return call<s32>(0xBBA950, self, {a1}); }
inline s32 function_BBAAD0() { return callVia<s32>(k3_00BBAAD0, 0xBBAAD0, 0); }
inline s32 function_BBAB40(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BBAB40, 0xBBAB40, 0, {a1, a2, a3}); }
inline String* function_BBAC80(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<String*>(k3_00BBAC80, 0xBBAC80, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_BBAF40(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00BBAF40, 0xBBAF40, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_BBB020(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00BBB020, 0xBBB020, self, edx_, {a1, a2}); }
inline s32 function_BBB110(Word a1, Word a2, Word a3) { return call<s32>(0xBBB110, 0, {a1, a2, a3}); }
inline String* function_BBB170(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00BBB170, 0xBBB170, self, {a1, a2, a3}); }
inline String* function_BBB240(Word self, Word a1, Word a2, Word a3) { return call<String*>(0xBBB240, self, {a1, a2, a3}); }
inline s32 function_BBB7E0(Word self, Word a1) { return call<s32>(0xBBB7E0, self, {a1}); }
inline s32 RawInflateStream_ResetDecoderAndCounters(Word self) { return callVia<s32>(k3_00BBBE10, 0xBBBE10, self); }
inline s32 RawInflateStream_RefillOutput(Word self) { return call<s32>(0xBBBF00, self); }
inline s32 inflateReset(Word self) { return call<s32>(0xBC9650, self); }
inline s32 inflateInit2(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xBC96A0, self, edx_, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
}
}
