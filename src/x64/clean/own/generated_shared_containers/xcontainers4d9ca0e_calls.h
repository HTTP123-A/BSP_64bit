#pragma once
#include "../generated_shared_layouts/xlayout4d9ca0e_calls.h"

namespace game::xlayout4d9ca0e::exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 function_4B5800(Word self) { return callVia<s32>(k3_004B5800, game::exe::fn::other::fn_4B5800, self); }
inline Object_1* function_4B8B00(Word self) { return callVia<Object_1*>(k3_004B8B00, game::exe::fn::network::fn_4B8B00, self); }
inline s32 LocalisedEntry_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004CC390, game::exe::fn::other::BSP_LocalisedEntry_CopyConstruct, self, {a1}); }
inline s32 function_4CE210(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004CE210, game::exe::fn::network::fn_4CE210, 0, {a1, a2, a3}); }
inline Object_1* function_4CE860(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Object_1*>(k3_004CE860, game::exe::fn::network::fn_4CE860, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_4CF790() { return callVia<s32>(k3_004CF790, game::exe::fn::network::fn_4CF790, 0); }
inline s32 function_4D0920(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004D0920, game::exe::fn::other::fn_4D0920, 0, {a1, a2, a3}); }
inline s32 function_4D0B80(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004D0B80, game::exe::fn::network::fn_4D0B80, self, edx_, {a1, a2}); }
inline Object_1* function_4D46E0(Word self, Word a1, Word a2, Word a3) { return callVia<Object_1*>(k3_004D46E0, game::exe::fn::network::fn_4D46E0, self, {a1, a2, a3}); }
inline Object_1* function_4D7440(Word self, Word a1, Word a2, Word a3) { return callVia<Object_1*>(k3_004D7440, game::exe::fn::other::fn_4D7440, self, {a1, a2, a3}); }
}
