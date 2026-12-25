// shot_toast.h - the pixels of the short "Screenshot saved" note (branch shotkey 23.12): a dark box with white letters of a 5x7 font, made once
// per text on the CPU and drawn by the host over the swap chain only (never into the back buffer, so never into the picture it announces).
// Letters of "Screenshot saved" and "Screenshot failed" only; an unknown character is a blank.
#pragma once
#include <cstdint>
#include <cstring>
#include <vector>
namespace shottoast {
struct Glyph { char c; uint8_t rows[7]; };   // bit 4 = left column
inline const Glyph* find(char c) {
    static const Glyph g[] = {
        {'S', {0x0F, 0x10, 0x10, 0x0E, 0x01, 0x01, 0x1E}}, {'c', {0x00, 0x00, 0x0E, 0x10, 0x10, 0x11, 0x0E}}, {'r', {0x00, 0x00, 0x16, 0x19, 0x10, 0x10, 0x10}},
        {'e', {0x00, 0x00, 0x0E, 0x11, 0x1F, 0x10, 0x0E}}, {'n', {0x00, 0x00, 0x16, 0x19, 0x11, 0x11, 0x11}}, {'s', {0x00, 0x00, 0x0E, 0x10, 0x0E, 0x01, 0x1E}},
        {'h', {0x10, 0x10, 0x16, 0x19, 0x11, 0x11, 0x11}}, {'o', {0x00, 0x00, 0x0E, 0x11, 0x11, 0x11, 0x0E}}, {'t', {0x08, 0x08, 0x1C, 0x08, 0x08, 0x09, 0x06}},
        {'a', {0x00, 0x00, 0x0E, 0x01, 0x0F, 0x11, 0x0F}}, {'v', {0x00, 0x00, 0x11, 0x11, 0x11, 0x0A, 0x04}}, {'d', {0x01, 0x01, 0x0D, 0x13, 0x11, 0x11, 0x0F}},
        {'f', {0x06, 0x09, 0x08, 0x1C, 0x08, 0x08, 0x08}}, {'i', {0x04, 0x00, 0x0C, 0x04, 0x04, 0x04, 0x0E}}, {'l', {0x0C, 0x04, 0x04, 0x04, 0x04, 0x04, 0x0E}},
    };
    for (const Glyph& x : g) if (x.c == c) return &x;
    return nullptr;
}
// BGRA8 pixels, w x h set; px = one font pixel in screen pixels (>= 1), box margin 2 font pixels. Opaque.
inline std::vector<uint32_t> make(const char* text, int px, int& w, int& h) {
    const int n = (int)std::strlen(text), m = 2 * px;
    w = (n * 6 - 1) * px + 2 * m; h = 7 * px + 2 * m;
    std::vector<uint32_t> out((size_t)w * h, 0xFF202020u);
    for (int x = 0; x < w; ++x) for (int y = 0; y < h; ++y) if (x < px || y < px || x >= w - px || y >= h - px) out[(size_t)y * w + x] = 0xFFC8C8C8u;   // frame
    for (int i = 0; i < n; ++i) {
        const Glyph* g = find(text[i]); if (!g) continue;
        for (int r = 0; r < 7; ++r) for (int c = 0; c < 5; ++c) if (g->rows[r] >> (4 - c) & 1)
            for (int dy = 0; dy < px; ++dy) for (int dx = 0; dx < px; ++dx) out[(size_t)(m + r * px + dy) * w + m + (i * 6 + c) * px + dx] = 0xFFFFFFFFu;
    }
    return out;
}
}  // namespace shottoast
