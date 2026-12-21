// unit_parts.h: numbers, a matrix and an entity with plain places for the hand-written starts (from crew_model.h).
#pragma once
#include "setup.h"
namespace ori {
inline float crew_f(float lim) { return lim * ((int)random(2001) - 1000) / 1000.0f; }
inline void crew_matrix(u32 m, float x, float y, float z) { for (u32 i = 0; i < 16; ++i) set(m + 4 * i, 0.0f); set(m, 1.0f); set(m + 0x14, 1.0f); set(m + 0x28, 1.0f); set(m + 0x30, x); set(m + 0x34, y); set(m + 0x38, z); set(m + 0x3C, 1.0f); }
// an Entity (game_types.h): vtable, parent +3C, side +54, in the world +5C, dead +5D, dying +60, world fresh +C8 with matrix +CC, inverse fresh +10C with matrix +110
inline u32 crew_entity(u32 bytes, int side, float x, float y, float z) {
    const u32 e = object(bytes);
    set(e, VTAB); set(e + 0x3C, 0u); set(e + 0x54, side); setByte(e + 0x5C, 1); setByte(e + 0x5D, 0); setByte(e + 0x60, 0);
    setByte(e + 0xC8, 1); crew_matrix(e + 0xCC, x, y, z); setByte(e + 0x10C, 1); crew_matrix(e + 0x110, -x, -y, -z);
    return e;
}
// velocityOf (+34): a real one of the game (6E2860: copies +318.. to the room and returns the room). A made-up one filled the room and answered with another address, and the exe reads now the one
// (901CB8), now the other (72C066, 900210). The other functions of the table stay made-up.
inline void crew_moves(u32 who, float most) {
    const u32 table = empty(0x400); for (u32 at = 0; at < 0x400; at += 4) set(table + at, *(u32*)(uintptr_t)(VTAB + at));
    set(table + 0x34, 0x6E2860u); set(who, table); for (u32 i = 0; i < 3; ++i) set(who + 0x318 + 4 * i, crew_f(most));
}
}
