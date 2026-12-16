// xrenderb35be0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb35be0f_types.h"

namespace game::xrenderb35be0f {
constexpr u32 kText_BiNormal = 0xD5F4E0;   // "BiNormal"
constexpr u32 kText_CustomValue0 = 0xD5F4D0;   // "CustomValue0"
constexpr u32 kText_CustomValue1 = 0xD5F4C0;   // "CustomValue1"
constexpr u32 kText_CustomValue2 = 0xD5F4B0;   // "CustomValue2"
constexpr u32 kText_CustomValue3 = 0xD5F4A0;   // "CustomValue3"
constexpr u32 kText_CustomVec2_0 = 0xD5F490;   // "CustomVec2_0"
constexpr u32 kText_CustomVec2_1 = 0xD5F480;   // "CustomVec2_1"
constexpr u32 kText_CustomVec2_2 = 0xD5F470;   // "CustomVec2_2"
constexpr u32 kText_CustomVec2_3 = 0xD5F460;   // "CustomVec2_3"
constexpr u32 kText_CustomVec4_0 = 0xD5F450;   // "CustomVec4_0"
constexpr u32 kText_CustomVec4_1 = 0xD5F440;   // "CustomVec4_1"
constexpr u32 kText_Normal = 0xCECD20;   // "Normal"
constexpr u32 kText_ObjectSpacePos = 0xD5F504;   // "ObjectSpacePos"
constexpr u32 kText_ScreenSpacePos = 0xD5F514;   // "ScreenSpacePos"
constexpr u32 kText_Tangent = 0xD5F4EC;   // "Tangent"
constexpr u32 kText_WorldSpacePos = 0xD5F4F4;   // "WorldSpacePos"
namespace exe {
inline s32 PointerArray_ReserveMinimumTen(Word self, Word a1) { return call<s32>(0xB34680, self, {a1}); }
inline s32 ShaderField_ConstructNamed(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00B34E20, 0xB34E20, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
}
}
