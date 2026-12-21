#pragma once
#include "../generated_shared_layouts/xlayout4bb8a0e_calls.h"

namespace game::xlayout4bb8a0e::exe {
inline u64 XenonSystemManager_GetActiveXuid(Word self) { callVia<u32>(k3_00A3EB00, game::exe::fn::other::BSP_XenonSystemManager_GetActiveXuid, self); return bothWords(); }
inline s32 function_A4D416(Word a1) { return callVia<s32>(k3_00A4D416, game::exe::fn::network::fn_A4D416, 0, {a1}); }
inline s32 function_A4D422(Word a1) { return callVia<s32>(k3_00A4D422, game::exe::fn::network::fn_A4D422, 0, {a1}); }
inline s32 RenderResources_ResetRemapTextures(Word self) { return callVia<s32>(k3_00B0FEB0, game::exe::fn::render::BSP_RenderResources_ResetRemapTextures, self); }
inline s32 SingletonLifetime_Unregister(Word self, Word a1) { return callVia<s32>(k3_00BCFCA0, game::exe::fn::shared::forgetSingleton, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return callVia<SingletonLifetime*>(k3_00415350, game::exe::fn::shared::getSingletons, 0); }
inline u8 Game_ParticipantSideHasRoom(Word self, Word a1) { return callVia<u8>(k3_004BB850, game::exe::fn::other::BSP_Game_ParticipantSideHasRoom, self, {a1}); }
}
