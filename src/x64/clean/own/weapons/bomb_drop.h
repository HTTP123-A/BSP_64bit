// bomb_drop.h - what weapons/bomb_drop.cpp tells ai/bomb_dodge.cpp of a bomb that a rack has just let go, and back.
#pragma once
namespace bomb_drop {
struct Drop {
    const void* plane;                                                       // the unit with the rack
    float x, height, z, speedX, climb, speedZ;                               // where and how it leaves, metres and seconds
    float driftX, driftZ;                                                    // the game's own random push (Wind of the rack); in: that, out: the one the bomb gets
};
bool released(Drop* drop);                                                   // ai/bomb_dodge.cpp; false = nothing changes
bool install();                                                              // weapons/bomb_drop.cpp: goes round the drop
}  // namespace bomb_drop
