#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hab7b60_types.h"

namespace game::hab7b60 {
constexpr u32 kText_Align = game::exe::var::text::Align;   // "Align"
constexpr u32 kText_Behind = game::exe::var::text::Behind;   // "Behind"
constexpr u32 kText_Bottom = game::exe::var::text::Bottom;   // "Bottom"
constexpr u32 kText_Center = game::exe::var::text::Center;   // "Center"
constexpr u32 kText_DefaultShadow = game::exe::var::text::DefaultShadow;   // "DefaultShadow"
constexpr u32 kText_DefaultText = game::exe::var::text::DefaultText;   // "DefaultText"
constexpr u32 kText_Disabled = game::exe::var::text::Disabled;   // "Disabled"
constexpr u32 kText_DistanceBetweenLines = game::exe::var::text::DistanceBetweenLines;   // "DistanceBetweenLines"
constexpr u32 kText_Focus = game::exe::var::text::Focus;   // "Focus"
constexpr u32 kText_Font = game::exe::var::text::Font;   // "Font"
constexpr u32 kText_FontScale = game::exe::var::text::FontScale;   // "FontScale"
constexpr u32 kText_Justified = game::exe::var::text::Justified;   // "Justified"
constexpr u32 kText_Left = game::exe::var::text::Left;   // "Left"
constexpr u32 kText_MISColors = game::exe::var::text::MISColors;   // "MISColors"
constexpr u32 kText_Multiline = game::exe::var::text::Multiline;   // "Multiline"
constexpr u32 kText_Normal = game::exe::var::text::Normal;   // "Normal"
constexpr u32 kText_Right = game::exe::var::text::Right;   // "Right"
constexpr u32 kText_Selected = game::exe::var::text::Selected;   // "Selected"
constexpr u32 kText_ShaderName = game::exe::var::text::ShaderName;   // "ShaderName"
constexpr u32 kText_ShadowColor = game::exe::var::text::ShadowColor;   // "ShadowColor"
constexpr u32 kText_ShadowOffset = game::exe::var::text::ShadowOffset;   // "ShadowOffset"
constexpr u32 kText_ShadowPos = game::exe::var::text::ShadowPos;   // "ShadowPos"
constexpr u32 kText_Shadowed = game::exe::var::text::Shadowed;   // "Shadowed"
constexpr u32 kText_Top = game::exe::var::text::Top;   // "Top"
constexpr u32 kText_VerticalAlign = game::exe::var::text::VerticalAlign;   // "VerticalAlign"
namespace exe {
inline s32 GuiWidget_DescribeProperties(Word self, Word a1) { return callVia<s32>(k3_00AAAED0, game::exe::fn::menu::writeWidget, self, {a1}); }
inline bool TaggedValue_Equals(Word self, Word a1) { return callVia<bool>(k3_00BD5680, game::exe::fn::taggedValue::equals, self, {a1}); }
}
}
