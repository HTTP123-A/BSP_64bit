#pragma once
#include "../auto/auto_containers.h"

namespace game::h795ee0 {
#pragma pack(push, 1)
struct Matrix {
    float m[4][4];
};
struct Entity {
    u8 unknown_0[0xC8];
    u8 worldIsFresh;
    u8 unknown_C9[0x3];
    Matrix world;
    u8 hasInverse;
    u8 unknown_10D[0x3];
    Matrix inverse;
};
struct View {
    u8 unknown_0[0x384];
    float gunRho;
    float gunTheta;
    u8 unknown_38C[0x38];
    float rho;
    float theta;
    u8 unknown_3CC[0x18];
    float wantedRho;
    union {
        float wantedTheta;
        s32 field_3E8;
    };
};
struct AimPoint {
    u8 unknown_0[0x25];
    u8 isChanged;
    u8 unknown_26[0xE];
    Vec3 place;
    Vec3 oldPlace;
    u8 unknown_4C[0xC];
    Vec3 up;
    Vec3 oldUp;
};
struct GameCamera {
    u8 unknown_0[0x1C];
    Ref<Entity> entity;
    Ref<AimPoint> aimPoint;
    u8 unknown_24[0x1C];
    Vec3 position;
    u8 unknown_4C[0x18];
    Vec3 up;
    u8 unknown_70[0xC];
    Matrix world;
    u8 isChanged;
    u8 unknown_BD[0xF];
    float field_CC;
};
struct CameraKey {
    float time;
    float angle;
};
struct GameCameraModifier {
    u8 unknown_0[0x4];
    Ref<GameCamera> camera;
    Ref<View> view;
    float lastTime;
    float thetaLinear;
    float rhoLinear;
    Vector<CameraKey> thetaKeys;
    Vector<CameraKey> rhoKeys;
    u8 unknown_38[0x14];
    Ref<Entity> target;
    u8 unknown_50[0x28];
    u8 setsAngles;
};
#pragma pack(pop)
}
