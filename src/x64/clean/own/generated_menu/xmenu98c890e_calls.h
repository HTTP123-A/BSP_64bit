// xmenu98c890e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu98c890e_types.h"

namespace game::xmenu98c890e {
constexpr u32 kImport_RegCloseKey = game::exe::var::mission::closeKey;   // import
constexpr u32 kImport_RegCreateKeyExA = game::exe::var::import::advapi32_RegCreateKeyExA;   // import
constexpr u32 kImport_RegSetValueExA = game::exe::var::import::advapi32_RegSetValueExA;   // import
constexpr u32 kText_Antialias_0 = game::exe::var::rdata::rdata_D1D3D0;   // "Antialias 0\n"
constexpr u32 kText_Antialias_i = game::exe::var::rdata::rdata_D1D3E0;   // "Antialias %i\n"
constexpr u32 kText_Clouds_1 = game::exe::var::rdata::rdata_D1D3C4;   // "Clouds 1\n"
constexpr u32 kText_Foliage_0 = game::exe::var::rdata::rdata_D1D3AC;   // "Foliage 0\n"
constexpr u32 kText_Foliage_1 = game::exe::var::rdata::rdata_D1D3B8;   // "Foliage 1\n"
constexpr u32 kText_ObjectDetail_0 = game::exe::var::rdata::rdata_D1D30C;   // "ObjectDetail 0\n"
constexpr u32 kText_ObjectDetail_2 = game::exe::var::rdata::rdata_D1D31C;   // "ObjectDetail 2\n"
constexpr u32 kText_OceanDetail_0 = game::exe::var::rdata::rdata_D1D354;   // "OceanDetail 0\n"
constexpr u32 kText_OceanDetail_1 = game::exe::var::rdata::rdata_D1D364;   // "OceanDetail 1\n"
constexpr u32 kText_Reflection_0 = game::exe::var::rdata::rdata_D1D374;   // "Reflection 0\n"
constexpr u32 kText_Reflection_1 = game::exe::var::rdata::rdata_D1D384;   // "Reflection 1\n"
constexpr u32 kText_Resolution_i_i = game::exe::var::rdata::rdata_D1D40C;   // "Resolution %i %i\n"
constexpr u32 kText_SOFTWARE_Eidos_BSM_HWD = game::exe::var::text::SOFTWARE_Eidos_BSM_HWD;   // "SOFTWARE\Eidos\BSM_HWD"
constexpr u32 kText_ShaderModel_i = game::exe::var::rdata::rdata_D1D3F0;   // "ShaderModel %i\n"
constexpr u32 kText_Shadow_0 = game::exe::var::rdata::rdata_D1D394;   // "Shadow 0\n"
constexpr u32 kText_Shadow_1 = game::exe::var::rdata::rdata_D1D3A0;   // "Shadow 1\n"
constexpr u32 kText_TextureDetail_0 = game::exe::var::rdata::rdata_D1D32C;   // "TextureDetail 0\n"
constexpr u32 kText_TextureDetail_2 = game::exe::var::rdata::rdata_D1D340;   // "TextureDetail 2\n"
constexpr u32 kText_Vsync_1 = game::exe::var::rdata::rdata_D1D400;   // "Vsync 1\n"
constexpr u32 kText_deutsch = game::exe::var::text::deutsch;   // "deutsch"
constexpr u32 kText_english = game::exe::var::text::english;   // "english"
constexpr u32 kText_francais = game::exe::var::text::francais;   // "francais"
constexpr u32 kText_fullscreen_1 = game::exe::var::rdata::rdata_D1D420;   // "fullscreen 1\n"
constexpr u32 kText_italiano = game::exe::var::text::italiano;   // "italiano"
constexpr u32 kText_polski = game::exe::var::text::polski;   // "polski"
constexpr u32 kText_russian = game::exe::var::text::russian;   // "russian"
inline s32& g_E0CFF8 = global<s32>(game::exe::var::data::gpuNames);
inline s32& g_F8A0E0 = global<s32>(game::exe::var::data::data_F8A0E0);
namespace exe {
inline bool HardwareRegistry_WriteValue(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<bool>(k3_0098D470, game::exe::fn::other::BSP_HardwareRegistry_WriteValue, self, edx_, {a1, a2}); }
inline s32 HardwareInfo_RecommendDetailLevel(Word self) { return callVia<s32>(k3_0098DF90, game::exe::fn::other::BSP_HardwareInfo_RecommendDetailLevel, self); }
inline bool HardwareInfo_SupportsDisplayMode(Word self, Word a1, Word a2) { return callVia<bool>(k3_0098E0E0, game::exe::fn::other::BSP_HardwareInfo_SupportsDisplayMode, self, {a1, a2}); }
inline s32 function_98E340(Word self, Word a1, Word a2) { return callVia<s32>(k3_0098E340, game::exe::fn::network::fn_98E340, self, {a1, a2}); }
template <class... A> s32 sprintf(A... a) { return callVia<s32>(k3_00BF7A6A, game::exe::fn::other::sprintf, 0, {Word(a)...}); }
inline s32 function_BFC87F(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BFC87F, 0, {a1, a2}); }
inline s32 function_BFCC1B(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BFCC1B, 0, {a1, a2}); }
inline s32 function_BFCE0B(Word a1) { return call<s32>(game::exe::fn::other::fn_BFCE0B, 0, {a1}); }
}
}
