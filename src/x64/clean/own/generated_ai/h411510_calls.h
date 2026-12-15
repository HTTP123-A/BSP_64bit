#pragma once
#include "h411510_types.h"

namespace game::h411510 {
constexpr u32 kTable_logic_error_std = 0xD69248;   // table of functions
namespace exe {
inline s32 AllocatorExceptionBase_Cleanup(Word self) { return call<s32>(0xBF6454, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
}
}
