// xrenderb372d0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb372d0f_types.h"

namespace game::xrenderb372d0f {
constexpr u32 kText_CustomValue0 = game::exe::var::text::CustomValue0;   // "CustomValue0"
constexpr u32 kText_CustomValue1 = game::exe::var::text::CustomValue1;   // "CustomValue1"
constexpr u32 kText_CustomValue2 = game::exe::var::text::CustomValue2;   // "CustomValue2"
constexpr u32 kText_CustomValue3 = game::exe::var::text::CustomValue3;   // "CustomValue3"
constexpr u32 kText_CustomVec2_0 = game::exe::var::text::CustomVec2_0;   // "CustomVec2_0"
constexpr u32 kText_CustomVec2_1 = game::exe::var::text::CustomVec2_1;   // "CustomVec2_1"
constexpr u32 kText_CustomVec2_2 = game::exe::var::text::CustomVec2_2;   // "CustomVec2_2"
constexpr u32 kText_CustomVec2_3 = game::exe::var::text::CustomVec2_3;   // "CustomVec2_3"
constexpr u32 kText_CustomVec4_0 = game::exe::var::text::CustomVec4_0;   // "CustomVec4_0"
constexpr u32 kText_CustomVec4_1 = game::exe::var::text::CustomVec4_1;   // "CustomVec4_1"
constexpr u32 kText_Depth = game::exe::var::text::Depth;   // "Depth"
constexpr u32 kText_DiffuseColor = game::exe::var::text::DiffuseColor;   // "DiffuseColor"
constexpr u32 kText_EmissiveColor = game::exe::var::text::EmissiveColor;   // "EmissiveColor"
constexpr u32 kText_Normal = game::exe::var::text::Normal;   // "Normal"
constexpr u32 kText_SpecularColor = game::exe::var::text::SpecularColor;   // "SpecularColor"
constexpr u32 kText_SpecularPower = game::exe::var::text::SpecularPower;   // "SpecularPower"
namespace exe {
inline s32 PointerArray_ReserveMinimumTen(Word self, Word a1) { return callVia<s32>(k3_00B34680, game::exe::fn::other::BSP_PointerArray_ReserveMinimumTen, self, {a1}); }
inline s32 ShaderField_ConstructNamed(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00B34E20, game::exe::fn::render::BSP_ShaderField_ConstructNamed, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
}
}
