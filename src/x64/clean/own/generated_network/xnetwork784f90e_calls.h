#pragma once
#include "../generated_shared_layouts/xlayout784f90e_calls.h"

namespace game::xlayout784f90e::exe {
inline float NetworkConsoleSend_SecondsSinceChannelTimeByIpv4(Word self, Word a1) { return callFloatVia(k3_00A3BF50, game::exe::fn::network::BSP_NetworkConsoleSend_SecondsSinceChannelTimeBy, self, {a1}); }
inline Object_5* CriticalSection_Create() { return callVia<Object_5*>(k3_00BD1860, game::exe::fn::effects::newLock, 0); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 BitCursor_ReadUnsignedWord(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428CB0, game::exe::fn::other::BSP_BitCursor_ReadUnsignedWord, self, {a1, a2}); }
inline s32 Game_ShowHighLatencyWarning(Word self) { return callVia<s32>(k3_004CA120, game::exe::fn::other::BSP_Game_ShowHighLatencyWarning, self); }
inline Object_22* SessionMessage_CreateFromBitStream(Word self) { return callVia<Object_22*>(k3_00768530, game::exe::fn::files::BSP_SessionMessage_CreateFromBitStream, self); }
inline Object_17* function_76EA10(Word a1, Word a2, Word a3) { return callVia<Object_17*>(k3_0076EA10, game::exe::fn::network::fn_76EA10, 0, {a1, a2, a3}); }
inline s32 function_773600(Word self, Word a1) { return callVia<s32>(k3_00773600, game::exe::fn::other::fn_773600, self, {a1}); }
inline s32 SessionTarget_UpdateTickHistory(Word self, Word a1) { return callVia<s32>(k3_007833E0, game::exe::fn::ai::BSP_SessionTarget_UpdateTickHistory, self, {a1}); }
inline Object_4* function_784040() { return callVia<Object_4*>(k3_00784040, game::exe::fn::other::fn_784040, 0); }
inline Object_4* function_7840B0() { return callVia<Object_4*>(k3_007840B0, game::exe::fn::other::fn_7840B0, 0); }
inline Object_17* function_7841A0(Word a1, Word a2, Word a3) { return callVia<Object_17*>(k3_007841A0, game::exe::fn::network::fn_7841A0, 0, {a1, a2, a3}); }
inline MNetwork* MNetwork_Construct(Word self, Word a1) { return callVia<MNetwork*>(k3_00784F90, game::exe::fn::network::BSP_MNetwork_Construct, self, {a1}); }
inline s32 MNetworkClient_ClearHostLists(Word self) { return callVia<s32>(k3_00785170, game::exe::fn::network::BSP_MNetworkClient_ClearHostLists, self); }
inline s32 function_785350(Word self, Word a1) { return callVia<s32>(k3_00785350, game::exe::fn::other::fn_785350, self, {a1}); }
inline s32 function_785700(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00785700, game::exe::fn::other::fn_785700, self, {a1, a2, a3, a4}); }
inline s32 PointerVector_PushBack(Word self, Word a1) { return callVia<s32>(k3_00785C50, game::exe::fn::other::BSP_PointerVector_PushBack_00785c50, self, {a1}); }
inline s32 function_786C90(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::network::fn_786C90, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
}
