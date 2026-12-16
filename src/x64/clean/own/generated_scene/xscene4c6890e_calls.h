// xscene4c6890e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene4c6890e_types.h"

namespace game::xscene4c6890e {
constexpr u32 kFunction_NamedRecord_Destruct = 0x4C6760;
constexpr u32 kFunction_ParentList_DestroyRawHeaderCallback = 0x4C2D30;
constexpr u32 kFunction_ParentList_InitializeRawHeaderStorage = 0x4B7EC0;
constexpr u32 kFunction_Record14_Clear = 0x4C7F80;
constexpr u32 kFunction_SceneRecordSlotUnit_Construct = 0x4C6750;
constexpr u32 kFunction_SoundRetainedSourceRecord_Destruct = 0x4C7FA0;
constexpr u32 kFunction_StreamedDialogRecord_Construct = 0x4C87D0;
constexpr u32 kFunction_StreamedDialogRecord_Destroy = 0x4C87F0;
constexpr u32 kTable_World = 0xCE7784;   // table of functions
inline Ref<SceneDatabase>& g_E18680 = global<Ref<SceneDatabase>>(0xE18680);
inline Ref<Object_7>& g_E188A8 = global<Ref<Object_7>>(0xE188A8);
inline Ref<Object_23>& g_F8A2FC = global<Ref<Object_23>>(0xF8A2FC);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 SceneDatabase_CreateEntityByName(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(0x46D930, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 Game_SetGameMode(Word self, Word a1, Word a2) { return callVia<s32>(k3_004BC890, 0x4BC890, self, {a1, a2}); }
inline s32 SceneRecordList_DestroyAll(Word self) { return callVia<s32>(k3_004BF930, 0x4BF930, self); }
inline s32 World_CreateMatrixVectorSentinel() { return call<s32>(0x4C3080, 0); }
inline s32 Game_AssignPartyPlayerSlots(Word self, Word a1) { return call<s32>(0x4C3840, self, {a1}); }
inline s32 Game_SelectSceneRecord(Word self, Word a1) { return callVia<s32>(k3_004C6890, 0x4C6890, self, {a1}); }
inline s32 GameReferenceSlots_ReserveActualStorage(Word self, Word a1) { return call<s32>(0x4C86A0, self, {a1}); }
}
}
