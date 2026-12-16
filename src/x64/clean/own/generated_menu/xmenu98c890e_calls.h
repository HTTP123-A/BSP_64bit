// xmenu98c890e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu98c890e_types.h"

namespace game::xmenu98c890e {
constexpr u32 kImport_RegCloseKey = 0xCE2008;   // import
constexpr u32 kImport_RegCreateKeyExA = 0xCE2018;   // import
constexpr u32 kImport_RegSetValueExA = 0xCE2014;   // import
constexpr u32 kText_Antialias_0 = 0xD1D3D0;   // "Antialias 0\n"
constexpr u32 kText_Antialias_i = 0xD1D3E0;   // "Antialias %i\n"
constexpr u32 kText_Clouds_1 = 0xD1D3C4;   // "Clouds 1\n"
constexpr u32 kText_Foliage_0 = 0xD1D3AC;   // "Foliage 0\n"
constexpr u32 kText_Foliage_1 = 0xD1D3B8;   // "Foliage 1\n"
constexpr u32 kText_ObjectDetail_0 = 0xD1D30C;   // "ObjectDetail 0\n"
constexpr u32 kText_ObjectDetail_2 = 0xD1D31C;   // "ObjectDetail 2\n"
constexpr u32 kText_OceanDetail_0 = 0xD1D354;   // "OceanDetail 0\n"
constexpr u32 kText_OceanDetail_1 = 0xD1D364;   // "OceanDetail 1\n"
constexpr u32 kText_Reflection_0 = 0xD1D374;   // "Reflection 0\n"
constexpr u32 kText_Reflection_1 = 0xD1D384;   // "Reflection 1\n"
constexpr u32 kText_Resolution_i_i = 0xD1D40C;   // "Resolution %i %i\n"
constexpr u32 kText_SOFTWARE_Eidos_BSM_HWD = 0xD1CEF0;   // "SOFTWARE\Eidos\BSM_HWD"
constexpr u32 kText_ShaderModel_i = 0xD1D3F0;   // "ShaderModel %i\n"
constexpr u32 kText_Shadow_0 = 0xD1D394;   // "Shadow 0\n"
constexpr u32 kText_Shadow_1 = 0xD1D3A0;   // "Shadow 1\n"
constexpr u32 kText_TextureDetail_0 = 0xD1D32C;   // "TextureDetail 0\n"
constexpr u32 kText_TextureDetail_2 = 0xD1D340;   // "TextureDetail 2\n"
constexpr u32 kText_Vsync_1 = 0xD1D400;   // "Vsync 1\n"
constexpr u32 kText_deutsch = 0xD1D268;   // "deutsch"
constexpr u32 kText_english = 0xD15B14;   // "english"
constexpr u32 kText_francais = 0xD1D270;   // "francais"
constexpr u32 kText_fullscreen_1 = 0xD1D420;   // "fullscreen 1\n"
constexpr u32 kText_italiano = 0xD1D25C;   // "italiano"
constexpr u32 kText_polski = 0xD1D254;   // "polski"
constexpr u32 kText_russian = 0xD1D24C;   // "russian"
inline s32& g_E0CFF8 = global<s32>(0xE0CFF8);
inline s32& g_F8A0E0 = global<s32>(0xF8A0E0);
namespace exe {
inline bool HardwareRegistry_WriteValue(Word self, Word edx_, Word a1, Word a2) { return callRegisters<bool>(0x98D470, self, edx_, {a1, a2}); }
inline s32 HardwareInfo_RecommendDetailLevel(Word self) { return call<s32>(0x98DF90, self); }
inline bool HardwareInfo_SupportsDisplayMode(Word self, Word a1, Word a2) { return call<bool>(0x98E0E0, self, {a1, a2}); }
inline s32 function_98E340(Word self, Word a1, Word a2) { return callVia<s32>(k3_0098E340, 0x98E340, self, {a1, a2}); }
template <class... A> s32 sprintf(A... a) { return call<s32>(0xBF7A6A, 0, {Word(a)...}); }
inline s32 function_BFC87F(Word a1, Word a2) { return call<s32>(0xBFC87F, 0, {a1, a2}); }
inline s32 function_BFCC1B(Word a1, Word a2) { return call<s32>(0xBFCC1B, 0, {a1, a2}); }
inline s32 function_BFCE0B(Word a1) { return call<s32>(0xBFCE0B, 0, {a1}); }
}
}
