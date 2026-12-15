#pragma once
#include "h4d0ea0_types.h"

namespace game::h4d0ea0 {
constexpr u32 kTable_CG = 0xCE7514;   // table of functions
namespace exe {
inline s32 EnumTable_ClearCEnums(Word self) { return call<s32>(0x4D0760, self); }
}
}
