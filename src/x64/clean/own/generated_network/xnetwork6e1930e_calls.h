// xnetwork6e1930e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork6e1930e_types.h"

namespace game::xnetwork6e1930e {
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_CF9B44;   // table of functions
constexpr u32 kTable_SessionMessage_ = game::exe::var::rdata::rdata_CFAA0C;   // table of functions
constexpr u32 kTable_SessionMessage__ = game::exe::var::rdata::rdata_CFAA20;   // table of functions
constexpr u32 kText_Jn = game::exe::vtable::ReloadRoundMessage;   // " Jn"
inline Ref<Object_14>& g_E188A8 = global<Ref<Object_14>>(game::exe::var::theGame);
inline s32& g_F876AC = global<s32>(game::exe::var::stepSeconds);
inline s32& g_F876B0 = global<s32>(game::exe::var::stepNumber);
inline s32& g_F89A0C = global<s32>(game::exe::var::planes::lowNumbers);
inline s32& g_F89A10 = global<s32>(game::exe::var::data::endOfFirstUnits);
inline Ref<Object_12>& g_F89A54 = global<Ref<Object_12>>(game::exe::var::data::firstUnitTable);
inline s32& g_F89A60 = global<s32>(game::exe::var::planes::highNumbers);
inline Ref<Object_11>& g_F89AA8 = global<Ref<Object_11>>(game::exe::var::data::secondUnitTable);
namespace exe {
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 Matrix_ExtractNormalizedBasisAngles(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0042D2E0, game::exe::fn::matrix::extractNormalizedBasisAngles, self, edx_, {a1, a2}); }
inline s32 Projectile_BindOwner(Word self, Word a1) { return callVia<s32>(k3_006E6BB0, game::exe::fn::shot::setOwner, self, {a1}); }
inline Ref<Object_5>* BulletClass_AcquireAndFinalise(Word self, Word edx_) { return callRegistersVia<Ref<Object_5>*>(k3_006EAFE0, game::exe::fn::shot::classOf, self, edx_); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 Transform_SetIdentity(Word self, Word a1) { return callVia<s32>(k3_0075B500, game::exe::fn::other::BSP_Transform_SetIdentity_0075b500, self, {a1}); }
inline s32 SimObject_RunFixedSteps_Provisional(Word self, Word a1) { return callVia<s32>(k3_008746A0, game::exe::fn::shot::runSteps, self, {a1}); }
}
}
