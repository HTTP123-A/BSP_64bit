// world.cpp - script functions for the world as a whole: land and water, borders, time, chance, camera, the screens of the mission.
#include "../shared/owners.h"
#include "call.h"
#include "calls.h"

namespace script {
namespace {
constexpr float kRadians = 3.14159274f / 180.0f;

// ---- questions about a place
// IsLandscape(place) -> height of the land above the water, nil over water
void isLandscape(Call& call) {
    float height = 0.0f;
    if (groundHeight(call.vector(0), &height) && height > 0.0f) call.push(height);
    else call.pushNil();
}
// IsShip(place) -> height of the deck there, nil without a ship
void isShip(Call& call) {
    constexpr float kTop = 50.0f;                                            // metres above the water where the search starts
    const Vec3 place = call.vector(0);
    Hit hit;
    if (firstOnLine({place.x, kTop, place.z}, {place.x, 0.0f, place.z}, &hit) && hit.unit && hit.unit->is(Kind::Ship)) call.push(hit.height);
    else call.pushNil();
}
// IsAreaEmpty(place, metres): no ship there and water deep enough, at three points of it
void isAreaEmpty(Call& call) {
    constexpr float kDeepEnough = -10.0f;
    const Vec3 place = call.vector(0);
    const float r = call.number(1);
    const auto isShallow = [](const Vec3& at) { float height = 0.0f; return groundHeight(at, &height) && height > kDeepEnough; };
    const Vec3 low = {place.x - r, -r, place.z - r}, high = {place.x + r, r, place.z + r};
    call.push(!hasShipIn({low, high}) && !isShallow({place.x, 0.0f, place.z}) && !isShallow(high) && !isShallow(low));
}
void replaceSceneBorder(Call& call) { setWorldBorder(call.vector(0), call.vector(1)); }
void removeWrecks(Call&) {
    for (UnitNode* node = world()->lists[kWreckList].last.get(); node != nullptr;) {
        UnitNode* const next = node->previous.get();
        kill(node->unit.get(), kVanishes);
        node = next;
    }
}

// ---- time, chance, values
void gameTimeOf(Call& call) { call.push(gameTime()); }
// Random() -> 0 .. 32766, Random(n) -> 0 .. n, Random(low, high) -> low .. high
void random(Call& call) {
    const int32_t count = call.count();
    if (count > 2) return;
    const float low = count == 2 ? static_cast<float>(call.integer(0)) : 0.0f;
    const float high = count == 0 ? 32767.0f : static_cast<float>(call.integer(count - 1) + 1);
    call.push(static_cast<int32_t>(randomBetween(low, high)));
}
void doVector3(Call& call) { call.pushVector({call.number(0), call.number(1), call.number(2)}); }
void getMeasure(Call& call) { call.pushText(usesMiles() ? "globals.mile" : "globals.kilometer"); }
void doFileOutsidePackages(Call& call) { runScript(&call.owner, Text(call, 0)); }

// ---- camera and picture
// GameCameraLookAtTarget(unit or place [, a, b, c, d])
void gameCameraLookAtTarget(Call& call) {
    GameCamera* const camera = owners::game<Ref<Game>>().get() != nullptr ? owners::game<Ref<Game>>().get()->camera.get() : nullptr;
    if (camera == nullptr) return;
    const float a = call.number(1, 2.0f), b = call.number(2, 99999.0f), c = call.number(3, 0.0f), d = call.number(4, 0.0f);      // ? words
    if (call.isUnit(0)) lookAt(camera, call.object(0), a, b, c, d);
    else if (call.isVector(0)) lookAt(camera, call.vector(0), a, b, c, d);
}
// FreeCameraSetPos(x, y, z, horizontal angle, vertical angle)
void freeCameraSetPos(Call& call) {
    FreeCamera* const camera = owners::view<Ref<Hud>>().get()->freeCamera->camera.get();
    if (camera == nullptr) return;
    camera->pose.place = {call.number(0), call.number(1), call.number(2)};
    setTurns(&camera->pose, call.number(4) * kRadians, call.number(3) * kRadians, 0.0f);
}
void setDof(Call& call) { setDepthOfField(call.number(0), call.number(1)); }
// SetMotionBlurParams(start, end, strongest)
void setMotionBlurParams(Call& call) {
    MotionBlur values;
    values.start = call.number(0);
    values.strongest = call.number(2);
    values.slope = (call.number(1) - values.start) / values.strongest;
    setMotionBlur(values);
}
void playBinkMovie(Call& call) { playMovie(Text(call, 0), call.boolean(2, false)); }

// ---- screens
void hideHint(Call&) { closeHint(owners::view<Ref<Hud>>().get()->hints.get()); }
void showHideSupportManager(Call&) { toggleSupportScreen(owners::view<Ref<Hud>>().get()); }
template <bool on> void switchSpawnMenu(Call&) { allowSpawnMenu(on); }
// SupportManagerEnable(unit, on)
void supportManagerEnable(Call& call) {
    const Unit* const unit = call.object(0);
    if (unit == nullptr) return;
    if (call.boolean(1)) allowSupport(owners::view<Ref<Hud>>().get()->support.get(), unit);
    else banSupport(owners::view<Ref<Hud>>().get()->support.get(), unit);
}
void isSupportManagerVisible(Call& call) { call.push(owners::view<Ref<Hud>>().get()->support->isVisible != 0); }
void setSodaSquadHack(Call& call) { owners::view<Ref<Hud>>().get()->support->sodaSquadHack = call.integer(0); }
void setForceSellableUnits(Call& call) { owners::view<Ref<Hud>>().get()->sell->sellableForced = call.boolean(0); }
void nothing(Call&) {}                                                       // the publisher took the body out
// SetBeachFight(unit, number): the publisher took the body out, the game still reads both arguments (89ADB0)
void setBeachFight(Call& call) {
    (void)call.object(0);
    (void)call.integer(1);
}

const Row kRows[] = {
    ROW(0x894820, "IsLandscape", isLandscape),
    ROW(0x8949D0, "IsShip", isShip),
    ROW(0x894C00, "IsAreaEmpty", isAreaEmpty),
    ROW(0x89C1B0, "ReplaceSceneBorder", replaceSceneBorder),
    ROW(0x8970B0, "RemoveWrecks", removeWrecks),
    ROW(0x8A9320, "GameTime", gameTimeOf),
    ROW(0x88C160, "Random", random),
    ROW(0x899300, "DoVector3", doVector3),
    ROW(0x88D8E0, "GetMeasure", getMeasure),
    ROW(0x88BD20, "DoFileOutsideMPAK", doFileOutsidePackages),
    ROW(0x891FB0, "GameCameraLookAtTarget", gameCameraLookAtTarget),
    ROW(0x8923B0, "FreeCameraSetPos", freeCameraSetPos),
    ROW(0x897210, "SetDOF", setDof),
    ROW(0x88E560, "SetMotionBlurParams", setMotionBlurParams),
    ROW(0x89A480, "LuaGame_PlayBinkMovie", playBinkMovie),
    ROW(0x88CEC0, "HideHint", hideHint),
    ROW(0x88CA70, "ShowHideSupportManager", showHideSupportManager),
    ROW(0x88C750, "BannSupportmanager", switchSpawnMenu<true>),
    ROW(0x88C8E0, "PermitSupportmanager", switchSpawnMenu<false>),
    ROW(0x88CBB0, "SupportManagerEnable", supportManagerEnable),
    ROW(0x88CD70, "IsSMVisible", isSupportManagerVisible),
    ROW(0x88D2B0, "SetBPCsodaSquadMereteHack", setSodaSquadHack),
    ROW(0x891070, "SetForceSellableUnits", setForceSellableUnits),
    ROW(0x88D000, "UnlockAllMission", nothing),
    ROW(0x89ADB0, "SetBeachFight", setBeachFight),
};
}  // namespace
SCRIPT_MODULE(script_world, kRows)
}  // namespace script
