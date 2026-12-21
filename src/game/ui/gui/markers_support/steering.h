#ifdef X64_PORT
#include "own/camera_input/lens.h"
#endif
// steering.h - damage direction, steering from the HUD
#pragma once
#include "../gui_common.h"
#include "markers.h"

namespace gui::markers_support {

// ---------------------------------------------------------------- damage direction
// four widgets around the crosshair that light up and fade
struct QuadFade {
    Ptr32<GuiWidget> widget[4];
    float level[4];              // +10: above, below, left, right (from use, not proven); drawn with at most 1
    uint32_t active;             // +20: 0 = all levels are dropped
};
static_assert(offsetof(QuadFade, level) == 0x10 && offsetof(QuadFade, active) == 0x20);

inline void __fastcall updateQuadFade(QuadFade* self, int /*edx*/, float dt) {
    if (self->widget[0] == nullptr) return;
    if (self->active == 0) {
        for (float& level : self->level) level = 0.0f;
    }
    const float remaining = 1.0f - dt * 4.0f;
    for (float& level : self->level) level = level * remaining;
    for (int i = 0; i < 4; ++i) {
        const float level = self->level[i];
        const bool hidden = 0.05f > level;
        if (!hidden) setAlpha(self->widget[i], level > 1.0f ? 1.0f : level);
        setVisible(self->widget[i], hidden ? 0 : 1);
    }
}

// a hit came from a world position: lights the widget of that side when it lies outside the view
inline void __fastcall registerDamageDirection(QuadFade* self, int /*edx*/, const Vec3* source) {
    const Matrix4* const toCamera = game::nodeGetInverseWorldMatrix<const Matrix4*>(theGame()->cameraNode);
    Vec3 inCamera;
    game::vector3fTransformAffinePoint<void*>(source, &inCamera, toCamera);
    Vec3 direction = inCamera;
    game::geometryNormalizeVectorWithFloor(&direction);
    const float sine = -1.0f > direction.y ? -1.0f : direction.y > 1.0f ? 1.0f : direction.y;
    const float pitch = game::geometryAsinClamped(sine);
    const float yaw = static_cast<float>(arcTangent2(direction.x, direction.z));

    const auto absolute = [](float v) { return v < 0.0f ? -v : v; };
    const float lit = 1.5f;
#ifdef X64_PORT
    const float halfView = optics::camera(theGame()->cameraNode.operator->()).angle * 0.5f;
#else
    const float halfView = theGame()->cameraNode->fieldOfView * 0.5f;
#endif
    if (absolute(pitch) > absolute(yaw)) {
        if (pitch > halfView) self->level[0] = lit;
        else if (-halfView > pitch) self->level[1] = lit;
    } else {
        if (yaw > halfView) self->level[3] = lit;
        else if (-halfView > yaw) self->level[2] = lit;
    }
}

// ---------------------------------------------------------------- steering from the HUD
struct InputAction {
    uint8_t unknown00;
    uint8_t flag01;
    uint8_t unknown02[0x22];
    float value;                 // +24
    uint8_t unknown28[8];
};
static_assert(offsetof(InputAction, value) == 0x24 && sizeof(InputAction) == 0x30);
struct InputState {
    uint8_t unknown0000[0x1B90];
    InputAction rudder;          // +1B90
    InputAction throttle;        // +1BC0
};
static_assert(offsetof(InputState, rudder) == 0x1B90 && offsetof(InputState, throttle) == 0x1BC0);
inline InputState* inputState() { return reinterpret_cast<InputState*>(const_cast<uint8_t*>(actionTable())); }

struct HudUnitOrder {
    uint8_t unknown00[0x1C];
    Ptr32<Unit> unit;     // +1C
    uint8_t unknown20[4];
    float rudder;                // +24
    float throttle;              // +28
    uint8_t unknown2C[4];
    uint8_t rudderHeld;          // +30: an absolute rudder that still stands where it was (+34h) does not take the helm
    uint8_t unknown31[3];
    float heldRudder;            // +34
};
static_assert(offsetof(HudUnitOrder, unit) == 0x1C && offsetof(HudUnitOrder, rudder) == 0x24);
static_assert(offsetof(HudUnitOrder, rudderHeld) == 0x30 && offsetof(HudUnitOrder, heldRudder) == 0x34);

inline void clampInPlace(float* value, float low, float high) { game::mathClampInPlace(value, &low, &high); }
// floor of the library, written out: the x64 build cannot call it
inline float roundDown(float value) {
    if (!(value > -8388608.0f && value < 8388608.0f) || value == 0.0f) return value;    // from 2^23 on a float has no fraction; -0 stays -0
    const float whole = static_cast<float>(static_cast<int32_t>(value));
    return whole > value ? whole - 1.0f : whole;
}

// rudder and throttle of the player; moving them takes the helm (role 1)
inline void __fastcall updateIntegratedControls(HudUnitOrder* self, int /*edx*/, float dt) {
    const auto absolute = [](float v) { return v > 0.0f ? v : -0.0f - v; };
    if (self->unit->integratedControls != 0) {
        const float throttleInput = inputState()->throttle.value;
        const float rudderInput = inputState()->rudder.value;
        const bool forced = game::inputActionAnyBindingForcesUnitScale(&inputState()->rudder);
        const bool devicePosition = game::inputActionHasDeviceQuery1C(&inputState()->rudder) || forced;   // HasDeviceQuery1C: the device gives a position, not a direction

        bool rudderMoved = false;
        if (!forced) rudderMoved = absolute(rudderInput) > 0.1f;
        else if (self->rudderHeld == 0) rudderMoved = true;
        else if (self->heldRudder != rudderInput) self->rudderHeld = 0;

        if ((absolute(throttleInput) > 0.1f || rudderMoved) && self->unit->value1130 == 0 && isLocalRole(self->unit, 0) && !isLocalRole(self->unit, 1)) {
            sendRoleTransfer(self->unit, 2, 1);
            self->throttle = self->unit->throttleOrder;
            self->rudder = self->unit->rudderOrder;
        }
        if (isLocalRole(self->unit, 1)) {
            if (!devicePosition) self->rudder = self->rudder - rudderInput * dt;
            else if (inputState()->rudder.flag01 != 0) self->rudder = 0.0f >= rudderInput ? -0.0f - rudderInput : -rudderInput * 0.5f;
            clampInPlace(&self->rudder, -0.5f, 1.0f);
            self->throttle = self->throttle - throttleInput * dt;
            clampInPlace(&self->throttle, -1.0f, 1.0f);

            // the order goes out in steps: throttle in sixths, rudder in quarters
            const float sixth = 0.16666667f, almostHalf = 0.49f;
            const float throttleOrder = roundDown(self->throttle / sixth + almostHalf) * sixth;
            const float rudderOrder = roundDown(self->rudder * 4.0f + almostHalf) * 0.25f;
            game::unitInstanceIssueOrder(self->unit, rudderOrder, throttleOrder, 0);
        }
    }
    if (isLocalRole(self->unit, 1) && theGame()->flag19C4 != 0) sendRoleTransfer(self->unit, 2, 0);
}

}  // namespace gui::markers_support
