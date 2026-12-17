#pragma once
#include "../auto/auto_support.h"

namespace game::camera_input_mov_cam_extrapolate_frame {
#pragma pack(push, 1)
struct Matrix {
    float m[4][4];
};
struct Angles {
    float pitch;
    float yaw;
};
struct Entity;
struct Camera;
struct CameraPath;
struct InputActions;
struct SceneNode {
    u8 unknown_0[0x44];
    Ref<SceneNode> nextSibling;
};
struct InputState {
    struct Action {
        u8 unknown_0[0x24];
        float value;
        u8 unknown_28[0x8];
    } actions[140];
};
struct InputManager {
    u8 unknown_0[0x4];
    Ref<InputState> state;
};
struct MovCamSettings {
    u8 unknown_0[0x34];
    float pathSpeed;
};
struct MovCam {
    u8 unknown_0[0x48];
    Ref<SceneNode> firstChild;
    u8 unknown_4C[0x28];
    Matrix local;
    u8 unknown_B4[0x14];
    u8 worldIsFresh;
    u8 unknown_C9[0x43];
    u8 hasInverse;
    u8 unknown_10D[0xAF];
    Ref<Camera> camera;
    u8 unknown_1C0[0x1C4];
    s32 mode;
    u8 unknown_388[0x4];
    Ref<Entity> carrier;
    Ref<Entity> target;
    Vec3 position;
    Vec3 speed;
    u8 unknown_3AC[0x18];
    Angles angles;
    Angles angleSpeed;
    u8 unknown_3D4[0x10];
    s32 isFollowing;
    u8 unknown_3E8[0x38];
    Matrix shake;
    float zoom;
    Ref<CameraPath> path;
    float pathPlace;
    float pathStart;
    u8 unknown_470[0x4];
    s32 isPathOwn;
    u8 unknown_478[0x40];
    Vec3 targetPoint;
    Vec3 carrierPoint;
    Ref<MovCamSettings> settings;
    u8 unknown_4D4[0xC];
    Vec3 oldPosition;                                                     // of the last logic step
    Angles oldAngles;
    float oldZoom;
    u8 unknown_4F8[0x4];
    float pathEnd;
    u8 unknown_500[0x14];
    float zoomSpeed;
    u8 unknown_518[0x4];
    u8 wasPressed[4];
    float axes[5];
    u8 wasPressed2[3];
};
#pragma pack(pop)
}
