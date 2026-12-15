#pragma once
#include "hb48950_types.h"

namespace game::hb48950 {
constexpr u32 kFunction_HardwareVertexLayout_ReleaseDeclarationRecord = 0xB483F0;
namespace exe {
inline void destroyArray(Word first, Word size, Word count, Word destructor) { call(0xBF7C6E, 0, {first, size, count, destructor}); }
}
}
