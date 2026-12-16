// xaia0b420_lc1g_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xaia0b420_lc1g_types.h"

namespace game::xaia0b420_lc1g {
constexpr u32 kText_VehicleClass = 0xCE5880;   // "VehicleClass"
constexpr u32 kText__6_2f_6_2f = 0xD21EAC;   // ":    %6.2f (%6.2f)"
constexpr u32 kText_aiVStable__s_from__s_txt = 0xD21EE0;   // "aiVStable_%s_from_%s.txt"
constexpr u32 kText_all = 0xCE3954;   // "all"
constexpr u32 kText_enemy = 0xD08E64;   // "enemy"
constexpr u32 kText_neutral = 0xCE5604;   // "neutral"
constexpr u32 kText_s = 0xD21DB8;   // "  - %s                                                "
constexpr u32 kText_s_VS_s = 0xD21E80;   // "    %s  VS  %s \n"
constexpr u32 kText_s_s_target_weight_from = 0xD21EC0;   // "\n  %s %s target weight from: \n"
constexpr u32 kText_wt = 0xD15B38;   // "wt"
inline s32* const table_E0CD80 = &global<s32>(0xE0CD80);
inline s32& g_E188A8 = global<s32>(0xE188A8);
namespace exe {
inline float Ai_ClassWeightForClassId(Word self) { return callFloat(0x9FDF30, self); }
inline s32 AiDebug_NameOrEmpty(Word self) { return call<s32>(0xA02010, self); }
inline s32 function_A04B40(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA04B40, self, edx_, {a1}); }
inline s32 function_A07B60(Word self, Word a1) { return call<s32>(0xA07B60, self, {a1}); }
inline float Ai_TargetWeight(Word self, Word edx_, Word a1, Word a2) { return callFloatRegisters(0xA08460, self, edx_, {a1, a2}); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline u8 LuaObject_IsTable(Word self) { return call<u8>(0xB661B0, self); }
inline Object_10* LuaObject_Assign(Word self, Word a1) { return call<Object_10*>(0xB67690, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<s32>(0xB67720, self, {a1, a2}); }
inline Object_10* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<Object_10*>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline char* SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return call<char*>(0xBD1120, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 function_BF75B3(Word a1, Word a2, Word a3) { return call<s32>(0xBF75B3, 0, {a1, a2, a3}); }
template <class... A> s32 sprintf(A... a) { return call<s32>(0xBF7A6A, 0, {Word(a)...}); }
inline s32 function_BF8081(Word a1) { return call<s32>(0xBF8081, 0, {a1}); }
inline s32 fopen(Word a1, Word a2) { return call<s32>(0xBF838E, 0, {a1, a2}); }
inline VehicleClass* function_BF8417(Word a1) { return call<VehicleClass*>(0xBF8417, 0, {a1}); }
inline bool function_BF924E(Word a1) { return call<bool>(0xBF924E, 0, {a1}); }
inline s32 strncpy(Word a1, Word a2, Word a3) { return call<s32>(0xBF9280, 0, {a1, a2, a3}); }
inline s32 function_BFB08B(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBFB08B, 0, {a1, a2, a3, a4}); }
inline s32 strcmp(Word a1, Word a2) { return call<s32>(0xC05920, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 VehicleClassRegistry_ResizeCache(Word self, Word a1) { return call<s32>(0x437BD0, self, {a1}); }
inline Object_12* VehicleClassRegistry_GetSingleton(Word self) { return call<Object_12*>(0x437F50, self); }
inline Object_10* function_441F30(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_10*>(0x441F30, self, {a1, a2, a3, a4}); }
inline s32 function_442190(Word self, Word a1) { return call<s32>(0x442190, self, {a1}); }
inline AiDebug* VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<AiDebug*>(0x964790, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
