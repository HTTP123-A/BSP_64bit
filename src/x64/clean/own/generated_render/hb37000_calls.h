#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hb37000_types.h"

namespace game::hb37000 {
constexpr u32 kText_PixelIn_s_0 = game::exe::var::rdata::rdata_D5F618;   // "		PixelIn.%s = 0;"
constexpr u32 kText_PixelIn_s_INT_Fog = game::exe::var::rdata::rdata_D5F600;   // "		PixelIn.%s = INT.Fog;"
constexpr u32 kText_PixelIn_s_c_INT_Color_i_c = game::exe::var::rdata::rdata_D5F62C;   // "		PixelIn.%s.%c = INT.Color%i.%c;"
constexpr u32 kText_PixelIn_s_c_INT_TexCoord_i_c = game::exe::var::rdata::rdata_D5F650;   // "		PixelIn.%s.%c = INT.TexCoord%i.%c;"
constexpr u32 kText_PixelIn_vPos_INT_vPos = game::exe::var::rdata::rdata_D5F5E4;   // "		PixelIn.vPos = INT.vPos;"
constexpr u32 kText_return_PixelIn = game::exe::var::rdata::rdata_D5F5D0;   // "		return PixelIn;"
constexpr u32 kText_sPixelIn_PixelIn = game::exe::var::rdata::rdata_D5F678;   // "		sPixelIn PixelIn;\n"
constexpr u32 kText_sPixelIn_UnpackInterpolators_sInterpolat = game::exe::var::rdata::rdata_D5F690;   // "\nsPixelIn UnpackInterpolators(sInterpolators INT)"
namespace exe {
inline void ShaderSource_AppendCStringLine(Word self, Word text) { callVia<u32>(k3_00B34F20, game::exe::fn::render::BSP_ShaderSource_AppendCStringLine, self, {text}); }
inline void ShaderSource_AppendStringLine(Word self, Word text) { callVia<u32>(k3_00B35030, game::exe::fn::render::BSP_ShaderSource_AppendStringLine, self, {text}); }
template <class... A> void ShaderSource_AppendFormattedLine(A... a) { callVia<u32>(k3_00B35110, game::exe::fn::render::BSP_ShaderSource_AppendFormattedLine, 0, {Word(a)...}); }
}
}
