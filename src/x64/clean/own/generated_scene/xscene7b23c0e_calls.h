// xscene7b23c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene7b23c0e_types.h"

namespace game::xscene7b23c0e {
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_OwnedPointsPathSource = game::exe::vtable::OwnedPointsPathSource;   // table of functions
constexpr u32 kTable_OwnedPointsPathSource_ = game::exe::var::rdata::rdata_D05440;   // table of functions
constexpr u32 kText_Group = game::exe::var::text::Group;   // "Group"
constexpr u32 kText_Party = game::exe::var::planes::nameParty;   // "Party"
constexpr u32 kText_PathPoints = game::exe::var::text::PathPoints;   // "PathPoints"
constexpr u32 kText_Point_002i = game::exe::var::text::Point_002i;   // "Point%002i"
constexpr u32 kText_Pos = game::exe::var::text::Pos;   // "Pos"
constexpr u32 kText_pathBaseEntity = game::exe::var::text::pathBaseEntity;   // "_pathBaseEntity"
constexpr u32 kText_simple = game::exe::var::text::simple;   // "simple"
constexpr u32 kText_type = game::exe::var::strings::type;   // "type"
constexpr u32 kText_x = game::exe::var::scene::textX;   // " "{"
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaReader_Construct, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return callVia<s32>(k3_00BD7A20, game::exe::fn::saved::leaveKey, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BD8E20, game::exe::fn::saved::enterKey, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 STL_Vector12_Allocate(Word self) { return callVia<s32>(k3_00415720, game::exe::fn::other::STL_Vector12_Allocate_00415720, self); }
inline s32 function_415870(Word self) { return callVia<s32>(k3_00415870, game::exe::fn::script::pathPointCountCall, self); }
inline s32 function_41F870() { return callVia<s32>(k3_0041F870, game::exe::fn::scene::fn_41F870, 0); }
inline s32 MSVC_Vector12_PushBack(Word self, Word a1) { return callVia<s32>(k3_004215D0, game::exe::fn::effect::appendMuzzle, self, {a1}); }
inline s32 LuaReader_DestroyStackInstance(Word self) { return callVia<s32>(k3_00441A20, game::exe::fn::saved::endReader, self); }
template <class... A> s32 FormatString128(A... a) { return callVia<s32>(k3_004F9A80, game::exe::fn::other::BSP_FormatString128, 0, {Word(a)...}); }
inline s32 CameraPath_DeriveKnots(Word self) { return callVia<s32>(k3_007AF150, game::exe::fn::camera::BSP_CameraPath_DeriveKnots, self); }
inline s32 function_7B1560(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_007B1560, game::exe::fn::scene::fn_7B1560, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_7B26F0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_007B26F0, game::exe::fn::other::fn_7B26F0, self, {a1, a2, a3, a4}); }
inline s32 ScenePath_LoadSourceHolder(Word self, Word a1) { return callVia<s32>(k3_007B34F0, game::exe::fn::other::BSP_ScenePath_LoadSourceHolder, self, {a1}); }
inline Object_17* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_17*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, game::exe::fn::saved::data, self, {a1}); }
inline s32 Entity_InheritRaceAndActivateThunk(Word self) { return callVia<s32>(k3_009277E0, game::exe::fn::units::activateEntity, self); }
}
}
