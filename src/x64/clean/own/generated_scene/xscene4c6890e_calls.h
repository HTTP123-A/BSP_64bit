// xscene4c6890e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene4c6890e_types.h"

namespace game::xscene4c6890e {
constexpr u32 kFunction_NamedRecord_Destruct = game::exe::fn::other::BSP_NamedRecord_Destruct_004c6760;
constexpr u32 kFunction_ParentList_DestroyRawHeaderCallback = game::exe::fn::other::BSP_ParentList_DestroyRawHeaderCallback;
constexpr u32 kFunction_ParentList_InitializeRawHeaderStorage = game::exe::fn::app::BSP_ParentList_InitializeRawHeaderStorage;
constexpr u32 kFunction_Record14_Clear = game::exe::fn::other::BSP_Record14_Clear_004c7f80;
constexpr u32 kFunction_SceneRecordSlotUnit_Construct = game::exe::fn::other::BSP_SceneRecordSlotUnit_Construct;
constexpr u32 kFunction_SoundRetainedSourceRecord_Destruct = game::exe::fn::sound::BSP_SoundRetainedSourceRecord_Destruct;
constexpr u32 kFunction_StreamedDialogRecord_Construct = game::exe::fn::files::BSP_StreamedDialogRecord_Construct;
constexpr u32 kFunction_StreamedDialogRecord_Destroy = game::exe::fn::files::BSP_StreamedDialogRecord_Destroy;
constexpr u32 kTable_World = game::exe::var::rdata::rdata_CE7784;   // table of functions
inline Ref<SceneDatabase>& g_E18680 = global<Ref<SceneDatabase>>(game::exe::var::mission::unitStock);
inline Ref<Object_7>& g_E188A8 = global<Ref<Object_7>>(game::exe::var::theGame);
inline Ref<Object_23>& g_F8A2FC = global<Ref<Object_23>>(game::exe::var::networkSession);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 SceneDatabase_CreateEntityByName(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SceneDatabase_CreateEntityByName, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 Game_SetGameMode(Word self, Word a1, Word a2) { return callVia<s32>(k3_004BC890, game::exe::fn::menu::setGameMode, self, {a1, a2}); }
inline s32 SceneRecordList_DestroyAll(Word self) { return callVia<s32>(k3_004BF930, game::exe::fn::other::BSP_SceneRecordList_DestroyAll, self); }
inline s32 World_CreateMatrixVectorSentinel() { return callVia<s32>(k3_004C3080, game::exe::fn::other::BSP_World_CreateMatrixVectorSentinel, 0); }
inline s32 Game_AssignPartyPlayerSlots(Word self, Word a1) { return callVia<s32>(k3_004C3840, game::exe::fn::mission::shareUnits, self, {a1}); }
inline s32 Game_SelectSceneRecord(Word self, Word a1) { return callVia<s32>(k3_004C6890, game::exe::fn::other::BSP_Game_SelectSceneRecord, self, {a1}); }
inline s32 GameReferenceSlots_ReserveActualStorage(Word self, Word a1) { return callVia<s32>(k3_004C86A0, game::exe::fn::other::BSP_GameReferenceSlots_ReserveActualStorage, self, {a1}); }
}
}
