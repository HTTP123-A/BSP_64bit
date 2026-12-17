#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "session_message_plane_create_create_entity_types.h"

namespace game::net_session_message_plane_create_create_entity {

namespace exe {
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 Transform_SetIdentity(Word self, Word a1) { return callVia<s32>(k3_0075B500, game::exe::fn::other::BSP_Transform_SetIdentity_0075b500, self, {a1}); }
inline Object_2* VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<Object_2*>(game::exe::fn::unitClass::byNumber, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
