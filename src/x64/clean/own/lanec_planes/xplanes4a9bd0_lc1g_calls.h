// xplanes4a9bd0_lc1g_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes4a9bd0_lc1g_types.h"

namespace game::xplanes4a9bd0_lc1g {
constexpr u32 kText_DeadEngineFireDelay = game::exe::var::text::DeadEngineFireDelay;   // "DeadEngineFireDelay"
constexpr u32 kText_EngineFireChance = game::exe::var::text::EngineFireChance;   // "EngineFireChance"
constexpr u32 kText_ExplosionChance = game::exe::var::text::ExplosionChance;   // "ExplosionChance"
constexpr u32 kText_ExplosionChanceDistMul = game::exe::var::text::ExplosionChanceDistMul;   // "ExplosionChanceDistMul"
constexpr u32 kText_ExplosionChanceDistRange = game::exe::var::text::ExplosionChanceDistRange;   // "ExplosionChanceDistRange"
constexpr u32 kText_ExplosionExplosionDelay = game::exe::var::text::ExplosionExplosionDelay;   // "ExplosionExplosionDelay"
constexpr u32 kText_LargePlanePartCount = game::exe::var::text::LargePlanePartCount;   // "LargePlanePartCount"
constexpr u32 kText_MaxExplosionNum = game::exe::var::text::MaxExplosionNum;   // "MaxExplosionNum"
constexpr u32 kText_PlanePartBornRange = game::exe::var::text::PlanePartBornRange;   // "PlanePartBornRange"
constexpr u32 kText_PlanePartClassMaxNum = game::exe::var::text::PlanePartClassMaxNum;   // "PlanePartClassMaxNum"
constexpr u32 kText_PlanePartClassWeights = game::exe::var::text::PlanePartClassWeights;   // "PlanePartClassWeights"
constexpr u32 kText_PowerLostExplosionDelay = game::exe::var::text::PowerLostExplosionDelay;   // "PowerLostExplosionDelay"
constexpr u32 kText_SinglePartBornTime = game::exe::var::text::SinglePartBornTime;   // "SinglePartBornTime"
constexpr u32 kText_SmallPlanePartCount = game::exe::var::text::SmallPlanePartCount;   // "SmallPlanePartCount"
constexpr u32 kText_SpinExplosionDelay = game::exe::var::text::SpinExplosionDelay;   // "SpinExplosionDelay"
constexpr u32 kText_SpinVSPowerLostChance = game::exe::var::text::SpinVSPowerLostChance;   // "SpinVSPowerLostChance"
inline float& g_E186F4 = global<float>(game::exe::var::data::data_E186F4);
inline float& g_E186F8 = global<float>(game::exe::var::data::data_E186F8);
inline float& g_E186FC = global<float>(game::exe::var::data::data_E186FC);
inline float& g_E18700 = global<float>(game::exe::var::data::data_E18700);
inline float& g_E18704 = global<float>(game::exe::var::data::data_E18704);
inline float& g_E18708 = global<float>(game::exe::var::data::data_E18708);
inline float& g_E1870C = global<float>(game::exe::var::data::data_E1870C);
inline float& g_E18710 = global<float>(game::exe::var::data::data_E18710);
inline float& g_E18714 = global<float>(game::exe::var::planes::shortestWreck);
inline float& g_E18718 = global<float>(game::exe::var::planes::longestWreck);
inline float& g_E1871C = global<float>(game::exe::var::data::data_E1871C);
inline float& g_E18720 = global<float>(game::exe::var::data::data_E18720);
inline float& g_E18724 = global<float>(game::exe::var::data::data_E18724);
inline float& g_E18728 = global<float>(game::exe::var::data::data_E18728);
inline float& g_E1872C = global<float>(game::exe::var::data::data_E1872C);
inline float& g_E18730 = global<float>(game::exe::var::data::data_E18730);
inline float& g_E18734 = global<float>(game::exe::var::data::data_E18734);
inline float& g_E18738 = global<float>(game::exe::var::data::data_E18738);
inline float& g_E1873C = global<float>(game::exe::var::data::data_E1873C);
inline float& g_E18740 = global<float>(game::exe::var::data::data_E18740);
inline float& g_E18744 = global<float>(game::exe::var::data::data_E18744);
inline float& g_E18748 = global<float>(game::exe::var::data::data_E18748);
inline s32& g_E1874C = global<s32>(game::exe::var::data::data_E1874C);
inline s32& g_E18750 = global<s32>(game::exe::var::data::data_E18750);
inline s32& g_E18754 = global<s32>(game::exe::var::data::data_E18754);
inline s32& g_E18758 = global<s32>(game::exe::var::data::data_E18758);
inline s32& g_E18790 = global<s32>(game::exe::var::data::data_E18790);
inline Ref<Object_5>& g_E18794 = global<Ref<Object_5>>(game::exe::var::data::data_E18794);
inline s32& g_E18798 = global<s32>(game::exe::var::data::data_E18798);
inline s32& g_E187B0 = global<s32>(game::exe::var::data::data_E187B0);
inline Ref<Object_6>& g_E187B4 = global<Ref<Object_6>>(game::exe::var::data::data_E187B4);
inline s32& g_E187B8 = global<s32>(game::exe::var::data::data_E187B8);
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline bool LuaObject_IsNil(Word self) { return callVia<bool>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline s32 LuaObject_GetInteger(Word self) { return callVia<s32>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline u8 LuaObject_IsUnbound(Word a1) { return callVia<u8>(k3_00B66420, game::exe::fn::mission::pairsOver, 0, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, game::exe::fn::mission::firstPair, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67190, game::exe::fn::mission::nextPair, self, {a1, a2}); }
inline s32 LuaObject_Assign(Word self, Word a1) { return callVia<s32>(k3_00B67690, game::exe::fn::mission::valueAssign, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 function_441F30(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00441F30, game::exe::fn::other::fn_441F30, self, {a1, a2, a3, a4}); }
inline s32 function_45AFD0(Word self, Word a1) { return callVia<s32>(k3_0045AFD0, game::exe::fn::shared::fn_45AFD0, self, {a1}); }
inline s32 TrafficWeights_Normalize(Word self) { return callVia<s32>(k3_004809F0, game::exe::fn::other::BSP_TrafficWeights_Normalize_004809f0, self); }
inline s32 STL_CheckedDwordVector_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_00492210, game::exe::fn::other::STL_CheckedDwordVector_Resize_00492210, self, {a1, a2}); }
inline s32 STL_CheckedFloatVector_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_004A8F10, game::exe::fn::other::STL_CheckedFloatVector_Resize_004a8f10, self, {a1, a2}); }
inline s32 STL_CheckedClassWordVector_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_004A8FD0, game::exe::fn::other::STL_CheckedClassWordVector_Resize_004a8fd0, self, {a1, a2}); }
inline s32 function_4A9340(Word self, Word a1) { return callVia<s32>(k3_004A9340, game::exe::fn::other::fn_4A9340, self, {a1}); }
inline s32 PlanePartClass_LoadFromGlobals(Word self) { return callVia<s32>(k3_004A9960, game::exe::fn::planes::BSP_PlanePartClass_LoadFromGlobals, self); }
}
}
