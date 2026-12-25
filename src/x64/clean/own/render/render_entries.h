// render_entries.h - a place in the list of draw records of one frame (40 bytes each, array at [0x108FE88] + 4, count behind it). The list is made once with
// room for drawlist_cap records and one spare (patches/image/sites.tsv puts that number at 0xBED20F, core/b8/b8_patched.cpp allocates with it). Everybody who
// writes a record takes its place here: the records after the last place share the spare one instead of writing over other memory (crash at A9ECB8).
//   clean/tests/mem_review/render_entries_test.cpp; users: scene/scene_walk.cpp, render/renderer_draw_debug_*_records.cpp, render/distortion_owner_render.cpp
#pragma once
#include "own/hot.h"
#include "own/exe/addresses.h"
#include <intrin.h>

namespace game::render {
inline x32::s32 takeRenderPlace(x32::s32& count) {                           // many threads at once
    static const x32::s32 most = x32::s32(x32::m32(::game::exe::var::render::entryRoom)) - 1;           // without the spare one
    x32::s32 now = *static_cast<volatile x32::s32*>(&count);
    while (now < most) {
        const x32::s32 seen = _InterlockedCompareExchange(reinterpret_cast<WinLong*>(&count), now + 1, now);
        if (seen == now) return now;
        now = seen;
    }
    return most;
}
}  // namespace game::render
