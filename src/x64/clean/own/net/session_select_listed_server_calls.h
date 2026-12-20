#pragma once
#include "../shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "session_select_listed_server_types.h"

namespace game::net_session_select_listed_server {
inline Ref<Object_5>& g_E188A8 = owners::game<Ref<Object_5>>();
inline s32& g_F1AF2C = global<s32>(game::exe::var::data::data_F1AF2C);
namespace exe {
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 SceneRecordList_DestroyAll(Word self) { return callVia<s32>(k3_004BF930, game::exe::fn::other::BSP_SceneRecordList_DestroyAll, self); }
inline s32 function_783F20(Word self, Word a1) { return callVia<s32>(k3_00783F20, game::exe::fn::network::fn_783F20, self, {a1}); }
}
}
