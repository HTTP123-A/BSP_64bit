// xrenderb35be0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb35be0f_types.h"

namespace game::xrenderb35be0f {
constexpr u32 kText_BiNormal = game::exe::var::text::BiNormal;   // "BiNormal"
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
constexpr u32 kText_Normal = game::exe::var::text::Normal;   // "Normal"
constexpr u32 kText_ObjectSpacePos = game::exe::var::text::ObjectSpacePos;   // "ObjectSpacePos"
constexpr u32 kText_ScreenSpacePos = game::exe::var::text::ScreenSpacePos;   // "ScreenSpacePos"
constexpr u32 kText_Tangent = game::exe::var::text::Tangent;   // "Tangent"
constexpr u32 kText_WorldSpacePos = game::exe::var::text::WorldSpacePos;   // "WorldSpacePos"
namespace exe {
inline s32 PointerArray_ReserveMinimumTen(Word self, Word a1) { return callVia<s32>(k3_00B34680, game::exe::fn::other::BSP_PointerArray_ReserveMinimumTen, self, {a1}); }
inline s32 ShaderField_ConstructNamed(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00B34E20, game::exe::fn::render::BSP_ShaderField_ConstructNamed, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
}
}
