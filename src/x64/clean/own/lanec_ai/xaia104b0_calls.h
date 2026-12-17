// xaia104b0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xaia104b0_types.h"

namespace game::xaia104b0 {
constexpr u32 kTable_AiCommand = game::exe::vtable::AiCommand;   // table of functions
constexpr u32 kTable_AiCommand_ = game::exe::vtable::MoveTo;   // table of functions
constexpr u32 kTable_AiGroup = game::exe::vtable::AiSelling;   // table of functions
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
constexpr u32 kText_command = game::exe::var::text::command_D22C84;   // "command: "
inline s32* const table_E0E308 = &global<s32>(game::exe::var::ai::commandNameValue);
namespace exe {
inline s32* function_A168A0() { return callVia<s32*>(k3_00A168A0, game::exe::fn::other::fn_A168A0, 0); }
inline s32 function_A169F0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00A169F0, game::exe::fn::AI::fn_A169F0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_A176A0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A176A0, game::exe::fn::AI::fn_A176A0, self, {a1, a2, a3, a4}); }
inline s32 function_A17760(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_00A17760, game::exe::fn::other::fn_A17760, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 AiGroup_SetCommand(Word self, Word a1) { return callVia<s32>(k3_00A2BD00, game::exe::fn::other::BSP_AiGroup_SetCommand, self, {a1}); }
inline bool AiGroup_IsSelling(Word self) { return callVia<bool>(k3_00A2BE10, game::exe::fn::other::BSP_AiGroup_IsSelling, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline Object_3* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<Object_3*>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
}
}
