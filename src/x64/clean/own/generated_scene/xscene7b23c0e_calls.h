// xscene7b23c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene7b23c0e_types.h"

namespace game::xscene7b23c0e {
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_OwnedPointsPathSource = 0xD052DC;   // table of functions
constexpr u32 kTable_OwnedPointsPathSource_ = 0xD05440;   // table of functions
constexpr u32 kText_Group = 0xD05680;   // "Group"
constexpr u32 kText_Party = 0xCE5804;   // "Party"
constexpr u32 kText_PathPoints = 0xD05674;   // "PathPoints"
constexpr u32 kText_Point_002i = 0xD05668;   // "Point%002i"
constexpr u32 kText_Pos = 0xCF168C;   // "Pos"
constexpr u32 kText_pathBaseEntity = 0xD05308;   // "_pathBaseEntity"
constexpr u32 kText_simple = 0xD05344;   // "simple"
constexpr u32 kText_type = 0xCE4AD0;   // "type"
constexpr u32 kText_x = 0xD053D8;   // " "{"
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(0x4425C0, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return call<s32>(0xBD7A20, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return call<s32>(0xBD8E20, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 STL_Vector12_Allocate(Word self) { return call<s32>(0x415720, self); }
inline s32 function_415870(Word self) { return callVia<s32>(k3_00415870, 0x415870, self); }
inline s32 function_41F870() { return callVia<s32>(k3_0041F870, 0x41F870, 0); }
inline s32 MSVC_Vector12_PushBack(Word self, Word a1) { return call<s32>(0x4215D0, self, {a1}); }
inline s32 LuaReader_DestroyStackInstance(Word self) { return callVia<s32>(k3_00441A20, 0x441A20, self); }
template <class... A> s32 FormatString128(A... a) { return call<s32>(0x4F9A80, 0, {Word(a)...}); }
inline s32 CameraPath_DeriveKnots(Word self) { return callVia<s32>(k3_007AF150, 0x7AF150, self); }
inline s32 function_7B1560(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_007B1560, 0x7B1560, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_7B26F0(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x7B26F0, self, {a1, a2, a3, a4}); }
inline s32 ScenePath_LoadSourceHolder(Word self, Word a1) { return callVia<s32>(k3_007B34F0, 0x7B34F0, self, {a1}); }
inline Object_17* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_17*>(k3_008F2260, 0x8F2260, self, {a1}); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, 0x9238A0, self, {a1}); }
inline s32 Entity_InheritRaceAndActivateThunk(Word self) { return callVia<s32>(k3_009277E0, 0x9277E0, self); }
}
}
