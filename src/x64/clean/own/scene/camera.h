// camera.h - the camera: a node that looks along its front. What follows from place and angle is worked out when it is asked for.
#pragma once
#include "own/camera_input/lens.h"
#include "nodes.h"

namespace game {
struct Plane { Vec3 normal; float distance; };                            // a point p is inside when normal * p >= distance
struct PlaneSet {
    struct Entry { Plane plane; u32 group; } entries[16];
    s32 count;
};
static_assert(sizeof(PlaneSet) == 0x144);
struct Camera : SceneNode {
    u8 h[4];                                                              // the first is 1
    float unused178;
    u8 clearsScreen;
    u8 i[3];
    Counted<CountedObject> viewport, fog;
    u32 clearWhat;
    float clearDepth;
    u32 clearColour, clearStencil;
    u32 kind, kindBit;                                                    // kShadowCamera ...; the bit is compared with SceneNode::shownTo
    Vec3 target, direction, unused1B8;
    float angle, ratio;                                                   // up and down, in radians; width : height
    float unused1CC[2];
    float nearest, farthest;
    float unused1DC;
    Matrix givenProjection, viewProjection, unused260, projection;
    Plane clip;
    u32 known;                                                            // kPlanesKnown ...
    PlaneSet planes;
    Counted<SceneNode> follows;
    Ref<float> depthScale;
    float unused440[6];
};
static_assert(offsetof(Camera, viewport) == 0x180 && offsetof(Camera, kind) == 0x198 && offsetof(Camera, target) == 0x1A0 && offsetof(Camera, angle) == 0x1C4);
static_assert(offsetof(Camera, nearest) == 0x1D4 && offsetof(Camera, viewProjection) == 0x220 && offsetof(Camera, projection) == 0x2A0 && offsetof(Camera, known) == 0x2F0);
static_assert(offsetof(Camera, planes) == 0x2F4 && offsetof(Camera, follows) == 0x438 && sizeof(Camera) == 0x458);
enum CameraKind : u32 { kShadowCamera = 2, kOtherShadowCamera = 7 };
enum CameraKnown : u32 { kPlanesKnown = 4, kProjectionKnown = 8, kViewKnown = 0x10, kAfterProjection = 0xBE, kAfterGivenProjection = 0xB4, kAfterPlace = 0x1B4 };
inline bool isShadowCamera(const Camera* c) { return c->kind == kShadowCamera || c->kind == kOtherShadowCamera; }

// another range of sight for as long as this lives; cameras of shadows keep theirs
class Sight {
public:
    Sight(Camera* camera, float nearest, float farthest) : camera_(isShadowCamera(camera) ? nullptr : camera) {
        if (!camera_) return;
        before_[0] = optics::camera(camera).nearest;
        before_[1] = optics::camera(camera).farthest;
        set(nearest, farthest);
    }
    ~Sight() { if (camera_) set(before_[0], before_[1]); }
    Sight(const Sight&) = delete;
    Sight& operator=(const Sight&) = delete;
private:
    void set(float nearest, float farthest) {
        camera_->known &= ~kAfterProjection;
        camera_->nearest = optics::camera(camera_).nearest = nearest;
        camera_->farthest = optics::camera(camera_).farthest = farthest;
    }
    Camera* camera_;
    float before_[2];
};
}  // namespace game
