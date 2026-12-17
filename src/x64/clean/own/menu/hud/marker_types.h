// marker_types.h - units as the HUD sees them, and the sets of widgets that mark them.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../menu.h"
#include "../../shared/limits.h"

namespace menu {
enum Kind : s32 { kMoves = 6, kSubmarine = 8, kPlane = 15, kCanBeOut = 27, kBuilding = 28 };
struct UnitClass { GAP(0, A0); float length, width, height; };
struct Unit {
    u32 table; GAP(4, 54);
    s32 party; GAP(58, 5C);
    u8 isAlive, unknown5D, unknown5E, unknown5F, unknown60, gap61[0x67];
    u8 isPoseFresh, gapC9[3];
    Vec3 right; float unknownD8; Vec3 up; float unknownE8; Vec3 forward; float unknownF8; Vec3 place; float unknown108;
    GAP(10C, 538);
    Ref<UnitClass> unitClass;
    GAP(53C, 720);
    u8 isOut; GAP(721, 9D4);
    u32 squadron;
};
AT_OFFSET(Unit, isPoseFresh, 0xC8); AT_OFFSET(Unit, place, 0xFC); AT_OFFSET(Unit, unitClass, 0x538); AT_OFFSET(Unit, squadron, 0x9D4);
inline bool is(const Unit* unit, Kind kind) { return callVirtual<bool>(unit, 23, {kind}); }
inline const Unit* posed(const Unit* unit) { if (!unit->isPoseFresh) callVia<u32>(k3_00414DB0, game::exe::fn::entity::refreshWorld, unit); return unit; }
inline const Vec3& placeOfUnit(const Unit* unit) { return posed(unit)->place; }
inline const Unit* partyOf(const Unit* unit) { return callVirtual<const Unit*>(unit, 80); }                       // the unit that counts for names and health

struct Marker;                                                            // a set of widgets for one unit
struct Markers {
    GAP(0, 1C);
    Ref<Unit> chosen; GAP(20, 24);
    Ref<Unit> lead; GAP(28, 2C);
    float unknown2C; GAP(30, 34);
    Vector<Ref<Unit>> shown; GAP(44, 4C);
    Vector<Ref<Marker>> markers; GAP(5C, 7C);
    s32 used; GAP(80, 88);
    float leastSize;
    Ref<Widget> page;
};
AT_OFFSET(Markers, lead, 0x24); AT_OFFSET(Markers, shown, 0x34); AT_OFFSET(Markers, markers, 0x4C); AT_OFFSET(Markers, used, 0x7C); AT_OFFSET(Markers, page, 0x8C);
struct Marker {
    u32 table;
    u8 isPlain, isPoint, gap6[2];
    Ref<Widget> closeParts[game::limits::kMarkerColours][4];              // the four corners in each colour
    Ref<Widget> health, healthBack, type, building, device, distance, side;
};
AT_OFFSET(Marker, health, 0x68); static_assert(sizeof(Marker) == 0x84);
}  // namespace menu
