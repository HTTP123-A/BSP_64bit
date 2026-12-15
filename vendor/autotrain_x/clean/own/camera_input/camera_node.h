// camera_node.h - the camera of the scene: place and turn come from the scene node, all that follows from them is computed when somebody asks and kept until the camera changes.
#pragma once
#include "../effects/particle_model.h"

namespace camera_input {
using namespace game;
using effects::SceneNode;
using effects::CountedObject;
using game::u8;
using game::u32;
using game::s32;

namespace calls {
constexpr u32 kViewOfCamera = 0xB6FCB0, kPerspective = 0xB642F0, kInverse = 0xB632D0, kInverseOfPose = 0xB63B30, kLookAt = 0xB63F10;
constexpr u32 kSetLocalPlace = 0xB6DAB0, kSetLocalMatrix = 0xB6DB10, kRenderer = 0xF8D394;
}  // namespace calls

struct CameraNode : SceneNode {
    enum Kept : u32 { kPlanes = 4, kProjection = 8, kViewProjection = 0x10, kInverse = 0x20, kBit80 = 0x80, kAxes = 0x100 };  // which results are kept; 0x80: ?
    static constexpr u32 kChangedWithLens = 2 | kPlanes | kProjection | kViewProjection | kInverse | kBit80;                  // 2: ?
    static constexpr u32 kChangedWithPlace = kPlanes | kViewProjection | kInverse | kBit80 | kAxes;
    u8 unknown14C[0x34];
    Counted<CountedObject> viewport;
    Ref<CountedObject> fog;
    u32 clearFlags;
    float clearDepth;
    u32 clearColour, clearStencil;
    s32 renderMode;
    u32 renderMask;                                                       // the bit of renderMode
    Vec3 target, direction;
    u8 unknown1B8[0xC];
    float fieldOfView, aspect;
    u8 unknown1CC[8];
    float nearest, farthest;
    u8 unknown1DC[4];
    Matrix lens, viewProjection, inverseViewProjection, projection;       // lens: without changes others make to projection
    u8 unknown2E0[0x10];
    u32 kept;
    u8 unknown2F4[0x148];
    Ref<void> depthScale;
    Vec3 up, right;                                                       // of the picture, with the horizon level

    bool hasToCompute(Kept what) { if (kept & what) return false; kept |= what; return true; }
    const Matrix& projectionMatrix();
    const Matrix& viewProjectionMatrix();
    const Matrix& inverseMatrix();
    void computeAxes();
    void setLens(float& part, float value) { part = value; kept &= ~kChangedWithLens; }
    void setProjection(const Matrix& m) { lens = projection = m; kept = (kept & ~(kChangedWithPlace & ~kAxes)) | kProjection; }
    void rememberWay();                                                   // after the node has moved
    void turnTo(Vec3 from);                                               // towards target
};
FIELD_AT(CameraNode, viewport, 0x180); FIELD_AT(CameraNode, target, 0x1A0); FIELD_AT(CameraNode, fieldOfView, 0x1C4); FIELD_AT(CameraNode, nearest, 0x1D4); FIELD_AT(CameraNode, lens, 0x1E0);
FIELD_AT(CameraNode, kept, 0x2F0); FIELD_AT(CameraNode, depthScale, 0x43C); FIELD_AT(CameraNode, right, 0x44C);
}  // namespace camera_input
