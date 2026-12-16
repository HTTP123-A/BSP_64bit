// xmenuab9240e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenuab9240e_types.h"

namespace game::xmenuab9240e {
constexpr u32 kTable_GuiSection = 0xD5C8E8;   // table of functions
constexpr u32 kTable_GuiText = 0xD5C6C8;   // table of functions
constexpr u32 kText_Align = 0xCED1A8;   // "Align"
constexpr u32 kText_Bottom = 0xCE92D0;   // "Bottom"
constexpr u32 kText_Center = 0xD5C67C;   // "Center"
constexpr u32 kText_ClockWise = 0xD5C8B8;   // "ClockWise"
constexpr u32 kText_DefaultShadow = 0xD5C624;   // "DefaultShadow"
constexpr u32 kText_DefaultText = 0xD5C684;   // "DefaultText"
constexpr u32 kText_Disabled = 0xD5C634;   // "Disabled"
constexpr u32 kText_DistanceBetweenLines = 0xD5C690;   // "DistanceBetweenLines"
constexpr u32 kText_Focus = 0xD5C64C;   // "Focus"
constexpr u32 kText_Font = 0xD5C6C0;   // "Font"
constexpr u32 kText_FontScale = 0xD5C6B4;   // "FontScale"
constexpr u32 kText_Front = 0xCE92C8;   // "Front"
constexpr u32 kText_Justified = 0xD5C670;   // "Justified"
constexpr u32 kText_Left = 0xCE92E4;   // "Left"
constexpr u32 kText_MISColors = 0xD5C654;   // "MISColors"
constexpr u32 kText_Multiline = 0xD5C6A8;   // "Multiline"
constexpr u32 kText_Normal = 0xCECD20;   // "Normal"
constexpr u32 kText_PosArray = 0xD5C7D0;   // "PosArray"
constexpr u32 kText_Right = 0xCE92DC;   // "Right"
constexpr u32 kText_RimWidthPercent = 0xD5C890;   // "RimWidthPercent"
constexpr u32 kText_Selected = 0xD5C640;   // "Selected"
constexpr u32 kText_ShaderName = 0xD5C3CC;   // "ShaderName"
constexpr u32 kText_ShadowColor = 0xD5C60C;   // "ShadowColor"
constexpr u32 kText_ShadowOffset = 0xD5C5E8;   // "ShadowOffset"
constexpr u32 kText_ShadowPos = 0xD5C5F8;   // "ShadowPos"
constexpr u32 kText_Shadowed = 0xD5C618;   // "Shadowed"
constexpr u32 kText_StartAngle = 0xD5C8C4;   // "StartAngle"
constexpr u32 kText_Texture = 0xCE5FEC;   // "Texture"
constexpr u32 kText_TextureAngle = 0xD5C8A8;   // "TextureAngle"
constexpr u32 kText_TextureMode = 0xD5C884;   // "TextureMode"
constexpr u32 kText_Top = 0xCE92D8;   // "Top"
constexpr u32 kText_U0 = 0xD5C8A4;   // "U0"
constexpr u32 kText_U1 = 0xD5C8A0;   // "U1"
constexpr u32 kText_Value = 0xD5C8D0;   // "Value"
constexpr u32 kText_VerticalAlign = 0xD5C660;   // "VerticalAlign"
constexpr u32 kText_cBlendFactor = 0xD5C454;   // "cBlendFactor"
constexpr u32 kText_cHighColor = 0xD5C464;   // "cHighColor"
constexpr u32 kText_cLowColor = 0xD5C470;   // "cLowColor"
constexpr u32 kText_cOverbrightFactor = 0xD5C47C;   // "cOverbrightFactor"
constexpr u32 kText_guidefault_mshd = 0xD5C25C;   // "guidefault.mshd"
inline float& g_E12FD4 = global<float>(0xE12FD4);
inline s32& g_E12FD8 = global<s32>(0xE12FD8);
inline s32& g_E12FDC = global<s32>(0xE12FDC);
inline s32& g_E12FE0 = global<s32>(0xE12FE0);
inline s32& g_E12FE4 = global<s32>(0xE12FE4);
inline float& g_F8BE38 = global<float>(0xF8BE38);
inline float& g_F8BE3C = global<float>(0xF8BE3C);
inline float& g_F8BE40 = global<float>(0xF8BE40);
inline float& g_F8BE44 = global<float>(0xF8BE44);
inline u8& g_F8BE48 = global<u8>(0xF8BE48);
namespace exe {
inline s32 GuiWidget_SetLocalPositionAndBounds(Word self, Word a1) { return call<s32>(0xAA7DC0, self, {a1}); }
inline s32 UIContext_Construct(Word self, Word a1) { return callVia<s32>(k3_00AA9390, 0xAA9390, self, {a1}); }
inline s32 GuiWidget_CopyConstruct(Word self, Word a1) { return call<s32>(0xAA9520, self, {a1}); }
inline s32 UIContext_RegisterClipParameters(Word self, Word a1) { return call<s32>(0xAA9F10, self, {a1}); }
inline s32 GuiWidget_ReadPropertiesAndChildren(Word self, Word a1) { return call<s32>(0xAAA710, self, {a1}); }
inline s32 GuiWidget_DescribeProperties(Word self, Word a1) { return call<s32>(0xAAAED0, self, {a1}); }
inline s32 GuiText_ApplyShadowPreset(Word self, Word a1) { return call<s32>(0xAB72D0, self, {a1}); }
inline s32 TextContext_EnsureDrawSections(Word self) { return call<s32>(0xAB8530, self); }
inline s32 GuiText_EnsureCursorModel(Word self) { return call<s32>(0xAB8910, self); }
inline s32 GuiText_SetFontByName(Word self, Word a1) { return call<s32>(0xAB8C30, self, {a1}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiCurve_SetTexture(Word self, Word a1) { return callVia<s32>(k3_00ABDD80, 0xABDD80, self, {a1}); }
inline s32 GuiWidget_SetQuadFloats(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xABE6E0, self, {a1, a2, a3, a4}); }
inline Object_4* Font_SelectGlyph(Word self, Word a1) { return call<Object_4*>(0xAD4480, self, {a1}); }
inline s32 Material_SetParameterOwner(Word self, Word a1, Word a2) { return call<s32>(0xB18A40, self, {a1, a2}); }
inline s32 Material_RegisterFloat4Parameter(Word self, Word a1, Word a2) { return call<s32>(0xB18AA0, self, {a1, a2}); }
inline s32 Material_RegisterFloatParameter(Word self, Word a1, Word a2) { return call<s32>(0xB18B20, self, {a1, a2}); }
inline Object_5* Geometry_GetVertexStream(Word self, Word a1) { return call<Object_5*>(0xB73260, self, {a1}); }
inline s32 MeshObject_AllocationContextEntry() { return call<s32>(0xB73B60, 0); }
inline Object_31* MeshObject_Construct(Word self) { return call<Object_31*>(0xB73D70, self); }
inline Geometry* GeneratedModel_GetGeometry(Word self, Word a1) { return call<Geometry*>(0xB74640, self, {a1}); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xB75170, self, {a1, a2, a3, a4}); }
inline bool TaggedValue_Equals(Word self, Word a1) { return callVia<bool>(k3_00BD5680, 0xBD5680, self, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 function_4222C0(Word self, Word a1) { return call<s32>(0x4222C0, self, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
inline Object_20* STL_Pod8Range_Copy(Word a1, Word a2, Word a3) { return call<Object_20*>(0x43B920, 0, {a1, a2, a3}); }
inline Material* Material_CreateForEffectName(Word self) { return call<Material*>(0x535320, self); }
inline s32 FloatArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_008153E0, 0x8153E0, self, {a1}); }
inline s32 FloatArray_Resize(Word self, Word a1) { return callVia<s32>(k3_00818030, 0x818030, self, {a1}); }
inline s32 NativeQwordVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_0086A350, 0x86A350, self, {a1}); }
}
}
