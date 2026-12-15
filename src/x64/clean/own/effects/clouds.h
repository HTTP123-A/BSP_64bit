// clouds.h - clouds of many puffs: a CloudKind has the puffs (a puff = a soft round picture), a Cloud is one of it in the sky, the Sky holds all and the colours of the light.
#pragma once
#include "effect_parts.h"

namespace effects {
struct Colour4 { float red, green, blue, alpha; };
struct Puff {
    static constexpr int kWrite = 2;                                      // (corners, , )
    u32 table;
    s32 users;
    s32 number;                                                           // its place in the vertex buffer
    Vec3 place;
    float angle, size;
    float light[2];                                                       // how much gets through the puffs before it: of the sun, from below
    float shade[2];
    u8 opacity, unknown31[3];
    float distance;                                                       // for sorting
};
FIELD_AT(Puff, light, 0x20); FIELD_AT(Puff, distance, 0x34); static_assert(sizeof(Puff) == 0x38);
struct PuffCorner { Vec3 place; u32 colour; float x, y, u, v; };          // x, y: from the middle of the puff, on the screen
static_assert(sizeof(PuffCorner) == 0x20);

struct Atmosphere { u8 unknown00[0x2C]; Vec3 wind; float windSpeed; };
struct SunLight { u8 unknown000[0x1E0]; Vec3 direction; };
struct Cloud;
struct Sky {
    u8 unknown00[8];
    Ref<Atmosphere> atmosphere;
    u8 unknown0C[0xC];
    Array<Ref<Cloud>> clouds;
    u8 unknown24[0xC];
    Ref<SceneNode> nodes;                                                 // above all clouds ?
    float unknown34;
    Vec3 axes[3];                                                         // ? the last two: to the right and up on the screen
    float unknown5C;
    Colour4 shadowColour, ambientColour, sunColour;                       // ? "cColor02", "cCloudAmbientColor", "cColor01"
    u32 unknown90;
    Ref<SunLight> sun;
    u8 isShown, hasWind;
    void step(SceneNode* camera, float seconds);
};
FIELD_AT(Sky, clouds, 0x18); FIELD_AT(Sky, axes, 0x38); FIELD_AT(Sky, shadowColour, 0x60); FIELD_AT(Sky, sun, 0x94);

struct CloudKind : CountedObject {
    u32 unknown08;
    String name;
    Ref<Sky> sky;
    u32 unknown18;
    Array<Ref<Puff>> puffs;
    u8 unknown28[4];
    float radius;
    u8 unknown30[0x14];
    Vec3 lowest, highest;                                                 // corners of a box around all puffs
    void addPuff(Vec3 place, float angle, float size);                    // not where one is already
    void sortFrom(Vec3 way);                                              // the farthest first, seen from outside in this direction
    float computeLight(int which, Vec3 toLight, float density, float blur);                                                  // answers how bright it is on the whole
private:
    float lightThrough(s32 puff, float density, const Matrix& view) const;
    void blurLight(int which, float blur);
};
FIELD_AT(CloudKind, sky, 0x14); FIELD_AT(CloudKind, puffs, 0x1C); FIELD_AT(CloudKind, radius, 0x2C); FIELD_AT(CloudKind, lowest, 0x44); FIELD_AT(CloudKind, highest, 0x50);

struct Cloud : SceneNode {
    static constexpr int kSort = 23;
    u8 unknown14C[0x38];
    Ref<CloudKind> kind;
    u32 unknown188;
    Vec3 lastCamera, lastFront;                                           // when the puffs were sorted
    u32 unknown1A4;
    Ref<void> corners;                                                    // vertex buffer
    float brightness[2];
    u8 hasLight, unknown1B5[3];
    Vec3 drifted;                                                         // by the wind
    float opacity;
    float scale[4], alpha[4];
    u8 movesWithWind;
    Vec3 place() const { return world().place.v; }
    float distanceFrom(Vec3 camera, Vec3 itsPlace) const { return std::max(length(camera - itsPlace) - kind->radius, 0.0f); }
    void light();
    void step(SceneNode* camera, float seconds);
private:
    void returnWhenUnseen(Vec3 camera);
    void drift(const Sky& sky, float seconds);
    void setMaterial();
};
FIELD_AT(Cloud, kind, 0x184); FIELD_AT(Cloud, lastFront, 0x198); FIELD_AT(Cloud, corners, 0x1A8); FIELD_AT(Cloud, hasLight, 0x1B4); FIELD_AT(Cloud, scale, 0x1C8); FIELD_AT(Cloud, movesWithWind, 0x1E8);
}  // namespace effects
