#pragma once
#include <cstdint>
#include <cstring>

namespace render_misc {
using Word = std::uint32_t;

// The adapter supplies the renderer guard and the actual D3D calls.
// Keep the enable flag live: the exe checks it again on exit.
struct StateDevice {
    virtual bool guardEnabled() = 0;
    virtual Word enter() = 0;
    virtual void leave(Word token) = 0;
    virtual void renderState(Word key, Word value) = 0;
    virtual void samplerState(Word stage, Word key, Word value) = 0;
};

}

