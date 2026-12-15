#pragma once
#include <cstdint>
#include <cstddef>
#include <cstring>
namespace ultra::dyncap::clean {
struct GameAddress { uint32_t value; };
static_assert(sizeof(GameAddress) == 4);
template<class T> T Read(const void* address) {
    T value;
    std::memcpy(&value, address, sizeof value);
    return value;
}
inline uint8_t* Decode(const GameAddress* address) {
    return reinterpret_cast<uint8_t*>(uintptr_t(Read<GameAddress>(address).value));
}
#pragma pack(push, 1)
struct World {
    float dt;
    float gravity[3];
    int32_t mode;
    float w14;
    float biasFrac;
    float w1C;
    float warm;
    uint8_t unk_24[4];
    float maxDepth;
    uint32_t simCount;
    uint8_t unk_30[8];
    int32_t iterations;
    uint8_t unk_3C[164];
    GameAddress staticHead;
    uint8_t staticEnd;
    uint8_t unk_E5[287];
    GameAddress dynamicHead;
    uint8_t dynamicEnd;
    uint8_t unk_209[571];
    GameAddress scene;
};
static_assert(sizeof(World) == 1096);
static_assert(offsetof(World, dt) == 0x0);
static_assert(offsetof(World, gravity) == 0x4);
static_assert(offsetof(World, mode) == 0x10);
static_assert(offsetof(World, w14) == 0x14);
static_assert(offsetof(World, biasFrac) == 0x18);
static_assert(offsetof(World, w1C) == 0x1C);
static_assert(offsetof(World, warm) == 0x20);
static_assert(offsetof(World, maxDepth) == 0x28);
static_assert(offsetof(World, simCount) == 0x2C);
static_assert(offsetof(World, iterations) == 0x38);
static_assert(offsetof(World, staticHead) == 0xE0);
static_assert(offsetof(World, staticEnd) == 0xE4);
static_assert(offsetof(World, dynamicHead) == 0x204);
static_assert(offsetof(World, dynamicEnd) == 0x208);
static_assert(offsetof(World, scene) == 0x444);
struct Scene {
    uint8_t unk_00[176];
    GameAddress contacts;
};
static_assert(sizeof(Scene) == 180);
static_assert(offsetof(Scene, contacts) == 0xB0);
struct Contacts {
    uint8_t unk_00[236];
    GameAddress head;
    uint8_t end;
};
static_assert(sizeof(Contacts) == 241);
static_assert(offsetof(Contacts, head) == 0xEC);
static_assert(offsetof(Contacts, end) == 0xF0);
struct Manifold {
    float friction;
    float restitution;
    uint8_t points[192];
    int32_t count;
    uint32_t bodyA;
    uint32_t bodyB;
    int16_t mark;
    uint8_t unk_D6[6];
    GameAddress next;
};
static_assert(sizeof(Manifold) == 224);
static_assert(offsetof(Manifold, friction) == 0x0);
static_assert(offsetof(Manifold, restitution) == 0x4);
static_assert(offsetof(Manifold, points) == 0x8);
static_assert(offsetof(Manifold, count) == 0xC8);
static_assert(offsetof(Manifold, bodyA) == 0xCC);
static_assert(offsetof(Manifold, bodyB) == 0xD0);
static_assert(offsetof(Manifold, mark) == 0xD4);
static_assert(offsetof(Manifold, next) == 0xDC);
struct Body {
    uint8_t unk_00[4];
    GameAddress motion;
    float transform[12];
    float box[6];
    uint32_t flags;
    uint8_t unk_54[12];
    GameAddress proxy;
    uint8_t unk_64[4];
    GameAddress callback;
    uint8_t unk_6C[4];
    GameAddress firstShape;
    uint8_t unk_74[16];
    GameAddress next;
};
static_assert(sizeof(Body) == 136);
static_assert(offsetof(Body, motion) == 0x4);
static_assert(offsetof(Body, transform) == 0x8);
static_assert(offsetof(Body, box) == 0x38);
static_assert(offsetof(Body, flags) == 0x50);
static_assert(offsetof(Body, proxy) == 0x60);
static_assert(offsetof(Body, callback) == 0x68);
static_assert(offsetof(Body, firstShape) == 0x70);
static_assert(offsetof(Body, next) == 0x84);
struct Proxy {
    uint8_t unk_00[4];
    float low[3];
    float high[3];
};
static_assert(sizeof(Proxy) == 28);
static_assert(offsetof(Proxy, low) == 0x4);
static_assert(offsetof(Proxy, high) == 0x10);
struct Motion {
    float v[3];
    float w[3];
    float maxV;
    float maxW;
    float pv[3];
    float pw[3];
    float force[3];
    float torque[3];
    float invMass;
    float invILocal[3];
    float invIWorld[9];
    uint8_t unk_84[48];
    uint8_t confine;
    uint8_t unk_B5[3];
    float linDamp;
    float angDamp;
};
static_assert(sizeof(Motion) == 192);
static_assert(offsetof(Motion, v) == 0x0);
static_assert(offsetof(Motion, w) == 0xC);
static_assert(offsetof(Motion, maxV) == 0x18);
static_assert(offsetof(Motion, maxW) == 0x1C);
static_assert(offsetof(Motion, pv) == 0x20);
static_assert(offsetof(Motion, pw) == 0x2C);
static_assert(offsetof(Motion, force) == 0x38);
static_assert(offsetof(Motion, torque) == 0x44);
static_assert(offsetof(Motion, invMass) == 0x50);
static_assert(offsetof(Motion, invILocal) == 0x54);
static_assert(offsetof(Motion, invIWorld) == 0x60);
static_assert(offsetof(Motion, confine) == 0xB4);
static_assert(offsetof(Motion, linDamp) == 0xB8);
static_assert(offsetof(Motion, angDamp) == 0xBC);
struct Callback {
    uint8_t unk_00[4];
    uint32_t mask;
};
static_assert(sizeof(Callback) == 8);
static_assert(offsetof(Callback, mask) == 0x4);
struct Shape {
    uint8_t unk_00[8];
    uint32_t kind;
    uint8_t unk_0C[24];
    float restitution;
    float friction;
    uint32_t group;
    uint32_t mask;
    float transform[12];
    uint8_t unk_64[420];
    GameAddress next;
    uint8_t unk_20C[4];
    uint8_t parameters[32];
};
static_assert(sizeof(Shape) == 560);
static_assert(offsetof(Shape, kind) == 0x8);
static_assert(offsetof(Shape, restitution) == 0x24);
static_assert(offsetof(Shape, friction) == 0x28);
static_assert(offsetof(Shape, group) == 0x2C);
static_assert(offsetof(Shape, mask) == 0x30);
static_assert(offsetof(Shape, transform) == 0x34);
static_assert(offsetof(Shape, next) == 0x208);
static_assert(offsetof(Shape, parameters) == 0x210);
#pragma pack(pop)
}
