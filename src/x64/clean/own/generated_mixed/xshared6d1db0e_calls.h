// xshared6d1db0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared6d1db0e_types.h"

namespace game::xshared6d1db0e {
constexpr u32 kTable_AirFieldLockSingleton = game::exe::var::rdata::rdata_CF8E48;   // table of functions
constexpr u32 kTable_MarkerClass = game::exe::var::rdata::rdata_CF8F78;   // table of functions
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_CF8EB8;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
inline u8& g_E17BF2 = global<u8>(game::exe::var::ai::squadronsStayValue);
inline s32& g_E19954 = global<s32>(game::exe::var::data::data_E19954);
namespace exe {
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, game::exe::fn::effects::endLock, self); }
inline s32 AirField_Destruct(Word self) { return callVia<s32>(k3_006D3B10, game::exe::fn::planes::BSP_AirField_Destruct, self); }
inline s32 SessionMessage_AIRFIELD_CREATE_Destruct(Word self) { return callVia<s32>(k3_006D4420, game::exe::fn::planes::BSP_SessionMessage_AIRFIELD_CREATE_Destruct, self); }
inline s32 SessionMessage_AIRFIELD_CREATE_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_006D4C70, game::exe::fn::planes::BSP_SessionMessage_AIRFIELD_CREATE_Construct, self, {a1, a2, a3}); }
inline s32 function_6DB970(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_006DB970, game::exe::fn::other::fn_6DB970, self, {a1, a2, a3, a4, a5}); }
inline s32 function_6DD140(Word self, Word a1) { return callVia<s32>(k3_006DD140, game::exe::fn::shared::fn_6DD140, self, {a1}); }
inline s32 Entity_SendMessageToPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00779FC0, game::exe::fn::network::BSP_Entity_SendMessageToPeer, self, {a1, a2}); }
}
}
