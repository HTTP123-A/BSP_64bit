#pragma once
#include "h8346e0_types.h"

namespace game::h8346e0 {
inline Ref<RadarEntry>& g_radars = global<Ref<RadarEntry>>(0x109FF90);          // of our mod: 2048 entries, the place comes from the address of the ship
inline float& g_radarAngleStep = global<float>(0xCE1FCC);
constexpr u32 kText_csavar_1 = 0xD09DA0;   // "csavar_1" = screw
constexpr u32 kText_csavar_2 = 0xD09D94;   // "csavar_2"
constexpr u32 kText_csavar_3 = 0xD09D88;   // "csavar_3"
constexpr u32 kText_csavar_4 = 0xD09D7C;   // "csavar_4"
constexpr u32 kText_rudder = 0xD06170;   // "rudder"
constexpr u32 kText_rudder_1 = 0xD09D70;   // "rudder_1"
constexpr u32 kText_rudder_2 = 0xD09D64;   // "rudder_2"
constexpr u32 kText_radar_1 = 0xCE1FE0;   // "radar_1"
constexpr u32 kText_radar_2 = 0xCE1FE8;   // "radar_2"
constexpr u32 kText_radar_3 = 0xCE1FF0;   // "radar_3"
namespace exe {
inline u32 Model_FindNoteNode(Word self, Word a1) { return call<u32>(0x71AD50, self, {a1}); }
}
}
