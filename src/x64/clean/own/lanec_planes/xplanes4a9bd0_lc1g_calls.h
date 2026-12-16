// xplanes4a9bd0_lc1g_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes4a9bd0_lc1g_types.h"

namespace game::xplanes4a9bd0_lc1g {
constexpr u32 kText_DeadEngineFireDelay = 0xCE6CD4;   // "DeadEngineFireDelay"
constexpr u32 kText_EngineFireChance = 0xCE6CE8;   // "EngineFireChance"
constexpr u32 kText_ExplosionChance = 0xCE6D58;   // "ExplosionChance"
constexpr u32 kText_ExplosionChanceDistMul = 0xCE6D24;   // "ExplosionChanceDistMul"
constexpr u32 kText_ExplosionChanceDistRange = 0xCE6D3C;   // "ExplosionChanceDistRange"
constexpr u32 kText_ExplosionExplosionDelay = 0xCE6CA8;   // "ExplosionExplosionDelay"
constexpr u32 kText_LargePlanePartCount = 0xCE6D7C;   // "LargePlanePartCount"
constexpr u32 kText_MaxExplosionNum = 0xCE6D14;   // "MaxExplosionNum"
constexpr u32 kText_PlanePartBornRange = 0xCE6D68;   // "PlanePartBornRange"
constexpr u32 kText_PlanePartClassMaxNum = 0xCE6DA4;   // "PlanePartClassMaxNum"
constexpr u32 kText_PlanePartClassWeights = 0xCE6DBC;   // "PlanePartClassWeights"
constexpr u32 kText_PowerLostExplosionDelay = 0xCE6C7C;   // "PowerLostExplosionDelay"
constexpr u32 kText_SinglePartBornTime = 0xCE6CC0;   // "SinglePartBornTime"
constexpr u32 kText_SmallPlanePartCount = 0xCE6D90;   // "SmallPlanePartCount"
constexpr u32 kText_SpinExplosionDelay = 0xCE6C94;   // "SpinExplosionDelay"
constexpr u32 kText_SpinVSPowerLostChance = 0xCE6CFC;   // "SpinVSPowerLostChance"
inline float& g_E186F4 = global<float>(0xE186F4);
inline float& g_E186F8 = global<float>(0xE186F8);
inline float& g_E186FC = global<float>(0xE186FC);
inline float& g_E18700 = global<float>(0xE18700);
inline float& g_E18704 = global<float>(0xE18704);
inline float& g_E18708 = global<float>(0xE18708);
inline float& g_E1870C = global<float>(0xE1870C);
inline float& g_E18710 = global<float>(0xE18710);
inline float& g_E18714 = global<float>(0xE18714);
inline float& g_E18718 = global<float>(0xE18718);
inline float& g_E1871C = global<float>(0xE1871C);
inline float& g_E18720 = global<float>(0xE18720);
inline float& g_E18724 = global<float>(0xE18724);
inline float& g_E18728 = global<float>(0xE18728);
inline float& g_E1872C = global<float>(0xE1872C);
inline float& g_E18730 = global<float>(0xE18730);
inline float& g_E18734 = global<float>(0xE18734);
inline float& g_E18738 = global<float>(0xE18738);
inline float& g_E1873C = global<float>(0xE1873C);
inline float& g_E18740 = global<float>(0xE18740);
inline float& g_E18744 = global<float>(0xE18744);
inline float& g_E18748 = global<float>(0xE18748);
inline s32& g_E1874C = global<s32>(0xE1874C);
inline s32& g_E18750 = global<s32>(0xE18750);
inline s32& g_E18754 = global<s32>(0xE18754);
inline s32& g_E18758 = global<s32>(0xE18758);
inline s32& g_E18790 = global<s32>(0xE18790);
inline Ref<Object_5>& g_E18794 = global<Ref<Object_5>>(0xE18794);
inline s32& g_E18798 = global<s32>(0xE18798);
inline s32& g_E187B0 = global<s32>(0xE187B0);
inline Ref<Object_6>& g_E187B4 = global<Ref<Object_6>>(0xE187B4);
inline s32& g_E187B8 = global<s32>(0xE187B8);
inline s32& g_E188A8 = global<s32>(0xE188A8);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline bool LuaObject_IsNil(Word self) { return call<bool>(0xB65FB0, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline s32 LuaObject_GetInteger(Word self) { return call<s32>(0xB66290, self); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline u8 LuaObject_IsUnbound(Word a1) { return callVia<u8>(k3_00B66420, 0xB66420, 0, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return call<s32>(0xB67190, self, {a1, a2}); }
inline s32 LuaObject_Assign(Word self, Word a1) { return call<s32>(0xB67690, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<s32>(0xB67720, self, {a1, a2}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return call<s32>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 function_441F30(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x441F30, self, {a1, a2, a3, a4}); }
inline s32 function_45AFD0(Word self, Word a1) { return callVia<s32>(k3_0045AFD0, 0x45AFD0, self, {a1}); }
inline s32 TrafficWeights_Normalize(Word self) { return callVia<s32>(k3_004809F0, 0x4809F0, self); }
inline s32 STL_CheckedDwordVector_Resize(Word self, Word a1, Word a2) { return call<s32>(0x492210, self, {a1, a2}); }
inline s32 STL_CheckedFloatVector_Resize(Word self, Word a1, Word a2) { return call<s32>(0x4A8F10, self, {a1, a2}); }
inline s32 STL_CheckedClassWordVector_Resize(Word self, Word a1, Word a2) { return call<s32>(0x4A8FD0, self, {a1, a2}); }
inline s32 function_4A9340(Word self, Word a1) { return call<s32>(0x4A9340, self, {a1}); }
inline s32 PlanePartClass_LoadFromGlobals(Word self) { return call<s32>(0x4A9960, self); }
}
}
