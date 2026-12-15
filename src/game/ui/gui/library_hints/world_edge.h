// world_edge.h - world edge and movie camera
#pragma once
#include "../gui_common.h"

namespace gui::library_hints {

// ---------------------------------------------------------------- world edge and movie camera
struct WorldBounds {                 // inside the game object
    uint8_t unknown0000[0x711C];
    float lowX;                      // +711C
    uint8_t unknown7120[4];
    float highZ;                     // +7124
    float highX;                     // +7128
    uint8_t unknown712C[4];
    float lowZ;                      // +7130
};
static_assert(offsetof(WorldBounds, lowX) == 0x711C && offsetof(WorldBounds, highZ) == 0x7124 && offsetof(WorldBounds, highX) == 0x7128 && offsetof(WorldBounds, lowZ) == 0x7130);

// closer than `margin` to the edge of the map, or outside
inline bool __fastcall nearWorldEdge(const WorldBounds* self, int /*edx*/, const Vec3* position, float margin) {
    const float x = position->x;
    if (x < margin + self->lowX || x > self->highX - margin) return true;
    const float z = position->z;
    return z > self->highZ - margin || z < self->lowZ + margin;
}

struct AngleRange { float from, to; };                     // from > to: the range goes through +-180 degrees
struct CameraAngleWindow { AngleRange heading, pitch; };   // which is which: guess

inline float wrappedDifference(float a, float b) { return game::mathSubtractWrappedAngle(a, b); }

// an angle outside the range goes to the nearer end
inline void clampAngle(const AngleRange* range, float* angle) {
    const float from = range->from, to = range->to, now = *angle;
    const bool outside = from <= to ? (now < from || now > to) : (now < from && now > to);
    if (!outside) return;
    const float toFrom = absolute(wrappedDifference(now, from));
    const float toEnd = absolute(wrappedDifference(*angle, range->to));
    *angle = toEnd > toFrom ? range->from : range->to;
}

// keeps the camera's two angles inside the window
inline void __fastcall clampToAngleWindow(const CameraAngleWindow* self, int /*edx*/, float* heading, float* pitch) {
    clampAngle(&self->heading, heading);
    clampAngle(&self->pitch, pitch);
}

struct CameraSteering {
    uint8_t unknown00[0x34];
    float topSpeed;                  // +34
    uint8_t unknown38[0x14];
    float acceleration;              // +4C
};
static_assert(offsetof(CameraSteering, topSpeed) == 0x34 && offsetof(CameraSteering, acceleration) == 0x4C);

struct MovieCamera {
    uint8_t unknown000[0x170];
    uint32_t motionPart;             // +170: sub-object with its own vtable
    uint8_t unknown174[0x22C];
    Vec3 velocity;                   // +3A0
    Vec3 acceleration;               // +3AC: summed up during a frame
    Vec3 carrierVelocity;            // +3B8: of the thing the camera follows (guess)
    uint8_t unknown3C4[8];
    float turning[4];                // +3CC: of the rotation, set to 0 with the rest (guess)
    uint8_t unknown3DC[0xF4];
    Ptr32<CameraSteering> steering;  // +4D0
};
static_assert(offsetof(MovieCamera, motionPart) == 0x170 && offsetof(MovieCamera, velocity) == 0x3A0 && offsetof(MovieCamera, acceleration) == 0x3AC);
static_assert(offsetof(MovieCamera, carrierVelocity) == 0x3B8 && offsetof(MovieCamera, turning) == 0x3CC && offsetof(MovieCamera, steering) == 0x4D0);

// the camera stands still
inline void __fastcall resetCameraMotion(MovieCamera* self, int /*edx*/) {
    self->acceleration = {0.0f, 0.0f, 0.0f};
    self->velocity = {0.0f, 0.0f, 0.0f};
    for (float& part : self->turning) part = 0.0f;
    vcall<void, 0x0C>(&self->motionPart);
}

// vector of the given length in the direction of `direction`
inline const Vec3* scaleToLength(Vec3* out, const Vec3* direction, float length) { return game::vector3fScaleToLength(out, direction, length); }
inline Vec3 difference(const Vec3& a, const Vec3& b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline float lengthOf(const Vec3& v) {
    const float squared = v.x * v.x + v.y * v.y + v.z * v.z;
    return squared > 1e-10 ? static_cast<float>(squareRoot(squared)) : 0.0f;
}

// accelerates the camera towards the velocity the input asks for; `fullInput` = input length that means top speed
inline void __fastcall steerCameraPosition(MovieCamera* self, int /*edx*/, float inputX, float inputY, float inputZ, float fullInput, bool gentle) {
    const Vec3 input = {inputX, inputY, inputZ};
    const float inputLength = lengthOf(input);
    const float used = inputLength > fullInput ? fullInput : inputLength;
    const CameraSteering* const steering = self->steering;
    Vec3 wanted;
    scaleToLength(&wanted, &input, steering->topSpeed / fullInput * used);

    const Vec3 ownVelocity = difference(self->velocity, self->carrierVelocity);
    const Vec3 missing = difference(wanted, ownVelocity);
    const float fullPowerFrom = steering->acceleration * 0.05f;   // less missing speed than this = less than full acceleration
    float power = lengthOf(missing) / fullPowerFrom;
    if (power > 1.0f) power = 1.0f;
    if (gentle) power = power * power;
    Vec3 scratch;
    const Vec3* const push = scaleToLength(&scratch, &missing, steering->acceleration * power);
    self->acceleration.x += push->x;
    self->acceleration.y += push->y;
    self->acceleration.z += push->z;
}

}  // namespace gui::library_hints
