#pragma once
#include <cstdint>

namespace render_core {
// Handles identify engine objects in the host adapter. read/write take an
// object handle and a byte offset (handle zero denotes the global VA space).
using Word = std::uintptr_t;
struct RunFrameHost {
    void* context;
    Word (*read)(void*, Word object, unsigned offset, unsigned width);
    void (*write)(void*, Word object, unsigned offset, unsigned width, Word value);
    Word (*invoke)(void*, unsigned function, Word self, Word argument);
    void (*update)(void*, Word game, float seconds);
    std::int64_t (*counter)(void*, Word pair, unsigned index);
};
void RunFrame(const RunFrameHost&, Word self);
}
