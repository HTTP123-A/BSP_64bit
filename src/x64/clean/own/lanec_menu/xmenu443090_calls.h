// xmenu443090_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu443090_types.h"

namespace game::xmenu443090 {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kImport_xlive_75 = game::exe::var::import::xlive_ordinal_75;   // import
constexpr u32 kTable_BSP = game::exe::var::rdata::rdata_CE4614;   // table of functions
constexpr u32 kTable_BSP_ = game::exe::var::rdata::rdata_CE45E0;   // table of functions
constexpr u32 kText_BombPlatform = game::exe::var::text::BombPlatform;   // "BombPlatform"
constexpr u32 kText_Catapult = game::exe::var::text::Catapult;   // "Catapult"
constexpr u32 kText_Depth_Charge_Launcher = game::exe::var::text::Depth_Charge_Launcher;   // "Depth_Charge_Launcher"
constexpr u32 kText_DeviceClass = game::exe::var::text::DeviceClass;   // "DeviceClass"
constexpr u32 kText_Got = game::exe::var::text::Got;   // "Got"
constexpr u32 kText_MultiBombPlatform = game::exe::var::text::MultiBombPlatform;   // "MultiBombPlatform"
constexpr u32 kText_Rapid_Fixed_Slave_Gun = game::exe::var::text::Rapid_Fixed_Slave_Gun;   // "Rapid_Fixed_Slave_Gun"
constexpr u32 kText_Rapid_Turning_Gun = game::exe::var::text::Rapid_Turning_Gun;   // "Rapid_Turning_Gun"
constexpr u32 kText_Single_Turning_Gun = game::exe::var::text::Single_Turning_Gun;   // "Single_Turning_Gun"
constexpr u32 kText_Type = game::exe::var::planes::nameType;   // "Type"
inline Ref<Object_50>& g_E188A8 = global<Ref<Object_50>>(game::exe::var::theGame);
inline u16& g_F876B8 = global<u16>(game::exe::var::pictureParity);
inline Ref<WarningManager>& g_F8A0C4 = global<Ref<WarningManager>>(game::exe::var::missionEvents);
namespace exe {
inline s32 sweeplist(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A6C9D0, game::exe::fn::other::sweeplist, self, edx_, {a1}); }
inline s32 luaC_freeall(Word self) { return callVia<s32>(k3_00A6CBC0, game::exe::fn::script::luaC_freeall, self); }
inline s32 luaF_close(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A70070, game::exe::fn::script::luaF_close, self, edx_); }
inline s32 luaM_realloc(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A70A10, game::exe::fn::script::luaM_realloc, self, {a1, a2}); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline s32 LuaObject_SetBoolean(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B673A0, game::exe::fn::lua::setBool, self, {a1, a2}); }
inline char* LuaObject_Destruct(Word self, Word eax_) { return callWith<char*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline s32 LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<s32>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline char* NativeString_DestroyStorage(Word self) { return callVia<char*>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline Object_17* GameSettings_GetSingleton(Word self) { return callVia<Object_17*>(k3_00424C40, game::exe::fn::settings::get, self); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline s32 function_43F6A0(Word self) { return callVia<s32>(k3_0043F6A0, game::exe::fn::other::fn_43F6A0, self); }
inline s32 DeviceClassRegistry_ResizeSlots(Word self, Word a1) { return callVia<s32>(k3_00440180, game::exe::fn::weapons::BSP_DeviceClassRegistry_ResizeSlots, self, {a1}); }
inline s32 function_441440() { return callVia<s32>(k3_00441440, game::exe::fn::menu::fn_441440, 0); }
inline Object_56* DeviceClassRegistry_GetSingleton(Word self) { return callVia<Object_56*>(k3_00441780, game::exe::fn::weapons::BSP_DeviceClassRegistry_GetSingleton, self); }
inline s32 GunDescriptor_ConstructCommon(Word self) { return callVia<s32>(k3_00442B90, game::exe::fn::weapons::BSP_GunDescriptor_ConstructCommon, self); }
inline BSP* ConstructBombPlatformClass(Word self) { return callVia<BSP*>(k3_00442C50, game::exe::fn::weapons::BSP_ConstructBombPlatformClass, self); }
inline BSP* ConstructMultibombPlatformClass(Word self) { return callVia<BSP*>(k3_00442CE0, game::exe::fn::weapons::BSP_ConstructMultibombPlatformClass, self); }
inline BSP* ConstructSingleTurningGunClass(Word self) { return callVia<BSP*>(k3_00442EC0, game::exe::fn::weapons::BSP_ConstructSingleTurningGunClass, self); }
inline BSP* ConstructDepthChargeLauncherClass(Word self) { return callVia<BSP*>(k3_00442F50, game::exe::fn::weapons::BSP_ConstructDepthChargeLauncherClass, self); }
inline BSP* ConstructCatapultClass(Word self) { return callVia<BSP*>(k3_00442FF0, game::exe::fn::other::BSP_ConstructCatapultClass, self); }
inline Object_48* FrameJobPool_GetSingleton(Word self) { return callVia<Object_48*>(k3_004C1130, game::exe::fn::app::BSP_FrameJobPool_GetSingleton, self); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, game::exe::fn::other::BSP_PooledStringList_ClearStorage, self); }
inline s32 RenderAliasList_InsertRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_004D26A0, game::exe::fn::render::BSP_RenderAliasList_InsertRange, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 SceneUnit_ApplyCommandProperty(Word self, Word edx_) { return callRegistersVia<s32>(k3_004E6B30, game::exe::fn::other::BSP_SceneUnit_ApplyCommandProperty, self, edx_); }
inline s32 SceneUnit_DeferHierarchyToProperties(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_004F03C0, game::exe::fn::models::BSP_SceneUnit_DeferHierarchyToProperties, self, edx_, {a1}); }
inline bool Circle2D_TangentChord(Word self, Word a1, Word a2, Word a3) { return callVia<bool>(k3_004F3810, game::exe::fn::other::BSP_Circle2D_TangentChord, self, {a1, a2, a3}); }
inline s32 STL_CheckedDwordVector_Allocate(Word self) { return callVia<s32>(k3_004F9AD0, game::exe::fn::other::STL_CheckedDwordVector_Allocate_004f9ad0, self); }
inline s32 STL_xlen_throw() { return callVia<s32>(k3_00504F10, game::exe::fn::other::STL_xlen_throw_00504f10, 0); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline Object_45* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_45*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline Object_47* VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<Object_47*>(game::exe::fn::unitClass::byNumber, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 WarningManager_ReportSubmarineAirLow(Word self, Word a1) { return callVia<s32>(k3_00977050, game::exe::fn::ships::BSP_WarningManager_ReportSubmarineAirLow, self, {a1}); }
inline s32 WarningManager_ReportSubmarineAirCritical(Word self, Word a1) { return callVia<s32>(k3_009771E0, game::exe::fn::ships::BSP_WarningManager_ReportSubmarineAirCritical, self, {a1}); }
inline s32 WarningManager_ReportSubmarineDepthDamage(Word self, Word a1) { return callVia<s32>(k3_00977370, game::exe::fn::ships::BSP_WarningManager_ReportSubmarineDepthDamage, self, {a1}); }
}
}
