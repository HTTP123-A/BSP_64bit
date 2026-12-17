// xships853e10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships853e10e_types.h"

namespace game::xships853e10e {
constexpr u32 kText_AutoAttackTarget = game::exe::var::planes::nameAutoAttack;   // "AutoAttackTarget"
constexpr u32 kText_air = game::exe::var::text::air;   // "air"
constexpr u32 kText_airSupply = game::exe::var::text::airSupply;   // "airSupply"
constexpr u32 kText_depthLevel = game::exe::var::text::depthLevel;   // "depthLevel"
constexpr u32 kText_needAir = game::exe::var::text::needAir;   // "needAir"
constexpr u32 kText_periscopeOut = game::exe::var::text::periscopeOut;   // "periscopeOut"
constexpr u32 kText_periscopeState = game::exe::var::text::periscopeState;   // "periscopeState"
constexpr u32 kText_periscopeY = game::exe::var::text::periscopeY;   // "periscopeY"
constexpr u32 kText_submarine = game::exe::var::text::submarine;   // "_submarine"
constexpr u32 kText_sullyesztoEro = game::exe::var::text::sullyesztoEro;   // "sullyesztoEro"
constexpr u32 kText_unlimitedAir = game::exe::var::text::unlimitedAir;   // "unlimitedAir"
inline Ref<Object_9>& g_E188A8 = global<Ref<Object_9>>(game::exe::var::theGame);
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaReader_Construct, {{&Cpu::ecx, self}}, {}, arguments); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 LuaReader_ReadField(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BD6830, game::exe::fn::saved::readField, self, {a1, a2, a3, a4}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return callVia<s32>(k3_00BD7A20, game::exe::fn::saved::leaveKey, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BD8E20, game::exe::fn::saved::enterKey, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438AA0, game::exe::fn::math::addWrappedAngle, 0, {a1, a2}); }
inline s32 LuaReader_DestroyStackInstance(Word self) { return callVia<s32>(k3_00441A20, game::exe::fn::saved::endReader, self); }
inline Object_5* CommandTarget_FromEntity(Word self, Word a1, Word a2) { return callVia<Object_5*>(k3_00465080, game::exe::fn::planes::targetOfUnit, self, {a1, a2}); }
inline s32 EntityHandleTable_Resolve(Word self) { return callVia<s32>(k3_00521E30, game::exe::fn::entity::ofHandle, self); }
inline s32 Entity_IssueCommand(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077D600, game::exe::fn::unit::orderGiven, self, {a1, a2, a3}); }
inline s32 Math_HeadingToDirectionXZ(Word self, Word a1) { return callVia<s32>(k3_007BA2E0, game::exe::fn::other::BSP_Math_HeadingToDirectionXZ, self, {a1}); }
inline s32 ShipUnit_BindSectionPoints_Provisional(Word self) { return callVia<s32>(k3_0081F980, game::exe::fn::ship::bindSectionPoints, self); }
inline Object_7* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_7*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, game::exe::fn::saved::data, self, {a1}); }
}
}
