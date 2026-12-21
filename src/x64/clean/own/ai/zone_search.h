#pragma once
#include "ship_navigation.h"
#include "own/shared/handles.h"
// The forbidden zones near a ship: the part of their outlines inside a box, kept until the ship leaves the box. Three for each ship, with owners of their own.
namespace game::ai {
struct ZoneLines { u32 first; s32 depth; };                                  // of the game's zones: the first piece of outline (the zones own the pieces' form, the list frees them), and for which depth
struct ZoneSearchShell {
    u8 isOn, unknown01[3];
    Box box;
    s32 depth;
    ZoneLines lines;
};
static_assert(sizeof(ZoneSearchShell) * 3 == sizeof(ShipBrain::shellZones));
struct ZoneSearch {
    u8 isOn;
    Box box;
    s32 depth;                                                               // that was asked for; -1 = look again
    ZoneLines lines;
};
enum ZoneUse : s32 { kZonesNear, kZonesAhead, kZonesOfGroup, kZoneUses };    // round the ship; on its heading; for the depth of the whole formation
struct ZoneQuery { Point centre, half; s32 depth; };

ZoneSearchShell* zoneShellOf(const void* navigation, ZoneUse use);
ZoneSearch& zoneSearchOf(const void* shell);
inline ZoneSearch& zonesOf(const void* navigation, ZoneUse use) { return zoneSearchOf(zoneShellOf(navigation, use)); }
void startZones(void* navigation);
void endZones(void* navigation);                                             // the pieces go back to the game, too
}  // namespace game::ai
