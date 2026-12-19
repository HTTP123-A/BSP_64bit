// camera.cpp - script functions for the cameras: the movie camera (MovCam_...), the newer one (MovCamNew_...) and the shaking of the game camera.
#include "call.h"
#include "calls.h"

namespace script {
namespace {
constexpr float kRadians = 3.14159274f / 180.0f;

Unit* unitOrNone(const Call& call, int32_t k) { return call.isUnit(k) ? call.object(k) : nullptr; }
bool flagOr(const Call& call, int32_t k, bool otherwise) { return call.isBoolean(k) ? call.boolean(k) : otherwise; }
float numberOr(const Call& call, int32_t k, float otherwise) { return call.isNumber(k) ? call.number(k) : otherwise; }

// Many orders to the camera end with: function to call when it is done [, values for it ...]
class WhenDone {
public:
    WhenDone(const Call& call, int32_t k) : function(call.isString(k) ? call.text(k) : "") {
        if (call.count() >= k + 2) values = CallValues(call.owner.state, k + 2, 4).copyFrom(0);
    }
    const game::OwnedString function;
    const void* values = nullptr;                                            // the camera keeps and frees them
};

// MovCam_HandMode_Targeted([unit [, flag [, flag]]])
void handMode(Call& call) { followWithHand(movieCamera(), unitOrNone(call, 0), flagOr(call, 1, true), flagOr(call, 2, true)); }
// MovCam_RefPos_Radius(unit, radius [, flag [, number [, function [, values ...]]]])
void refPosRadius(Call& call) {
    const WhenDone done(call, 4);
    circleAround(movieCamera(), unitOrNone(call, 0), call.number(1), flagOr(call, 2, true), numberOr(call, 3, 0.0f), done.function, done.values);
}
// MovCam_PathWalkPathPointPropertyPotlekokkal(path or places, speed [, flag [, number [, function [, values ...]]]])
void pathWalk(Call& call) {
    const WhenDone done(call, 4);
    call.read(0, [&](const LuaObject* path) { walkPath(movieCamera(), *path, call.number(1), flagOr(call, 2, true), numberOr(call, 3, 0.0f), done.function, done.values); });
}
// MovCam_SetSecondaryTarget([unit [, flag [, number [, function [, values ...]]]]])
void setSecondaryTarget(Call& call) {
    const WhenDone done(call, 3);
    setSecondTarget(movieCamera(), unitOrNone(call, 0), flagOr(call, 1, true), numberOr(call, 2, 0.0f), done.function, done.values);
}
void setZoomOf(Call& call) { setZoom(movieCamera(), call.number(0)); }
// MovCam_PickSnittDeckPosition(name of the place, ship [, unit to look at])
void pickDeckPosition(Call& call) { goToDeck(movieCamera(), Text(call, 0), call.object(1), unitOrNone(call, 2)); }

void* movieSettings() { return hud()->movieCamera.get(); }
void setSpeedLimitsOf(Call& call) { setSpeedLimits(movieSettings(), call.number(0), call.number(1)); }
template <void (*set)(void*, float)> void setting(Call& call) { set(movieSettings(), call.number(0)); }
template <void (*reset)(void*)> void settingBack(Call&) { reset(movieSettings()); }

// ---- MovCamNew_AddPosition(table), MovCamNew_AddPositions(table of tables): the camera sorts them out itself
void addPosition(Call& call) {
    NewMovieCamera* const camera = newMovieCamera();
    if (camera != nullptr) call.read(0, [&](const LuaObject* o) { addPositions(camera, o); });
}
// MovCamNew_SetFOV(degrees)
void setViewAngle(Call& call) {
    if (NewMovieCamera* const camera = newMovieCamera()) camera->viewAngle = call.number(0) * kRadians;
}

// ---- the camera of the game
// GetCameraPosRot() -> {pos = place, rot = angles in radians}
void getCameraPosRot(Call& call) {
    SceneCamera* const camera = theGame()->sceneCamera.get();
    if ((camera->flags & 2) == 0) refreshWorld(camera);
    float angle[3];
    turnsOf(camera->world, angle);
    lua_cpp::LuaTable table(call);
    const auto add = [&](const char* name, const Vec3& v) {
        addTable(&table.value, game::OwnedString(name));
        LuaValue one;
        Call::fillVector(*lua_cpp::getByName(&table.value, &one, name), v);
    };
    add("pos", camera->world.place);
    add("rot", {angle[0], angle[1], angle[2]});
}
template <void (*set)(GameCamera*, float)> void shaking(Call& call) { set(theGame()->camera.get(), call.number(0)); }

const Row kRows[] = {
    ROW(0x8B2CC0, "MovCam_HandMode_Targeted", handMode),
    ROW(0x8B4270, "MovCam_RefPos_Radius", refPosRadius),
    ROW(0x8B4DA0, "MovCam_PathWalkPathPointPropertyPotlekokkal", pathWalk),
    ROW(0x8B60C0, "MovCam_SetSecondaryTarget", setSecondaryTarget),
    ROW(0x8B65C0, "MovCam_SetZoom", setZoomOf),
    ROW(0x8B6AD0, "MovCam_PickSnittDeckPosition", pickDeckPosition),
    ROW(0x8B6D20, "MovCam_SetSpeedLimits", setSpeedLimitsOf),
    ROW(0x8B7010, "MovCam_SetAccelTime", setting<setAccelerationTime>),
    ROW(0x8B7180, "MovCam_ResetAccelTime", settingBack<resetAccelerationTime>),
    ROW(0x8B72C0, "MovCam_SetDeviationFactor", setting<setDeviation>),
    ROW(0x8B7460, "MovCam_ResetDeviationFactor", settingBack<resetDeviation>),
    ROW(0x8B75A0, "MovCam_SetOverviewHeight", setting<setOverviewHeight>),
    ROW(0x8B7710, "MovCam_ResetOverviewHeight", settingBack<resetOverviewHeight>),
    ROW(0x8B7850, "MovCamNew_AddPositions", addPosition),
    ROW(0x8B79F0, "MovCamNew_AddPosition", addPosition),
    ROW(0x8B7BA0, "MovCamNew_SetFOV", setViewAngle),
    ROW(0x8B7D30, "GetCameraPosRot", getCameraPosRot),
    ROW(0x8B8040, "Camera_Shake", shaking<shake>),
    ROW(0x8B81C0, "Camera_SetShakeMax", shaking<setShakeMax>),
    ROW(0x8B8340, "Camera_SetShakeBase", shaking<setShakeBase>),
    ROW(0x8B84C0, "Camera_SetShakeDecay", shaking<setShakeDecay>),
};
}  // namespace
SCRIPT_MODULE(script_camera, kRows)
}  // namespace script
