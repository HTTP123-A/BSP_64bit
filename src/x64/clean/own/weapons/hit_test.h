// hit_test.h - does a shot meet something on the way of one step? The sea, the ground below it, or an object.
#pragma once
#include "game_calls.h"

namespace weapon_cpp::hit_test {
inline WaterHit* __fastcall meetSea(WaterHit* out, const FlightLines* lines) {
    out->hit = 0;
    for (int32_t i = 0; i < lines->count; ++i) {
        const FlightLine& line = lines->line[i];
        if (line.to.y > waveHeight(line.to.x, line.to.y)) continue;          // the game takes the height of the wave at (x, y), not at (x, z)
        Vec3 place;
        meetWave(&place, line.from, line.to);
        out->place = place;
        out->hit = 1;
        break;
    }
    return out;
}
// The step itself (0x84BF00) is generated_weapons/xweapons84bf00y_01.cpp, the one C++ body of that address; test below reaches it through the game's address.
// from / to by reference: the adapter then reads them in place on the game's stack (12 bytes each, as the exe pops them: ret 0x2C), the same with
// MSVC x64 and g++ (a 12-byte struct by value is a hidden pointer only for MSVC x64, entry.h by_address)
inline uint32_t __fastcall test(bool decides, bool shows, const Vec3& from, const Vec3& to, Shot* shot, Entity* owner, ShotClass* cls, const void* still, const void* last) {
    FlightLines lines{};
    lines.line[0] = {from, to};
    lines.count = 1;
    return weapon_cpp::testLines(decides, shows, &lines, shot, owner, cls, still, last);
}
}  // namespace weapon_cpp::hit_test
