#pragma once
#include "../generated_shared_layouts/xlayout766550e_calls.h"

namespace game::xlayout766550e::exe {
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 function_4C1F50() { return callVia<s32>(k3_004C1F50, game::exe::fn::other::fn_4C1F50, 0); }
inline s32 SessionMessage_SHIP_CREATE_ConstructForRead(Word self) { return callVia<s32>(k3_0080E2C0, game::exe::fn::ships::BSP_SessionMessage_SHIP_CREATE_ConstructForRead, self); }
}
