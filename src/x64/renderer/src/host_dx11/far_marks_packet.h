// far_marks_packet.h - flak bursts and far planes that must stay visible (max_altitude2, 25.12.2026): places and least sizes from the game.
// Sender: clean/own/menu/aids/aa_aids.cpp (module "aa_aids", bsp_ultra.ini [aa_aids]), once per picture, from the sky step of the scene.
// Receiver: the r4 renderer (bsp_r4host_farmarks.inl): one instanced draw of small discs, opaque, with depth test and depth write, right after the
// first draw of the main view. Fixed-width fields only, no pointers. The renderer sets kHostCapFarMarks; without it nothing is sent.
#pragma once
#include <cstdint>

namespace farmk {
constexpr uint16_t OP_FAR_MARKS = 0x1B9;        // Head + Mark[count] (0x1B0..0x1B8, 0x1BA, 0x1BC..0x1BF are taken)
constexpr uint32_t kHostCapFarMarks = 0x40000;  // R4Header::reserved[r7s::kHostCapsIndex] (1 .. 2048, 0x1000, 0x4000, 0x10000, 0x20000 are taken)
constexpr uint32_t kMaxMarks = 512;             // the renderer draws at most this many
constexpr uint32_t kVersion = 1;
enum Kind : uint32_t { kPlane = 0, kPuff = 1 };

#pragma pack(push, 4)
struct Head { uint32_t count, version, frame, spare; };
struct Mark {                                   // 32 bytes, world metres, y up
    float x, y, z;
    float size;                                 // metres of the body that one sees: from where it covers `least` the disc is not needed
    float least;                                // least size on the picture, share of its height
    float behind;                               // metres that the disc stands behind the place, so that the model lies in front of it
    float share;                                // 0 .. 1: of a plane's size, of a burst's strength (it comes and goes)
    uint32_t kind;
};
#pragma pack(pop)
static_assert(sizeof(Head) == 16 && sizeof(Mark) == 32, "far marks packet layout");

// The size rule, the same in far_marks.hlsl (VS_FarMarks): the disc is `least` across while the body is smaller than that, and shrinks to nothing until
// the body is twice as large. The larger of the two is never below `least` and never jumps; near or zoomed in there is no disc.
inline float discShare(float body, float least) {
    if (!(least > 0.0f)) return 0.0f;
    const float t = 2.0f - body / least;
    return least * (t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t);
}
// A burst is soft smoke, not a solid dot that one takes for a plane: darkest in the middle, nothing at the rim, so it is half as dark at half its width.
// That half is what one sees, so the disc is twice `least` across and never shrinks: with a larger body, and with age, it grows fainter instead.
struct PuffDisc { float across, strength; };
inline PuffDisc puffDisc(float body, float least, float share) {
    if (!(least > 0.0f)) return {0.0f, 0.0f};
    return {2.0f * least, 0.6f * share * discShare(body, least) / least};
}
}  // namespace farmk
