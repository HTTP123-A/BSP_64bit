#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hb35540_types.h"

namespace game::hb35540 {
constexpr u32 kText_INT_Color_i_c_OUT_s_c = 0xD5F33C;   // "		INT.Color%i.%c = OUT.%s.%c;"
constexpr u32 kText_INT_Fog_OUT_s = 0xD5F328;   // "		INT.Fog = OUT.%s;"
constexpr u32 kText_INT_Position_OUT_ScreenSpacePos = 0xD5F380;   // "		INT.Position = OUT.ScreenSpacePos;"
constexpr u32 kText_INT_TexCoord_i_c_OUT_s_c = 0xD5F35C;   // "		INT.TexCoord%i.%c = OUT.%s.%c;"
constexpr u32 kText_return_INT = 0xD5F318;   // "		return INT;"
constexpr u32 kText_sInterpolators_INT = 0xD5F3A8;   // "		sInterpolators INT;\n"
constexpr u32 kText_sInterpolators_PackInterpolators_sVertex = 0xD5F3C0;   // "\nsInterpolators PackInterpolators(sVertexOut OUT)"
namespace exe {
inline void ShaderSource_AppendCStringLine(Word self, Word text) { call(0xB34F20, self, {text}); }
inline void ShaderSource_AppendStringLine(Word self, Word text) { callVia<u32>(k3_00B35030, 0xB35030, self, {text}); }
template <class... A> void ShaderSource_AppendFormattedLine(A... a) { call(0xB35110, 0, {Word(a)...}); }
}
}
