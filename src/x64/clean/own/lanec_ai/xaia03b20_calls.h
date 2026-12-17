// xaia03b20_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xaia03b20_types.h"

namespace game::xaia03b20 {
constexpr u32 kText__6d_d = game::exe::var::text::n6d_d;   // "%6d-%d"
constexpr u32 kText__8_3f = game::exe::var::rdata::rdata_D21D60;   // "%8.3f"
constexpr u32 kText_aiVStable_txt = game::exe::var::text::aiVStable_txt;   // "aiVStable.txt"
constexpr u32 kText_for_vehicle_class = game::exe::var::text::for_vehicle_class;   // " for vehicle class: "
constexpr u32 kText_invalid_equipment_index = game::exe::var::text::invalid_equipment_index;   // "invalid equipment index: "
constexpr u32 kText_invalid_vehicle_class_index = game::exe::var::text::invalid_vehicle_class_index;   // "invalid vehicle class index: "
constexpr u32 kText_wt = game::exe::var::text::wt;   // "wt"
constexpr u32 kText_x = game::exe::var::rdata::rdata_D21D00;   // " - "
constexpr u32 kText_x_ = game::exe::var::rdata::rdata_D21D5C;   // " ,-"
constexpr u32 kText_x__ = game::exe::var::rdata::rdata_D18C14;   // ")\n"
constexpr u32 kText_x___ = game::exe::var::rdata::rdata_D08B78;   // " ("
constexpr u32 kText_x____ = game::exe::var::rdata::rdata_D21D80;   // "\n\n"
constexpr u32 kText_x_____ = game::exe::var::rdata::rdata_D21D74;   // "\n        "
constexpr u32 kText_x______ = game::exe::var::rdata::rdata_D21D68;   // " : "
namespace exe {
inline s32 function_9FE940(Word self) { return callVia<s32>(k3_009FE940, game::exe::fn::AI::fn_9FE940, self); }
inline s32 function_9FE9C0(Word self) { return callVia<s32>(k3_009FE9C0, game::exe::fn::AI::fn_9FE9C0, self); }
inline s32 function_9FF4F0(Word self) { return callVia<s32>(k3_009FF4F0, game::exe::fn::AI::fn_9FF4F0, self); }
inline s32 function_9FF550(Word self) { return callVia<s32>(k3_009FF550, game::exe::fn::AI::fn_9FF550, self); }
inline s32 function_A00FF0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00A00FF0, game::exe::fn::AI::fn_A00FF0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_A01020(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00A01020, game::exe::fn::AI::fn_A01020, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_A017E0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A017E0, game::exe::fn::AI::fn_A017E0, 0, {a1, a2, a3}); }
inline s32 function_A01810(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A01810, game::exe::fn::AI::fn_A01810, 0, {a1, a2, a3}); }
inline s32 function_A018C0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00A018C0, game::exe::fn::AI::fn_A018C0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_A018F0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00A018F0, game::exe::fn::AI::fn_A018F0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_A01B30(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00A01B30, game::exe::fn::AI::fn_A01B30, self, edx_, {a1, a2}); }
inline s32 function_A01BB0(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A01BB0, game::exe::fn::AI::fn_A01BB0, self, edx_, {a1}); }
inline s32 function_A01D20(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00A01D20, game::exe::fn::AI::fn_A01D20, self, edx_, {a1, a2}); }
inline s32 function_A01DA0(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A01DA0, game::exe::fn::AI::fn_A01DA0, self, edx_, {a1}); }
inline s32 function_A01F30(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A01F30, game::exe::fn::AI::fn_A01F30, self, edx_, {a1}); }
inline s32 function_A01FA0(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A01FA0, game::exe::fn::AI::fn_A01FA0, self, edx_, {a1}); }
inline s32 function_A02640(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A02640, game::exe::fn::other::fn_A02640, 0, {a1, a2, a3}); }
inline s32 function_A02680(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A02680, game::exe::fn::other::fn_A02680, 0, {a1, a2, a3}); }
inline s32 function_A02730(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A02730, game::exe::fn::AI::fn_A02730, self, edx_, {a1}); }
inline s32 function_A02D90(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A02D90, game::exe::fn::AI::fn_A02D90, self, edx_, {a1}); }
inline s32 function_A03D60(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A03D60, game::exe::fn::AI::fn_A03D60, self, {a1, a2, a3}); }
inline s32 function_A03DA0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A03DA0, game::exe::fn::AI::fn_A03DA0, self, {a1, a2, a3}); }
inline s32 function_A03FB0(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A03FB0, game::exe::fn::AI::fn_A03FB0, self, edx_); }
inline s32 function_A04000(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A04000, game::exe::fn::AI::fn_A04000, self, edx_); }
inline AiDebug* AiDebug_DescribeClass(Word self, Word edx_, Word ebx_, Word a1) { return callWith<AiDebug*>(game::exe::fn::other::BSP_AiDebug_DescribeClass, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 function_A044B0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A044B0, game::exe::fn::other::fn_A044B0, self, {a1, a2, a3}); }
inline s32 function_A044E0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A044E0, game::exe::fn::other::fn_A044E0, self, {a1, a2, a3}); }
inline s32 function_A04A10(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A04A10, game::exe::fn::AI::fn_A04A10, self, edx_, {a1}); }
inline s32 function_A04B40(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A04B40, game::exe::fn::AI::fn_A04B40, self, edx_, {a1}); }
inline s32 function_A05300() { return callVia<s32>(k3_00A05300, game::exe::fn::AI::fn_A05300, 0); }
inline s32 function_A05370() { return callVia<s32>(k3_00A05370, game::exe::fn::AI::fn_A05370, 0); }
inline s32 function_A05C40(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A05C40, game::exe::fn::AI::fn_A05C40, self, {a1, a2, a3, a4}); }
inline s32 function_A05F10(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A05F10, game::exe::fn::AI::fn_A05F10, self, {a1, a2, a3, a4}); }
inline Object_20* function_A06680(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_20*>(k3_00A06680, game::exe::fn::AI::fn_A06680, self, {a1, a2, a3, a4}); }
inline Object_21* function_A06740(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_21*>(k3_00A06740, game::exe::fn::AI::fn_A06740, self, {a1, a2, a3, a4}); }
inline s32 AiDebug_ParseClassEquipmentList(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00A06840, game::exe::fn::other::BSP_AiDebug_ParseClassEquipmentList, self, edx_, {a1, a2}); }
inline float AiGroupRecords_MinSpeed(Word self) { return callFloatVia(k3_00A07C10, game::exe::fn::other::BSP_AiGroupRecords_MinSpeed, self); }
inline s32 AiGroup_BuildEntityRecords(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A07E40, game::exe::fn::other::BSP_AiGroup_BuildEntityRecords, self, edx_, {a1}); }
inline float Ai_TargetWeight(Word self, Word edx_, Word a1, Word a2) { return callFloatRegistersVia(k3_00A08460, game::exe::fn::ai::targetWeight, self, edx_, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
template <class... A> s32 sprintf(A... a) { return callVia<s32>(k3_00BF7A6A, game::exe::fn::other::sprintf, 0, {Word(a)...}); }
inline s32 function_BF8081(Word a1) { return call<s32>(game::exe::fn::mission::closeFile, 0, {a1}); }
inline VehicleClass* fopen(Word a1, Word a2) { return call<VehicleClass*>(game::exe::fn::mission::openFile, 0, {a1, a2}); }
inline VehicleClass* function_BF8417(Word a1) { return callVia<VehicleClass*>(k3_00BF8417, game::exe::fn::other::fn_BF8417, 0, {a1}); }
inline s32 strchr(Word a1, Word a2) { return callVia<s32>(k3_00BF86F0, game::exe::fn::other::strchr, 0, {a1, a2}); }
inline s32 memmove(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BF87E0, game::exe::fn::other::memmove, 0, {a1, a2, a3}); }
inline Ai* strspn(Word a1, Word a2) { return callVia<Ai*>(k3_00BF9840, game::exe::fn::other::strspn, 0, {a1, a2}); }
inline Ai* strcspn(Word a1, Word a2) { return callVia<Ai*>(k3_00BF9A50, game::exe::fn::other::strcspn, 0, {a1, a2}); }
inline s32 function_BFB08B(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::mission::writeToFile, 0, {a1, a2, a3, a4}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return callVia<String*>(k3_004263B0, game::exe::fn::other::BSP_NativeString_ConcatInt, self, {a1, a2}); }
inline s32 function_441F30(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00441F30, game::exe::fn::other::fn_441F30, self, {a1, a2, a3, a4}); }
inline s32 function_442190(Word self, Word a1) { return callVia<s32>(k3_00442190, game::exe::fn::other::fn_442190, self, {a1}); }
inline Object_12* DeviceClass_ResolveAndActivate(Word self, Word edx_) { return callRegistersVia<Object_12*>(k3_00443490, game::exe::fn::gun::loadedClass, self, edx_); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline s32 NativeString_Erase(Word self, Word a1, Word a2) { return callVia<s32>(k3_005558F0, game::exe::fn::other::BSP_NativeString_Erase_005558f0, self, {a1, a2}); }
inline s32 NativeString_TrimRightSet(Word self, Word a1) { return callVia<s32>(k3_00584110, game::exe::fn::other::BSP_NativeString_TrimRightSet, self, {a1}); }
inline s32 NativeString_TrimLeftSet(Word self, Word a1) { return callVia<s32>(k3_00585EB0, game::exe::fn::other::BSP_NativeString_TrimLeftSet, self, {a1}); }
inline s32 function_951F10(Word self) { return callVia<s32>(k3_00951F10, game::exe::fn::shared::fn_951F10, self); }
inline Object_11* class_loadout_record(Word self, Word a1) { return callVia<Object_11*>(k3_009552E0, game::exe::fn::rack::loadoutOf, self, {a1}); }
inline Ai* VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<Ai*>(game::exe::fn::unitClass::byNumber, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
inline char* VehicleClass_GetOrCreateFromLuaIndex(Word self) { return callVia<char*>(k3_009653B0, game::exe::fn::script::BSP_VehicleClass_GetOrCreateFromLuaIndex, self); }
}
}
