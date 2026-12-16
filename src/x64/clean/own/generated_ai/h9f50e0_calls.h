#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9f50e0_types.h"

namespace game::h9f50e0 {

namespace exe {
inline s32 ShipAi_RestoreSteeringBackup(Word self) { return callVia<s32>(k3_009DA0D0, 0x9DA0D0, self); }
inline s32 ShipAi_RefreshAvoidZoneSearchers(Word self, Word a1) { return callVia<s32>(k3_009DA6E0, 0x9DA6E0, self, {a1}); }
inline s32 ShipAi_TorpedoWarningTimer(Word self, Word a1) { return callVia<s32>(k3_009DA8D0, 0x9DA8D0, self, {a1}); }
inline s32 ShipAi_SaveSteeringBackup(Word self) { return callVia<s32>(k3_009DDBC0, 0x9DDBC0, self); }
inline s32 ShipAi_HullPreStep(Word self, Word a1) { return callVia<s32>(k3_009E0270, 0x9E0270, self, {a1}); }
inline s32 ShipAi_BuildThrottleCostProfile(Word self, Word a1) { return call<s32>(0x9E04E0, self, {a1}); }
inline s32 ShipAi_SelectNavigationLayer(Word self, Word a1) { return call<s32>(0x9ECA20, self, {a1}); }
inline bool ShipAi_ControlsStep(Word self, Word a1) { return call<bool>(0x9ED6B0, self, {a1}); }
inline s32 ShipAi_RefreshObstacleSectors(Word self) { return call<s32>(0x9EF230, self); }
inline s32 ShipAi_NeighbourListRefresh(Word self, Word a1) { return call<s32>(0x9F0EA0, self, {a1}); }
inline s32 ShipAi_BrainPrePass(Word self, Word a1) { return call<s32>(0x9F1420, self, {a1}); }
inline bool ShipAi_SyncStateToCurrentCommand(Word self) { return call<bool>(0x9F3DD0, self); }
inline s32 ShipAi_PublishOrderSlot(Word self, Word a1) { return callVia<s32>(k3_009F4D10, 0x9F4D10, self, {a1}); }
inline s32 ShipAi_ThrottleCeilingStep(Word self, Word a1) { return call<s32>(0x9F4DA0, self, {a1}); }
}
}
