// xshared4d48a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared4d48a0e_types.h"

namespace game::xshared4d48a0e {
constexpr u32 kFunction_NativeStringHeader_InitializeEmpty = game::exe::fn::app::BSP_NativeStringHeader_InitializeEmpty;
constexpr u32 kFunction_NativeString_DestroyStorage = game::exe::fn::other::BSP_NativeString_DestroyStorage;
constexpr u32 kTable_GameParticipant = game::exe::var::rdata::rdata_CE7794;   // table of functions
constexpr u32 kTable_ObserverHandleDerived = game::exe::vtable::EntityWatcherB;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_CameraPath = game::exe::var::text::CameraPath;   // "CameraPath"
constexpr u32 kText_MovieCamLookat = game::exe::var::text::MovieCamLookat;   // "MovieCamLookat"
constexpr u32 kText_MovieCamPos = game::exe::var::text::MovieCamPos;   // "MovieCamPos"
constexpr u32 kText_NavPoint = game::exe::var::text::NavPoint;   // "NavPoint"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline s32& g_F8998C = global<s32>(game::exe::var::data::data_F8998C);
inline s32& g_F8A71C = global<s32>(game::exe::var::data::data_F8A71C);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32* PooledStringList_AllocateSentinel() { return callVia<s32*>(k3_004C3020, game::exe::fn::other::BSP_PooledStringList_AllocateSentinel, 0); }
inline s32 STL_ParticipantPairList_AllocateSentinel() { return callVia<s32>(k3_004C3180, game::exe::fn::other::STL_ParticipantPairList_AllocateSentinel, 0); }
inline s32 TMPL_RefPtrRange_Release_4CE580(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004CE580, game::exe::fn::other::TMPL_RefPtrRange_Release_004ce580, self, edx_, {a1, a2}); }
inline s32 TMPL_RefPtrRange_Release_4CE5C0(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004CE5C0, game::exe::fn::other::TMPL_RefPtrRange_Release_004ce5c0, self, edx_, {a1, a2}); }
inline s32 TMPL_RefPtrRange_Release(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004CE600, game::exe::fn::other::TMPL_RefPtrRange_Release_004ce600, self, edx_, {a1, a2}); }
inline s32 RenderAliasList_InsertRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_004D26A0, game::exe::fn::render::BSP_RenderAliasList_InsertRange, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 STL_ParticipantPairList_InsertCopiesAtBegin(Word self, Word a1, Word a2) { return callVia<s32>(k3_004D2920, game::exe::fn::other::STL_ParticipantPairList_InsertCopiesAtBegin, self, {a1, a2}); }
inline Object_10* function_4D3CD0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_10*>(k3_004D3CD0, game::exe::fn::other::fn_4D3CD0, self, {a1, a2, a3, a4}); }
inline s32 Game_SetUserPresenceContextForMode(Word self) { return callVia<s32>(k3_004D8000, game::exe::fn::hud::BSP_Game_SetUserPresenceContextForMode, self); }
inline s32 Session_BroadcastGameClosed(Word self, Word a1) { return callVia<s32>(k3_007728B0, game::exe::fn::network::BSP_Session_BroadcastGameClosed, self, {a1}); }
}
}
