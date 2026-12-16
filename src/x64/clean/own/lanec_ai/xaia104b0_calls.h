// xaia104b0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xaia104b0_types.h"

namespace game::xaia104b0 {
constexpr u32 kTable_AiCommand = 0xD22968;   // table of functions
constexpr u32 kTable_AiCommand_ = 0xD22ABC;   // table of functions
constexpr u32 kTable_AiGroup = 0xD229B8;   // table of functions
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
constexpr u32 kText_command = 0xD22C84;   // "command: "
inline s32* const table_E0E308 = &global<s32>(0xE0E308);
namespace exe {
inline s32* function_A168A0() { return call<s32*>(0xA168A0, 0); }
inline s32 function_A169F0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00A169F0, 0xA169F0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_A176A0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A176A0, 0xA176A0, self, {a1, a2, a3, a4}); }
inline s32 function_A17760(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return call<s32>(0xA17760, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 AiGroup_SetCommand(Word self, Word a1) { return callVia<s32>(k3_00A2BD00, 0xA2BD00, self, {a1}); }
inline bool AiGroup_IsSelling(Word self) { return callVia<bool>(k3_00A2BE10, 0xA2BE10, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline Object_3* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<Object_3*>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
}
}
