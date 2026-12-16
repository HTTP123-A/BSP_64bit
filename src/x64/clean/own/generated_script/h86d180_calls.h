#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h86d180_types.h"

namespace game::h86d180 {
constexpr u32 kText_Alpha = 0xCE4E8C;   // "Alpha"
constexpr u32 kText_AlphaScale = 0xD0D8FC;   // "AlphaScale"
constexpr u32 kText_AlphaScaler = 0xD0D8F0;   // "AlphaScaler"
constexpr u32 kText_BoneCount = 0xD0D8B4;   // "BoneCount"
constexpr u32 kText_BoneLength = 0xD0D8C0;   // "BoneLength"
constexpr u32 kText_DisplacementScale = 0xD0D7D8;   // "DisplacementScale"
constexpr u32 kText_Divisions = 0xD0D948;   // "Divisions"
constexpr u32 kText_FadeIn = 0xD0D894;   // "FadeIn"
constexpr u32 kText_FitToWater = 0xD0D954;   // "FitToWater"
constexpr u32 kText_FullLines = 0xD0D928;   // "FullLines"
constexpr u32 kText_HeadingLength = 0xD0D838;   // "HeadingLength"
constexpr u32 kText_HeadingLines = 0xD0D848;   // "HeadingLines"
constexpr u32 kText_HeightScale = 0xCE9640;   // "HeightScale"
constexpr u32 kText_HeightX = 0xD0D8A4;   // "HeightX"
constexpr u32 kText_HeightY = 0xD0D89C;   // "HeightY"
constexpr u32 kText_HorizDivisions = 0xD0D808;   // "HorizDivisions"
constexpr u32 kText_HorizTessPower = 0xD0D7F8;   // "HorizTessPower"
constexpr u32 kText_LOD = 0xD0D934;   // "LOD"
constexpr u32 kText_Length = 0xD0D8AC;   // "Length"
constexpr u32 kText_Lifetime = 0xD0D740;   // "Lifetime"
constexpr u32 kText_LineDistance = 0xD0D938;   // "LineDistance"
constexpr u32 kText_LocalSpace = 0xD0D864;   // "LocalSpace"
constexpr u32 kText_SegmentCount = 0xD0D828;   // "SegmentCount"
constexpr u32 kText_ShowBackwards = 0xD0D960;   // "ShowBackwards"
constexpr u32 kText_ShowForward = 0xD0D970;   // "ShowForward"
constexpr u32 kText_StartSpeed = 0xCFCCFC;   // "StartSpeed"
constexpr u32 kText_StartTime = 0xD0D888;   // "StartTime"
constexpr u32 kText_StopSpeed = 0xD0D870;   // "StopSpeed"
constexpr u32 kText_StopTime = 0xD0D87C;   // "StopTime"
constexpr u32 kText_TextureFile = 0xCE9400;   // "TextureFile"
constexpr u32 kText_TextureFile2 = 0xD0D908;   // "TextureFile2"
constexpr u32 kText_TextureRate = 0xD0D91C;   // "TextureRate"
constexpr u32 kText_TimeScale = 0xCE9620;   // "TimeScale"
constexpr u32 kText_VertTessPower = 0xD0D818;   // "VertTessPower"
constexpr u32 kText_WaterSpray = 0xD0D7CC;   // "WaterSpray"
constexpr u32 kText_Width = 0xD0CB40;   // "Width"
constexpr u32 kText_WidthOffset = 0xD0D8CC;   // "WidthOffset"
constexpr u32 kText_WidthScale = 0xD0D8E4;   // "WidthScale"
constexpr u32 kText_WidthScaler = 0xD0D8D8;   // "WidthScaler"
constexpr u32 kText_WidthSpeed = 0xD0CB34;   // "WidthSpeed"
constexpr u32 kText_WidthWave = 0xD0D858;   // "WidthWave"
inline Ref<Renderer>& g_renderer = global<Ref<Renderer>>(0xF8D394);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline bool LuaObject_IsString(Word self) { return call<bool>(0xB660A0, self); }
inline bool LuaObject_IsTable(Word self) { return call<bool>(0xB661B0, self); }
inline u8 LuaObject_GetBoolean(Word self) { return call<u8>(0xB66250, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline u32 LuaObject_GetInteger(Word self) { return call<u32>(0xB66290, self); }
inline const char* LuaObject_GetString(Word self) { return call<const char*>(0xB662B0, self); }
inline u8 LuaReference_GetBooleanOrDefault(Word self, Word a1) { return callVia<u8>(k3_00B662F0, 0xB662F0, self, {a1}); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, 0xB66330, self, {a1}); }
inline u32 LuaReference_GetIntegerOrDefault(Word self, Word a1) { return callVia<u32>(k3_00B66380, 0xB66380, self, {a1}); }
inline bool LuaObject_IsUnbound(Word a1) { return callVia<bool>(k3_00B66420, 0xB66420, 0, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return call<s32>(0xB67190, self, {a1, a2}); }
inline s32 LuaObject_Destruct(Word self) { return call<s32>(0xB67700, self); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67720, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline s32 WaterTracerResource_Initialize(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15, Word a16, Word a17) { return call<s32>(0xBADC70, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17}); }
inline s32 WaterSprayResource_Construct(Word self, Word a1) { return callVia<s32>(k3_00BAE2E0, 0xBAE2E0, self, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 FloatArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_008153E0, 0x8153E0, self, {a1}); }
inline s32 EffectComponent_ReadLuaBase(Word self, Word a1) { return callVia<s32>(k3_00868BF0, 0x868BF0, self, {a1}); }
inline s32 TracerParameterCurve_LoadLua(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00869E40, 0x869E40, 0, {a1, a2, a3}); }
inline s32 NativeDwordVector_Reserve(Word self, Word a1) { return call<s32>(0x86A220, self, {a1}); }
inline s32 NativeQwordVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_0086A350, 0x86A350, self, {a1}); }
inline s32 EffectWaterTracer_DestroyCurves(Word self, Word ebx_) { return callWith<s32>(0x86C120, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
}
}
