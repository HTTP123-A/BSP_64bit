#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hab7b60_types.h"

namespace game::hab7b60 {
constexpr u32 kText_Align = 0xCED1A8;   // "Align"
constexpr u32 kText_Behind = 0xD5C604;   // "Behind"
constexpr u32 kText_Bottom = 0xCE92D0;   // "Bottom"
constexpr u32 kText_Center = 0xD5C67C;   // "Center"
constexpr u32 kText_DefaultShadow = 0xD5C624;   // "DefaultShadow"
constexpr u32 kText_DefaultText = 0xD5C684;   // "DefaultText"
constexpr u32 kText_Disabled = 0xD5C634;   // "Disabled"
constexpr u32 kText_DistanceBetweenLines = 0xD5C690;   // "DistanceBetweenLines"
constexpr u32 kText_Focus = 0xD5C64C;   // "Focus"
constexpr u32 kText_Font = 0xD5C6C0;   // "Font"
constexpr u32 kText_FontScale = 0xD5C6B4;   // "FontScale"
constexpr u32 kText_Justified = 0xD5C670;   // "Justified"
constexpr u32 kText_Left = 0xCE92E4;   // "Left"
constexpr u32 kText_MISColors = 0xD5C654;   // "MISColors"
constexpr u32 kText_Multiline = 0xD5C6A8;   // "Multiline"
constexpr u32 kText_Normal = 0xCECD20;   // "Normal"
constexpr u32 kText_Right = 0xCE92DC;   // "Right"
constexpr u32 kText_Selected = 0xD5C640;   // "Selected"
constexpr u32 kText_ShaderName = 0xD5C3CC;   // "ShaderName"
constexpr u32 kText_ShadowColor = 0xD5C60C;   // "ShadowColor"
constexpr u32 kText_ShadowOffset = 0xD5C5E8;   // "ShadowOffset"
constexpr u32 kText_ShadowPos = 0xD5C5F8;   // "ShadowPos"
constexpr u32 kText_Shadowed = 0xD5C618;   // "Shadowed"
constexpr u32 kText_Top = 0xCE92D8;   // "Top"
constexpr u32 kText_VerticalAlign = 0xD5C660;   // "VerticalAlign"
namespace exe {
inline s32 GuiWidget_DescribeProperties(Word self, Word a1) { return call<s32>(0xAAAED0, self, {a1}); }
inline bool TaggedValue_Equals(Word self, Word a1) { return callVia<bool>(k3_00BD5680, 0xBD5680, self, {a1}); }
}
}
