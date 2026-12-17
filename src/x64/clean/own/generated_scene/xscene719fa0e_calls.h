// xscene719fa0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene719fa0e_types.h"

namespace game::xscene719fa0e {
constexpr u32 kTable_CG = game::exe::var::rdata::rdata_CFD93C;   // table of functions
constexpr u32 kTable_GameResource = game::exe::var::rdata::rdata_CFD8CC;   // table of functions
constexpr u32 kTable_SessionMessage96 = game::exe::var::rdata::rdata_CFDA00;   // table of functions
inline s32& g_E19B64 = global<s32>(game::exe::var::data::data_E19B64);
namespace exe {
inline ModelNoteList* ModelNoteList_FindIfNameEquals_placed(Word self, Word edx_, const void* arguments) { return callPlaced<ModelNoteList*>(game::exe::fn::models::BSP_ModelNoteList_FindIfNameEquals, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 ResourceItem_DestroyReferenceBase(Word self) { return callVia<s32>(k3_00B86890, game::exe::fn::physics::endResource, self); }
inline s32 Resource_AppendRawItem(Word self, Word a1) { return callVia<s32>(k3_00B87AA0, game::exe::fn::render::BSP_Resource_AppendRawItem, self, {a1}); }
inline s32 Resource_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_00B88260, game::exe::fn::files::BSP_Resource_ConstructBase, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, game::exe::fn::other::BSP_LegacySboString_AssignSubstring, self, {a1, a2, a3}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 STL_CheckedDwordVector_Append(Word self, Word a1) { return callVia<s32>(k3_00506DD0, game::exe::fn::other::STL_CheckedDwordVector_Append_00506dd0, self, {a1}); }
inline s32 GameResource_Type54Token() { return callVia<s32>(k3_006F9A80, game::exe::fn::files::BSP_GameResource_Type54Token, 0); }
inline bool ModelNoteNameEquals_Predicate(Word self, Word a1) { return callVia<bool>(k3_00718C70, game::exe::fn::models::BSP_ModelNoteNameEquals_Predicate, self, {a1}); }
inline GameResource* GameResource_Construct(Word self, Word a1) { return callVia<GameResource*>(k3_0071B810, game::exe::fn::files::BSP_GameResource_Construct, self, {a1}); }
inline Object_11* GameResource_Type44List_AppendRawPointer(Word self, Word a1) { return callVia<Object_11*>(k3_0071B8D0, game::exe::fn::render::BSP_GameResource_Type44List_AppendRawPointer, self, {a1}); }
inline Object_11* GameResource_Type54List_AppendRawPointer(Word self, Word a1) { return callVia<Object_11*>(k3_0071B940, game::exe::fn::render::BSP_GameResource_Type54List_AppendRawPointer, self, {a1}); }
inline Object_11* GameResource_Type64List_AppendRawPointer(Word self, Word a1) { return callVia<Object_11*>(k3_0071B9B0, game::exe::fn::render::BSP_GameResource_Type64List_AppendRawPointer, self, {a1}); }
inline s32 GameResource_Type44Token() { return callVia<s32>(k3_00721C90, game::exe::fn::files::BSP_GameResource_Type44Token, 0); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077C2A0, game::exe::fn::message::sendToHost, self, {a1, a2, a3}); }
inline s32 PathCursor_PointAtIndex(Word self, Word a1, Word a2) { return callVia<s32>(k3_007ADB90, game::exe::fn::other::BSP_PathCursor_PointAtIndex, self, {a1, a2}); }
}
}
