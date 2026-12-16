// xaia03b20_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xaia03b20_types.h"

namespace game::xaia03b20 {
constexpr u32 kText__6d_d = 0xD21D6C;   // "%6d-%d"
constexpr u32 kText__8_3f = 0xD21D60;   // "%8.3f"
constexpr u32 kText_aiVStable_txt = 0xD21D84;   // "aiVStable.txt"
constexpr u32 kText_for_vehicle_class = 0xD21D24;   // " for vehicle class: "
constexpr u32 kText_invalid_equipment_index = 0xD21D08;   // "invalid equipment index: "
constexpr u32 kText_invalid_vehicle_class_index = 0xD21D3C;   // "invalid vehicle class index: "
constexpr u32 kText_wt = 0xD15B38;   // "wt"
constexpr u32 kText_x = 0xD21D00;   // " - "
constexpr u32 kText_x_ = 0xD21D5C;   // " ,-"
constexpr u32 kText_x__ = 0xD18C14;   // ")\n"
constexpr u32 kText_x___ = 0xD08B78;   // " ("
constexpr u32 kText_x____ = 0xD21D80;   // "\n\n"
constexpr u32 kText_x_____ = 0xD21D74;   // "\n        "
constexpr u32 kText_x______ = 0xD21D68;   // " : "
namespace exe {
inline s32 function_9FE940(Word self) { return call<s32>(0x9FE940, self); }
inline s32 function_9FE9C0(Word self) { return call<s32>(0x9FE9C0, self); }
inline s32 function_9FF4F0(Word self) { return callVia<s32>(k3_009FF4F0, 0x9FF4F0, self); }
inline s32 function_9FF550(Word self) { return call<s32>(0x9FF550, self); }
inline s32 function_A00FF0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0xA00FF0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_A01020(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0xA01020, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_A017E0(Word a1, Word a2, Word a3) { return call<s32>(0xA017E0, 0, {a1, a2, a3}); }
inline s32 function_A01810(Word a1, Word a2, Word a3) { return call<s32>(0xA01810, 0, {a1, a2, a3}); }
inline s32 function_A018C0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0xA018C0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_A018F0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0xA018F0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_A01B30(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xA01B30, self, edx_, {a1, a2}); }
inline s32 function_A01BB0(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA01BB0, self, edx_, {a1}); }
inline s32 function_A01D20(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xA01D20, self, edx_, {a1, a2}); }
inline s32 function_A01DA0(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA01DA0, self, edx_, {a1}); }
inline s32 function_A01F30(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA01F30, self, edx_, {a1}); }
inline s32 function_A01FA0(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA01FA0, self, edx_, {a1}); }
inline s32 function_A02640(Word a1, Word a2, Word a3) { return call<s32>(0xA02640, 0, {a1, a2, a3}); }
inline s32 function_A02680(Word a1, Word a2, Word a3) { return call<s32>(0xA02680, 0, {a1, a2, a3}); }
inline s32 function_A02730(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA02730, self, edx_, {a1}); }
inline s32 function_A02D90(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA02D90, self, edx_, {a1}); }
inline s32 function_A03D60(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xA03D60, self, {a1, a2, a3}); }
inline s32 function_A03DA0(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xA03DA0, self, {a1, a2, a3}); }
inline s32 function_A03FB0(Word self, Word edx_) { return callRegisters<s32>(0xA03FB0, self, edx_); }
inline s32 function_A04000(Word self, Word edx_) { return callRegisters<s32>(0xA04000, self, edx_); }
inline AiDebug* AiDebug_DescribeClass(Word self, Word edx_, Word ebx_, Word a1) { return callWith<AiDebug*>(0xA04050, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 function_A044B0(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xA044B0, self, {a1, a2, a3}); }
inline s32 function_A044E0(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xA044E0, self, {a1, a2, a3}); }
inline s32 function_A04A10(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA04A10, self, edx_, {a1}); }
inline s32 function_A04B40(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA04B40, self, edx_, {a1}); }
inline s32 function_A05300() { return callVia<s32>(k3_00A05300, 0xA05300, 0); }
inline s32 function_A05370() { return callVia<s32>(k3_00A05370, 0xA05370, 0); }
inline s32 function_A05C40(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xA05C40, self, {a1, a2, a3, a4}); }
inline s32 function_A05F10(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xA05F10, self, {a1, a2, a3, a4}); }
inline Object_20* function_A06680(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_20*>(0xA06680, self, {a1, a2, a3, a4}); }
inline Object_21* function_A06740(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_21*>(0xA06740, self, {a1, a2, a3, a4}); }
inline s32 AiDebug_ParseClassEquipmentList(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xA06840, self, edx_, {a1, a2}); }
inline float AiGroupRecords_MinSpeed(Word self) { return callFloatVia(k3_00A07C10, 0xA07C10, self); }
inline s32 AiGroup_BuildEntityRecords(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A07E40, 0xA07E40, self, edx_, {a1}); }
inline float Ai_TargetWeight(Word self, Word edx_, Word a1, Word a2) { return callFloatRegisters(0xA08460, self, edx_, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
template <class... A> s32 sprintf(A... a) { return call<s32>(0xBF7A6A, 0, {Word(a)...}); }
inline s32 function_BF8081(Word a1) { return call<s32>(0xBF8081, 0, {a1}); }
inline VehicleClass* fopen(Word a1, Word a2) { return call<VehicleClass*>(0xBF838E, 0, {a1, a2}); }
inline VehicleClass* function_BF8417(Word a1) { return call<VehicleClass*>(0xBF8417, 0, {a1}); }
inline s32 strchr(Word a1, Word a2) { return call<s32>(0xBF86F0, 0, {a1, a2}); }
inline s32 memmove(Word a1, Word a2, Word a3) { return call<s32>(0xBF87E0, 0, {a1, a2, a3}); }
inline Ai* strspn(Word a1, Word a2) { return call<Ai*>(0xBF9840, 0, {a1, a2}); }
inline Ai* strcspn(Word a1, Word a2) { return call<Ai*>(0xBF9A50, 0, {a1, a2}); }
inline s32 function_BFB08B(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBFB08B, 0, {a1, a2, a3, a4}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return call<String*>(0x4263B0, self, {a1, a2}); }
inline s32 function_441F30(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x441F30, self, {a1, a2, a3, a4}); }
inline s32 function_442190(Word self, Word a1) { return call<s32>(0x442190, self, {a1}); }
inline Object_12* DeviceClass_ResolveAndActivate(Word self, Word edx_) { return callRegistersVia<Object_12*>(k3_00443490, 0x443490, self, edx_); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<String*>(0x469840, self, {a1, a2, a3}); }
inline s32 NativeString_Erase(Word self, Word a1, Word a2) { return callVia<s32>(k3_005558F0, 0x5558F0, self, {a1, a2}); }
inline s32 NativeString_TrimRightSet(Word self, Word a1) { return callVia<s32>(k3_00584110, 0x584110, self, {a1}); }
inline s32 NativeString_TrimLeftSet(Word self, Word a1) { return callVia<s32>(k3_00585EB0, 0x585EB0, self, {a1}); }
inline s32 function_951F10(Word self) { return callVia<s32>(k3_00951F10, 0x951F10, self); }
inline Object_11* class_loadout_record(Word self, Word a1) { return callVia<Object_11*>(k3_009552E0, 0x9552E0, self, {a1}); }
inline Ai* VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<Ai*>(0x964790, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
inline char* VehicleClass_GetOrCreateFromLuaIndex(Word self) { return call<char*>(0x9653B0, self); }
}
}
