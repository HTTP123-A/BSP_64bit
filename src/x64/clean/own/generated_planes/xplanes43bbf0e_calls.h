// xplanes43bbf0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes43bbf0e_types.h"

namespace game::xplanes43bbf0e {
constexpr u32 kTable_WeatherConfig = game::exe::var::rdata::rdata_CE4934;   // table of functions
constexpr u32 kText_BaseAmplitudes = game::exe::var::text::BaseAmplitudes;   // "BaseAmplitudes"
constexpr u32 kText_CameraHimbilimbi = game::exe::var::text::CameraHimbilimbi;   // "CameraHimbilimbi"
constexpr u32 kText_DayTime = game::exe::var::text::DayTime;   // "DayTime"
constexpr u32 kText_EveningEnd = game::exe::var::text::EveningEnd;   // "EveningEnd"
constexpr u32 kText_EveningStart = game::exe::var::text::EveningStart;   // "EveningStart"
constexpr u32 kText_FireMaxModifier = game::exe::var::text::FireMaxModifier;   // "FireMaxModifier"
constexpr u32 kText_FireSmokeModifierDuration = game::exe::var::text::FireSmokeModifierDuration;   // "FireSmokeModifierDuration"
constexpr u32 kText_Frequencies = game::exe::var::text::Frequencies;   // "Frequencies"
constexpr u32 kText_Globals = game::exe::var::text::Globals;   // "Globals"
constexpr u32 kText_HighNoonMaxVisionRange = game::exe::var::text::HighNoonMaxVisionRange;   // "HighNoonMaxVisionRange"
constexpr u32 kText_MorningEnd = game::exe::var::text::MorningEnd;   // "MorningEnd"
constexpr u32 kText_MorningStart = game::exe::var::text::MorningStart;   // "MorningStart"
constexpr u32 kText_NightVisibility = game::exe::var::text::NightVisibility;   // "NightVisibility"
constexpr u32 kText_Scripts_datatables_Globals_lua = game::exe::var::text::Scripts_datatables_Globals_lua;   // "Scripts\datatables\Globals.lua"
constexpr u32 kText_SmokeMaxModifier = game::exe::var::text::SmokeMaxModifier;   // "SmokeMaxModifier"
constexpr u32 kText_StartDayTimeDefault = game::exe::var::text::StartDayTimeDefault;   // "StartDayTimeDefault"
constexpr u32 kText_ViewModeAmpMultipliers = game::exe::var::text::ViewModeAmpMultipliers;   // "ViewModeAmpMultipliers"
constexpr u32 kText_WeatherAmpMultipliers = game::exe::var::text::WeatherAmpMultipliers;   // "WeatherAmpMultipliers"
constexpr u32 kText_WeatherReconModifiers = game::exe::var::text::WeatherReconModifiers;   // "WeatherReconModifiers"
constexpr u32 kText_default = game::exe::var::text::default_;   // "default"
inline Ref<Object_20>& g_E188A8 = global<Ref<Object_20>>(game::exe::var::theGame);
inline u8& g_108D6DC = global<u8>(game::exe::var::render::guardFlag);
inline Ref<ObjectHandle>& g_109CED4 = global<Ref<ObjectHandle>>(game::exe::var::script::colourOfNumberValue);
inline s32& g_109CED8 = global<s32>(game::exe::var::script::colourOfTableValue);
inline s32& g_109CEDC = global<s32>(game::exe::var::mission::numberOfReference);
namespace exe {
inline s32 Renderer_SetClipPlane(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B23E50, game::exe::fn::render::BSP_Renderer_SetClipPlane, self, {a1, a2}); }
inline s32 D3D9Renderer_SetRenderStateCached(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B24460, game::exe::fn::d3D9Renderer::setRenderStateCached, self, {a1, a2}); }
inline s32 FUN(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B24510, game::exe::fn::other::fn_B24510, self, {a1, a2, a3}); }
inline u8 Renderer_EnterOptionalGuard(Word self) { return callVia<u8>(k3_00B33AD0, game::exe::fn::renderer::enterOptionalGuard, self); }
inline s32 Renderer_LeaveOptionalGuard(Word self, Word a1) { return callVia<s32>(k3_00B33B00, game::exe::fn::renderer::leaveOptionalGuard, self, {a1}); }
inline s32 PlaneSet_SetCount(Word self, Word a1) { return callVia<s32>(k3_00B65070, game::exe::fn::planes::BSP_PlaneSet_SetCount, self, {a1}); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline bool LuaObject_IsUnbound(Word a1) { return callVia<bool>(k3_00B66420, game::exe::fn::mission::pairsOver, 0, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_Construct(Word self) { return callVia<s32>(k3_00B66BD0, game::exe::fn::mission::constructScripts, self); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, game::exe::fn::mission::firstPair, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67190, game::exe::fn::mission::nextPair, self, {a1, a2}); }
inline LuaObject* LuaObject_Assign(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67690, game::exe::fn::mission::valueAssign, self, {a1}); }
inline LuaObject* LuaObject_Destruct(Word self, Word eax_) { return callWith<LuaObject*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B69D40, game::exe::fn::mission::runFile, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return callVia<s32>(k3_00B6A020, game::exe::fn::mission::openScripts, self, {a1}); }
inline s32 Camera_GetViewMatrix(Word self) { return callVia<s32>(k3_00B6FCB0, game::exe::fn::cameraInput::viewOfCamera, self); }
inline s32 Camera_GetProjectionMatrix(Word self) { return callVia<s32>(k3_00B6FCF0, game::exe::fn::render::projection, self); }
inline char* SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return callVia<char*>(k3_00BD1120, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 STL_StringScalarTree_EraseRange_N1C(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00444B10, game::exe::fn::stl::stringScalarTreeEraseRangeN1C, self, {a1, a2, a3, a4, a5}); }
inline float* WeatherFloatMap_LookupOrInsert(Word self, Word a1) { return callVia<float*>(k3_00444BE0, game::exe::fn::ocean::BSP_WeatherFloatMap_LookupOrInsert, self, {a1}); }
inline s32 WeatherConfig_ApplyCameraShake(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::camera::BSP_WeatherConfig_ApplyCameraShake, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
}
}
