#pragma once
#include "../lanec_shared_layouts/xlayout42ed80_calls.h"

namespace game::xlayout42ed80::exe {
inline CameraMover* operator_new(Word a1) { return call<CameraMover*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 CameraMover_ConstructBase(Word self) { return callVia<s32>(k3_00432750, game::exe::fn::camera::BSP_CameraMover_ConstructBase, self); }
inline s32 Game_SetCameraMover(Word self, Word a1) { return callVia<s32>(k3_004BC410, game::exe::fn::camera::BSP_Game_SetCameraMover, self, {a1}); }
inline s32 GameInputContexts_PushLevel(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callVia<s32>(k3_004D8A50, game::exe::fn::camera::BSP_GameInputContexts_PushLevel_004d8a50, 0, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 PlaneSpawnCamera_SetTargets(Word self, Word a1, Word a2) { return callVia<s32>(k3_0060CD50, game::exe::fn::planes::BSP_PlaneSpawnCamera_SetTargets, self, {a1, a2}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline Object_18* AirOps_GetBlock(Word self, Word edx_) { return callRegistersVia<Object_18*>(k3_006BCD20, game::exe::fn::planes::airBaseOf, self, edx_); }
inline s32 EntityPlaceAndCommit(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00923870, game::exe::fn::entity::enterScene, self, {a1, a2, a3}); }
}
