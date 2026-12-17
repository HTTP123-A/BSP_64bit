// xsave437ea0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsave437ea0e_types.h"

namespace game::xsave437ea0e {
constexpr u32 kTable_VehicleClassRegistry = game::exe::var::rdata::rdata_CE417C;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_device = game::exe::var::text::device;   // "_device"
constexpr u32 kText_deviceclass = game::exe::var::text::deviceclass;   // "deviceclass"
constexpr u32 kText_p = game::exe::var::rdata::rdata_CF8290;   // "_p_"
constexpr u32 kText_platform = game::exe::var::text::platform_CE4460;   // "platform"
constexpr u32 kText_state = game::exe::var::text::state;   // "state"
constexpr u32 kText_timeLeft = game::exe::var::text::timeLeft;   // "timeLeft"
constexpr u32 kText_wreck = game::exe::var::text::wreck;   // "_wreck"
constexpr u32 kText_wreckclass = game::exe::var::text::wreckclass;   // "wreckclass"
constexpr u32 kText_x = game::exe::var::rdata::rdata_CF8284;   // " = "
constexpr u32 kText_x_ = game::exe::var::rdata::rdata_CF8288;   // " =\n"
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
inline u8& g_E194B8 = global<u8>(game::exe::var::data::data_E194B8);
inline s32& g_E198F0 = global<s32>(game::exe::var::data::data_E198F0);
inline Ref<StorageOperation>& g_E198F8 = global<Ref<StorageOperation>>(game::exe::var::data::data_E198F8);
inline s32& g_F8A0B8 = global<s32>(game::exe::var::data::data_F8A0B8);
inline Ref<StorageOperation>& g_109CECC = global<Ref<StorageOperation>>(game::exe::var::mission::storage);
namespace exe {
inline bool LuaObject_IsTable(Word self) { return callVia<bool>(k3_00B661B0, game::exe::fn::luaObject::isTable, self); }
inline Object_22* LuaObject_ToUserdata(Word self) { return callVia<Object_22*>(k3_00B662D0, game::exe::fn::mission::asUserdata, self); }
inline s32 LuaObject_SetStringField(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B674C0, game::exe::fn::script::BSP_LuaObject_SetStringField, self, {a1, a2}); }
inline char* LuaObject_Destruct(Word self, Word eax_) { return callWith<char*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline char* LuaObject_GetByNativeString(Word self, Word a1, Word a2) { return callVia<char*>(k3_00B68100, game::exe::fn::units::valueAtString, self, {a1, a2}); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 StorageOperation_SetResponse(Word self, Word a1) { return callVia<s32>(k3_00BD3550, game::exe::fn::other::BSP_StorageOperation_SetResponse, self, {a1}); }
inline s32 SaveStorage_AppendArchiveBytes(Word self, Word a1) { return callVia<s32>(k3_00BD49B0, game::exe::fn::mission::appendText, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return callVia<String*>(k3_004263B0, game::exe::fn::other::BSP_NativeString_ConcatInt, self, {a1, a2}); }
inline s32 VehicleClassPartyRows_Resize(Word self, Word a1) { return callVia<s32>(k3_004359E0, game::exe::fn::other::BSP_VehicleClassPartyRows_Resize, self, {a1}); }
inline s32 VehicleClassRegistry_ResizeCache(Word self, Word a1) { return callVia<s32>(k3_00437BD0, game::exe::fn::vehicleClassRegistry::resizeCache, self, {a1}); }
inline String* LuaValue_FormatSourceText(Word self, Word edx_) { return callRegistersVia<String*>(k3_0043C1C0, game::exe::fn::script::BSP_LuaValue_FormatSourceText, self, edx_); }
inline char* LuaTable_DumpSourceText(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<char*>(k3_0043C530, game::exe::fn::script::BSP_LuaTable_DumpSourceText, self, edx_, {a1, a2}); }
inline s32 StorageOperation_RunContinuation(Word self) { return callVia<s32>(k3_006ADB50, game::exe::fn::mission::afterStorage, self); }
inline s32 UnitTickableEntity_WriteState(Word self, Word a1) { return callVia<s32>(k3_008776E0, game::exe::fn::other::BSP_UnitTickableEntity_WriteState, self, {a1}); }
inline s32 EntityWriteArchive(Word self, Word a1) { return callVia<s32>(k3_00924D90, game::exe::fn::saved::writeEntity, self, {a1}); }
}
}
