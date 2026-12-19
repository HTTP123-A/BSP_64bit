// ui_layer.h - a 2D layer the boot program draws over the finished frame (profile picker of the xlive replacement, imports/picker.cpp).
// One call per game frame: r4_ui(frame, bytes) of bsp_r4.dll copies the list; the renderer draws the last list over every present until a list with
// no quads (or bytes == 0) clears it. Stateless: textures are named by file in every list, the renderer loads each name once (DDS DXT1/DXT3/DXT5 or
// A8R8G8B8, TGA 24/32 bit) and keeps it, so a renderer restarted after a lost device draws the next list again without anything else.
// Coordinates: the game's own 4:3 frame (memory note bsp-gui-layout-rules): x, y in 0..1 cover the centred 4:3 box of the window,
// px = W/2 + (x - 0.5) * S * 4/3, py = H/2 + (y - 0.5) * S, S = min(H, W * 3/4). x outside 0..1 reaches the sides of a wide window.
#pragma once
#include <cstdint>
namespace uilayer {
constexpr uint32_t kMagic = 0x314C4955;   // "UIL1"
constexpr uint32_t kMaxTex = 8, kPathChars = 260, kMaxQuads = 4096, kNoTex = 0xFFFFFFFFu;
struct Quad {
    float x0, y0, x1, y1;   // corners in the 4:3 frame
    float u0, v0, u1, v1;   // texture coordinates (whole texture 0..1; an atlas item is its own part)
    uint32_t rgba;          // colour multiplied with the texel: R in the low byte (R8G8B8A8_UNORM)
    uint32_t tex;           // index into Frame::tex, kNoTex = plain colour
};
struct Frame {
    uint32_t magic, quads, flags, reserved;  // flags bit 0: linear filter (else point)
    char tex[kMaxTex][kPathChars];           // absolute file names, "" = unused
    // Quad q[quads] follows
};
static_assert(sizeof(Quad) == 40, "Quad layout");
inline uint32_t rgba(float r, float g, float b, float a) {
    auto c = [](float v) { return (uint32_t)(v <= 0 ? 0 : v >= 1 ? 255 : v * 255.f + 0.5f); };
    return c(r) | c(g) << 8 | c(b) << 16 | c(a) << 24;
}
}  // namespace uilayer
