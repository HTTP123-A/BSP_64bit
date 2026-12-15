// digits.h - rolling digits
#pragma once
#include "../gui_common.h"

namespace gui::hud_frame {

// ---------------------------------------------------------------- rolling digits
// vertices of the icon's quad between lock (slot 10h) and unlock (slot 14h); the vertex begins with its texture coordinate
struct QuadBuffer {
    uint32_t vtable;
    uint8_t unknown04[4];
    uint32_t offset;                     // +08
    uint32_t stride;                     // +0C
    uint8_t unknown10[0x18];
    uint32_t memory;                     // +28
    Vec2* vertex(uint32_t i) const { return ptr<Vec2>(memory + offset + stride * i); }
};
static_assert(offsetof(QuadBuffer, stride) == 0xC && offsetof(QuadBuffer, memory) == 0x28);
struct IconState {
    uint8_t unknown00[0xC];
    float left, top, right, bottom;      // +0C: texture rectangle
};
static_assert(offsetof(IconState, left) == 0xC);

// turns the wheel of one digit (0 = ones) of a counter; the ones roll with the hundredths, a higher digit while all below show 9
inline void __fastcall rollDigit(int32_t digit, const GuiWidget* icon, float value) {
    char text[24];
    std::memset(text, '0', sizeof(text));
    game::integerToText(static_cast<int32_t>(static_cast<float>(value * 100.0)), &text[8], 10);   // _itoa; the zeros before it fill up short numbers
    const char* const lastEight = text + std::strlen(text) - 8;                           // six digits, two hundredths
    float shown = static_cast<float>(lastEight[5 - digit] - '0');
    bool rolls = true;
    for (int32_t i = 6 - digit; i < 6; ++i)
        if (lastEight[i] != '9') rolls = false;
    if (rolls) {
        char hundredths[4];
        std::memcpy(hundredths, lastEight + 6, 2);
        hundredths[2] = 0;
        shown = static_cast<float>(game::textToLong<int32_t>(&hundredths[0]) / 100.0) + shown;   // _atol
    }
    shown = static_cast<float>(10.0 - shown);
    QuadBuffer* const quad = vcall<QuadBuffer*, 0xA0>(icon);
    const IconState* const state = vcall<const IconState*, 0x9C>(icon, 0);
    const float left = state->left, right = state->right, base = state->top;
    const float height = state->bottom - base;
    vcall<void, 0x10>(quad, 0, 0, 0);
    const float top = static_cast<float>(shown * height * 0.08333333333333333) + base;    // the picture has twelve digits below each other
    *quad->vertex(0) = {left, top};
    *quad->vertex(1) = {right, top};
    const float bottom = static_cast<float>(static_cast<float>(shown + 1.0) * height * 0.08333333333333333) + base;
    *quad->vertex(3) = {right, bottom};
    *quad->vertex(2) = {left, bottom};
    vcall<void, 0x14>(quad);
}

}  // namespace gui::hud_frame
