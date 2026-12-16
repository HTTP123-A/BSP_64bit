#pragma once
#include "hb48950_types.h"

namespace game::hb48950 {
constexpr u32 kFunction_HardwareVertexLayout_ReleaseDeclarationRecord = game::exe::fn::render::BSP_HardwareVertexLayout_ReleaseDeclarationRecor;
namespace exe {
inline void destroyArray(Word first, Word size, Word count, Word destructor) { call(game::exe::fn::other::fn_BF7C6E, 0, {first, size, count, destructor}); }
}
}
