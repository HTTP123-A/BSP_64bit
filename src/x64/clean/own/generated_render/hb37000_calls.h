#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hb37000_types.h"

namespace game::hb37000 {
constexpr u32 kText_PixelIn_s_0 = 0xD5F618;   // "		PixelIn.%s = 0;"
constexpr u32 kText_PixelIn_s_INT_Fog = 0xD5F600;   // "		PixelIn.%s = INT.Fog;"
constexpr u32 kText_PixelIn_s_c_INT_Color_i_c = 0xD5F62C;   // "		PixelIn.%s.%c = INT.Color%i.%c;"
constexpr u32 kText_PixelIn_s_c_INT_TexCoord_i_c = 0xD5F650;   // "		PixelIn.%s.%c = INT.TexCoord%i.%c;"
constexpr u32 kText_PixelIn_vPos_INT_vPos = 0xD5F5E4;   // "		PixelIn.vPos = INT.vPos;"
constexpr u32 kText_return_PixelIn = 0xD5F5D0;   // "		return PixelIn;"
constexpr u32 kText_sPixelIn_PixelIn = 0xD5F678;   // "		sPixelIn PixelIn;\n"
constexpr u32 kText_sPixelIn_UnpackInterpolators_sInterpolat = 0xD5F690;   // "\nsPixelIn UnpackInterpolators(sInterpolators INT)"
namespace exe {
inline void ShaderSource_AppendCStringLine(Word self, Word text) { call(0xB34F20, self, {text}); }
inline void ShaderSource_AppendStringLine(Word self, Word text) { callVia<u32>(k3_00B35030, 0xB35030, self, {text}); }
template <class... A> void ShaderSource_AppendFormattedLine(A... a) { call(0xB35110, 0, {Word(a)...}); }
}
}
