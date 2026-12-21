// neighbour.h - a ship near the one that the computer steers, as its captain sees it: a box where it is, a box where it will be when they meet, and on which side to pass it.
// 64-bit owners. The game's object stays a shell: its first 18h bytes are the watch on the ship (the game takes the ship out when that ends).
#pragma once
#include "driver_state.h"
#include "own/shared/handles.h"
#include <array>

namespace game::native64 { struct Check; }

namespace game::ai {
struct Ship;
struct WatchBox {
    Point centre, along, across;                                             // the two directions have length 1
    float halfAlong, halfAcross, heading;                                    // metres, radians
};
static_assert(sizeof(WatchBox) == 0x24);
enum PassSide : s32 { kNoSide = 0, kPassLeft = 1, kPassRight = 2 };          // ? which is which
enum Crossing : s32 { kNotCrossing = 0, kWePassFirst = 1, kItPassesFirst = 2 };                                          // ?
constexpr s32 kMostNeighbours = 128;

struct Neighbour {
    WatchBox now{}, soon{};
    u8 isClear = 1, isIgnored = 0;                                           // nothing to steer round; ? its side is not one to keep off
    float square = 0, bearing = 0;                                           // to the corner where it is passed
    u8 isChosen = 0, isInWindow = 0;                                         // ? the second one is set by an agreement, too
    float lifetime = 0, agreementLeft = 0;                                   // seconds
    float top = -1000, bottom = -1000;                                       // the heights of its body
    s32 passSide = kNoSide, crossing = kNotCrossing;
    u32 shellAddress = 0;
};
struct NeighbourShell {
    u8 watch[0x14];
    Ref<Ship> ship;
    u32 unknown18;
    Ref<struct Navigation> navigation;
    WatchBox now, soon;
    u8 isClear, isIgnored, unknown6A[2];
    float square, bearing;
    u8 isChosen, isInWindow, unknown76[2];
    float lifetime, agreementLeft, top, bottom;
    s32 passSide, crossing;
};
static_assert(sizeof(NeighbourShell) == 0x90 && offsetof(NeighbourShell, now) == 0x20 && offsetof(NeighbourShell, isClear) == 0x68 && offsetof(NeighbourShell, lifetime) == 0x78
    && offsetof(NeighbourShell, passSide) == 0x88);

struct NeighbourTable { s32 count; Ref<NeighbourShell> places[kMostNeighbours]; };
struct NeighbourList {
    OwnedVector<Neighbour*> items;
    bool read(const NeighbourTable& from, native64::Check& check, const char* field);
    void write(NeighbourTable& to) const;                                    // places behind the count keep their old words, as in the game
};
struct Neighbours { NeighbourList list; };
struct NeighboursShell { u8 navigation[0x604]; NeighbourTable table; };

Owners<Neighbour>& neighbourOwners();
Neighbour& neighbourAt(const NeighbourShell* shell);
NeighbourShell* shellOf(const Neighbour* neighbour);
Ship* shipOf(const Neighbour& neighbour);                                    // null = it has ended
OwnedVector<Neighbour*>& neighboursOf(const void* navigation);
void startNeighbours(void* navigation);                                      // the constructor's and the destructor's part
void endNeighbours(void* navigation);
void endNeighbour(Neighbour* neighbour);

// ---- the boxes (neighbour_boxes.cpp)
Point farthestPoint(const Neighbour& neighbour, const Point& direction);     // the corner that lies farthest in this direction
Point nearestPointOf(const Neighbour& neighbour, const Point& from);
Point cornerToPass(const Neighbour& neighbour, const Point& from);           // on the side where it is passed
Point cornerToSteerFor(const Neighbour& neighbour, const Point& from, float heading, s32 hint, bool* passesRight);       // the side that turns the ship less
bool isInBoxNow(const Neighbour& neighbour, const Point& point);
bool isInBoxSoon(const Neighbour& neighbour, const Point& point);
bool clipRay(const Neighbour& neighbour, const Point& from, const Point& direction, float* range);                        // range becomes the distance of the box, if it is nearer
bool clipArc(const Neighbour& neighbour, const Point& centre, float radius, float from, float* to);                       // an arc from one heading to the other ends where it meets the box
void lookAtCorner(Neighbour& neighbour, const Point& from, const Point& direction);                                       // square, bearing and isInWindow
void refreshBoxNow(Neighbour& neighbour);
// ---- who passes on which side (ship_neighbours.cpp)
bool tickAgreement(Neighbour& neighbour, const struct Unit* self, float seconds);                                         // true = it has run out, ask again
void agreeOnSide(Neighbour& neighbour, struct Unit* self, s32 side);         // 0 = forget it
float speedPast(const Neighbour& neighbour, const Point& from, s32 side);    // its speed as seen from there when it is passed on this side
bool sideCounts(const void* navigation, s32 side);                           // ? it keeps off the ships of this side
}  // namespace game::ai
