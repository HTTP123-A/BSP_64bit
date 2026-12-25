// torpedo_track.h - the torpedoes that the captain of a ship watches, up to 128. The records are the game's. "?" = guessed from use.
#pragma once
#include "ship_navigation.h"

namespace game::ai {
template <class T> struct Watch {                                            // the game empties it when what it watches goes
    u32 table;
    u8 unknown04[0x10];
    Ref<T> watched;
};
struct Torpedo : Unit { u8 unknown30C[0x17C]; float swimTime; };             // seconds in the water
AT(Torpedo, swimTime, 0x488);
struct TorpedoTrack {
    float halfWidth, halfLength, length;                                     // metres ?
    float reach;                                                             // farther away it is let be
    float leastSwimTime;                                                     // it counts from then on
    float secondsLeft;
    float speed, extraSpeed;                                                 // ? the second: added to that of a torpedo
    float heading;
    Point direction, place;
    Watch<Torpedo> torpedo;
    Watch<Ship> boat;                                                        // ? instead of a torpedo
    u8 isPassed, unknown65[3];
};
static_assert(sizeof(TorpedoTrack) == 0x68);
AT(TorpedoTrack, secondsLeft, 0x14); AT(TorpedoTrack, direction, 0x24); AT(TorpedoTrack, torpedo, 0x34); AT(TorpedoTrack, boat, 0x4C); AT(TorpedoTrack, isPassed, 0x64);
struct TorpedoTracks {                                                       // they lie behind the Navigation
    s32 count;
    Ref<TorpedoTrack> tracks[128];
};
static_assert(sizeof(Navigation) == 0x400);
inline TorpedoTracks& tracksOf(Navigation* navigation) { return *reinterpret_cast<TorpedoTracks*>(navigation + 1); }
}  // namespace game::ai
