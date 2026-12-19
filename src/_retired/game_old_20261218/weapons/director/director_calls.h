// director_calls.h - addresses of the game that the orders of a unit need: functions it calls, globals it reads.
#pragma once
#include "../../shared/containers.h"

namespace weapons::calls {
using game::u32;
// entities
constexpr u32 kWorldPosition = 0x427EB0, kIsAliveAndVisible = 0x43F080, kIsHostileTo = 0x5457C0, kPartyIsComputer = 0x521E70;
constexpr u32 kWatch = 0x694A60, kStopWatching = 0x6952A0;                // (entity, watcher): the watcher hears of the entity's end
constexpr u32 kKindOrFakedKind = 0x9229F0, kPathOf = 0x7AC9D0, kIsOccupantOwner = 0x778890;
constexpr u32 kTurnRadius = 0x82E850, kResetNavigator = 0x822B70, kForwardToGroup = 0xA2BD90;
// order targets
constexpr u32 kResolveTarget = 0x521EA0, kTargetPosition = 0x6F7DD0;
// paths
constexpr u32 kSourceFromEntity = 0x7B22A0, kSourceFromPoints = 0x7B2250, kReleaseSource = 0x71F3B0;
constexpr u32 kStartPath = 0x7B1D30, kFollowPath = 0x7ADD70, kLastPathPoint = 0x7B1350;
constexpr u32 kAddPathPoint = 0x71FDE0, kClearPathPoints = 0x71F570;
// messages
constexpr u32 kStartMessage = 0x75B430, kRouteMessage = 0x77C2A0, kClearOrderMessage = 0x71C730, kSetOrderMessage = 0x71C830;
constexpr u32 kSettingTable = 0xCFD9C4, kClearOrdersTable = 0xCFD9D8, kFireTargetTable = 0xD02E98;
constexpr u32 kSessionDecides = 0x6E38E0;
// mission script
constexpr u32 kReportOrder = 0x984300, kReportTarget = 0x984800, kMissionEvents = 0xF8A0C4;
// parts of the director that are still the game's
constexpr u32 kClearQueued = 0x720850, kStillValid = 0x71EDD0, kLatchCruise = 0x835AC0;
constexpr u32 kConstructBase = 0x720180, kDestructBase = 0x71D480, kCopyBase = 0x720450, kConstructAutoTarget = 0x9F6A20;
constexpr u32 kDestructTargetWatcher = 0x6E0860;
constexpr u32 kBaseTable = 0xD09EC0, kBaseWatcherTable = 0xD09EA8, kTable = 0xD09F58, kWatcherTable = 0xD09F40, kTargetWatcherTable = 0xCF938C;
// globals
constexpr u32 kGame = 0xE188A8, kNowhere = 0xF87574, kGameTime = 0xF876A4;
constexpr u32 kOrders = 0xE08EF8;                                         // the order objects, 8 bytes each, in the order of enum Order
}  // namespace weapons::calls
