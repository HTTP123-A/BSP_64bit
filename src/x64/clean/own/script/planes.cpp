// planes.cpp - script functions for planes and squadrons: how they fly, what they carry, where they have landed.
#include "../shared/owners.h"
#include "call.h"
#include "calls.h"

namespace script {
namespace {
// one field of a plane or a squadron set to a number / a true-false value
template <class T, auto member> void setNumberField(Call& call) {
    if (T* const object = call.object<T>(0)) object->*member = call.number(1);
}
template <class T, auto member> void setFlagField(Call& call) {
    if (T* const object = call.object<T>(0)) object->*member = call.boolean(1);
}
template <class Work> void forEachPlane(const Squadron* squadron, Work work) {
    if (squadron == nullptr) return;
    for (const Ref<Plane>& plane : *squadron) if (plane) work(plane.get());
}

// ---- how a squadron flies
// SquadronSetAttackAlt(squadron, metres [, flag]), SquadronSetReleaseAlt, SquadronSetTravelSpeed(squadron, metres per second [, flag])
void squadronSetAttackAlt(Call& call) {
    Squadron* const squadron = call.object<Squadron>(0);
    if (squadron == nullptr) return;
    squadron->attackHeightRoom = 0.5f;
    squadron->attackHeightFlag = thirdOfThree(call);
    squadron->attackHeight = call.number(1);
    squadron->hasAttackHeight = 1;
    squadron->heightReached = 0;
}
void squadronSetReleaseAlt(Call& call) {
    Squadron* const squadron = call.object<Squadron>(0);
    if (squadron == nullptr) return;
    squadron->releaseHeightRoom = 0.5f;
    squadron->releaseHeightFlag = thirdOfThree(call);
    squadron->releaseHeight = call.number(1);
    squadron->hasReleaseHeight = 1;
    squadron->heightReached = 0;
}
void squadronSetTravelSpeed(Call& call) {
    Squadron* const squadron = call.object<Squadron>(0);
    if (squadron == nullptr) return;
    squadron->travelSpeedRoom = 0.5f;
    squadron->travelSpeedFlag = thirdOfThree(call);
    squadron->travelSpeed = call.number(1);
    squadron->hasTravelSpeed = 1;
}
template <Avoidance what> void squadronAvoids(Call& call) {
    Squadron* const squadron = call.object<Squadron>(0);
    if (squadron == nullptr) return;
    squadron->avoids = call.boolean(1) ? squadron->avoids | what : squadron->avoids & (0xFF & ~what);       // switching one off also clears the bits above 7
}
template <uint8_t value> void squadronPlayerTakeoff(Call& call) {
    if (Squadron* const squadron = call.object<Squadron>(0)) squadron->playerMayLaunch = value;
}
void squadronSetAIRetreatEnabled(Call& call) {
    if (Squadron* const squadron = call.object<Squadron>(0)) squadron->neverRetreats = !call.boolean(1);
}
// SquadronSetWandererMul(plane or squadron, factor), SquadronSetWandererEnabled(plane or squadron, on)
template <class Work> void forPlaneOrSquadron(Unit* unit, Work work) {
    if (unit == nullptr) return;
    if (unit->is(Kind::Plane)) work(static_cast<Plane*>(unit));
    else forEachPlane(static_cast<Squadron*>(unit), work);
}
void squadronSetWandererMul(Call& call) {
    const float factor = call.number(1);
    forPlaneOrSquadron(call.object(0), [&](Plane* plane) { plane->wander = factor; });
}
void squadronSetWandererEnabled(Call& call) {
    const bool on = call.boolean(1);
    forPlaneOrSquadron(call.object(0), [&](Plane* plane) { plane->wanders = on; });
}
// SetPlaneGears(squadron, state): as fast as the gear moves. ForcePlaneGears: at once
template <bool atOnce> void setPlaneGears(Call& call) {
    const int32_t state = call.integer(1);
    forEachPlane(call.object<Squadron>(0), [&](Plane* plane) { setGear(plane, state, atOnce); });
}
// SetTipEffect(squadron, on)
void setTipEffect(Call& call) {
    const float amount = call.boolean(1) ? 1.0f : 0.0f;
    forEachPlane(call.object<Squadron>(0), [&](Plane* plane) { showEngineSmoke(plane, amount); });
}
// SetCheatTurbo(squadron or unit, factor)
void setCheatTurbo(Call& call) {
    Unit* const unit = call.object(0);
    if (unit == nullptr) return;
    const float factor = call.number(1);
    if (unit->is(Kind::Squadron)) {
        for (const Ref<Plane>& plane : static_cast<Squadron*>(unit)->planes) {
            if (!plane) return;
            plane->cheatSpeed = factor;
        }
    } else if (unit->is(Kind::WithHealth)) {
        static_cast<Vehicle*>(unit)->cheatSpeed = factor;
    }
}

// ---- weapons
void releaseIfReady(Plane* plane) { if (plane->bombBays[currentStep()].isReady != 0) releaseOrdnance(plane); }
void squadronForceRelease(Call& call) { forEachPlane(call.object<Squadron>(0), releaseIfReady); }
void planeForceRelease(Call& call) {
    if (Plane* const plane = call.object<Plane>(0)) releaseIfReady(plane);
}
void forceEquippedOrdnanceType(Call& call) {
    const int32_t kind = call.integer(1);
    forEachPlane(call.object<Squadron>(0), [&](Plane* plane) { plane->ordnance = kind; });
}
// PlaneSetGunfire(plane or squadron, on): for a squadron its leader
void planeSetGunfire(Call& call) {
    Unit* const unit = call.object(0);
    if (unit == nullptr) return;
    Plane* plane = nullptr;
    if (unit->is(Kind::Squadron)) plane = static_cast<Squadron*>(unit)->planes[0].get();
    else if (unit->is(Kind::Plane)) plane = static_cast<Plane*>(unit);
    if (plane != nullptr) plane->gunFire = call.boolean(1) ? 1 : -1;
}
void planeReloadBombPlatforms(Call& call) {
    if (Squadron* const squadron = call.object<Squadron>(0)) reloadBombs(squadron);
}
// PlaneChangeAmmoType(kind): of the squadron that the player has selected
void planeChangeAmmoType(Call& call) {
    if (Unit* const squadron = owners::playerObject<Ref<Unit>>().get(); squadron && squadron->is(Kind::Squadron)) changeOrdnance(squadron, call.integer(0));
}
void planeBombFallingTime(Call& call) {
    Plane* const plane = call.object<Plane>(0);
    if (plane != nullptr) call.push(bombFallSeconds(plane, plane->place().y));
}

// ---- what is known about them
void getPlaneSurelyLanded(Call& call) {
    const Plane* const plane = call.object<Plane>(0);
    call.push(plane != nullptr && plane->isLanding != 0 && (plane->landingState == kStanding || plane->landingState == kRollingOut));
}
void getPlaneLandingAborted(Call& call) {
    const Plane* const plane = call.object<Plane>(0);
    if (plane == nullptr) return call.push(false);
    const bool away = plane->isLanding == 0 && (plane->landingState == kStanding || plane->landingState == kGoingAround);
    call.push(away || isGoingAround(plane));
}
// GetSquadronPlanes(squadron) -> {"number", ...}: keys of thisTable
void getSquadronPlanes(Call& call) {
    Squadron* const squadron = call.object<Squadron>(0);                     // the exe reads the argument (888AA0) and frees its reference before it pushes the table (B67930): the order decides which freed blocks the table takes
    lua_cpp::LuaTable table(call);
    int32_t index = 1;
    forEachPlane(squadron, [&](const Plane* plane) {
        setText(&table.value, index++, game::OwnedString(game::NumberText(static_cast<int32_t>(plane->number))));
    });
}
// GetSquadronPlane(squadron, number from 0)
void getSquadronPlane(Call& call) {
    const Squadron* const squadron = call.object<Squadron>(0);
    const int32_t i = call.integer(1);
    if (squadron != nullptr && i >= 0 && i < squadron->planeCount) call.pushUnit(squadron->plane(i));       // no result at all for a number that does not exist
}
void getPlaneSquadron(Call& call) {
    const Plane* const plane = call.object<Plane>(0);
    call.pushUnit(plane != nullptr ? plane->squadron.get() : nullptr);
}
void getSquadronLanded(Call& call) {
    const Squadron* const squadron = call.object<Squadron>(0);
    call.push(squadron != nullptr && squadron->hasLanded != 0);
}
void getSquadronLandedBase(Call& call) {
    const Squadron* const squadron = call.object<Squadron>(0);
    call.pushUnit(squadron != nullptr ? squadron->landedOn.get() : nullptr);
}
void getSquadFlyTime(Call& call) {
    const Squadron* const squadron = call.pointed<Squadron>(0);
    if (squadron != nullptr && squadron->is(Kind::Squadron)) call.push(longestFlight(squadron));
}

// ---- bases and the player
// SquadronSetHomeBase(squadron, base), SquadronSetBaseUnsupported(squadron, base): it will not land there
void squadronSetHomeBase(Call& call) {
    if (Squadron* const squadron = call.object<Squadron>(0)) setHomeBase(squadron, call.object(1));
}
void squadronSetBaseUnsupported(Call& call) {
    Unit* const squadron = call.object(0);
    Unit* const base = call.object(1);
    if (squadron != nullptr && base != nullptr) refuseLanding(airBasePart(base), squadron);
}
// SquadronLandAndKill(squadron): it is gone as if it had landed
void squadronLandAndKill(Call& call) {
    Squadron* const squadron = call.object<Squadron>(0);
    if (squadron == nullptr || !squadron->is(Kind::Squadron)) return;
    leaveAllBases(squadron);
    for (int32_t i = squadron->planeCount - 1; i >= 0; --i) {
        Plane* const plane = squadron->plane(i);
        if (plane == nullptr) continue;
        kill(plane, kLeaves);
        removePlane(squadron, plane);
    }
}
void setPlayerControl(Call& call) {
    Unit* const unit = call.pointed(0);
    if (unit == nullptr) return;
    offerRole(unit, 2, 1);
    if (!unit->is(Kind::Squadron)) return;
    if (Plane* const leader = static_cast<Squadron*>(unit)->planes[0].get()) letPlayerFly(leader, true);
}
void playerSetBomberView(Call& call) {
    BomberView& view = bomberView();
    view.a = call.number(0);
    view.b = call.number(1);
    view.isSet = 1;
}

const Row kRows[] = {
    ROW(0x8A22B0, "SquadronSetAttackAlt", squadronSetAttackAlt),
    ROW(0x8A24E0, "SquadronSetReleaseAlt", squadronSetReleaseAlt),
    ROW(0x8A0630, "SquadronSetTravelSpeed", squadronSetTravelSpeed),
    ROW(0x89FE50, "SquadronEnableTerrainAvoidance", squadronAvoids<kAvoidsTerrain>),
    ROW(0x8A0000, "SquadronEnableVehicleAvoidance", squadronAvoids<kAvoidsVehicles>),
    ROW(0x8A01B0, "SquadronEnableGunfireAvoidance", squadronAvoids<kAvoidsGunfire>),
    ROW(0x8A0360, "SquadronEnablePlayerTakeoff", squadronPlayerTakeoff<1>),
    ROW(0x8A04C0, "SquadronDisablePlayerTakeoff", squadronPlayerTakeoff<0>),
    ROW(0x89FCB0, "SquadronSetAIRetreatEnabled", squadronSetAIRetreatEnabled),
    X64_GUI_ROW(0x8A1F40, CC_FASTCALL, (script::entry<script::bindingIndex("SquadronSetDropAllBombPercent"), &setNumberField<Squadron, &Squadron::dropAllBelow>>), "SquadronSetDropAllBombPercent", 0, 0),
    X64_GUI_ROW(0x8A28B0, CC_FASTCALL, (script::entry<script::bindingIndex("SquadronSetForceRelease"), &setFlagField<Squadron, &Squadron::forcedRelease>>), "SquadronSetForceRelease", 0, 0),
    X64_GUI_ROW(0x89EA00, CC_FASTCALL, (script::entry<script::bindingIndex("SquadronSetOldStyleBombing"), &setFlagField<Squadron, &Squadron::bombsInOldStyle>>), "SquadronSetOldStyleBombing", 0, 0),
    X64_GUI_ROW(0x89F950, CC_FASTCALL, (script::entry<script::bindingIndex("SquadronForceGunnerMode"), &setFlagField<Squadron, &Squadron::playerSitsInGun>>), "SquadronForceGunnerMode", 0, 0),
    X64_GUI_ROW(0x89D690, CC_FASTCALL, (script::entry<script::bindingIndex("PlaneSetTargetRoll"), &setNumberField<Plane, &Plane::targetRoll>>), "PlaneSetTargetRoll", 0, 0),
    X64_GUI_ROW(0x89D830, CC_FASTCALL, (script::entry<script::bindingIndex("PlaneSetTargetPitch"), &setNumberField<Plane, &Plane::targetPitch>>), "PlaneSetTargetPitch", 0, 0),
    X64_GUI_ROW(0x89D9D0, CC_FASTCALL, (script::entry<script::bindingIndex("SetPlaneYawControl"), &setNumberField<Plane, &Plane::yawControl>>), "SetPlaneYawControl", 0, 0),
    X64_GUI_ROW(0x89DB70, CC_FASTCALL, (script::entry<script::bindingIndex("SetPlanePitchControl"), &setNumberField<Plane, &Plane::pitchControl>>), "SetPlanePitchControl", 0, 0),
    X64_GUI_ROW(0x89DD10, CC_FASTCALL, (script::entry<script::bindingIndex("SetPlaneRollControl"), &setNumberField<Plane, &Plane::rollControl>>), "SetPlaneRollControl", 0, 0),
    X64_GUI_ROW(0x89DEB0, CC_FASTCALL, (script::entry<script::bindingIndex("SetPlanePowerControl"), &setNumberField<Plane, &Plane::powerControl>>), "SetPlanePowerControl", 0, 0),
    ROW(0x8A1B70, "SquadronSetWandererMul", squadronSetWandererMul),
    ROW(0x8A1D60, "SquadronSetWandererEnabled", squadronSetWandererEnabled),
    ROW(0x890340, "SetPlaneGears", setPlaneGears<false>),
    ROW(0x890840, "ForcePlaneGears", setPlaneGears<true>),
    ROW(0x89E670, "SetTipEffect", setTipEffect),
    ROW(0x8A62A0, "SetCheatTurbo", setCheatTurbo),
    ROW(0x89E850, "SquadronForceRelease", squadronForceRelease),
    ROW(0x89EBA0, "PlaneForceRelease", planeForceRelease),
    ROW(0x89BD20, "ForceEquippedOrdnanceType", forceEquippedOrdnanceType),
    ROW(0x89E050, "PlaneSetGunfire", planeSetGunfire),
    ROW(0x89F080, "PlaneReloadBombPlatforms", planeReloadBombPlatforms),
    ROW(0x89F1F0, "PlaneChangeAmmoType", planeChangeAmmoType),
    ROW(0x8A54C0, "PlaneBombFallingTime", planeBombFallingTime),
    ROW(0x890510, "GetPlaneSurelyLanded", getPlaneSurelyLanded),
    ROW(0x8906A0, "GetPlaneLandingAborted", getPlaneLandingAborted),
    ROW(0x89CC50, "GetSquadronPlanes", getSquadronPlanes),
    ROW(0x89CFE0, "GetSquadronPlane", getSquadronPlane),
    ROW(0x89D250, "GetPlaneSquadron", getPlaneSquadron),
    ROW(0x89CE60, "GetSquadronLanded", getSquadronLanded),
    ROW(0x89D470, "GetSquadronLandedBase", getSquadronLandedBase),
    ROW(0x8A5D60, "GetSquadFlyTime", getSquadFlyTime),
    ROW(0x89E220, "SquadronSetHomeBase", squadronSetHomeBase),
    ROW(0x89FAF0, "SquadronSetBaseUnsupported", squadronSetBaseUnsupported),
    ROW(0x8A20E0, "SquadronLandAndKill", squadronLandAndKill),
    ROW(0x8A5BD0, "SetPlayerControl", setPlayerControl),
    ROW(0x8A0850, "PlayerSetBomberView", playerSetBomberView),
};
}  // namespace
SCRIPT_MODULE(script_planes, kRows)
}  // namespace script
