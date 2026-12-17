// xmission6de4c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission6de4c0e_types.h"

namespace game::xmission6de4c0e {
constexpr u32 kTable_CommandClass = game::exe::var::rdata::rdata_CFB378;   // table of functions
constexpr u32 kTable_ObserverMember9348 = game::exe::vtable::OwnerWatcher;   // table of functions
constexpr u32 kText_clearorders = game::exe::var::text::clearorders;   // "clearorders"
constexpr u32 kText_cleartarget = game::exe::var::text::cleartarget;   // "cleartarget"
constexpr u32 kText_dogfight = game::exe::var::text::dogfight;   // "dogfight"
constexpr u32 kText_settarget = game::exe::var::text::settarget;   // "settarget"
constexpr u32 kText_strafe = game::exe::var::text::strafe;   // "strafe"
constexpr u32 kText_undefined_command_name = game::exe::var::text::undefined_command_name;   // "undefined command name"
inline Ref<Object_9>& g_E19A70 = global<Ref<Object_9>>(game::exe::var::data::data_E19A70);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 TMPL_DList_EraseNode(Word self, Word a1) { return callVia<s32>(k3_00522B70, game::exe::fn::other::TMPL_DList_EraseNode_00522b70, self, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline Ref<Object_3>* function_6DBD40(Word self, Word a1) { return callVia<Ref<Object_3>*>(k3_006DBD40, game::exe::fn::other::fn_6DBD40, self, {a1}); }
inline s32 function_6DE150(Word self, Word a1) { return callVia<s32>(k3_006DE150, game::exe::fn::mission::fn_6DE150, self, {a1}); }
}
}
