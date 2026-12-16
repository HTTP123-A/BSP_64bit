// xmenu475df0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu475df0_types.h"

namespace game::xmenu475df0 {
constexpr u32 kTable_PhysicalStream = 0xD5C104;   // table of functions
constexpr u32 kText_EngineJam = 0xCF6124;   // "EngineJam"
constexpr u32 kText_SRCH = 0xD684CC;   // "<SRCH><"
constexpr u32 kText_error_in_error_handling = 0xD580B4;   // "error in error handling"
constexpr u32 kText_not_enough_memory = 0xD580A0;   // "not enough memory"
inline s32& g_109CEE8 = global<s32>(0x109CEE8);
namespace exe {
inline s32 luaD_seterrorobj(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA68AF0, self, edx_, {a1}); }
inline s32 function_A68B80(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA68B80, self, edx_, {a1}); }
inline s32 luaD_reallocCI(Word self, Word edx_) { return callRegisters<s32>(0xA68CD0, self, edx_); }
inline s32 function_A6FD10(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA6FD10, self, edx_, {a1}); }
inline s32 luaF_close(Word self, Word edx_) { return callRegisters<s32>(0xA70070, self, edx_); }
inline StringBuilder* StringBuilder_AppendHeader(Word self, Word a1) { return callVia<StringBuilder*>(k3_00BD1A20, 0xBD1A20, self, {a1}); }
inline StringBuilder* StringBuilder_AppendCString(Word self, Word ebx_, Word a1) { return callWith<StringBuilder*>(0xBD1A60, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline s32 FileStore_LowerBoundNativeName(Word self, Word a1) { return call<s32>(0xBE54D0, self, {a1}); }
inline Object_47* operator_new(Word a1) { return call<Object_47*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 StringBuilder_Destroy(Word self) { return callVia<s32>(k3_00425F80, 0x425F80, self); }
inline StringBuilder* StringBuilder_Construct(Word self) { return callVia<StringBuilder*>(k3_00426500, 0x426500, self); }
inline s32 STL_allocator_allocate(Word self) { return call<s32>(0x42BF40, self); }
inline s32 STL_xlen_throw() { return call<s32>(0x431F70, 0); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, 0x443D00, 0, {a1, a2}); }
inline s32 NativeString_ConstructCopy(Word self, Word edx_) { return callRegistersVia<s32>(k3_0044BCB0, 0x44BCB0, self, edx_); }
inline s32 function_535110(Word self) { return call<s32>(0x535110, self); }
inline s32 STL_NativeStringRange_UninitializedCopy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x556B10, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_63AD70(Word self, Word a1) { return call<s32>(0x63AD70, self, {a1}); }
inline s32 AirField_FindUsableHangarObject(Word self) { return callVia<s32>(k3_006D2730, 0x6D2730, self); }
template <class... A> Unit* Unit_FormationLeader(Word self, A... a) { return call<Unit*>(0x7788D0, self, {Word(a)...}); }
inline s32 Shipyard_FirstLiveHangarObject(Word self) { return callVia<s32>(k3_00845750, 0x845750, self); }
}
}
