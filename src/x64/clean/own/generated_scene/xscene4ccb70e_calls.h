// xscene4ccb70e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene4ccb70e_types.h"

namespace game::xscene4ccb70e {
constexpr u32 kFunction_SoundRetainedSourceRecord_Destruct = game::exe::fn::sound::BSP_SoundRetainedSourceRecord_Destruct;
constexpr u32 kFunction_StreamedDialogRecord_Destroy = game::exe::fn::files::BSP_StreamedDialogRecord_Destroy;
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_scn = game::exe::var::text::scn;   // ".scn"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline s32* const table_E08240 = &global<s32>(game::exe::var::data::data_E08240);
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(game::exe::var::theGame);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 strstr(Word a1, Word a2) { return callVia<s32>(k3_00BF9440, game::exe::fn::other::strstr, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 VehicleClassRegistry_GetSingleton(Word self) { return callVia<s32>(k3_00437F50, game::exe::fn::mission::unitClasses, self); }
inline s32 DeviceClassRegistry_Clear(Word ebx_) { return callWith<s32>(game::exe::fn::weapons::BSP_DeviceClassRegistry_Clear, {{&Cpu::ebx, ebx_}}, {}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline s32 AnimClassRegistry_DeleteAllClasses() { return callVia<s32>(k3_00472420, game::exe::fn::models::BSP_AnimClassRegistry_DeleteAllClasses, 0); }
inline s32 BuoyClassRegistry_DeleteAllClasses() { return callVia<s32>(k3_00475860, game::exe::fn::other::BSP_BuoyClassRegistry_DeleteAllClasses, 0); }
inline s32 CloudClassRegistry_DeleteAllClasses() { return callVia<s32>(k3_00479AC0, game::exe::fn::ocean::BSP_CloudClassRegistry_DeleteAllClasses, 0); }
inline s32 VehicleVisualClassRegistry_DeleteAllClasses() { return callVia<s32>(k3_0047B4E0, game::exe::fn::other::BSP_VehicleVisualClassRegistry_DeleteAllClasses, 0); }
inline s32 SoldierRegistry_Destroy() { return callVia<s32>(k3_004B1540, game::exe::fn::other::BSP_SoldierRegistry_Destroy, 0); }
inline s32 WreckClassRegistry_Clear() { return callVia<s32>(k3_004B3E60, game::exe::fn::other::BSP_WreckClassRegistry_Clear, 0); }
inline s32 function_4B8C90(Word self) { return callVia<s32>(k3_004B8C90, game::exe::fn::other::fn_4B8C90, self); }
inline s32 NativeString_ReverseFindAnyByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_004BCB80, game::exe::fn::other::BSP_NativeString_ReverseFindAnyByte, self, {a1, a2}); }
inline s32* function_4C80A0(Word self) { return callVia<s32*>(k3_004C80A0, game::exe::fn::scene::fn_4C80A0, self); }
inline s32 String_ReplaceSubstrings(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004CAD40, game::exe::fn::other::BSP_String_ReplaceSubstrings, self, {a1, a2, a3}); }
inline s32 GameReferenceSlots_ResizeActualStorage(Word self, Word a1) { return callVia<s32>(k3_004CB220, game::exe::fn::other::BSP_GameReferenceSlots_ResizeActualStorage, self, {a1}); }
inline s32 GameSmallStringNodeList_ClearActualStorage(Word self) { return callVia<s32>(k3_004CF3F0, game::exe::fn::other::BSP_GameSmallStringNodeList_ClearActualStorage, self); }
inline s32 STL_xlen_throw() { return callVia<s32>(k3_004CFE20, game::exe::fn::other::STL_xlen_throw_004cfe20, 0); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, game::exe::fn::other::BSP_PooledStringList_ClearStorage, self); }
inline s32 STL_CheckedVector12_Resize(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_004D1510, game::exe::fn::other::STL_CheckedVector12_Resize_004D1510, self, {a1, a2, a3, a4}); }
inline s32 BulletClassCache_Clear(Word ebx_) { return callWith<s32>(game::exe::fn::weapons::BSP_BulletClassCache_Clear, {{&Cpu::ebx, ebx_}}, {}); }
inline s32 function_6F7B60() { return callVia<s32>(k3_006F7B60, game::exe::fn::scene::fn_6F7B60, 0); }
inline s32 RaceRecords_DeleteAll() { return callVia<s32>(k3_007FFD60, game::exe::fn::other::BSP_RaceRecords_DeleteAll, 0); }
inline s32 StationaryClassMap_DestroyAll() { return callVia<s32>(k3_00850930, game::exe::fn::other::BSP_StationaryClassMap_DestroyAll, 0); }
inline s32 clear_robot_registry() { return callVia<s32>(k3_00900BB0, game::exe::fn::ai::clear_robot_registry_00900bb0, 0); }
inline s32 VehicleClassRegistry_Clear(Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_VehicleClassRegistry_Clear, {{&Cpu::ebx, ebx_}}, {}); }
}
}
