// xsave437ea0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsave437ea0e_types.h"

namespace game::xsave437ea0e {
constexpr u32 kTable_VehicleClassRegistry = 0xCE417C;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_device = 0xCE446C;   // "_device"
constexpr u32 kText_deviceclass = 0xCE4474;   // "deviceclass"
constexpr u32 kText_p = 0xCF8290;   // "_p_"
constexpr u32 kText_platform = 0xCE4460;   // "platform"
constexpr u32 kText_state = 0xCE7324;   // "state"
constexpr u32 kText_timeLeft = 0xCE7318;   // "timeLeft"
constexpr u32 kText_wreck = 0xCE732C;   // "_wreck"
constexpr u32 kText_wreckclass = 0xCE7334;   // "wreckclass"
constexpr u32 kText_x = 0xCF8284;   // " = "
constexpr u32 kText_x_ = 0xCF8288;   // " =\n"
inline s32& g_E188A8 = global<s32>(0xE188A8);
inline u8& g_E194B8 = global<u8>(0xE194B8);
inline s32& g_E198F0 = global<s32>(0xE198F0);
inline Ref<StorageOperation>& g_E198F8 = global<Ref<StorageOperation>>(0xE198F8);
inline s32& g_F8A0B8 = global<s32>(0xF8A0B8);
inline Ref<StorageOperation>& g_109CECC = global<Ref<StorageOperation>>(0x109CECC);
namespace exe {
inline bool LuaObject_IsTable(Word self) { return call<bool>(0xB661B0, self); }
inline Object_22* LuaObject_ToUserdata(Word self) { return call<Object_22*>(0xB662D0, self); }
inline s32 LuaObject_SetStringField(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B674C0, 0xB674C0, self, {a1, a2}); }
inline char* LuaObject_Destruct(Word self, Word eax_) { return callWith<char*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline char* LuaObject_GetByNativeString(Word self, Word a1, Word a2) { return call<char*>(0xB68100, self, {a1, a2}); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 StorageOperation_SetResponse(Word self, Word a1) { return callVia<s32>(k3_00BD3550, 0xBD3550, self, {a1}); }
inline s32 SaveStorage_AppendArchiveBytes(Word self, Word a1) { return callVia<s32>(k3_00BD49B0, 0xBD49B0, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return call<String*>(0x4263B0, self, {a1, a2}); }
inline s32 VehicleClassPartyRows_Resize(Word self, Word a1) { return callVia<s32>(k3_004359E0, 0x4359E0, self, {a1}); }
inline s32 VehicleClassRegistry_ResizeCache(Word self, Word a1) { return call<s32>(0x437BD0, self, {a1}); }
inline String* LuaValue_FormatSourceText(Word self, Word edx_) { return callRegistersVia<String*>(k3_0043C1C0, 0x43C1C0, self, edx_); }
inline char* LuaTable_DumpSourceText(Word self, Word edx_, Word a1, Word a2) { return callRegisters<char*>(0x43C530, self, edx_, {a1, a2}); }
inline s32 StorageOperation_RunContinuation(Word self) { return call<s32>(0x6ADB50, self); }
inline s32 UnitTickableEntity_WriteState(Word self, Word a1) { return callVia<s32>(k3_008776E0, 0x8776E0, self, {a1}); }
inline s32 EntityWriteArchive(Word self, Word a1) { return call<s32>(0x924D90, self, {a1}); }
}
}
