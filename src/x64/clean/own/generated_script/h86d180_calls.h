#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h86d180_types.h"

namespace game::h86d180 {
constexpr u32 kText_Alpha = game::exe::var::text::Alpha;   // "Alpha"
constexpr u32 kText_AlphaScale = game::exe::var::text::AlphaScale;   // "AlphaScale"
constexpr u32 kText_AlphaScaler = game::exe::var::text::AlphaScaler;   // "AlphaScaler"
constexpr u32 kText_BoneCount = game::exe::var::text::BoneCount;   // "BoneCount"
constexpr u32 kText_BoneLength = game::exe::var::text::BoneLength;   // "BoneLength"
constexpr u32 kText_DisplacementScale = game::exe::var::text::DisplacementScale;   // "DisplacementScale"
constexpr u32 kText_Divisions = game::exe::var::text::Divisions;   // "Divisions"
constexpr u32 kText_FadeIn = game::exe::var::text::FadeIn;   // "FadeIn"
constexpr u32 kText_FitToWater = game::exe::var::text::FitToWater;   // "FitToWater"
constexpr u32 kText_FullLines = game::exe::var::text::FullLines;   // "FullLines"
constexpr u32 kText_HeadingLength = game::exe::var::text::HeadingLength;   // "HeadingLength"
constexpr u32 kText_HeadingLines = game::exe::var::text::HeadingLines;   // "HeadingLines"
constexpr u32 kText_HeightScale = game::exe::var::text::HeightScale;   // "HeightScale"
constexpr u32 kText_HeightX = game::exe::var::text::HeightX;   // "HeightX"
constexpr u32 kText_HeightY = game::exe::var::text::HeightY;   // "HeightY"
constexpr u32 kText_HorizDivisions = game::exe::var::text::HorizDivisions;   // "HorizDivisions"
constexpr u32 kText_HorizTessPower = game::exe::var::text::HorizTessPower;   // "HorizTessPower"
constexpr u32 kText_LOD = game::exe::var::text::LOD;   // "LOD"
constexpr u32 kText_Length = game::exe::var::text::Length;   // "Length"
constexpr u32 kText_Lifetime = game::exe::var::text::Lifetime;   // "Lifetime"
constexpr u32 kText_LineDistance = game::exe::var::text::LineDistance;   // "LineDistance"
constexpr u32 kText_LocalSpace = game::exe::var::text::LocalSpace;   // "LocalSpace"
constexpr u32 kText_SegmentCount = game::exe::var::text::SegmentCount;   // "SegmentCount"
constexpr u32 kText_ShowBackwards = game::exe::var::text::ShowBackwards;   // "ShowBackwards"
constexpr u32 kText_ShowForward = game::exe::var::text::ShowForward;   // "ShowForward"
constexpr u32 kText_StartSpeed = game::exe::var::text::StartSpeed;   // "StartSpeed"
constexpr u32 kText_StartTime = game::exe::var::text::StartTime;   // "StartTime"
constexpr u32 kText_StopSpeed = game::exe::var::text::StopSpeed;   // "StopSpeed"
constexpr u32 kText_StopTime = game::exe::var::text::StopTime;   // "StopTime"
constexpr u32 kText_TextureFile = game::exe::var::text::TextureFile;   // "TextureFile"
constexpr u32 kText_TextureFile2 = game::exe::var::text::TextureFile2;   // "TextureFile2"
constexpr u32 kText_TextureRate = game::exe::var::text::TextureRate;   // "TextureRate"
constexpr u32 kText_TimeScale = game::exe::var::text::TimeScale;   // "TimeScale"
constexpr u32 kText_VertTessPower = game::exe::var::text::VertTessPower;   // "VertTessPower"
constexpr u32 kText_WaterSpray = game::exe::var::text::WaterSpray;   // "WaterSpray"
constexpr u32 kText_Width = game::exe::var::text::Width;   // "Width"
constexpr u32 kText_WidthOffset = game::exe::var::text::WidthOffset;   // "WidthOffset"
constexpr u32 kText_WidthScale = game::exe::var::text::WidthScale;   // "WidthScale"
constexpr u32 kText_WidthScaler = game::exe::var::text::WidthScaler;   // "WidthScaler"
constexpr u32 kText_WidthSpeed = game::exe::var::text::WidthSpeed;   // "WidthSpeed"
constexpr u32 kText_WidthWave = game::exe::var::text::WidthWave;   // "WidthWave"
inline Ref<Renderer>& g_renderer = global<Ref<Renderer>>(game::exe::var::mission::renderer);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline bool LuaObject_IsString(Word self) { return callVia<bool>(k3_00B660A0, game::exe::fn::script::BSP_LuaObject_IsString, self); }
inline bool LuaObject_IsTable(Word self) { return callVia<bool>(k3_00B661B0, game::exe::fn::luaObject::isTable, self); }
inline u8 LuaObject_GetBoolean(Word self) { return callVia<u8>(k3_00B66250, game::exe::fn::mission::yesNo, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline u32 LuaObject_GetInteger(Word self) { return callVia<u32>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline const char* LuaObject_GetString(Word self) { return callVia<const char*>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline u8 LuaReference_GetBooleanOrDefault(Word self, Word a1) { return callVia<u8>(k3_00B662F0, game::exe::fn::script::BSP_LuaReference_GetBooleanOrDefault, self, {a1}); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, game::exe::fn::luaReference::getFloatOrDefault, self, {a1}); }
inline u32 LuaReference_GetIntegerOrDefault(Word self, Word a1) { return callVia<u32>(k3_00B66380, game::exe::fn::luaReference::getIntegerOrDefault, self, {a1}); }
inline bool LuaObject_IsUnbound(Word a1) { return callVia<bool>(k3_00B66420, game::exe::fn::mission::pairsOver, 0, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, game::exe::fn::mission::firstPair, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67190, game::exe::fn::mission::nextPair, self, {a1, a2}); }
inline s32 LuaObject_Destruct(Word self) { return callVia<s32>(k3_00B67700, game::exe::fn::lua::end, self); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline s32 WaterTracerResource_Initialize(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15, Word a16, Word a17) { return callVia<s32>(k3_00BADC70, game::exe::fn::files::BSP_WaterTracerResource_Initialize, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17}); }
inline s32 WaterSprayResource_Construct(Word self, Word a1) { return callVia<s32>(k3_00BAE2E0, game::exe::fn::files::BSP_WaterSprayResource_Construct, self, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 FloatArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_008153E0, game::exe::fn::other::BSP_FloatArray_Reserve, self, {a1}); }
inline s32 EffectComponent_ReadLuaBase(Word self, Word a1) { return callVia<s32>(k3_00868BF0, game::exe::fn::script::BSP_EffectComponent_ReadLuaBase, self, {a1}); }
inline s32 TracerParameterCurve_LoadLua(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00869E40, game::exe::fn::script::BSP_TracerParameterCurve_LoadLua, 0, {a1, a2, a3}); }
inline s32 NativeDwordVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_0086A220, game::exe::fn::other::BSP_NativeDwordVector_Reserve_0086A220, self, {a1}); }
inline s32 NativeQwordVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_0086A350, game::exe::fn::other::BSP_NativeQwordVector_Reserve_0086A350, self, {a1}); }
inline s32 EffectWaterTracer_DestroyCurves(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::ocean::BSP_EffectWaterTracer_DestroyCurves, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
}
}
