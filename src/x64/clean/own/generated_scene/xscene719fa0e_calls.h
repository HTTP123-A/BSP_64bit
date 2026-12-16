// xscene719fa0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene719fa0e_types.h"

namespace game::xscene719fa0e {
constexpr u32 kTable_CG = 0xCFD93C;   // table of functions
constexpr u32 kTable_GameResource = 0xCFD8CC;   // table of functions
constexpr u32 kTable_SessionMessage96 = 0xCFDA00;   // table of functions
inline s32& g_E19B64 = global<s32>(0xE19B64);
namespace exe {
inline ModelNoteList* ModelNoteList_FindIfNameEquals_placed(Word self, Word edx_, const void* arguments) { return callPlaced<ModelNoteList*>(0x719FA0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 ResourceItem_DestroyReferenceBase(Word self) { return call<s32>(0xB86890, self); }
inline s32 Resource_AppendRawItem(Word self, Word a1) { return callVia<s32>(k3_00B87AA0, 0xB87AA0, self, {a1}); }
inline s32 Resource_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_00B88260, 0xB88260, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, 0x408120, self, {a1, a2, a3}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 STL_CheckedDwordVector_Append(Word self, Word a1) { return call<s32>(0x506DD0, self, {a1}); }
inline s32 GameResource_Type54Token() { return call<s32>(0x6F9A80, 0); }
inline bool ModelNoteNameEquals_Predicate(Word self, Word a1) { return callVia<bool>(k3_00718C70, 0x718C70, self, {a1}); }
inline GameResource* GameResource_Construct(Word self, Word a1) { return callVia<GameResource*>(k3_0071B810, 0x71B810, self, {a1}); }
inline Object_11* GameResource_Type44List_AppendRawPointer(Word self, Word a1) { return call<Object_11*>(0x71B8D0, self, {a1}); }
inline Object_11* GameResource_Type54List_AppendRawPointer(Word self, Word a1) { return call<Object_11*>(0x71B940, self, {a1}); }
inline Object_11* GameResource_Type64List_AppendRawPointer(Word self, Word a1) { return call<Object_11*>(0x71B9B0, self, {a1}); }
inline s32 GameResource_Type44Token() { return call<s32>(0x721C90, 0); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x77C2A0, self, {a1, a2, a3}); }
inline s32 PathCursor_PointAtIndex(Word self, Word a1, Word a2) { return callVia<s32>(k3_007ADB90, 0x7ADB90, self, {a1, a2}); }
}
}
