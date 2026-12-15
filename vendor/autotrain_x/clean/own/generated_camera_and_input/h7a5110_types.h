#pragma once
#include "../auto/auto_support.h"

namespace game::h7a5110 {
#pragma pack(push, 1)
struct Matrix {
    float m[4][4];
};
struct Angles {
    float pitch;
    float yaw;
};
struct VehicleCameras {
    s32 unknown_0;
    s32 count;
};
struct VehicleCamera {
    String name;
    Matrix place;
};
struct VehicleClass {
    u8 unknown_0[0xA0];
    float size;
    u8 unknown_A4[0x18];
    Ref<VehicleCameras> cameras;
};
struct Entity {
    u8 unknown_0[0xC8];
    u8 worldIsFresh;
    u8 unknown_C9[0x3];
    Matrix world;
    u8 unknown_10C[0x42C];
    Ref<VehicleClass> vehicleClass;
};
struct PlayerCamera {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0x93];
    Matrix world;
};
struct Weather;
struct Game {
    u8 unknown_0[0x19FC];
    Ref<PlayerCamera> playerCamera;
    u8 unknown_1A00[0x7C4];
    Ref<Weather> weather;
};
struct Tuning {
    u8 unknown_0[0x5C];
    float orbitHeight;
};
struct GameLibrary {
    u8 unknown_0[0x98];
    Ref<Tuning> tuning;
};
struct MovCamSettings {
    u8 unknown_0[0x54];
    float lead;
    u8 unknown_58[0xC];
    s32 cameraIndices[3];                                                 // map: entity -> the camera used last
    s32 cameraAngles[3];                                                  // map: entity -> the angles of each camera
};
struct CameraRef {
    u8 unknown_0[0x18];
    Vec3 point;
    float field_24;
};
struct Camera;
struct CameraPath;
struct MovCam {
    u8 unknown_0[0x74];
    Matrix local;
    u8 unknown_B4[0xBC];
    s32 mover;                                                            // the second base class, with its own virtual functions
    u8 unknown_174[0x48];
    Ref<Camera> camera;
    u8 unknown_1C0[0x1C4];
    s32 mode;
    s32 cameraIndex;
    Ref<Entity> carrier;
    Ref<Entity> target;
    Vec3 position;
    Vec3 speed;
    Vec3 push;
    u8 unknown_3B8[0xC];
    Angles angles;
    Angles angleSpeed;
    Angles anglePush;
    u8 unknown_3DC[0x8];
    Ref<Entity> followed;
    float field_3E8;
    u8 unknown_3EC[0x4];
    CameraRef orbit;
    Angles orbitAngles;
    Matrix shake;
    float zoom;
    Ref<CameraPath> path;
    float pathPlace;
    u8 unknown_46C[0x8];
    s32 isPathOwn;
    u8 unknown_478[0x10];
    float orbitDistance;
    float orbitHeight;
    u8 field_490;
    u8 unknown_491[0x23];
    u8 field_4B4;
    u8 unknown_4B5[0x1B];
    Ref<MovCamSettings> settings;
};
static_assert(offsetof(MovCam, settings) == 0x4D0 && offsetof(MovCam, shake) == 0x420 && offsetof(MovCam, followed) == 0x3E4);
#pragma pack(pop)
}
