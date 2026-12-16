// xmenu443090_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu443090_types.h"

namespace game::xmenu443090 {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kImport_xlive_75 = 0xCE2608;   // import
constexpr u32 kTable_BSP = 0xCE4614;   // table of functions
constexpr u32 kTable_BSP_ = 0xCE45E0;   // table of functions
constexpr u32 kText_BombPlatform = 0xCE4730;   // "BombPlatform"
constexpr u32 kText_Catapult = 0xCE46F8;   // "Catapult"
constexpr u32 kText_Depth_Charge_Launcher = 0xCE4704;   // "Depth_Charge_Launcher"
constexpr u32 kText_DeviceClass = 0xCE44BC;   // "DeviceClass"
constexpr u32 kText_Got = 0xCE452C;   // "Got"
constexpr u32 kText_MultiBombPlatform = 0xCE471C;   // "MultiBombPlatform"
constexpr u32 kText_Rapid_Fixed_Slave_Gun = 0xCE4768;   // "Rapid_Fixed_Slave_Gun"
constexpr u32 kText_Rapid_Turning_Gun = 0xCE4754;   // "Rapid_Turning_Gun"
constexpr u32 kText_Single_Turning_Gun = 0xCE4740;   // "Single_Turning_Gun"
constexpr u32 kText_Type = 0xCE4780;   // "Type"
inline Ref<Object_50>& g_E188A8 = global<Ref<Object_50>>(0xE188A8);
inline u16& g_F876B8 = global<u16>(0xF876B8);
inline Ref<WarningManager>& g_F8A0C4 = global<Ref<WarningManager>>(0xF8A0C4);
namespace exe {
inline s32 sweeplist(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA6C9D0, self, edx_, {a1}); }
inline s32 luaC_freeall(Word self) { return call<s32>(0xA6CBC0, self); }
inline s32 luaF_close(Word self, Word edx_) { return callRegisters<s32>(0xA70070, self, edx_); }
inline s32 luaM_realloc(Word self, Word a1, Word a2) { return call<s32>(0xA70A10, self, {a1, a2}); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline s32 LuaObject_SetBoolean(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B673A0, 0xB673A0, self, {a1, a2}); }
inline char* LuaObject_Destruct(Word self, Word eax_) { return callWith<char*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<s32>(0xB67720, self, {a1, a2}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return call<s32>(0xB67800, self, {a1, a2}); }
inline s32 LuaStateOwner_GetGlobals(Word self, Word a1) { return call<s32>(0xB67980, self, {a1}); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline char* NativeString_DestroyStorage(Word self) { return callVia<char*>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline Object_17* GameSettings_GetSingleton(Word self) { return call<Object_17*>(0x424C40, self); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
inline s32 function_43F6A0(Word self) { return call<s32>(0x43F6A0, self); }
inline s32 DeviceClassRegistry_ResizeSlots(Word self, Word a1) { return call<s32>(0x440180, self, {a1}); }
inline s32 function_441440() { return callVia<s32>(k3_00441440, 0x441440, 0); }
inline Object_56* DeviceClassRegistry_GetSingleton(Word self) { return callVia<Object_56*>(k3_00441780, 0x441780, self); }
inline s32 GunDescriptor_ConstructCommon(Word self) { return call<s32>(0x442B90, self); }
inline BSP* ConstructBombPlatformClass(Word self) { return call<BSP*>(0x442C50, self); }
inline BSP* ConstructMultibombPlatformClass(Word self) { return call<BSP*>(0x442CE0, self); }
inline BSP* ConstructSingleTurningGunClass(Word self) { return call<BSP*>(0x442EC0, self); }
inline BSP* ConstructDepthChargeLauncherClass(Word self) { return call<BSP*>(0x442F50, self); }
inline BSP* ConstructCatapultClass(Word self) { return call<BSP*>(0x442FF0, self); }
inline Object_48* FrameJobPool_GetSingleton(Word self) { return call<Object_48*>(0x4C1130, self); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, 0x4D05E0, self); }
inline s32 RenderAliasList_InsertRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return call<s32>(0x4D26A0, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 SceneUnit_ApplyCommandProperty(Word self, Word edx_) { return callRegistersVia<s32>(k3_004E6B30, 0x4E6B30, self, edx_); }
inline s32 SceneUnit_DeferHierarchyToProperties(Word self, Word edx_, Word a1) { return callRegisters<s32>(0x4F03C0, self, edx_, {a1}); }
inline bool Circle2D_TangentChord(Word self, Word a1, Word a2, Word a3) { return callVia<bool>(k3_004F3810, 0x4F3810, self, {a1, a2, a3}); }
inline s32 STL_CheckedDwordVector_Allocate(Word self) { return call<s32>(0x4F9AD0, self); }
inline s32 STL_xlen_throw() { return call<s32>(0x504F10, 0); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline Object_45* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_45*>(k3_008F2260, 0x8F2260, self, {a1}); }
inline Object_47* VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<Object_47*>(0x964790, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 WarningManager_ReportSubmarineAirLow(Word self, Word a1) { return callVia<s32>(k3_00977050, 0x977050, self, {a1}); }
inline s32 WarningManager_ReportSubmarineAirCritical(Word self, Word a1) { return call<s32>(0x9771E0, self, {a1}); }
inline s32 WarningManager_ReportSubmarineDepthDamage(Word self, Word a1) { return call<s32>(0x977370, self, {a1}); }
}
}
