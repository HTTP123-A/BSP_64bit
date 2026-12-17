// xplanes6c2400f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes6c2400f_types.h"

namespace game::xplanes6c2400f {
inline float& g_E19904 = global<float>(game::exe::var::data::data_E19904);
inline float& g_E19908 = global<float>(game::exe::var::data::data_E19908);
inline float& g_E1990C = global<float>(game::exe::var::data::data_E1990C);
inline float& g_E19910 = global<float>(game::exe::var::data::data_E19910);
inline u8& g_E19914 = global<u8>(game::exe::var::data::data_E19914);
inline float& g_E19918 = global<float>(game::exe::var::data::data_E19918);
inline float& g_E1991C = global<float>(game::exe::var::data::data_E1991C);
inline float& g_E19920 = global<float>(game::exe::var::data::data_E19920);
inline float& g_E19924 = global<float>(game::exe::var::data::data_E19924);
inline u8& g_E19928 = global<u8>(game::exe::var::data::data_E19928);
inline float& g_E1992C = global<float>(game::exe::var::data::data_E1992C);
inline float& g_E19930 = global<float>(game::exe::var::data::data_E19930);
inline float& g_E19934 = global<float>(game::exe::var::data::data_E19934);
inline float& g_E19938 = global<float>(game::exe::var::data::data_E19938);
inline u8& g_E1993C = global<u8>(game::exe::var::data::data_E1993C);
namespace exe {
inline Object_6* GameTuning_GetSingleton(Word self) { return callVia<Object_6*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline s32 DebugDraw_LineRgbaFloats(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callRegistersVia<s32>(k3_0085F990, game::exe::fn::render::BSP_DebugDraw_LineRgbaFloats, self, edx_, {a1, a2, a3, a4, a5, a6, a7, a8}); }
}
}
