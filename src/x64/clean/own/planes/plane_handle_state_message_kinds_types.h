#pragma once
#include "../auto/auto_support.h"

namespace game::planes_plane_handle_state_message_kinds {
#pragma pack(push, 1)
struct PlaneDebrisSpawner;
struct PlaneDebris;
struct Node { u8 unknown_0[0x5C]; u8 flags; u8 unknown_5D[0x93]; u8 world[0x40]; };          // flags 2: the world matrix is fresh
struct NodeList {
    u32 unknown_0;
    s32 first, last, end;
    u32 size() const { return first != 0 ? (last - first) >> 2 : 0; }
};
struct Box24 { u8 bytes[0x18]; };
struct Effect { u8 unknown_0[0x9]; u8 isOwn; };
struct Model { u8 unknown_0[0x160]; Ref<Node> root; };
struct Wheels { u8 unknown_0[0x38]; u32 areOnGround; };                   // its table of virtual functions
struct Options { u8 unknown_0[0x4AC]; u8 movedActive; };
struct Session {
    u8 unknown_0[0x19CC];
    Ref<Options> options;
    u8 unknown_19D0[0x1C];
    s32 effectRoot;
    u8 unknown_19F0[0x5F4];
    s32 role;                                                             // 2: a client
    u8 unknown_1FE8[0x1E8];
    Ref<PlaneDebrisSpawner> debrisSpawner;
};
struct StateMessage {
    u8 unknown_0[0x20];
    float health;
    union { s32 engine; u8 rightWing; };
};
struct Plane {
    u8 unknown_0[0x5D];
    u8 dead;
    u8 removed;
    u8 unknown_5F[0x69];
    u8 poseIsFresh;
    u8 unknown_C9[0x37];
    float height;
    u8 unknown_104[0x25C];
    Ref<Model> model;
    u8 unknown_364[0x140];
    Ref<Node> root;
    u8 unknown_4A8[0x90];
    s32 planeClass;
    u8 unknown_53C[0x1F0];
    Ref<Wheels> wheels;
    u8 unknown_730[0x239];
    u8 field_969;
    u8 unknown_96A[0x7E];
    float field_9E8;
    u8 unknown_9EC[0x224];
    float health;
    u8 unknown_C14[0x22];
    u8 wingLost, rightWingLost, leftWingLost, enginesStopped, wreckReported;
    u8 unknown_C3B[0x11];
    Ref<PlaneDebris> debris;
    u8 unknown_C50[0x18];
    float bank;
    u8 unknown_C6C[0x2C];
    u32 engines;                                                          // list of engines
};
static_assert(sizeof(Plane) == 0xC9C);
#pragma pack(pop)
}
