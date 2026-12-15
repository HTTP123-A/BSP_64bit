#pragma once
#include "h98f900_types.h"

namespace game::h98f900 {
constexpr u32 kTable_vtable_D1D46C = 0xD1D46C;   // table of functions
namespace exe {
inline s32 AllocatorExceptionBase_Cleanup(Word self) { return call<s32>(0xBF6454, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
}
}
