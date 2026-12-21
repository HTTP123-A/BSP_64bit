#pragma once
#include "../lanec_shared_layouts/xlayout42dfd0_calls.h"

namespace game::xlayout42dfd0::exe {
inline ShipCamera* operator_new(Word a1) { return call<ShipCamera*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 ShipCamera_CopyState(Word self, Word a1) { return callVia<s32>(k3_0042DC20, game::exe::fn::ships::BSP_ShipCamera_CopyState, self, {a1}); }
inline s32 CameraMover_SetTarget(Word self, Word a1) { return callVia<s32>(k3_0042F650, game::exe::fn::ai::BSP_CameraMover_SetTarget, self, {a1}); }
inline s32 Game_SetCameraMover(Word self, Word a1) { return callVia<s32>(k3_004BC410, game::exe::fn::camera::BSP_Game_SetCameraMover, self, {a1}); }
inline s32 ShipCamera_ConstructBase(Word self) { return callVia<s32>(k3_00519290, game::exe::fn::ships::BSP_ShipCamera_ConstructBase, self); }
inline s32 HudBinoculars_BindUnit(Word self, Word a1) { return callVia<s32>(k3_0051E730, game::exe::fn::weaponGroups::aimBinoculars, self, {a1}); }
inline s32 HudBinoculars_Reset(Word self) { return callVia<s32>(k3_0051E8E0, game::exe::fn::binoculars::reset, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 EntityPlaceAndCommit(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00923870, game::exe::fn::entity::enterScene, self, {a1, a2, a3}); }
}
