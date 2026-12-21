#ifdef X64_PORT
#include "own/camera_input/lens.h"
#endif
// binoculars.h - binoculars
#pragma once
#include "../gui_common.h"
#include "common.h"

namespace gui::pick_counters {

// ---------------------------------------------------------------- binoculars
struct CameraMover {
    uint8_t unknown000[0x1BC];
    Ptr32<CameraNode> camera;        // +1BC
    uint8_t unknown1C0[0x1C4];
    float yaw;                       // +384
    uint8_t unknown388[0x6C];
    uint32_t value3F4;               // nonzero = the part can tell a direction (guess)
};
static_assert(offsetof(CameraMover, camera) == 0x1BC && offsetof(CameraMover, yaw) == 0x384 && offsetof(CameraMover, value3F4) == 0x3F4);
struct HudBinoculars {
    uint32_t vtable;
    uint8_t unknown04;
    uint8_t shown;                   // +05: the screen is on
    uint8_t unknown06[0x1A];
    Ptr32<GuiWidget> overlay;        // +20
    uint8_t turningToTarget;         // +24: the view turns by itself until the player moves it
    uint8_t unknown25[3];
    float targetZoom;                // +28
    uint8_t stepFlag2C, stepFlag2D, stepFlag2E;   // state of hudBinocularsStepInputAxes
    uint8_t unknown2F;
    int32_t raised;                  // +30: 1 = looking through
    uint8_t justRaised, justLowered; // +34, +35: this frame
    uint8_t unknown36[2];
    float zoom;                      // +38: factor of the view angle, 1 = none, 0.25 = strongest
    float stepSpeed;                 // +3C (guess)
    Ptr32<CameraMover> cameraMover;  // +40
};
static_assert(offsetof(HudBinoculars, overlay) == 0x20 && offsetof(HudBinoculars, targetZoom) == 0x28 && offsetof(HudBinoculars, stepFlag2E) == 0x2E);
static_assert(offsetof(HudBinoculars, raised) == 0x30 && offsetof(HudBinoculars, justLowered) == 0x35 && offsetof(HudBinoculars, zoom) == 0x38);
static_assert(offsetof(HudBinoculars, cameraMover) == 0x40);

inline void applyFieldOfView(HudBinoculars* self) { game::hudBinocularsApplyFov(self); }

// the input manager's value of an action
inline float inputAxis(uint32_t offset) {
    return *reinterpret_cast<const float*>(actionTable() + offset);
}

// the observer part of the binoculars screen, probably at +8 of it, so that +38 here is cameraMover
struct BinocularsObserverPart {
    uint8_t unknown00[0x38];
    Ptr32<void> observed;
};

// forgets the observed object when it goes away
inline void __fastcall onObserverReleased(BinocularsObserverPart* self, int /*edx*/, void* released) {
    if (released == self->observed) self->observed = nullptr;
}

inline CameraNode* cameraOf(const HudBinoculars* self) { return self->cameraMover != nullptr ? static_cast<CameraNode*>(self->cameraMover->camera) : nullptr; }
inline void setNearPlane(void* camera, float distance) { game::cameraSetNearPlane(camera, distance); }

// raises or lowers the binoculars; the camera's near plane is 1.5 while they are up
inline void __fastcall toggleBinoculars(HudBinoculars* self, int /*edx*/) {
    float& nearPlaneBefore = global<float>(game::kNearPlaneBefore);
    if (self->raised == 1 && (self->zoom == 0.25f || self->zoom == 1.0f)) {
        self->zoom = 1.0f;
        self->targetZoom = 1.0f;
        self->raised = 0;
        self->justLowered = 1;
        self->stepFlag2C = 0;
        self->stepFlag2D = 0;
        self->stepFlag2E = 0;
        if (nearPlaneBefore != 0.0f) {
            if (CameraNode* const camera = cameraOf(self)) setNearPlane(camera, nearPlaneBefore);
        }
    } else if (self->raised == 0 && self->zoom == 1.0f) {
        self->raised = 1;
        self->justRaised = 1;
        self->zoom = 1.0f;
        if (CameraNode* const camera = cameraOf(self)) {
#ifdef X64_PORT
            nearPlaneBefore = optics::camera(camera).nearest;
#else
            nearPlaneBefore = camera->nearPlane;
#endif
#ifdef X64_PORT
            setNearPlane(camera, optics::binocularNear);
#else
            setNearPlane(camera, 1.5f);
#endif
        }
    }
    if (isKind(controlledUnit(), 6)) {
        const bool raised = self->raised == 1;
        game::unitBroadcastControlledPartFlag(controlledUnit(), static_cast<uint32_t>(raised));
    }
    applyFieldOfView(self);
}

inline void lowerAndHide(HudBinoculars* self) {
    self->raised = 0;
    self->zoom = 1.0f;
    self->targetZoom = 1.0f;
    applyFieldOfView(self);
    if (self->shown != 0) {
        setVisible(self->overlay, false);
        enableLensFlare(false);
    }
}

inline void __fastcall resetBinoculars(HudBinoculars* self, int /*edx*/) { lowerAndHide(self); }

// the same code
inline void __fastcall exitBinoculars(HudBinoculars* self, int /*edx*/) { lowerAndHide(self); }

// raises / lowers the binoculars on the zoom axis or the button, steps the zoom, shows the overlay
inline void __fastcall updateRaise(HudBinoculars* self, int /*edx*/, float seconds) {
    constexpr uint32_t ZOOM_AXIS = 0x15E4;
    constexpr int32_t ACTION_BINOCULARS = 0xE0;
    self->justRaised = 0;
    self->justLowered = 0;
    const bool toggle = (self->raised == 0 && inputAxis(ZOOM_AXIS) < -0.5f)
        || (self->raised == 1 && inputAxis(ZOOM_AXIS) > 0.5f && self->zoom >= 1.0f)
        || actionPressed(ACTION_BINOCULARS);
    if (toggle && controlledUnit() != nullptr && !isKind(controlledUnit(), 0x18)) {
        // not while state 46h lasts and the object at +40 of the HUD screens is busy (guess)
        if (!isKind(controlledUnit(), 0x46) || inGame()->screen40->candidates == 0) game::hudBinocularsUpdateZoom(self);
    }
    if (self->cameraMover == nullptr) return;
    if (self->raised != 1) {
        setVisible(self->overlay, false);
        enableLensFlare(false);
        return;
    }
    game::hudBinocularsStepInputAxes(&self->zoom, &self->targetZoom, self->stepSpeed, seconds, &self->stepFlag2C, &self->stepFlag2D, &self->stepFlag2E, 0);
    applyFieldOfView(self);
    setVisible(self->overlay, true);
    game::lensFlareUpdateFromCamera(ptr<void>(game::kLensFlare), seconds, self->zoom);
}

inline float clampAxis(float value) {
    if (value < -50.0f) return -50.0f;
    return value > 50.0f ? 50.0f : value;
}
inline float lookSensitivity() { return game::globalConfigGetSingleton<const GlobalConfig*>()->lookSensitivity; }

// turns the camera mover with the look axes; after the "look ahead" button it turns
// by itself to the part's own direction until the player moves an axis
inline void __fastcall turnMover(CameraMover* mover, uint8_t* turning, float seconds, float zoom) {
    constexpr uint32_t YAW_AXIS = 0x1584, PITCH_AXIS = 0x15B4;
    constexpr int32_t ACTION_LOOK_AHEAD = 0x75;
    if (mover == nullptr) return;
    const float yawInput = clampAxis(inputAxis(YAW_AXIS));
    const float pitchInput = clampAxis(inputAxis(PITCH_AXIS));
    const float step = seconds > 0.5f ? 0.5f : seconds;
    const float yawStep = step * -1.0f * zoom * yawInput * lookSensitivity();
    mover->yaw = game::mathAddWrappedAngle(mover->yaw, yawStep);
    const float pitchStep = step * 0.5f * zoom * pitchInput * lookSensitivity();
    game::hudBinocularsAddClampedPitch(mover, pitchStep);
    if (*turning == 0) {
        if (actionPressed(ACTION_LOOK_AHEAD)) *turning = 1;
        return;
    }
    float targetYaw = 0.0f, targetPitch = -0.17453293f;                           // 10 degrees down
    if (!isKind(controlledUnit(), 8) && !isKind(controlledUnit(), 0x18) && mover->value3F4 != 0) targetYaw = vcall<float, 0xC8>(controlledUnit());
    if (isKind(controlledUnit(), 0xE) || isKind(controlledUnit(), 0x18) || isKind(controlledUnit(), 0x10) || isKind(controlledUnit(), 8)) targetPitch = 0.0f;
    const bool playerTurns = yawInput > 0.5f || yawInput < -0.5f || pitchInput > 0.5f || pitchInput < -0.5f;
    if (!playerTurns) {
        const float maxTurn = seconds * 3.1415927f;
        if (!game::cameraMoverTurnTowardAngles(mover, targetYaw, maxTurn, targetPitch, maxTurn)) return;   // true = arrived
    }
    *turning = 0;
}

inline void __fastcall updateView(HudBinoculars* self, int /*edx*/, float seconds) {
    game::hudBinocularsUpdateRaise(self, seconds);
    game::hudBinocularsTurnMover(self->cameraMover, &self->turningToTarget, seconds, self->zoom);
}

}  // namespace gui::pick_counters
