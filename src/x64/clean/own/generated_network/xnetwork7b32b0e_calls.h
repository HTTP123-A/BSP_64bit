#pragma once
#include "../generated_shared_layouts/xlayout7b32b0e_calls.h"

namespace game::xlayout7b32b0e::exe {
inline NetPath* operator_new(Word a1) { return call<NetPath*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 NetEntityCreateMessage_Destruct(Word self) { return callVia<s32>(k3_007668E0, game::exe::fn::other::BSP_NetEntityCreateMessage_Destruct, self); }
inline s32 Entity_SendMessageToPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00779FC0, game::exe::fn::network::BSP_Entity_SendMessageToPeer, self, {a1, a2}); }
inline s32 SessionMessage_PATH_CREATE_Construct(Word self, Word a1) { return callVia<s32>(k3_007B2950, game::exe::fn::network::BSP_SessionMessage_PATH_CREATE_Construct, self, {a1}); }
inline s32 NetPath_Construct(Word self, Word a1) { return callVia<s32>(k3_007B3200, game::exe::fn::other::BSP_NetPath_Construct, self, {a1}); }
}
