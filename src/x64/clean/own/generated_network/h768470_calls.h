#pragma once
#include "h768470_types.h"

namespace game::h768470 {
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_D03824;   // table of functions
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_6EE960(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_6EE960, self, {a1, a2, a3, a4, a5}); }
}
}
