// xscene4ccb70e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscene4ccb70e_types.h"

namespace game::xscene4ccb70e {
constexpr u32 kFunction_SoundRetainedSourceRecord_Destruct = 0x4C7FA0;
constexpr u32 kFunction_StreamedDialogRecord_Destroy = 0x4C87F0;
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_scn = 0xCE7888;   // ".scn"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline s32* const table_E08240 = &global<s32>(0xE08240);
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(0xE188A8);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 strstr(Word a1, Word a2) { return call<s32>(0xBF9440, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return call<s32>(0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return call<s32>(0x411700, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return call<s32>(0x41E870, self, {a1}); }
inline s32 VehicleClassRegistry_GetSingleton(Word self) { return call<s32>(0x437F50, self); }
inline s32 DeviceClassRegistry_Clear(Word ebx_) { return callWith<s32>(0x442170, {{&Cpu::ebx, ebx_}}, {}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<String*>(0x469840, self, {a1, a2, a3}); }
inline s32 AnimClassRegistry_DeleteAllClasses() { return call<s32>(0x472420, 0); }
inline s32 BuoyClassRegistry_DeleteAllClasses() { return call<s32>(0x475860, 0); }
inline s32 CloudClassRegistry_DeleteAllClasses() { return call<s32>(0x479AC0, 0); }
inline s32 VehicleVisualClassRegistry_DeleteAllClasses() { return call<s32>(0x47B4E0, 0); }
inline s32 SoldierRegistry_Destroy() { return call<s32>(0x4B1540, 0); }
inline s32 WreckClassRegistry_Clear() { return call<s32>(0x4B3E60, 0); }
inline s32 function_4B8C90(Word self) { return call<s32>(0x4B8C90, self); }
inline s32 NativeString_ReverseFindAnyByte(Word self, Word a1, Word a2) { return call<s32>(0x4BCB80, self, {a1, a2}); }
inline s32* function_4C80A0(Word self) { return call<s32*>(0x4C80A0, self); }
inline s32 String_ReplaceSubstrings(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x4CAD40, self, {a1, a2, a3}); }
inline s32 GameReferenceSlots_ResizeActualStorage(Word self, Word a1) { return call<s32>(0x4CB220, self, {a1}); }
inline s32 GameSmallStringNodeList_ClearActualStorage(Word self) { return call<s32>(0x4CF3F0, self); }
inline s32 STL_xlen_throw() { return call<s32>(0x4CFE20, 0); }
inline s32 PooledStringList_ClearStorage(Word self) { return call<s32>(0x4D05E0, self); }
inline s32 STL_CheckedVector12_Resize(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x4D1510, self, {a1, a2, a3, a4}); }
inline s32 BulletClassCache_Clear(Word ebx_) { return callWith<s32>(0x6EA1A0, {{&Cpu::ebx, ebx_}}, {}); }
inline s32 function_6F7B60() { return call<s32>(0x6F7B60, 0); }
inline s32 RaceRecords_DeleteAll() { return call<s32>(0x7FFD60, 0); }
inline s32 StationaryClassMap_DestroyAll() { return call<s32>(0x850930, 0); }
inline s32 clear_robot_registry() { return call<s32>(0x900BB0, 0); }
inline s32 VehicleClassRegistry_Clear(Word ebx_) { return callWith<s32>(0x95BA30, {{&Cpu::ebx, ebx_}}, {}); }
}
}
