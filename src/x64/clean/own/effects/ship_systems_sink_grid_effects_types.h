#pragma once
#include "../auto/auto_support.h"

namespace game::effects_ship_systems_sink_grid_effects {
#pragma pack(push, 1)
struct Matrix {
    float m[4][4];
};
struct EffectKind {
    s32 vtable;
    s32 references;
};
struct PointEffect {
    s32 vtable;
    s32 references;
    u8 unknown_8;
    u8 field_9;
};
struct GameSettings {
    u8 unknown_0[0x730];
    Ref<EffectKind> sinkEffect;
};
struct DeckPart {
    u8 unknown_0[0x1C];
    float height;
    u32 unknown_20;
};
struct ShipClass {
    u8 unknown_0[0xA0];
    float length;
    float width;
    u8 unknown_A8[0x484];
    Ref<DeckPart> deckParts;                                              // begin and end of a std::vector
    Ref<DeckPart> deckPartsEnd;
};
struct Entity {
    u8 unknown_0[0x3C];
    Ref<Entity> parent;
    u8 unknown_40[0x34];
    Matrix local;
    u8 unknown_B4[0x14];
    u8 worldIsFresh;
    u8 unknown_C9[0x3];
    Matrix world;
    u8 hasInverse;
    u8 unknown_10D[0x42B];
    Ref<ShipClass> shipClass;
};
struct ShipSystems {
    u8 unknown_0[0x1C];
    Ref<Entity> ship;
};
struct Game {
    u8 unknown_0[0x19EC];
    s32 effects;
};
#pragma pack(pop)
}
