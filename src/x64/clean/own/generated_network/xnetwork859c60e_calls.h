#pragma once
#include "../generated_shared_layouts/xlayout859c60e_calls.h"

namespace game::xlayout859c60e::exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, game::exe::fn::other::BSP_BitCursor_ReadBoolean, self, {a1}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, game::exe::fn::other::BSP_BitCursor_WriteByteBits, self, {a1, a2}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429070, game::exe::fn::other::BSP_BitCursor_WriteUnsignedDwordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return callVia<s32>(k3_004290B0, game::exe::fn::other::BSP_BitCursor_WriteBoolean, self, {a1}); }
inline s32 BitCursor_WriteOwnedString(Word self, Word a1) { return callVia<s32>(k3_00429AC0, game::exe::fn::other::BSP_BitCursor_WriteOwnedString, self, {a1}); }
inline s32 function_5672D0(Word self) { return callVia<s32>(k3_005672D0, game::exe::fn::other::fn_5672D0, self); }
inline s32 function_569B00(Word self) { return callVia<s32>(k3_00569B00, game::exe::fn::other::fn_569B00, self); }
inline s32 function_5724D0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_005724D0, game::exe::fn::other::fn_5724D0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_576120(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00576120, game::exe::fn::other::fn_576120, self, {a1, a2, a3, a4, a5}); }
inline s32 function_5761F0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_005761F0, game::exe::fn::other::fn_5761F0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_576740(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00576740, game::exe::fn::other::fn_576740, self, {a1, a2, a3, a4, a5}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B480, game::exe::fn::network::BSP_SessionMessage_WriteExtendedHeader, self, {a1}); }
inline s32 SessionMessage_ReadExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B4C0, game::exe::fn::message::readHeader, self, {a1}); }
}
