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

inline void setCached(unsigned char* object, StateDevice& device, bool sampler,
                      Word stage, Word key, Word value) {
    const Word token = device.guardEnabled() ? device.enter() : 0;
    const auto bank = sampler ? stage * 0x48u : 0u;
    auto& valid = object[(sampler ? 0x11cc : 0x40) + bank + key];
    auto* slot = object + (sampler ? 0x11dc : 0x114) + bank + key * 4;
    Word previous = 0;
    if (valid) std::memcpy(&previous, slot, sizeof(previous));
    if (!valid || previous != value) {
        valid = 1;
        std::memcpy(slot, &value, sizeof(value));
        if (sampler)
            device.samplerState(stage < 16 ? stage : stage + 0xf1, key, value);
        else
            device.renderState(key, value);
        auto* counter = object + (sampler ? 0x1ba4 : 0x1ba0);
        Word count;
        std::memcpy(&count, counter, sizeof(count));
        ++count;
        std::memcpy(counter, &count, sizeof(count));
    }
    if (device.guardEnabled())
        device.leave(token);
}
}


