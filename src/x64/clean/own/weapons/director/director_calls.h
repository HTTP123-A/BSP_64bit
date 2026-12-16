// director_calls.h - functions and globals of the game that the orders of a unit need, by their names in src/game/exe/exe.tsv.
#pragma once
#include "../../shared/containers.h"
#include "../../exe/addresses.h"

namespace weapons::calls {
using game::u32;
// entities
constexpr u32 kWorldPosition = game::exe::fn::entity::worldPosition, kIsAliveAndVisible = game::exe::fn::entity::isAliveAndVisible, kIsHostileTo = game::exe::fn::entity::isHostileTo, kPartyIsComputer = game::exe::fn::entity::computerHolds;
constexpr u32 kWatch = game::exe::fn::entity::watch, kStopWatching = game::exe::fn::entity::watchEnds;                // (entity, watcher): the watcher hears of the entity's end
constexpr u32 kKindOrFakedKind = game::exe::fn::entity::kindOrFakedKind, kPathOf = game::exe::fn::entity::pathOf, kIsOccupantOwner = game::exe::fn::entity::isOccupantOwner;
constexpr u32 kTurnRadius = game::exe::fn::ship::turnRadius, kResetNavigator = game::exe::fn::ship::resetNavigator, kForwardToGroup = game::exe::fn::group::forwardOrder;
// order targets
constexpr u32 kResolveTarget = game::exe::fn::crew::orderedTarget, kTargetPosition = game::exe::fn::orderTarget::position;
// paths
constexpr u32 kSourceFromEntity = game::exe::fn::path::sourceFromEntity, kSourceFromPoints = game::exe::fn::path::sourceFromPoints, kReleaseSource = game::exe::fn::path::releaseSource;
constexpr u32 kStartPath = game::exe::fn::path::start, kFollowPath = game::exe::fn::path::follow, kLastPathPoint = game::exe::fn::path::lastPoint;
constexpr u32 kAddPathPoint = game::exe::fn::path::addPoint, kClearPathPoints = game::exe::fn::path::clearPoints;
// messages
constexpr u32 kStartMessage = game::exe::fn::message::construct, kRouteMessage = game::exe::fn::message::sendToHost, kClearOrderMessage = game::exe::fn::message::clearOrder, kSetOrderMessage = game::exe::fn::message::setOrder;
constexpr u32 kSettingTable = game::exe::vtable::DirectorSettingMessage, kClearOrdersTable = game::exe::vtable::ClearOrdersMessage, kFireTargetTable = game::exe::vtable::FireTargetMessage;
constexpr u32 kSessionDecides = game::exe::fn::session::decides;
// mission script
constexpr u32 kReportOrder = game::exe::fn::missionScript::reportOrder, kReportTarget = game::exe::fn::missionScript::reportTarget, kMissionEvents = game::exe::var::missionEvents;
// parts of the director that are still the game's
constexpr u32 kClearQueued = game::exe::fn::director::clearQueued, kStillValid = game::exe::fn::director::stillValid, kLatchCruise = game::exe::fn::director::latchCruise;
constexpr u32 kConstructBase = game::exe::fn::director::constructBase, kDestructBase = game::exe::fn::director::destructBase, kCopyBase = game::exe::fn::director::copyBase, kConstructAutoTarget = game::exe::fn::director::constructAutoTarget;
constexpr u32 kDestructTargetWatcher = game::exe::fn::director::destructTargetWatcher;
constexpr u32 kBaseTable = game::exe::vtable::DirectorBase, kBaseWatcherTable = game::exe::vtable::DirectorBaseWatcher, kTable = game::exe::vtable::Director, kWatcherTable = game::exe::vtable::DirectorWatcher, kTargetWatcherTable = game::exe::vtable::TargetWatcher;
// globals
constexpr u32 kGame = game::exe::var::theGame, kNowhere = game::exe::var::nowhere, kGameTime = game::exe::var::gameTime;
constexpr u32 kOrders = game::exe::var::orders;                                         // the order objects, 8 bytes each, in the order of enum Order
}  // namespace weapons::calls
