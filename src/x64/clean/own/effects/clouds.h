// clouds.h - clouds of many puffs: a CloudKind has the puffs (a puff = a soft round picture), a Cloud is one of it in the sky, the Sky holds all and the colours of the light.
#pragma once
#include "effect_parts.h"

namespace effects {
using GameText = String;                                                 // the game's text of 8 bytes: length and characters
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

struct CloudKind : CountedObject {                                        // the shell (exe layout, 0x90 bytes, class table D64860); the puffs it holds live in its owner (cloud_puffs.h)
    u32 unknown08;
    GameText name;
    Ref<Sky> sky;
    u32 unknown18;
    Array<Ref<Puff>> puffs;                                               // the owner holds the list once it has taken the kind over: these three words are then 0
    u8 unknown28[4];
    float radius;
    s32 spheres[3];                                                       // the game's own list of the spheres of the cloud system (items, count, room)
    float unknown3C;
    u8 unknown40[4];
    Vec3 lowest, highest;                                                 // corners of a box around all puffs
    u8 unknown5C[4];
    GameText texture;
    u32 material;                                                         // a counted object of the game: its address
    float unknown6C[6];                                                   // a box, as the exe's BC47D0 works it out; the table's function of the puff is given the part at +6C and the part at +84
    float unknown84[3];
};
FIELD_AT(CloudKind, sky, 0x14); FIELD_AT(CloudKind, puffs, 0x1C); FIELD_AT(CloudKind, radius, 0x2C); FIELD_AT(CloudKind, lowest, 0x44); FIELD_AT(CloudKind, highest, 0x50);
FIELD_AT(CloudKind, unknown6C, 0x6C); FIELD_AT(CloudKind, unknown84, 0x84); FIELD_AT(CloudKind, texture, 0x60); FIELD_AT(CloudKind, material, 0x68); static_assert(sizeof(CloudKind) == 0x90);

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
    float distanceFrom(Vec3 camera, Vec3 itsPlace) const { return std::max(lengthAsExe(camera - itsPlace) - kind->radius, 0.0f); }
    void light();
    void step(SceneNode* camera, float seconds);
private:
    void returnWhenUnseen(SceneNode* camera);
    void drift(const Sky& sky, float seconds);
    void setMaterial();
};
FIELD_AT(Cloud, kind, 0x184); FIELD_AT(Cloud, lastFront, 0x198); FIELD_AT(Cloud, corners, 0x1A8); FIELD_AT(Cloud, hasLight, 0x1B4); FIELD_AT(Cloud, scale, 0x1C8); FIELD_AT(Cloud, movesWithWind, 0x1E8);
}  // namespace effects
