// xphysicsc37b50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xphysicsc37b50e_types.h"

namespace game::xphysicsc37b50e {

namespace exe {
inline s32* operator_new(Word a1) { return call<s32*>(0xBF55BE, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline Object_14* malloc(Word a1) { return call<Object_14*>(0xBF9F1A, 0, {a1}); }
inline s32 DYN_ProfileNode_DeleteTree(Word self) { return callVia<s32>(k3_00C35400, 0xC35400, self); }
inline s32 DYN_ConvexHull_FindSupportVertex(Word eax_, Word a1, Word a2) { return callWith<s32>(0xC358A0, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 DYN_SAPProxy_AppendPair(Word esi_, Word a1) { return callWith<s32>(0xC37290, {{&Cpu::esi, esi_}}, {a1}); }
inline Object_14* DYN_SAPProxy_FindPair(Word eax_, Word a1) { return callWith<Object_14*>(0xC37300, {{&Cpu::eax, eax_}}, {a1}); }
inline s32 DYN_TaskManager_Destroy(Word a1) { return call<s32>(0xC40FF0, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
}
}
