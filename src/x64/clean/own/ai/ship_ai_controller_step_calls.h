#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "ship_ai_controller_step_types.h"

namespace game::ai_ship_ai_controller_step {

namespace exe {
inline s32 ShipAi_RestoreSteeringBackup(Word self) { return callVia<s32>(k3_009DA0D0, game::exe::fn::ships::BSP_ShipAi_RestoreSteeringBackup, self); }
inline s32 ShipAi_RefreshAvoidZoneSearchers(Word self, Word a1) { return callVia<s32>(k3_009DA6E0, game::exe::fn::ships::BSP_ShipAi_RefreshAvoidZoneSearchers, self, {a1}); }
inline s32 ShipAi_TorpedoWarningTimer(Word self, Word a1) { return callVia<s32>(k3_009DA8D0, game::exe::fn::weapons::BSP_ShipAi_TorpedoWarningTimer, self, {a1}); }
inline s32 ShipAi_SaveSteeringBackup(Word self) { return callVia<s32>(k3_009DDBC0, game::exe::fn::ships::BSP_ShipAi_SaveSteeringBackup, self); }
inline s32 ShipAi_HullPreStep(Word self, Word a1) { return callVia<s32>(k3_009E0270, game::exe::fn::ships::BSP_ShipAi_HullPreStep, self, {a1}); }
inline s32 ShipAi_BuildThrottleCostProfile(Word self, Word a1) { return callVia<s32>(k3_009E04E0, game::exe::fn::planes::BSP_ShipAi_BuildThrottleCostProfile, self, {a1}); }
inline s32 ShipAi_SelectNavigationLayer(Word self, Word a1) { return callVia<s32>(k3_009ECA20, game::exe::fn::ships::BSP_ShipAi_SelectNavigationLayer, self, {a1}); }
inline bool ShipAi_ControlsStep(Word self, Word a1) { return callVia<bool>(k3_009ED6B0, game::exe::fn::ships::BSP_ShipAi_ControlsStep, self, {a1}); }
inline s32 ShipAi_RefreshObstacleSectors(Word self) { return callVia<s32>(k3_009EF230, game::exe::fn::ships::BSP_ShipAi_RefreshObstacleSectors, self); }
inline s32 ShipAi_NeighbourListRefresh(Word self, Word a1) { return callVia<s32>(k3_009F0EA0, game::exe::fn::ships::BSP_ShipAi_NeighbourListRefresh, self, {a1}); }
inline s32 ShipAi_BrainPrePass(Word self, Word a1) { return callVia<s32>(k3_009F1420, game::exe::fn::ships::BSP_ShipAi_BrainPrePass, self, {a1}); }
inline bool ShipAi_SyncStateToCurrentCommand(Word self) { return callVia<bool>(k3_009F3DD0, game::exe::fn::ships::BSP_ShipAi_SyncStateToCurrentCommand, self); }
inline s32 ShipAi_PublishOrderSlot(Word self, Word a1) { return callVia<s32>(k3_009F4D10, game::exe::fn::ships::BSP_ShipAi_PublishOrderSlot, self, {a1}); }
inline s32 ShipAi_ThrottleCeilingStep(Word self, Word a1) { return callVia<s32>(k3_009F4DA0, game::exe::fn::planes::BSP_ShipAi_ThrottleCeilingStep, self, {a1}); }
}
}
