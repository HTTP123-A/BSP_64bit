// xmenuab9240e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenuab9240e_types.h"

namespace game::xmenuab9240e {
constexpr u32 kTable_GuiSection = game::exe::vtable::MenuSection;   // table of functions
constexpr u32 kTable_GuiText = game::exe::var::rdata::guiTextVtable;   // table of functions
constexpr u32 kText_Align = game::exe::var::text::Align;   // "Align"
constexpr u32 kText_Bottom = game::exe::var::text::Bottom;   // "Bottom"
constexpr u32 kText_Center = game::exe::var::text::Center;   // "Center"
constexpr u32 kText_ClockWise = game::exe::var::text::ClockWise;   // "ClockWise"
constexpr u32 kText_DefaultShadow = game::exe::var::text::DefaultShadow;   // "DefaultShadow"
constexpr u32 kText_DefaultText = game::exe::var::text::DefaultText;   // "DefaultText"
constexpr u32 kText_Disabled = game::exe::var::text::Disabled;   // "Disabled"
constexpr u32 kText_DistanceBetweenLines = game::exe::var::text::DistanceBetweenLines;   // "DistanceBetweenLines"
constexpr u32 kText_Focus = game::exe::var::text::Focus;   // "Focus"
constexpr u32 kText_Font = game::exe::var::text::Font;   // "Font"
constexpr u32 kText_FontScale = game::exe::var::text::FontScale;   // "FontScale"
constexpr u32 kText_Front = game::exe::var::text::Front;   // "Front"
constexpr u32 kText_Justified = game::exe::var::text::Justified;   // "Justified"
constexpr u32 kText_Left = game::exe::var::text::Left;   // "Left"
constexpr u32 kText_MISColors = game::exe::var::text::MISColors;   // "MISColors"
constexpr u32 kText_Multiline = game::exe::var::text::Multiline;   // "Multiline"
constexpr u32 kText_Normal = game::exe::var::text::Normal;   // "Normal"
constexpr u32 kText_PosArray = game::exe::var::text::PosArray;   // "PosArray"
constexpr u32 kText_Right = game::exe::var::text::Right;   // "Right"
constexpr u32 kText_RimWidthPercent = game::exe::var::text::RimWidthPercent;   // "RimWidthPercent"
constexpr u32 kText_Selected = game::exe::var::text::Selected;   // "Selected"
constexpr u32 kText_ShaderName = game::exe::var::text::ShaderName;   // "ShaderName"
constexpr u32 kText_ShadowColor = game::exe::var::text::ShadowColor;   // "ShadowColor"
constexpr u32 kText_ShadowOffset = game::exe::var::text::ShadowOffset;   // "ShadowOffset"
constexpr u32 kText_ShadowPos = game::exe::var::text::ShadowPos;   // "ShadowPos"
constexpr u32 kText_Shadowed = game::exe::var::text::Shadowed;   // "Shadowed"
constexpr u32 kText_StartAngle = game::exe::var::text::StartAngle;   // "StartAngle"
constexpr u32 kText_Texture = game::exe::var::text::Texture;   // "Texture"
constexpr u32 kText_TextureAngle = game::exe::var::text::TextureAngle;   // "TextureAngle"
constexpr u32 kText_TextureMode = game::exe::var::text::TextureMode;   // "TextureMode"
constexpr u32 kText_Top = game::exe::var::text::Top;   // "Top"
constexpr u32 kText_U0 = game::exe::var::rdata::rdata_D5C8A4;   // "U0"
constexpr u32 kText_U1 = game::exe::var::rdata::rdata_D5C8A0;   // "U1"
constexpr u32 kText_Value = game::exe::var::text::Value;   // "Value"
constexpr u32 kText_VerticalAlign = game::exe::var::text::VerticalAlign;   // "VerticalAlign"
constexpr u32 kText_cBlendFactor = game::exe::var::text::cBlendFactor;   // "cBlendFactor"
constexpr u32 kText_cHighColor = game::exe::var::text::cHighColor;   // "cHighColor"
constexpr u32 kText_cLowColor = game::exe::var::text::cLowColor;   // "cLowColor"
constexpr u32 kText_cOverbrightFactor = game::exe::var::text::cOverbrightFactor;   // "cOverbrightFactor"
constexpr u32 kText_guidefault_mshd = game::exe::var::text::guidefault_mshd;   // "guidefault.mshd"
inline float& g_E12FD4 = global<float>(game::exe::var::menu::inValue);
inline s32& g_E12FD8 = global<s32>(game::exe::var::menu::textShadowPresetValue);
inline s32& g_E12FDC = global<s32>(game::exe::var::data::data_E12FDC);
inline s32& g_E12FE0 = global<s32>(game::exe::var::data::data_E12FE0);
inline s32& g_E12FE4 = global<s32>(game::exe::var::data::data_E12FE4);
inline float& g_F8BE38 = global<float>(game::exe::var::data::data_F8BE38);
inline float& g_F8BE3C = global<float>(game::exe::var::data::data_F8BE3C);
inline float& g_F8BE40 = global<float>(game::exe::var::data::data_F8BE40);
inline float& g_F8BE44 = global<float>(game::exe::var::data::data_F8BE44);
inline u8& g_F8BE48 = global<u8>(game::exe::var::data::data_F8BE48);
namespace exe {
inline s32 GuiWidget_SetLocalPositionAndBounds(Word self, Word a1) { return callVia<s32>(k3_00AA7DC0, game::exe::fn::widget::setLocalPlace, self, {a1}); }
inline s32 UIContext_Construct(Word self, Word a1) { return callVia<s32>(k3_00AA9390, game::exe::fn::menu::constructWidget, self, {a1}); }
inline s32 GuiWidget_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00AA9520, game::exe::fn::menu::copyWidget, self, {a1}); }
inline s32 UIContext_RegisterClipParameters(Word self, Word a1) { return callVia<s32>(k3_00AA9F10, game::exe::fn::menu::linkClipping, self, {a1}); }
inline s32 GuiWidget_ReadPropertiesAndChildren(Word self, Word a1) { return callVia<s32>(k3_00AAA710, game::exe::fn::menu::readWidget, self, {a1}); }
inline s32 GuiWidget_DescribeProperties(Word self, Word a1) { return callVia<s32>(k3_00AAAED0, game::exe::fn::menu::writeWidget, self, {a1}); }
inline s32 GuiText_ApplyShadowPreset(Word self, Word a1) { return callVia<s32>(k3_00AB72D0, game::exe::fn::render::BSP_GuiText_ApplyShadowPreset, self, {a1}); }
inline s32 TextContext_EnsureDrawSections(Word self) { return callVia<s32>(k3_00AB8530, game::exe::fn::menu::ensureElements, self); }
inline s32 GuiText_EnsureCursorModel(Word self) { return callVia<s32>(k3_00AB8910, game::exe::fn::guiText::ensureCursorModel, self); }
inline s32 GuiText_SetFontByName(Word self, Word a1) { return callVia<s32>(k3_00AB8C30, game::exe::fn::menu::setFont, self, {a1}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiCurve_SetTexture(Word self, Word a1) { return callVia<s32>(k3_00ABDD80, game::exe::fn::render::BSP_GuiCurve_SetTexture, self, {a1}); }
inline s32 GuiWidget_SetQuadFloats(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00ABE6E0, game::exe::fn::hud::BSP_GuiWidget_SetQuadFloats, self, {a1, a2, a3, a4}); }
inline Object_4* Font_SelectGlyph(Word self, Word a1) { return callVia<Object_4*>(k3_00AD4480, game::exe::fn::menu::glyph, self, {a1}); }
inline s32 Material_SetParameterOwner(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18A40, game::exe::fn::menu::setOwner, self, {a1, a2}); }
inline s32 Material_RegisterFloat4Parameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18AA0, game::exe::fn::effects::colourOfMaterial, self, {a1, a2}); }
inline s32 Material_RegisterFloatParameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18B20, game::exe::fn::effects::numberOfMaterial, self, {a1, a2}); }
inline Object_5* Geometry_GetVertexStream(Word self, Word a1) { return callVia<Object_5*>(k3_00B73260, game::exe::fn::effects::vertexStream, self, {a1}); }
inline s32 MeshObject_AllocationContextEntry() { return callVia<s32>(k3_00B73B60, game::exe::fn::menu::allocateMesh, 0); }
inline Object_31* MeshObject_Construct(Word self) { return callVia<Object_31*>(k3_00B73D70, game::exe::fn::menu::constructMesh, self); }
inline Geometry* GeneratedModel_GetGeometry(Word self, Word a1) { return callVia<Geometry*>(k3_00B74640, game::exe::fn::effects::geometry, self, {a1}); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00B75170, game::exe::fn::menu::setMesh, self, {a1, a2, a3, a4}); }
inline bool TaggedValue_Equals(Word self, Word a1) { return callVia<bool>(k3_00BD5680, game::exe::fn::taggedValue::equals, self, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 function_4222C0(Word self, Word a1) { return callVia<s32>(k3_004222C0, game::exe::fn::menu::cam4PairPush, self, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline Object_20* STL_Pod8Range_Copy(Word a1, Word a2, Word a3) { return callVia<Object_20*>(k3_0043B920, game::exe::fn::other::STL_Pod8Range_Copy_0043B920, 0, {a1, a2, a3}); }
inline Material* Material_CreateForEffectName(Word self) { return callVia<Material*>(k3_00535320, game::exe::fn::menu::createMaterial, self); }
inline s32 FloatArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_008153E0, game::exe::fn::other::BSP_FloatArray_Reserve, self, {a1}); }
inline s32 FloatArray_Resize(Word self, Word a1) { return callVia<s32>(k3_00818030, game::exe::fn::floatArray::resize, self, {a1}); }
inline s32 NativeQwordVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_0086A350, game::exe::fn::other::BSP_NativeQwordVector_Reserve_0086A350, self, {a1}); }
}
}
