// planes_test.cpp - own/planes against the exe on the made-up world of planes_world.h. A case says: the answer, all calls that went out, and every word of the world that has changed.
#include "planes_edges.h"

namespace test { extern bool calleesAreMadeUp; }
namespace game::planes::test_world {
using namespace calls;
constexpr Callee kCallees[] = {
    {::game::exe::fn::planes::hasPlayer, "hasPlayer", "sp", 'q'}, {::game::exe::fn::planes::setback, "!setback", "s", 'W'}, {::game::exe::fn::planes::touchdownInWorld, "!touchdownInWorld", "so", 'V'}, {::game::exe::fn::planes::chooseMode, "chooseMode", "spbpf", '-'}, {::game::exe::fn::planes::followOthers, "followOthers", "sp", '-'}, {::game::exe::fn::planes::fliesFarAway, "fliesFarAway", "sp", 'q'},
    {::game::exe::fn::planes::copySlot, "copySlot", "so", '='}, {::game::exe::fn::planes::leftOf, "leftOf", "sp", 'i'}, {::game::exe::fn::planes::setClassOfSlot, "setClassOfSlot", "spp", '-'}, {::game::exe::fn::planes::slotIsSetMessage, "slotIsSet", "pp", 'M'}, {::game::exe::fn::planes::removeFromQueue, "removeFromQueue", "s*", '-'},
    {::game::exe::fn::bag::make, "makeProperties", "p", '-'}, {::game::exe::fn::bag::end, "endProperties", "", '-'}, {::game::exe::fn::bag::addInt, "addInteger", "pp", '-'}, {::game::exe::fn::bag::addFloat, "addFloat", "pf", '-'}, {::game::exe::fn::planes::addReference, "addReference", "pppp", '-'}, {::game::exe::fn::planes::pathOfUnit, "pathOfUnit", "d", 'e'},
    {::game::exe::fn::squadron::create, "createSquadron", "sdpMop", '7'}, {::game::exe::fn::bag::keep, "keepProperties", "o", 'x'},
    {::game::exe::fn::planes::isInTheWay, "isInTheWay", "spp", 'q'}, {::game::exe::fn::planes::isClear, "isClear", "spp", 'q'}, {::game::exe::fn::airOpsHolder::takeoffLocalPoint, "fromTakeOff", "sov", 'V'}, {::game::exe::fn::planes::pointOfPath, "pointOfPath", "sop", 'V'}, {::game::exe::fn::planes::pathIn, "pathIn", "s", 'I'}, {::game::exe::fn::planes::pathOut, "pathOut", "s", 'k'}, {::game::exe::fn::planes::groundHeight, "groundHeight", "vo", 'H'},
    {::game::exe::fn::planes::dropStrangers, "dropStrangers", "s", '-'}, {::game::exe::fn::planes::readyMessage, "readyMessage", "p", 'M'}, {::game::exe::fn::planes::placeOnDeck, "placeOnDeck", "sp", '-'}, {::game::exe::fn::planes::requestRolling, "requestRolling", "sb", '-'}, {::game::exe::fn::planes::requestShown, "requestShown", "s", '-'}, {::game::exe::fn::planes::foldWings, "foldWings", "s", '-'}, {::game::exe::fn::planes::wingsAreIn, "wingsAreIn", "s", 'q'}, {::game::exe::fn::planes::enterHangar, "enterHangar", "s", '-'},
    {::game::exe::fn::ship::carryPlane, "carryPlane", "s", '-'}, {::game::exe::fn::planes::releaseFromLift, "releaseFromLift", "s", '-'}, {::game::exe::fn::planes::stepElevator, "stepElevator", "sf", '-'}, {::game::exe::fn::deck::distanceToLift, "noseToLift", "sp", 'f'}, {::game::exe::fn::planes::liftIsFree, "liftIsFree", "sp", 'q'}, {::game::exe::fn::planes::orderLift, "orderLift", "spp", '-'}, {::game::exe::fn::planes::liftIsBlocked, "liftIsBlocked", "s", 'q'}, {::game::exe::fn::settings::get, "settings", "", 'G'},
    {::game::exe::fn::airBase::handleMessage, "receiveAsBase", "sp", 'q'}, {::game::exe::fn::airBase::mayFollow, "acceptsAsBase", "snp", 'q'}, {::game::exe::fn::planes::mayFollow, "acceptsAsUnit", "snp", 'q'}, {::game::exe::fn::entity::property, "propertyOfUnit", "spp", '-'}, {::game::exe::fn::airBase::getProperty, "propertyOfBase", "spp", '-'}, {::game::exe::fn::planes::setPartyOfUnit, "setPartyOfUnit", "sppo", '-'}, {::game::exe::fn::planes::restoreHealth, "restoreUnit", "s", '-'},
    {::game::exe::fn::planes::findTargets, "findTargets", "s", '-'}, {::game::exe::fn::planes::targetLock, "targetLock", "", 'l'}, {::game::exe::fn::ship::stepShip, "stepAsUnit", "sf", '-'}, {::game::exe::fn::airBase::move, "stepBase", "sf", '-'}, {::game::exe::fn::entity::health, "healthOf", "s", 'W'}, {::game::exe::fn::planes::appendUnit, "appendUnit", "s*", '-'}, {::game::exe::fn::entity::enterWorld, "enterUnitLists", "s", '-'}, {::game::exe::fn::worldList::leaveListsOfBuilding, "leaveUnitLists", "s", '-'},
    {::game::exe::fn::list::append, "appendToUnits", "sp", '-'}, {::game::exe::fn::list::erase, "removeFromUnits", "sp", '-'}, {::game::exe::fn::planes::setBounds, "setBounds", "svv", '-'},
    {::game::exe::fn::planes::chooseFirstState, "chooseFirstState", "s", '-'}, {::game::exe::fn::planes::makePhysicsPose, "makePhysicsPose", "M", '-'}, {::game::exe::fn::planes::setPhysicsPose, "setPhysicsPose", "so", '-'}, {::game::exe::fn::planes::placeInFormation, "placeInFormation", "spo", 'v'}, {::game::exe::fn::planes::placePlanes, "placePlanes", "s", '-'}, {::game::exe::fn::message::constructPlace, "moveMessage", "vp", 'M'},
    {::game::exe::fn::planes::setPlace, "setPlace", "sv", '-'}, {::game::exe::fn::place::turnTo, "setHeadingOfNode", "sf", '-'}, {::game::exe::fn::planes::setInvincible, "invincible", "sf", '-'}, {::game::exe::fn::planes::setNameOfUnit, "setNameOfUnit", "sNp", '-'}, {::game::exe::fn::planes::makeSquadron, "makeSquadron", "p", '='},
    {::game::exe::fn::unitLife::unitsLock, "scriptLock", "", 'l'}, {::game::exe::fn::lua::byName, "luaField", "on", '1'}, {::game::exe::fn::planes::luaIsNil, "luaIsNil", "", 'q'}, {::game::exe::fn::scriptArgs::toInteger, "luaInteger", "", 'i'}, {::game::exe::fn::mission::setTableAtName, "luaNewTable", "N", '-'}, {::game::exe::fn::mission::valueAssign, "luaAssign", "o", '-'},
    {::game::exe::fn::planes::countLoss, "countLoss", "spp", '-'}, {::game::exe::fn::planes::onKilledUnit, "onKilledUnit", "s", '-'}, {::game::exe::fn::planes::warnOfLoss, "warnOfLoss", "sp", '-'}, {::game::exe::fn::planes::showLostScreen, "showLostScreen", "sp", '-'}, {::game::exe::fn::screen::open, "pushScreen", "spp", '-'}, {::game::exe::fn::planes::setControlledUnit, "setControlled", "s", '-'},
    {::game::exe::fn::planes::onKilledInScript, "onKilledInScript", "s", '-'}, {::game::exe::fn::planes::exitMessage, "exitMessage", "p", 'M'}, {::game::exe::fn::planes::setFireStance, "setFireStance", "sp", '-'}, {::game::exe::fn::planes::middleOfMap, "middleOfMap", "so", 'V'}, {::game::exe::fn::planes::targetOfPlace, "targetOfPlace", "vf", 'Q'}, {::game::exe::fn::planes::takesNobodyBack, "takesNobodyBack", "s", 'q'},
    {::game::exe::fn::planes::isGone, "isGone", "s", 'q'}, {::game::exe::fn::planes::nearestExit, "nearestExit", "svppp", 'y'}, {::game::exe::fn::planes::makeOrder, "makeOrder", "pt", 'w'}, {::game::exe::fn::planes::makeOrderForUnit, "makeOrderForUnit", "pp", 'w'}, {::game::exe::fn::planes::orderOfMessage, "orderOfMessage", "s", 'o'}, {::game::exe::fn::planes::clearOrders, "clearOrders", "s", '-'},
    {::game::exe::fn::planes::clearOrder, "clearOrder", "sp", '-'}, {::game::exe::fn::planes::raiseStage, "raiseStage", "sp", '-'}, {::game::exe::fn::planes::copyTarget, "copyTarget", "t", '-'}, {::game::exe::fn::planes::pathOfSlot, "pathOfSlot", "sp", 'z'}, {::game::exe::fn::planes::countPoints, "countPoints", "s", 'i'}, {::game::exe::fn::planes::countOrders, "countOrders", "s", 'i'}, {::game::exe::fn::planes::findWayHome, "findWayHome", "so", 'b'},
    {::game::exe::fn::planes::countReady, "countReady", "s", '-'}, {::game::exe::fn::plane::isLeader, "isFlightLeader", "s", 'q'}, {::game::exe::fn::unitInstance::expireAtScheduledTime, "endAtItsTime", "s", '-'}, {::game::exe::fn::planes::scoreTarget, "scoreTarget", "sp", 'f'}, {::game::exe::fn::planes::refreshNeighbours, "refreshNeighbours", "s", '-'}, {::game::exe::fn::planes::watchNeighbour, "watchNeighbour", "sp", '-'}, {::game::exe::fn::planes::stopAllWatches, "stopAllWatches", "s", '-'},
    {::game::exe::fn::pointEffect::stopAllParts, "stopParticles", "s", '-'}, {::game::exe::fn::node::find, "findPart", "sn", 'N'}, {::game::exe::fn::planes::placeOfPart, "placeOfPart", "so", 'V'}, {::game::exe::fn::ship::movePeriscope, "poseOfPart", "s", 'm'}, {::game::exe::fn::planes::effectOnPart, "effectOnPart", "dpvppp", 'K'}, {::game::exe::fn::effect::startOnNode, "effectOnPartAt", "dpMppp", 'K'},
    {::game::exe::fn::planes::appendEffect, "appendEffect", "s*", '-'}, {::game::exe::fn::planes::setEngineOnFire, "setEngineOnFire", "spp", '-'}, {::game::exe::fn::planes::startLoops, "startLoops", "s", '-'}, {::game::exe::fn::planes::startSound, "startSound", "sp", '-'}, {::game::exe::fn::planes::stepActuator, "stepActuator", "sf", '-'}, {::game::exe::fn::plane::leaves, "leavePlaneLists", "s", '-'},
    {::game::exe::fn::ship::updateFort, "stepUnit", "sf", '-'}, {::game::exe::fn::planes::stepDamageEffects, "stepDamageEffects", "sf", '-'}, {::game::exe::fn::planes::movePartsOfModel, "moveParts", "s", '-'}, {::game::exe::var::planes::shallOpenDoors, "shallOpenDoors", "spp", 'q'}, {::game::exe::fn::planes::stepEngineEffects, "engineEffects", "sf", '-'}, {::game::exe::fn::planes::stepBowWave, "bowWave", "s", '-'},
    {::game::exe::fn::planes::sphereInView, "sphereInView", "sop", 'j'}, {::game::exe::fn::planes::viewOfCamera, "viewOfCamera", "s", 'x'}, {::game::exe::fn::planes::releaseUnitEffects, "releaseUnitEffects", "s", '-'}, {::game::exe::fn::planes::steepestClimb, "steepestClimb", "sf", 'f'}, {::game::exe::fn::planes::circleOfLeader, "circleOfLeader", "s", 'f'}, {::game::exe::fn::planes::deriveOfVehicle, "deriveOfVehicle", "s", 'x'},
    {::game::exe::fn::planes::complain, "complain", "p", '0'}, {::game::exe::fn::planes::readUnitProperties, "readUnit", "s", '-'}, {::game::exe::fn::planes::makeUnitDevices, "makeDevices", "s", '-'}, {::game::exe::fn::planes::paintNoseArt, "noseArt", "s", '-'}, {::game::exe::fn::mountArray::resize, "enlarge", "sp", '-'}, {::game::exe::fn::hit::testLines, "runCollisions", "cLppppo", 'i'},
    {::game::exe::fn::planes::lookForSite, "lookForSite", "sf", '-'}, {::game::exe::fn::planes::nearestSite, "nearestSite", "sdopb", 'Z'}, {::game::exe::fn::planes::setSite, "setSite", "sp", '-'}, {::game::exe::fn::planes::overRunwayAt, "overRunwayAt", "svo", 'H'}, {::game::exe::fn::planes::acceptsPlane, "acceptsPlane", "sp", 'q'}, {::game::exe::fn::entity::ancestor, "!ancestor", "sp", 'u'},
    {::game::exe::fn::planes::changeParent, "changeParent", "sp", '-'}, {::game::exe::fn::planes::resetMotion, "resetMotion", "s", '-'}, {::game::exe::fn::planes::setWire, "setWire", "sf", '-'}, {::game::exe::fn::planes::setTumble, "setTumble", "sv", '-'}, {::game::exe::fn::planes::stopMoving, "stopMoving", "s", '-'},
    {::game::exe::fn::planes::foresee, "foresee", "sof", 'J'}, {::game::exe::fn::planes::setback, "setback", "s", 'W'}, {::game::exe::fn::planes::attachToSite, "attachToSite", "s", '-'}, {::game::exe::fn::planes::beginFlying, "beginFlying", "s", '-'}, {::game::exe::fn::planes::enterShown, "enterShown", "s", '-'}, {::game::exe::fn::planes::enterStowed, "enterStowed", "s", '-'},
    {::game::exe::fn::planes::enterUnderPlayer, "enterUnderPlayer", "s", '-'}, {::game::exe::fn::planes::followToGround, "followToGround", "s", '-'}, {::game::exe::fn::planes::leaveParent, "leaveParent", "sb", '-'}, {::game::exe::fn::planes::setStateFreely, "setStateFreely", "spb", '-'}, {::game::exe::fn::planes::startOnGround, "startOnGround", "sb", '-'},
    {::game::exe::fn::planes::touchDown, "touchDown", "s", '-'}, {::game::exe::fn::planes::orderLanding, "orderLanding", "s", '-'}, {::game::exe::fn::planes::returnToStock, "returnToStock", "sp", '-'}, {::game::exe::fn::planes::touchWater, "touchWater", "s", '-'}, {::game::exe::fn::planes::mayDive, "mayDive", "sb", 'q'}, {::game::exe::fn::planes::updateAngles, "updateAngles", "sf", '-'},
    {::game::exe::fn::planes::beginFire, "beginFire", "s", '-'}, {::game::exe::fn::planes::endFire, "endFire", "s", '-'}, {::game::exe::fn::planes::firstBomb, "firstBomb", "s", 'U'}, {::game::exe::fn::planes::holdsBombBehindDoor, "holdsBomb", "s", 'q'}, {::game::exe::fn::planes::waitOfWingman, "waitOfWingman", "s", 'f'}, {::game::exe::fn::planes::releaseOrdnance, "releaseOrdnance", "s", '-'},
    {::game::exe::fn::planes::impact, "impact", "sp", '-'}, {::game::exe::fn::planes::setLaunchDelay, "setLaunchDelay", "sb", '-'}, {::game::exe::fn::planes::isOnGround, "isOnGround", "s", 'q'}, {::game::exe::fn::planes::isAttackOrder, "isAttackOrder", "s", 'q'}, {::game::exe::fn::session::gameMode, "kindOfGame", "s", '9'}, {::game::exe::fn::ship::handleMessage, "receiveAsUnit", "sp", 'q'},
    {::game::exe::fn::planes::unitOfMessage, "unitOfMessage", "s", 'u'}, {::game::exe::fn::message::sendRole, "giveRoleBack", "spp", '-'}, {::game::exe::fn::planes::rebuildSightings, "rebuildSightings", "s", '-'}, {::game::exe::fn::planes::startTask, "startTask", "s", '-'}, {::game::exe::fn::planes::endTasks, "endTasks", "s", '-'}, {::game::exe::fn::planes::targetOfUnit, "targetOfUnit", "pf", 'Q'},
    {::game::exe::fn::unit::orderGiven, "orderSquadron", "sptp", '-'}, {::game::exe::fn::planes::returnPlane, "returnPlane", "spp", '-'}, {::game::exe::fn::planes::leavesOnPurpose, "leavesOnPurpose", "sb", 'q'}, {::game::exe::fn::planes::tellLeaving, "tellLeaving", "spp", '-'}, {::game::exe::fn::planes::planeLeftMap, "planeLeftMap", "spp", '-'},
    {::game::exe::fn::border::isFarOutside, "isBeyondBorder", "svf", 'q'}, {::game::exe::fn::border::exitAt, "borderZone", "sv", 'x'}, {::game::exe::fn::events::reportBorder, "warnOfBorder", "spp", '-'}, {::game::exe::fn::planes::groundBetween, "groundBetween", "svv", 'q'}, {::game::exe::fn::effect::startAtPlace, "createEffect", "dpvpp", 'K'}, {::game::exe::fn::planes::releaseEffect, "releaseEffect", "", '-'},
    {::game::exe::fn::scriptArgs::thisTableOf, "luaTableOf", "so", '1'}, {::game::exe::fn::scriptArgs::setField, "setLuaNumber", "Np", '-'}, {::game::exe::fn::lua::end, "endLuaTable", "", '-'}, {::game::exe::fn::planes::attachMessage, "attachMessage", "", 'M'},
    {::game::exe::fn::entity::watch, "watch", "sd", '-'}, {::game::exe::fn::entity::watchEnds, "unwatch", "sd", '-'}, {::game::exe::fn::entity::remove, "kill", "sp", '-'}, {::game::exe::fn::entity::health, "health", "s", 'h'},
    {::game::exe::fn::ship::openRolesAndShow, "setRole", "spp", '-'}, {::game::exe::fn::planes::shareRoles, "shareRoles", "sppp", '-'}, {::game::exe::fn::unit::isLocalPlayersRole, "isLocalRole", "sp", 'q'}, {::game::exe::fn::entity::isComputerPlayer, "isComputer", "sp", 'q'}, {::game::exe::fn::planes::isOutsideMap, "isOutside", "v", 'q'},
    {::game::exe::fn::planes::restoreHealth, "restoreHealth", "s", '-'}, {::game::exe::fn::unitInstance::applyHitRecord, "applyHit", "sp", '-'}, {::game::exe::fn::ship::hitHull, "hitBy", "s", 'u'}, {::game::exe::fn::planes::unitLost, "unitLost", "s", '-'}, {::game::exe::fn::planes::setSkill, "setSkill", "sp", '-'},
    {::game::exe::fn::node::setVisibility, "showNode", "sfp", '-'}, {::game::exe::fn::planes::enableNode, "enable", "sp", '-'}, {::game::exe::fn::planes::disableNode, "disable", "sp", '-'}, {::game::exe::fn::planes::updateHud, "updateHud", "sf", '-'}, {::game::exe::fn::hitMarks::add, "hitDirection", "sv", '-'},
    {::game::exe::fn::planes::addDevices, "addDevices", "sppp", '-'}, {::game::exe::fn::rack::loadoutOf, "loadoutOf", "sp", '3'}, {::game::exe::fn::shot::endEffect, "pointEffect", "sDv", 'x'}, {::game::exe::fn::planes::attachCockpit, "attachCockpit", "sp", '-'}, {::game::exe::fn::sea::waveHeight, "waterHeight", "ff", 'f'},
    {::game::exe::fn::entity::groundHeight, "landHeight", "sff", 'f'}, {::game::exe::fn::entity::property, "unitProperty", "spp", '-'},
    {::game::exe::fn::message::sendToHost, "route", "smpp", '-'}, {::game::exe::fn::unit::sendToOthers, "broadcast", "smp", '-'}, {::game::exe::fn::planes::sendBySecondWay, "sendSecond", "sm", '-'},
    {::game::exe::fn::planes::roundControls, "roundControls", "sp", '-'}, {::game::exe::fn::planes::canDrop, "canDrop", "sp", 'q'}, {::game::exe::fn::planes::hitPilot, "hitPilot", "sp", '-'}, {::game::exe::fn::plane::setElevatorAttachment, "elevator", "sp", '-'}, {::game::exe::fn::planes::roundsIn, "roundsIn", "s", 'i'}, {::game::exe::fn::planes::bombLoad, "bombLoad", "s", 'h'},
    {::game::exe::fn::planes::stepEffects, "stepEffects", "sf", '-'}, {::game::exe::fn::planes::effectsOfState, "effectsOfState", "sb", '-'}, {::game::exe::fn::planes::achievement, "achievement", "pp", '-'}, {::game::exe::fn::settings::tuning, "!tuning", "", 'G'}, {::game::exe::fn::planes::coreLaw, "coreLaw", "sffbb", '-'},
    {::game::exe::fn::planes::isParkBomber, "!isParkBomber", "s", 'q'}, {::game::exe::fn::planes::addSampleToHistory, "addToHistory", "sffffffffff", '-'}, {::game::exe::fn::planes::placeInParent, "placeInParent", "sffffffffff", '-'}, {::game::exe::fn::planes::forgetTarget, "forgetTarget", "s", '-'},
    {::game::exe::fn::planes::numberPlanes, "numberPlanes", "s", '-'}, {::game::exe::fn::director::currentOrder, "!orderNow", "s", 'O'}, {::game::exe::fn::planes::orderedTarget, "orderedTarget", "s", 'T'}, {::game::exe::fn::crew::orderedTarget, "targetUnit", "s", 'u'}, {::game::exe::fn::planes::pathOfOrder, "pathOfOrder", "sp", 'x'},
    {::game::exe::fn::path::lastPoint, "pathEnd", "so", 'E'}, {::game::exe::fn::planes::ammunition, "ammunition", "s", 'x'}, {::game::exe::fn::planes::airBaseOf, "airOpsOf", "s", 'A'}, {::game::exe::fn::planes::readyPlane, "readyPlane", "sp", '-'}, {::game::exe::fn::planes::pushNumber, "pushNumber", "sp", '-'}, {::game::exe::fn::planes::pushYesNo, "pushYesNo", "sb", '-'},
    {::game::exe::fn::planes::mayFollow, "mayFollow", "snp", 'q'}, {::game::exe::fn::random::bits, "random", "ff", 'h'},
    {::game::exe::fn::list::append, "append", "sp", '-'}, {::game::exe::fn::list::erase, "erase", "sp", '-'}, {::game::exe::fn::entity::enterWorld, "enterWorld", "s", '-'}, {::game::exe::fn::entity::leaveWorld, "leaveWorld", "s", '-'}, {::game::exe::fn::planes::chooseAttack, "chooseAttack", "sppp", 'O'},
    {::game::exe::fn::planes::issueOrder, "issue", "spt", '-'}, {::game::exe::fn::planes::freeSlotOf, "freeSlotOf", "sp", '-'}, {::game::exe::fn::planes::returnSlots, "returnSlots", "sp", '-'}, {::game::exe::fn::planes::addStock, "addStock", "spp", '-'}, {::game::exe::fn::planes::pushReadyPlane, "pushReady", "sp", '-'},
    {::game::exe::fn::planes::pushReadyAlone, "pushReadyAlone", "sp", '-'}, {::game::exe::fn::entity::runsOut, "tellObservers", "sdp", '-'}, {::game::exe::fn::entity::areHostile, "!relation", "sd", 'i'}, {::game::exe::fn::planes::isSurfaceTarget, "onSurface", "s", 'q'}, {::game::exe::fn::planes::isFlyingTarget, "flies", "s", 'q'},
    {::game::exe::fn::planes::turnsWell, "turnsWell", "s", 'q'}, {::game::exe::fn::planes::airBaseFor, "airOpsFor", "s", 'q'}, {::game::exe::fn::planes::hasBombs, "hasBombs", "sp", 'q'}, {::game::exe::fn::planes::hasTorpedoes, "hasTorpedoes", "sp", 'q'},
    {::game::exe::fn::planes::stowPlane, "stowPlane", "s", '-'}, {::game::exe::fn::planes::fliesOrStands, "fliesOrStands", "s", 'q'}, {::game::exe::fn::planes::reEquip, "reEquip", "sp", '-'}, {::game::exe::fn::planes::setRoundsToDrop, "setRounds", "sp", '-'}, {::game::exe::fn::planes::droppableRounds, "droppable", "s", 'i'},
    {::game::exe::fn::planes::armedShare, "armedShare", "sp", '-'}, {::game::exe::fn::planes::askForLeader, "askForLeader", "sp", '-'}, {::game::exe::fn::planes::targetIsHome, "targetIsHome", "s", 'q'}, {::game::exe::fn::planes::stowAll, "stowAll", "s", '-'}, {::game::exe::fn::planes::sendNext, "sendNext", "s", 'q'},
    {::game::exe::fn::planes::setState, "setState", "sp", '-'}, {::game::exe::fn::planes::stateChanged, "stateChanged", "sb", '-'}, {::game::exe::fn::planes::syncElevator, "syncElevator", "s", '-'}, {::game::exe::fn::planes::setCommandTime, "setCommandTime", "spf", '-'}, {::game::exe::fn::planes::hideModel, "hideModel", "s", '-'},
    {::game::exe::fn::planes::addShare, "addShare", "sppf", '-'}, {::game::exe::fn::planes::tearDown, "tearDown", "sb", '-'}, {::game::exe::fn::planes::toWorldVelocity, "toWorldVelocity", "s", '-'}, {::game::exe::fn::planes::forwardSpeed, "forwardSpeed", "s", 'f'},
    {::game::exe::fn::planes::authority, "authority", "s", 'h'}, {::game::exe::fn::planes::updateForward, "updateForward", "sf", '-'}, {::game::exe::fn::planes::refreshLocal, "refreshLocal", "s", '-'}, {::game::exe::fn::planes::pushAt, "pushAt", "svvfff", '-'}, {::game::exe::fn::planes::freeFlight, "freeFlight", "sf", '-'},
    {::game::exe::fn::planes::holdDirection, "holdDirection", "svf", '-'}, {::game::exe::fn::planes::stopEngine, "stopEngine", "sp", '-'}, {::game::exe::fn::planes::resetEngines, "resetEngines", "s", '-'}, {::game::exe::fn::planes::stopLoops, "stopLoops", "s", '-'}, {::game::exe::fn::planes::levelSpeed, "levelSpeed", "s", 'f'},
    {::game::exe::fn::planes::refreshNode, "refreshNode", "s", '-'}, {::game::exe::fn::planes::isViewed, "isViewed", "s", 'q'}, {::game::exe::fn::planes::bodyOf, "bodyOf", "s", 'B'},
    {::game::exe::fn::planes::slotMessage, "slotMessage", "pp", 'M'}, {::game::exe::fn::planes::stockMessage, "stockMessage", "pp", 'M'}, {::game::exe::fn::planes::warnOfStock, "warnOfStock", "sppp", '-'}, {::game::exe::fn::planes::stockOfKind, "stockOfKind", "sp", 'i'}, {::game::exe::fn::planes::removeStock, "removeStock", "spp", '-'},
    {::game::exe::fn::planes::slotCommand, "slotCommand", "sppppp", '-'}, {::game::exe::fn::plane::classOf, "classOfNumber", "s", 'C'}, {::game::exe::fn::planes::planesUnderWay, "planesUnderWay", "s", 'i'}, {::game::exe::fn::planes::stockOf, "stockOf", "sop", 'S'}, {::game::exe::fn::planes::publishSlot, "publishSlot", "sp", '-'},
    {::game::exe::fn::planes::consumeStock, "consumeStock", "spp", '-'}, {::game::exe::fn::planes::assignToSlot, "assignToSlot", "sp", '-'}, {::game::exe::fn::planes::stepSlot, "stepSlot", "sf", 'q'}, {::game::exe::fn::planes::committed, "committed", "s", 'i'}, {::game::exe::fn::planes::tellQueued, "tellQueued", "sp", '-'}, {::game::exe::fn::planes::queueSlot, "queueSlot", "sp", '-'},
    {::game::exe::fn::planes::dropWatched, "dropWatched", "s", '-'}, {::game::exe::fn::planes::allFlyOrStand, "allFlyOrStand", "s", 'q'}, {::game::exe::fn::planes::forgetLanding, "leaveQueue", "sp", '-'}, {::game::exe::fn::planes::eraseLandings, "eraseLandings", "sp", '-'}, {::game::exe::fn::planes::retire, "retire", "sp", '-'}, {::game::exe::fn::planes::fillSlot, "fillSlot", "sppp", '-'},
    {::game::exe::fn::planes::freeSlot, "freeSlot", "s", 'i'}, {::game::exe::fn::planes::startSlot, "startSlot", "spp", '-'}, {::game::exe::fn::planes::joinLanding, "joinLanding", "sp", '-'}, {::game::exe::fn::planes::findLanding, "findLanding", "spo", 'F'}, {::game::exe::fn::planes::circleRadius, "circleRadius", "sp", 'W'}, {::game::exe::fn::planes::planeCircle, "planeCircle", "s", 'f'},
    {::game::exe::fn::planes::circlePoint, "circlePoint", "sopb", 'V'}, {::game::exe::fn::planes::overRunway, "overRunway", "sp", 'q'}, {::game::exe::fn::planes::isOnCircle, "onCircle", "sp", 'q'}, {::game::exe::fn::planes::nearApproach, "nearApproach", "sp", 'q'}, {::game::exe::fn::planes::placeInQueue, "placeInQueue", "sp", 'i'}, {::game::exe::fn::planes::isQueued, "isQueued", "sp", 'q'},
    {::game::exe::fn::planes::fromTouchdown, "!fromTouchdown", "sov", 'V'}, {::game::exe::fn::planes::isFar, "isFar", "sp", 'q'}, {::game::exe::fn::planes::isReady, "isReady", "s", 'q'}, {::game::exe::fn::planes::recordState, "recordState", "sp", '-'}, {::game::exe::fn::planes::landingStep, "landingStep", "spf", 'h'}, {::game::exe::fn::planes::touchdown, "placeTouchdown", "s", '-'},
    {::game::exe::fn::runway::followOwner, "followOwner", "so", '-'}, {::game::exe::fn::planes::makeHolder, "makeHolder", "spvff", 'x'}, {::game::exe::fn::planes::unlinkHolder, "unlinkHolder", "sp", '-'}, {::game::exe::fn::planes::accepts, "accepts", "sp", 'q'}, {::game::exe::fn::planes::notRefused, "notRefused", "sp", 'q'}, {::game::exe::fn::orderTarget::position, "targetPlace", "so", 'V'},
    {::game::exe::fn::planes::requestState, "requestState", "spb", '-'}, {::game::exe::fn::scenePropertyBag::find, "findProperty", "sn", 'P'}, {::game::exe::fn::mission::needUnitClass, "needClass", "sd", '-'}, {::game::exe::fn::mission::addToStock, "addHiddenStock", "sp", '-'}};
void noteFactors(Cpu& c) {                                                   // three results through pointers
    const u32 hash = answer(say("factors %s", nameOf(c.ecx).c_str()));
    *x32::gp<float>(argument(c, 1)) = static_cast<float>(hash & 0xFF) / 255.0f;
    *x32::gp<float>(argument(c, 2)) = static_cast<float>(hash >> 8 & 0xFF) / 255.0f;
    x32::m8(argument(c, 3)) = hash >> 16 & 1;
    leaveStub(c, 3, 0);
}
void forgetPoses(Cpu& c) {                                                  // some copies of this function stand inside their callers: what it leaves is compared, not the call
    const auto forget = [](auto self, Unit* u) -> void {
        at<u8>(u, 0xC8) = at<u8>(u, 0x10C) = 0;
        for (Unit* child = at<Ref<Unit>>(u, 0x48).get(); child; child = at<Ref<Unit>>(child, 0x44).get()) self(self, child);
    };
    forget(forget, x32::gp<Unit>(c.ecx));
    leaveStub(c, 0, 0);
}
void removeFromSquadron(Cpu& c) { static constexpr Callee self{::game::exe::fn::planes::removePlane, "removePlane", "spp", '-'}; x32::gp<Plane>(argument(c, 1))->state = kShown; noteCallee(c, self); }          // else the caller would ask for ever
void refreshWorld(Cpu& c) {                                                  // not noted: who asks for a pose, and how often, does not matter
    auto* u = x32::gp<Unit>(c.ecx);
    u->poseIsFresh = 1;
    at<u8>(u, 0x10C) = 0;
    leaveStub(c, 0, 0);
}
constexpr Callee kStepCallees[] = {                                          // only while the whole step is tested: the others call the real ones
    {::game::exe::fn::planes::stepWanderer, "stepWanderer", "sf", '-'}, {::game::exe::fn::base::dockAround, "zoneAt", "sdv", 'y'}, {::game::exe::fn::planes::reloadRacks, "reloadRacks", "s", '-'}, {::game::exe::fn::planes::heightOfLand, "heightOfLand", "so", 'f'}, {::game::exe::fn::planes::groundForPilots, "groundForPilots", "sff", 'f'}, {::game::exe::fn::planes::endLandingMode, "endLandingMode", "s", '-'},
    {::game::exe::fn::planes::useCommand, "useCommand", "s", '-'}, {::game::exe::fn::planes::keepInput, "keepInput", "s", '-'}, {::game::exe::fn::planes::releaseNext, "releaseNext", "s", '-'}, {::game::exe::fn::sea::modifierProduct, "modifierFor", "spp", 'h'}, {::game::exe::fn::planes::flyStep, "flyStep", "sf", '-'}, {::game::exe::fn::planes::rollStep, "rollStep", "sf", '-'}, {::game::exe::fn::planes::swimStep, "swimStep", "sf", '-'},
    {::game::exe::fn::math::makeSquare, "square", "s", '-'}, {::game::exe::fn::planes::isDown, "isDown", "s", 'q'}, {::game::exe::fn::planes::sweep, "sweep", "sppvf", '5'}, {::game::exe::fn::entity::isAliveAndVisible, "isAlive", "s", 'q'}, {::game::exe::fn::lua::setBool, "setLuaTruth", "Np", '-'}, {::game::exe::fn::planes::hitMessage, "hitMessage", "pfffv", 'M'}, {::game::exe::fn::planes::scoreHit, "scoreHit", "spp", '-'},
    {::game::exe::fn::planes::publishStep, "publishStep", "s", '-'}};
void replaceCallees() {
    x32::set_fn(::game::exe::fn::entity::refreshWorld, refreshWorld, "note");
    x32::set_fn(::game::exe::fn::planes::removePlane, removeFromSquadron, "note");
    x32::set_fn(::game::exe::fn::entity::forgetWorld, forgetPoses, "note");
    eachEntry<kCallees>([](const Callee& f, x32::Fn body) { x32::set_fn(f.address, body, "note"); });
    x32::set_fn(::game::exe::fn::planes::modeFactors, noteFactors, "note");
}
namespace {
// ---- every function with its arguments
//   self: p plane, s squadron, f flight controller, d dynamics, c class, h history, o follower, a shares, m second base of a plane, t launch task, n node, e sent state, - nothing
//   arguments: p plane or none, P plane, u unit or none, U unit, w any word, i small number, q yes or no, x float, s seconds, v Vec3*, V place for one, R record, M matrix, I its inverse, n name, N name of an order, y zone,
//              H hit, g message of a hit, b two bodies, e peer, r room for a target, k state, c class in edx (first), Q yes or no in edx, l pitch
//   result: b byte, x word, f number, - none
struct Function { const char* name; u32 address; char self; const char* arguments; char result; };
const Function functions[] = {
    {"findWayHome", 0x7F16D0, 's', "r", 'x'}, {"obey", 0x7F1940, 's', "!", '-'}, {"setInvincible", 0x7F2290, 's', "x", '-'}, {"placePlanes", 0x7F2920, 's', "", '-'}, {"moveTo", 0x7F2E20, 's', "v", '-'}, {"turnTo", 0x7F2EB0, 's', "x", '-'},
    {"setPose", 0x7F2F90, 's', "M", '-'}, {"countLoss", 0x7F2FD0, 's', "Wi", '-'}, {"onPlaneLeftMap", 0x7F31A0, 's', "Pw", '-'}, {"makeOneLike", 0x7F3500, '@', "", 'n'}, {"setName", 0x7F3820, 's', "nq", '-'}, {"removePlane", 0x7F3970, 's', "Pq", '-'},
    {"endControl", 0x7F3A60, 's', "", '-'}, {"onKilled", 0x7F3B10, 's', "", '-'}, {"stepSquadron", 0x7F3BA0, '#', "S", '-'}, {"appendPlanes", 0x7F44E0, 's', "%", 'l'},
    {"friendInLineOfFire", 0x7DEDB0, '$', "", 'b'}, {"score", 0x7DEEC0, '$', "p", 'f'}, {"isWayBlocked", 0x7DF360, '$', "pv", 'b'}, {"refreshNeighbours", 0x7E11D0, '$', "", '-'}, {"stepNeighbours", 0x7E2010, '$', "S", '-'}, {"forgetNeighbourTarget", 0x7E2070, '$', "", '-'},
    {"findTarget", 0x7E2090, '$', "^^&&xGx", 'x'},
    {"sweep", 0x7C0910, 'p', "WWws", 'x'}, {"makeWanderer", 0x7C4560, '8', "P", '-'}, {"deriveNumbers", 0x7C4850, 'c', "", 'b'}, {"stepPicture", 0x7C6820, 'p', "S", '-'}, {"enterGame", 0x7C9770, 'p', "", '-'}, {"endEffects", 0x7CC580, 'p', "", '-'},
    {"seekCommitted", 0x7CD930, 'p', "", '-'}, {"enterLists", 0x7DDB70, '9', "", '-'}, {"leaveLists", 0x7DDBC0, '9', "", '-'}, {"makeSurface", 0x7DDD60, '6', "W7x", 'x'}, {"restartEngine", 0x7DDEB0, '5', "q", '-'}, {"restartPropeller", 0x7DDEC0, '5', "q", '-'},
    {"markStopped", 0x7DDF00, '5', "", '-'}, {"stopPropeller", 0x7DDF10, '5', "", '-'}, {"stepSurface", 0x7DE2E0, '6', "1", '-'}, {"stepActuators", 0x7DE3A0, '7', "S", '-'}, {"turnAll", 0x7DE540, '4', "x", '-'}, {"blendAll", 0x7DE580, '4', "", '-'},
    {"anyBurns", 0x7DE5B0, '4', "", 'b'}, {"stopOneEngine", 0x7DE5E0, '4', "W", '-'}, {"stopAllEngines", 0x7DE600, '4', "", '-'}, {"resetAllEngines", 0x7DE630, '4', "", '-'}, {"resetEngine", 0x7E1C00, '5', "", '-'}, {"resetPropeller", 0x7E1C60, '5', "", '-'},
    {"surfaceOfName", 0x7E1D80, 'Z', "", 'x'}, {"setOnFire", 0x7E23E0, '5', "pW", '-'}, {"destroyOne", 0x7EB0B0, '4', "i", '-'}, {"startLoops", 0x7EB160, '4', "", '-'}, {"onFlightState", 0x7EB270, '4', "q", '-'}, {"bindPropeller", 0x7EBF10, '5', "86ix", '-'},
    {"stepPropeller", 0x7EC180, '5', "xS", '-'}, {"turnPropeller", 0x7EC1F0, '5', "S", '-'}, {"blendPropeller", 0x7EC3B0, '5', "", '-'},
    {"stepFlash", 0x7C3CB0, 'p', "T", '-'}, {"orderLanding", 0x7C3EA0, 'b', "", '-'}, {"findSite", 0x7C5AC0, 'p', "x", '-'}, {"placeOnDeck", 0x7C5F60, 'p', "o", '-'}, {"chooseFirstState", 0x7C6340, 'p', "", '-'}, {"watchBorder", 0x7C6C30, 'p', "T", '-'},
    {"onWatched", 0x7C6E90, '1', "2", '-'}, {"leaveParent", 0x7C6F50, 'p', "q", '-'}, {"beginFlying", 0x7C7110, 'p', "", '-'}, {"attachToSite", 0x7C71E0, 'p', "", '-'}, {"followToGround", 0x7C7430, 'p', "", '-'}, {"mayDive", 0x7C7600, 'p', "q", 'b'},
    {"setStateFreely", 0x7C78A0, 'p', "kq", '-'}, {"placeInWorld", 0x7C9540, 'p', "M", '-'}, {"startOnGround", 0x7CA3F0, '3', "q", '-'}, {"leftMap", 0x7CA790, 'p', "w", '-'}, {"chooseDeath", 0x7CA8A0, 'p', "", '-'}, {"touchDown", 0x7CB5F0, 'b', "", '-'},
    {"enterUnderPlayer", 0x7CB9E0, 'p', "", '-'}, {"flyStep", 0x7CC2F0, 'p', "S", '-'}, {"enterShown", 0x7CC7A0, 'p', "", '-'}, {"enterStowed", 0x7CC820, 'b', "", '-'}, {"returnToStock", 0x7CC8B0, 'p', "u", '-'}, {"mayDrop", 0x7CC8E0, 'p', "q", 'b'},
    {"receive", 0x7CCFA0, 'p', "3", 'b'}, {"publishStep", 0x7CDC70, 'p', "", '-'},
    {"botOfLeader", 0x7ECF70, 's', "", 'x'}, {"setSkillOfAll", 0x7ECF80, 's', "w", '-'}, {"leaderOf", 0x7ED010, 's', "", 'x'}, {"setRole", 0x7ED020, 's', "iw", '-'}, {"shareRoles", 0x7ED070, 's', "iiw", '-'},
    {"addPlane", 0x7ED0D0, 's', "pi", '-'}, {"indexOf", 0x7ED160, 's', "p", 'x'}, {"setShown", 0x7ED1D0, 's', "w", '-'}, {"clearRelease", 0x7ED3C0, 's', "", '-'}, {"startLeaving", 0x7ED3E0, 's', "w", '-'},
    {"setReleaseMode", 0x7ED3F0, 's', "i", '-'}, {"raiseReleaseMode", 0x7ED430, 's', "i", '-'}, {"speedOfLeader", 0x7ED470, 'S', "", 'f'}, {"descriptionOf", 0x7ED480, 's', "", 'x'}, {"classOfLeader", 0x7ED4A0, 'S', "", 'x'},
    {"headingWord", 0x7ED4D0, 's', "", 'f'}, {"orderNow", 0x7ED580, 's', "", 'x'}, {"resetTravelSpeed", 0x7ED590, 's', "", '-'}, {"renewTravelSpeed", 0x7ED5D0, 's', "", '-'}, {"makeLeader", 0x7ED610, 's', "i", '-'},
    {"reEquipAll", 0x7ED690, 's', "w", '-'}, {"stow", 0x7ED6E0, 's', "", '-'}, {"allFlyOrStand", 0x7ED740, 's', "", 'b'}, {"anyCanDrop", 0x7ED790, 's', "i", 'b'}, {"leaderIsCommitted", 0x7EDAC0, 'S', "", 'b'},
    {"meanHealth", 0x7EDC30, 's', "", 'f'}, {"headingOf", 0x7EE290, 's', "", 'f'}, {"planesUnderWay", 0x7EE5C0, 's', "", 'x'}, {"removeStowed", 0x7EE620, 's', "", '-'}, {"leaderIsThere", 0x7EE670, 's', "", 'b'},
    {"allPilotsMayStop", 0x7EE6B0, 's', "", 'b'}, {"allPilotsAreDone", 0x7EE720, 's', "", 'b'}, {"countReadyWingmen", 0x7EE790, 's', "", '-'}, {"updateArmedShare", 0x7EE7F0, 's', "p", '-'},
    {"hasLeftTheMap", 0x7EE8B0, 's', "", 'b'}, {"orderedTarget", 0x7EEDC0, 's', "r", 'x'}, {"release", 0x7EEF30, 's', "p", '-'}, {"letLeaderDropToo", 0x7EFB30, 's', "", '-'},
    {"leavesOnPurpose", 0x7EE2E0, 'S', "q", 'b'}, {"tellLeaving", 0x7EE410, 's', "Py", '-'}, {"leaveMap", 0x7EE4E0, 's', "", '-'}, {"targetIsHome", 0x7EEE20, 's', "", 'b'}, {"askForLeader", 0x7EEE50, 's', "p", '-'},
    {"sendNextFromHangar", 0x7EF010, 'S', "", 'b'}, {"pushProperty", 0x7EF1C0, 's', "Un", '-'}, {"endLanding", 0x7EFB60, 's', "", '-'}, {"acceptsOrder", 0x7EFBA0, 's', "Nu", 'b'}, {"knowsOrder", 0x7EFEB0, 's', "N", 'b'},
    {"enterWorld", 0x7F10B0, 's', "", '-'}, {"leaveWorld", 0x7F10E0, 's', "", '-'}, {"attackAtOnce", 0x7F15F0, 's', "u", '-'}, {"freeSlots", 0x7F1B70, 's', "", '-'}, {"setHome", 0x7F1C00, 's', "uq", '-'},
    {"returnPlane", 0x7F1CA0, 's', "UP", '-'}, {"stepLaunch", 0x7F1F00, 't', "s", '-'},

    {"setLaunchDelay", 0x7B83F0, 'p', "q", '-'}, {"endLandingMode", 0x7B8450, 'p', "", '-'}, {"leadsFlight", 0x7B8AD0, 'p', "", 'b'}, {"fliesOrStands", 0x7B8BD0, 'p', "", 'b'}, {"isCockpitShown", 0x7B8C20, 'p', "", 'b'},
    {"setGearMode", 0x7B8CE0, 'p', "iq", '-'}, {"wingsAreOut", 0x7B8D10, 'p', "", 'b'}, {"wingsAreIn", 0x7B8D40, 'p', "", 'b'}, {"gearIsDown", 0x7B8D70, 'p', "", 'b'}, {"foldWings", 0x7B8DA0, 'p', "", '-'},
    {"spreadWings", 0x7B8DC0, 'p', "", '-'}, {"foldWingsAtOnce", 0x7B8DE0, 'p', "", '-'}, {"setSite", 0x7B8E80, 'p', "A", '-'}, {"leadsWingmen", 0x7B95E0, 'p', "", 'b'}, {"enterHangar", 0x7B96C0, 'p', "", '-'},
    {"squadronOf", 0x7B97E0, 'p', "", 'x'}, {"restoreHealth", 0x7B97F0, 'p', "", '-'}, {"hideNode", 0x7BAC80, 'n', "", '-'}, {"ram", 0x7BAD00, '-', "b", '-'}, {"select", 0x7BB150, 'p', "q", '-'},
    {"turnCockpit", 0x7BB310, 'p', "", '-'}, {"impact", 0x7BBA10, 'p', "g", '-'}, {"standsAheadOnDeck", 0x7BBC50, 'p', "", 'b'}, {"applyHit", 0x7BBCF0, 'p', "H", 'b'}, {"showOnDeck", 0x7BC550, 'p', "", '-'},
    {"isDown", 0x7BC5B0, 'p', "", 'b'}, {"enterCockpit", 0x7BC610, 'p', "", '-'}, {"leaveCockpit", 0x7BC690, 'p', "", '-'}, {"lost", 0x7BCAA0, 'p', "", '-'}, {"reEquip", 0x7BCB30, 'p', "w", '-'},
    {"setRoundsToDrop", 0x7BCBE0, 'p', "i", '-'}, {"stateChanged", 0x7C11E0, 'p', "q", '-'}, {"setState", 0x7C1430, 'p', "k", 'b'}, {"requestState", 0x7C1570, 'p', "kq", '-'}, {"stopBraking", 0x7C1680, 'p', "", '-'},
    {"startBraking", 0x7C16F0, 'b', "", '-'}, {"goOnLanding", 0x7C17D0, 'p', "", '-'}, {"droppableRounds", 0x7C1F60, 'p', "", 'x'}, {"requestShown", 0x7C2090, 'p', "", '-'}, {"requestStowed", 0x7C2130, 'p', "", '-'},

    {"setEngineShare", 0x7B8140, 'a', "jjx", '-'}, {"endTurbo", 0x7B8A90, 'p', "", '-'}, {"setSkill", 0x7B8AE0, 'p', "w", '-'}, {"setEngine", 0x7B8C30, 'p', "q", '-'}, {"setCommand", 0x7B8C90, 'p', "R", '-'},
    {"speedOf", 0x7B8E60, 'p', "", 'f'}, {"forwardSpeedOf", 0x7B8E70, 'p', "", 'f'}, {"isFasterThanLevel", 0x7B9080, 'm', "", 'b'}, {"forgetTarget", 0x7B9740, 'p', "", '-'}, {"keepInput", 0x7B9770, 'p', "", '-'},
    {"landHeightAt", 0x7BA340, 'g', "xx", 'f'}, {"keepPlace", 0x7BA600, 'p', "v", '-'}, {"resetSent", 0x7BA7B0, 'e', "", '-'}, {"stepFollower", 0x7BAE90, 'o', "xs", '-'}, {"setCommandTime", 0x7BB170, 'p', "iT", '-'},
    {"useCommand", 0x7BB920, 'p', "", '-'}, {"pilotAimsAt", 0x7BBC10, 'p', "u", 'b'}, {"setShare", 0x7BBDC0, 'p', "njx", 'b'}, {"getShare", 0x7BBF10, 'p', "njV", 'b'}, {"releasePoint", 0x7BCCF0, 'p', "V", 'x'},
    {"reserveRecords", 0x7BD600, 'A', "L", 'A'}, {"addSample", 0x7BE9B0, 'h', "xxxxxxxxxT", '-'}, {"holdDirection", 0x7C07A0, 'p', "vx", '-'}, {"placeFromElsewhere", 0x7C0C60, 'p', "xxxxxxxxxT", '-'},
    {"updateAngles", 0x7C18B0, 'p', "s", '-'}, {"taskTarget", 0x7C2050, 'p', "r", 'x'}, {"sentTo", 0x7C2810, '-', "e", 'E'}, {"headingRaw", 0x7C2AA0, 'p', "", 'f'},

    {"levelFlightSpeed", 0x7C47F0, 'c', "", 'f'}, {"leastControlSpeed", 0x7C4810, 'c', "", 'f'}, {"stallRangeSpeed", 0x7C4830, 'c', "", 'f'}, {"startStep", 0x7D7C00, 'd', "vv", '-'}, {"touchGround", 0x7D7D70, 'd', "", '-'},
    {"holdDirectionF", 0x7D83D0, 'f', "vx", '-'}, {"moveStep", 0x7D8470, 'd', "SMI", '-'}, {"thrust", 0x7D9050, 'c', "Qxxq", 'f'}, {"drag", 0x7D9140, 'c', "zxxxx", 'f'}, {"response", 0x7D92B0, '-', "x", 'f'},
    {"trialFlight", 0x7D9360, 'V', "clB5j", '-'}, {"steepestClimb", 0x7D98F0, 'c', "B", 'f'}, {"leaderTurnRadius", 0x7DB4D0, 'c', "", 'f'},
    {"turnRateOfLeader", 0x7D7DA0, 'f', "", 'f'}, {"updateSpeed", 0x7D8020, 'f', "", '-'}, {"updateForward", 0x7D80C0, 'f', "s", '-'}, {"tearDown", 0x7D8180, 'f', "q", '-'}, {"stepTimers", 0x7D81B0, 'f', "s", '-'},
    {"showAhead", 0x7D8230, 'f', "s", '-'}, {"writeRecord", 0x7D8330, 'f', "R", 'x'}, {"forwardSpeed", 0x7D99C0, 'f', "", 'f'}, {"authority", 0x7D9A70, 'f', "", 'f'}, {"refreshLocal", 0x7D9C10, 'f', "", '-'},
    {"toWorldVelocity", 0x7D9C80, 'f', "", '-'}, {"changeParent", 0x7D9CE0, 'f', "u", '-'}, {"setForwardSpeed", 0x7D9E80, 'f', "B", '-'}, {"setWorldVelocity", 0x7D9EE0, 'f', "v", '-'}, {"factors", 0x7DA380, 'f', "VV4", '-'},
    {"steer", 0x7DA710, 'f', "s", '-'}, {"pushAt", 0x7DAFD0, 'f', "vvxsx", '-'}, {"applyRecord", 0x7DB1F0, 'f', "R", '-'}, {"reset", 0x7DB2C0, 'f', "", '-'}, {"setWire", 0x7DB630, 'f', "x", '-'},
    {"freeFlight", 0x7DC830, 'f', "s", '-'}, {"rollOnGround", 0x7DCCF0, 'f', "sq", 'b'},

    {"setClassOfSlot", 0x6BC6F0, 'l', "Cj", '-'}, {"countPlanes", 0x6BC730, 'l', "", '-'}, {"setDeck", 0x6BA690, 'B', "u", '-'}, {"endOfDeck", 0x6BC890, 'B', "V", '-'}, {"tellQueued", 0x6BC8E0, 'B', "W", '-'},
    {"baseOf", 0x6BCD20, 'u', "Q", 'x'}, {"registerPartyStock", 0x6BCF40, 'y', "", '-'}, {"orderForSquadron", 0x6BD230, 'O', "Wj", '-'}, {"emptySlots", 0x6BD360, 'B', "", '-'}, {"committedPlanes", 0x6BD3F0, 'B', "", 'x'},
    {"roomInSlot", 0x6BD460, 'B', "W", 'x'}, {"freeSlots", 0x6BDC30, 'B', "", 'x'}, {"isClosed", 0x6BED30, 'B', "", 'b'}, {"isOpen", 0x6BED60, 'B', "", 'b'}, {"readTraffic", 0x6BEF30, 'B', "X", '-'},
    {"stockOfKind", 0x6BF100, 'B', "m", 'x'}, {"publishSlot", 0x6BF150, 'B', "W", '-'}, {"classOfStock", 0x6BF1B0, 'B', "W", 'x'}, {"stockOf", 0x6BF230, 'B', "VC", 'x'}, {"allOf", 0x6BF310, 'B', "C", 'x'},
    {"leftOf", 0x6BF330, 'B', "C", 'x'}, {"ordnanceOfStock", 0x6BF3E0, 'B', "C", 'x'}, {"setOrdnanceOfStock", 0x6BF430, 'B', "Cj", '-'}, {"statusOf", 0x6BF5C0, 'B', "", 'x'}, {"canStartNow", 0x6BF620, 'B', "", 'b'},
    {"setOrders", 0x6BF650, 'B', "qqj", '-'}, {"stepSlot", 0x6C0510, 'l', "s", 'b'}, {"stepSlots", 0x6C0DA0, 'B', "s", '-'}, {"dropFirst", 0x6C4A70, 'w', "", '-'}, {"setTarget", 0x6C4F70, 'l', "u", '-'},
    {"assignToSlot", 0x6C56D0, 'J', "G", '-'}, {"assignReturned", 0x6C58A0, 'B', "", '-'}, {"endStart", 0x6C5B70, 'B', "s", '-'}, {"stepQueue", 0x6C64B0, 'B', "s", '-'}, {"pullReady", 0x6C6540, 'B', "s", '-'},
    {"releaseSlotOf", 0x6C65B0, 'B', "G", '-'}, {"consumeStock", 0x6C7D10, 'B', "Cj", '-'}, {"removeAllStock", 0x6C8840, 'B', "", '-'}, {"stockKinds", 0x6CA5C0, 'B', "", 'x'}, {"planesOfStock", 0x6CA5D0, 'B', "W", 'x'},
    {"queueSlot", 0x6CA640, 'B', "W", '-'}, {"refuse", 0x6CA730, 'B', "G", '-'}, {"addStock", 0x6CA770, 'B', "Cj", '-'}, {"startOrQueue", 0x6CA8E0, 'B', "Wq", '-'}, {"cancelQueued", 0x6CC5C0, 'B', "W", '-'},
    {"launch", 0x6CC690, 'B', "wjj", 'x'}, {"pushReady", 0x6CC760, 'B', "G", '-'}, {"pushReturned", 0x6CC7B0, 'B', "G", '-'}, {"receiveSlotOrder", 0x6CD160, 'B', "K", '-'},

    {"setback", 0x6BA620, 'r', "", 'f'}, {"isOverRunway", 0x6BC530, 'r', "vV", 'b'}, {"isNearTarget", 0x6BC5E0, 's', "", 'b'}, {"placeTouchdown", 0x6BC960, 'r', "", '-'}, {"touchdown", 0x6BCA40, 'r', "V", 'x'},
    {"foresee", 0x6BCA80, 'r', "Vx", '-'}, {"fromTouchdown", 0x6BCC90, 'r', "Vv", 'x'}, {"hold", 0x6BCD80, 'B', "P", '-'}, {"letGo", 0x6BCE60, 'B', "P", '-'}, {"findLanding", 0x6BD080, 'B', "PD", 'b'},
    {"followOwner", 0x6BEE40, 'r', "s", '-'}, {"placeInQueue", 0x6BEF70, 'B', "P", 'x'}, {"isQueued", 0x6BF060, 'B', "G", 'b'}, {"setRunway", 0x6BF0D0, 'B', "zz", '-'}, {"joinQueue", 0x6BF720, 'q', "Y", '-'},
    {"leaveQueue", 0x6BF7F0, 'J', "Y", 'x'}, {"unlinkHolder", 0x6BF880, 'x', "h", '-'}, {"makeHolder", 0x6C0750, 'H', "ovzz", 'x'}, {"addHolder", 0x6C0D20, 'B', "vzz", '-'}, {"endHolder", 0x6C23D0, 'r', "0", 'x'},
    {"circleRadius", 0x6C3E50, 'B', "p", 'f'}, {"fliesFarAway", 0x6C45C0, 'B', "P", 'b'}, {"isFar", 0x6C46B0, 'B', "P", 'b'}, {"isNotRefused", 0x6C4790, 'B', "u", 'b'}, {"circlePoint", 0x6C5380, 'r', "VPq", '-'},
    {"planLanding", 0x6C54C0, 'r', "PD", '-'}, {"accepts", 0x6C5640, 'J', "G", 'b'}, {"acceptsPlane", 0x6C56B0, 'B', "p", 'b'}, {"isOnCircle", 0x6C5C40, 'B', "p", 'b'}, {"isNearApproach", 0x6C5E20, 'B', "p", 'b'},
    {"forgetLandingsOf", 0x6C7540, 'B', "G", '-'}, {"retire", 0x6C7680, 'B', "G", '-'}, {"forgetLostPlanes", 0x6C77E0, 'B', "", '-'}, {"chooseMode", 0x6C7960, 'J', "aqkx", '-'}, {"retireEverywhere", 0x6C8800, 'G', "", '-'},
    {"inset", 0x6CA5A0, 'B', "", 'f'}, {"stepLandingQueue", 0x6CD240, 'B', "s", '-'},
        {"nearestSite", 0x6C0840, 'i', "pVqq", 'x'},
    {"isOnFinalWay", 0x6C3B10, 'J', "p", 'b'}, {"onSquadronEnded", 0x6C4B30, 'q', "2", '-'}, {"buildSquadron", 0x6C5050, 'O', "qwiiiui", 'x'}, {"returnSlots", 0x6C5950, 'O', "G", '-'}, {"updateWay", 0x6C6020, 'J', "a", '-'},
    {"freeSlot", 0x6C7210, 'O', "", 'x'}, {"removeStock", 0x6C7B10, 'O', "Cj", '-'}, {"landingStep", 0x6CC9F0, 'J', "Gx", 'f'}, {"setSlot", 0x6CD350, 'O', "WCji", '-'},
    {"isFree", 0x6CDF60, '(', "", 'b'}, {"isInTheWay", 0x6CDF70, '(', "pp", 'b'}, {"noteLanding", 0x6CE230, '(', "", '-'}, {"hasLanded", 0x6CE4A0, '(', "", 'b'}, {"isClear", 0x6CE610, '(', "p000", 'b'}, {"appendUser", 0x6CE910, '{', "P", '-'}, {"addUser", 0x6CED90, '(', "P", '-'},
    {"dropStrangers", 0x6CEDD0, '(', "", '-'}, {"removeUserOfList", 0x6CEF80, '{', "P", '-'}, {"removeUser", 0x6CF180, '(', "P", '-'}, {"setReady", 0x6CF190, '(', "p", '-'}, {"baseOfField", 0x6CF3E0, '(', "", 'x'}, {"taxiTarget", 0x6CF420, '(', "VP", 'x'}, {"mayTaxi", 0x6CF5B0, '(', "pqxx", 'b'},
    {"poseInHangar", 0x6CF730, '(', ")P", '-'}, {"stepField", 0x6CF980, '(', "s", '-'}, {"putReady", 0x6CF9F0, '(', "P", '-'},
    {"stepElevator", 0x6CFE40, ')', "s", '-'}, {"noseToLift", 0x6CFE90, ')', "P", 'f'}, {"mayBringUp", 0x6CFF40, ')', "", 'b'}, {"standsOnLift", 0x6CFF70, ')', "p", 'b'}, {"liftTarget", 0x6D00E0, '}', "VP", 'x'}, {"liftPlaceOf", 0x6D0120, '}', "V", 'x'}, {"liftIsFreeFor", 0x6D0150, ')', "P", 'b'},
    {"mayRollToLift", 0x6D0390, '}', "P000", 'b'}, {"runwayIsFree", 0x6D0530, '}', "", 'b'}, {"stepCarrier", 0x6D0600, ')', "s", '-'}, {"poseInLift", 0x6D0930, '}', ")P", '-'}, {"carry", 0x6FC0D0, '[', "", '-'}, {"letGo", 0x6FC250, '[', "", 'x'}, {"bringDown", 0x6FC720, '[', "P", '-'}, {"bringUp", 0x6FC810, '[', "P", '-'},
    {"tableOfSite", 0x6D0D20, 'B', "", 'x'}, {"onOpened", 0x6D0D50, '9', "2", '-'}, {"onClosed", 0x6D0D90, '9', "2", '-'}, {"airfieldAccepts", 0x6D0DF0, '9', "Nu", 'b'}, {"airfieldProperty", 0x6D0E60, '9', "Un", '-'}, {"isAirfieldPart", 0x6D1530, '-', "[", 'b'}, {"makeRunway", 0x6D1990, ']', "Uzzw", 'x'},
    {"kindOfSite", 0x6D1D70, 'B', "", 'x'}, {"setPartyOfField", 0x6D2070, '9', "ii4", '-'}, {"stepAirfield", 0x6D2510, '|', "s", '-'}, {"healthOfField", 0x6D2560, '9', "", 'f'}, {"airfieldKnows", 0x6D25F0, '9', "N", 'b'}, {"pathIn", 0x6D2640, '9', "", 'x'}, {"usableHangar", 0x6D2730, '9', "", 'x'}, {"pathOut", 0x6D2780, '9', "", 'x'},
    {"receiveOfField", 0x6D2910, '9', "(", 'b'}, {"findTargetsOfField", 0x6D2980, '9', "", '-'}, {"nameOfField", 0x6D2FC0, '9', "", 'x'}, {"restoreField", 0x6D31A0, '9', "", '-'}, {"anyTargetOfField", 0x6D3250, '9', "V000000", 'x'}, {"enterLists", 0x6D36D0, '9', "", '-'}, {"leaveLists", 0x6D3710, '9', "", '-'},
    {"setFieldInvincible", 0x6D3EB0, '9', "x", '-'}, {"isNearTargetOfField", 0x6D3F20, '9', "xxx", 'b'}, {"checkLosses", 0x6D40F0, '9', "", '-'}, {"listHangars", 0x6D4DD0, '9', "o", '-'},
    {"fixedStep", 0x7CE040, '<', "S", '-'}, {"requestRolling", 0x7C3C90, 'p', "q", '-'}, {"isAtJumpHeight", 0x7C4D90, 'p', "", 'b'}, {"circleOfPlane", 0x7C6760, 'p', "", 'f'}};

const char* pick(Random& r, std::initializer_list<const char*> texts) { return texts.begin()[r.below(static_cast<s32>(texts.size()))]; }
char* textBelow4G(const char* text) { return static_cast<char*>(std::memcpy(fresh<char>(32), text, std::strlen(text) + 1)); }
String* nameBelow4G(const char* text) {
    auto* s = fresh<String>();
    if (!*text) return s;
    s->length = static_cast<s32>(std::strlen(text));
    setRef(s->characters, textBelow4G(text));
    return s;
}
Word makeArgument(char kind, Random& r, int number) {
    World& w = *world;
    switch (kind) {
    case 'p': return r.chance(20) ? nullptr : planeAt(r.below(kPlanes));
    case 'P': return planeAt(r.below(kPlanes));
    case 'u': return r.chance(25) ? nullptr : r.chance(30) ? static_cast<Unit*>(planeAt(1)) : r.chance(50) ? unitOf(w.ship) : unitOf(w.other);
    case 'U': return unitOf(w.ship);
    case 'w': return r.next();
    case 'i': return r.below(6) - 1;
    case 'j': return r.below(3) + (number == 1 && r.chance(50));
    case 'k': return r.below(8);
    case 'q': case 'Q': return (r.next() << 8) | static_cast<u32>(r.below(2));
    case 'x': return r.number(-1.5f, 1.5f);
    case 'z': return r.number(-40, 200);
    case 's': return r.chance(15) ? 0.0f : r.number(0.01f, 0.1f);
    case 'S': return r.number(0.01f, 0.1f);
    case 'T': return r.chance(25) ? 2.0f : r.number(0, 2);
    case 'B': return r.number(30, 120);
    case '5': return 0.04f;
    case 'l': return r.number(-1.2f, 1.2f);
    case 'v': { Vec3* v = &w.in[number & 1]; if (r.chance(30)) *v = *v * 30.0f; return v; }
    case 'V': return number == 1 ? static_cast<void*>(&w.numbers) : static_cast<void*>(&w.out);
    case '4': return &w.zone[3];
    case 'R': { auto* record = reinterpret_cast<FlightRecord*>(w.loose); *record = {anyVec(r, 80), anyVec(r, 80), anyVec(r, 1), static_cast<u8>(r.below(2)), static_cast<u8>(r.below(2)), static_cast<u8>(r.below(2)), 0, 1.5f, 0.5f, anyVec(r, 1)}; return record; }
    case 'M': return &w.matrix[0];
    case 'I': return &w.matrix[1];
    case 'n': return nameBelow4G(pick(r, {"roll", "Pitch", "power", "POWER", "ammoType", "state", "targetishome", "other", ""}));
    case 'N': return textBelow4G(pick(r, {"moveto", "cleartarget", "land", "settarget", "strafe", "bomb", "torpedo", "dogfight", "clearorders", "returntobase", "nothing"}));
    case 'y': return w.zone;
    case 'H': return w.hit;
    case 'g': { auto* m = reinterpret_cast<Message*>(w.loose); m->words[0] = static_cast<u32>(1 + r.below(3)); for (int i = 1; i < 7; ++i) m->numbers[i] = r.number(-9, 9); return m; }
    case 'b': at<u32>(w.loose, 0) = addressOf(w.body[0]); at<u32>(w.loose, 4) = addressOf(w.body[1]); return w.loose;
    case 'e': return r.chance(20) ? nullptr : w.peer;
    case 'r': return w.loose;
    case 'c': return &w.cls[0];
    case 'L': return r.below(6);
    case 'C': return &w.cls[r.below(2)];
    case 'A': for (Site& one : w.site) if (!one.base->owner) setRef(one.base->owner, unitOf(w.ship)); return r.chance(20) ? nullptr : &w.site[r.below(2)];
    case 'W': return r.below(4);
    case 'G': return r.chance(60) ? static_cast<Unit*>(squadron()) : unitOf(w.other);
    case 'm': return w.cls[r.below(2)].number;
    case 'X': return w.reader;
    case 'K': { auto* m = reinterpret_cast<Message*>(w.loose); m->words[0] = r.below(4); m->words[1] = r.below(3); m->words[2] = r.below(16) | 0xAB0000; m->words[3] = r.below(9); return m; }
    case 'D': std::memset(w.found, 0, sizeof w.found); return w.found;
    case 'Y': return &w.queued;
    case '0': return 0;
    case '2': return w.news;
    case '%': return &w.list;
    case '^': return r.number(0.1f, 3);
    case '&': return r.number(200, 2000);
    case '!': { auto* m = w.loose; m[0x21] = r.chance(50); *reinterpret_cast<ai::Target*>(m + 0x24) = w.target; return m; }
    case '1': return r.chance(50) ? 1.0f : r.number(-1, 1);
    case '6': return r.chance(30) ? nullptr : w.model[1];
    case '7': return w.node[0];
    case '8': return w.model[0];
    case '3': { static constexpr u8 kinds[] = {0x7A, 0xC3, 0xC3, 0xC3, 0xC3, 0xC3, 0xC4, 0xC5, 0xC6, 0xC7, 0xC8, 0xC9, 0xCA, 0xCC, 0x11}; auto* m = reinterpret_cast<u8*>(w.news); m[0x10] = kinds[r.below(15)]; for (int i = 8; i < 15; ++i) w.news[i] = std::bit_cast<u32>(r.number(-9, 9)); if (m[0x10] == 0xC3) { m[0x20] = static_cast<u8>(r.below(9)); m[0x21] = static_cast<u8>(r.below(9)); } return m; }
    case 'a': return &w.landing;
    case ')': return &w.matrix[1];
    case '[': { static constexpr s32 kinds[] = {0x62, 0x49, 0x46, 0x45}; return kinds[r.below(4)]; }
    case '(': w.loose[0x10] = static_cast<u8>(0x70 + r.below(8)); return w.loose;
    case 'h': return &w.holders[r.below(3)];
    case 'o': return w.airOps[0];
    default: return 0;
    }
}
Word makeSelf(const Function& f, Random& r) {
    World& w = *world;
    Plane* p = planeAt(r.below(kPlanes));
    makeEdges(f.address, p, r);
    switch (f.self) {
    case 'i': return r.below(4) - 1;
    case 'S': if (!squadron()->planes.count) { squadron()->planes.count = 1; setRef(squadron()->planes.items[0], planeAt(0)); } squadron()->home.address = addressOf(&w.ship); return squadron();
    case 's': return squadron();
    case 'b': if (!p->site) setRef(p->site, &w.site[0]); if (!p->site->base->owner) setRef(p->site->base->owner, unitOf(w.ship)); return p;
    case 'f': return &p->flight;
    case '1': return reinterpret_cast<u8*>(p) + 0x10;
    case '4': return &p->engines;
    case '$': return w.neighbourhood;
    case '#': return reinterpret_cast<u8*>(squadron()) + 0x310;
    case '@': at<u32>(w.loose, 0xC0) = r.chance(80) ? addressOf(textBelow4G("bombers of the first carrier")) : 0; return w.loose;
    case '5': return w.engine[0];
    case '6': return w.surface;
    case '7': return w.actuators[0];
    case '8': return w.wanderer;
    case '<':
        makeStep(p, r);
        return reinterpret_cast<u8*>(p) + 0x310;
    case '9': if (f.address == 0x6D2560 && at<s32>(&w.ship, 0x834) == 0) at<s32>(&w.ship, 0x834) = 1; return unitOf(w.ship);
    case '|': return reinterpret_cast<u8*>(&w.ship) + 0x310;
    case '(': return w.spot[0];
    case '{': return w.spot[0] + 0x20;
    case ')': return w.spot[1];
    case '}': at<u32>(w.spot[1], 0xB8) = addressOf(&w.ship); return w.spot[1];
    case '[': return w.spot[1] + 0x44;
    case ']': return w.runway;
    case 'Z': { const char* text = pick(r, {"aileron_l", "aileron_r", "rudder", "elevator", "elevator_l", "elevator_r", "elevator_lx", "rudde", "", "elevator_right_long"}); auto* s = fresh<u32>(8); const u32 size = static_cast<u32>(std::strlen(text)); s[5] = size; s[6] = size < 16 ? 15 : 31; if (size < 16) std::strcpy(reinterpret_cast<char*>(s + 1), text); else s[1] = addressOf(textBelow4G(text)); return s; }
    case '3': if (!p->pilot) setRef(p->pilot, reinterpret_cast<TaskStack*>(w.pilot[0])); return p;
    case 'd': return &w.dynamics[0];
    case 'c': case 'V': return f.self == 'V' ? Word(&w.out) : Word(&w.cls[0]);
    case 'h': return &p->history;
    case 'o': return &p->history.yaw;
    case 'a': return &p->shares;
    case 'm': return &p->controlMode;
    case 't': return w.launch;
    case 'n': return w.node[0];
    case 'e': return w.sent;
    case 'O': at<u32>(w.airOps[0], 0x7C) = addressOf(&w.ship); return w.airOps[0];
    case 'B': if (f.address == 0x6CA770 || f.address == 0x6C7D10) at<u32>(w.airOps[0], 0x7C) = addressOf(&w.ship); return w.airOps[0];
    case 'J': {                                                              // a squadron with a leader; its planes belong to it
        if (!squadron()->planes.count) { squadron()->planes.count = 1; setRef(squadron()->planes.items[0], planeAt(0)); }
        for (int i = 0; i < kPlanes; ++i) setRef(planeAt(i)->squadron, squadron());
        auto* b = reinterpret_cast<AirBase*>(w.airOps[0]);
        if (f.address != 0x6BF7F0) return b;
        if (b->landingQueue.isEmpty()) b->landingQueue.append(w.queued);
        return &b->landingWatch;
    }
    case 'l': return &w.slots[r.below(4)];
    case 'q': return &reinterpret_cast<AirBase*>(w.airOps[0])->landingWatch;
    case 'w': { auto* b = reinterpret_cast<AirBase*>(w.airOps[0]); if (b->ready.count == 0) b->ready.append({addressOf(&w.squadron)}); return &b->readyWatch; }
    case 'r': at<u32>(w.airOps[0], 0x7C) = at<u32>(w.airOps[1], 0x7C) = addressOf(&w.ship); return &w.holders[r.below(3)];
    case 'H': return &w.matrix[0];
    case 'x': return &w.holderList;
    case 'y': w.property[0][3] = w.property[1][3] = addressOf(w.loose); return w.reader;
    case 'u': return r.chance(10) ? nullptr : unitOf(w.ship);
    case 'G': return squadron();
    case 'g': return w.game;
    case 'A': { w.recordList[0] = addressOf(std::memcpy(fresh<u8>(128), w.loose, 128)); w.recordList[1] = 2; w.recordList[2] = 2; return w.recordList; }
    default: return f.self == 'p' ? Word(p) : Word(0);
    }
}
std::string changes(const std::vector<u32>& before) {
    const auto* now = reinterpret_cast<const u32*>(world);
    const auto isPoseState = [](size_t i) {                                  // with old poses: whether they are fresh now, and the inverse
        const size_t place = 4 * i, unit = place / sizeof(Thing) * sizeof(Thing);
        if (!posesAreOld || unit >= offsetof(World, cls)) return false;
        const size_t in = place - unit;
        return in == 0xC8 || (in >= 0x10C && in < 0x150);
    };
    std::string text;
    int shown = 0;
    for (size_t i = 0; i < before.size() && shown < 90; ++i) {
        if (isPoseState(i) || now[i] == before[i] || 4 * i == offsetof(World, stockDebt) || 4 * i == offsetof(World, spot) + 0x3C || 4 * i == offsetof(World, airOps) + offsetof(AirBase, landingQueue.capacity)) continue;                // our arrays grow in other steps
        const float f = std::bit_cast<float>(now[i]);
        const auto isNoise = [](u32 word) { const float size = std::fabs(std::bit_cast<float>(word)); return word == 0 || word == 0x80000000 || (size > 1e-12f && size < 1e-7f); };
        if (isNoise(now[i]) && isNoise(before[i])) continue;                 // what is left of a sum that should be 0
        text += now[i] == 0 || now[i] == 0x80000000 ? say("+%X:~0 ", 4 * i) : std::fabs(f) > 1e-12f && std::fabs(f) < 1e7f ? say("+%X:", 4 * i) + about(f) : say("+%X:%s ", 4 * i, nameOf(now[i]).c_str());
        ++shown;
    }
    return text;
}
bool mayBeNull(u32 function) { return function == 0x6BC6F0 || function == 0x6C65B0 || function == 0x6FC720 || function == 0x6FC810; }
float stopLine(Random& r) { return worldInverse(unitOf(world->ship)).pose().toWorld(placeOf(planeAt(r.below(kPlanes)))).z + (r.chance(70) ? r.number(16, 34) : r.number(0, 90)); }           // of mayTaxi: just ahead of one of the planes
std::string oneCase(const Function& f, Run& run, Random& r) {
    makeWorld(r);
    World& w = *world;
    const Word self = makeSelf(f, r);
    std::vector<Word> arguments;
    Word second = 0;
    int number = 0;
    for (const char* a = f.arguments; *a; ++a) {
        const Word made = number == 0 && mayBeNull(f.address) && r.chance(20) ? Word(0) : f.address == 0x6CF5B0 && number == 3 ? Word(stopLine(r)) : f.address == 0x7B8140 && number == 1 ? Word(1 + r.below(4)) : f.address == 0x6C5050 && number == 6 && r.chance(30) ? Word(9) : f.address == 0x7D9360 && number == 2 && r.chance(25) ? Word(r.number(0, 1)) : makeArgument(*a, r, number);
        ++number;
        if (a == f.arguments && (*a == 'c' || *a == 'Q' || f.address == 0x6C0840)) second = made;
        else arguments.push_back(made);
    }
    const auto* words = reinterpret_cast<const u32*>(world);
    const std::vector<u32> before(words, words + sizeof(World) / 4);
    const auto go = [&]<size_t... I>(std::index_sequence<I...>) { return run(f.address, self, std::initializer_list<Word>{arguments[I]...}, second); };
    u32 eax = 0;
    switch (arguments.size()) {
    case 0: eax = run(f.address, self, {}, second); break;
    case 1: eax = go(std::make_index_sequence<1>()); break;
    case 2: eax = go(std::make_index_sequence<2>()); break;
    case 3: eax = go(std::make_index_sequence<3>()); break;
    case 4: eax = go(std::make_index_sequence<4>()); break;
    case 5: eax = go(std::make_index_sequence<5>()); break;
    case 7: eax = go(std::make_index_sequence<7>()); break;
    default: eax = go(std::make_index_sequence<10>());
    }
    std::string text = f.result == 'b' ? say("= %d ", eax & 0xFF) : f.result == 'x' ? say("= %s ", nameOf(eax).c_str()) : f.result == 'f' ? "= " + about(static_cast<float>(run.number)) : "";
    if (f.result == 'E') text = eax ? say("= made %d %d ", x32::m32(eax + 0x2C), x32::m32(eax + 0x18)) : "= none ";
    if (f.result == 'n') return say("= %s %d ", at<String>(x32::gp<void>(eax), 0x154).text(), x32::m8(eax + 0x369)) + notes;
    if (f.result == 'l') { for (const auto& one : w.list) text += nameOf(one.address) + " "; return text; }
    if (f.result == 'A') text = say("list %d %d same %d ", w.recordList[1], w.recordList[2], std::memcmp(x32::gp(w.recordList[0]), w.loose, 128) == 0);
    if (f.self == 'A' || f.result == 'E') return text;
    if (f.address >= 0x6BA000 && f.address < 0x6D0000) text += sayBase(*reinterpret_cast<AirBase*>(w.airOps[0]));
    return text + notes + "| " + changes(before);
}
void run() {
    quickReset = calleesAreMadeUp = true;
    resetGlobals = false;                                                    // the world sets all globals these functions use
    for (const Function& f : functions) {
        if (f.address == 0x7CE040) continue;
        closeness = f.address == 0x7D8470 ? 2e-3f : 2e-4f;                   // the step divides differences of speeds by the short time: that enlarges rounding
        compare(f.name, f.address, 900, [&f](Run& go, Random& r) { return oneCase(f, go, r); });
    }
    eachEntry<kStepCallees>([](const Callee& f, x32::Fn body) { x32::set_fn(f.address, body, "note"); });
    for (const Function& f : functions) if (f.address == 0x7CE040) compare(f.name, f.address, 4000, [&f](Run& go, Random& r) { return oneCase(f, go, r); });
}
Group group("planes", run);
}  // namespace
}  // namespace game::planes::test_world
