#pragma once
#include "particles_core.h"
namespace guns {

// The same two geometry buffers are acquired before AF5E90 and released after it.
// The engine lock encloses both virtual calls when both buffers are present.
template<bool Acquire, class E> void visit_buffers(E& e, u32 model) {
    bool primary = e.r32(model + 0x1f4) != 0;
    bool secondary = e.r32(model + 0x1f0) != 0;
    if (!primary && !secondary) return;
    u32 lock = e.r32(e.r32(0xf8c274) + 0x30);
    if (lock) {
        call_v(e, e.r32(0xce2218), 0, {lock});
        e.w32(lock + 0x18, e.r32(lock + 0x18) + 1);
    }
    auto visit = [&](u32 field, u32 count, u32 cursor) {
        u32 buffer = call_i(e, 0xb73260, e.r32(model + field), {0});
        if constexpr (Acquire) {
            u32 data = call_i(e, vfn(e, buffer, 0x10), buffer, {4*e.r32(model + count), 0, 0});
            e.w32(model + cursor, data);
        } else call_v(e, vfn(e, buffer, 0x14), buffer, {});
    };
    if (primary) visit(0x1b4, 0x1f4, 0x1c0);
    if (secondary) {
        visit(0x1c8, 0x1f0, 0x1d0);
        if constexpr (Acquire)
            call_v(e, 0xb0d170, e.r32(0xf8d39c), {model, e.r32(model + 0x1c8)});
    }
    if (lock) {
        e.w32(lock + 0x18, e.r32(lock + 0x18) - 1);
        call_v(e, e.r32(0xce2210), 0, {lock});
    }
}

template<class E> void build_frame_geometry(E& e, u32 model, u32 camera) {
    float scale = call_f(e, 0xaf6300, model, {camera});
    e.wf(model + 0x1d8, scale * e.rf(model + 0x1dc));
    e.w32(model + 0x1c0, 0);
    e.w32(model + 0x1d0, 0);
    visit_buffers<true>(e, model);
    u32 pending = e.r32(model + 0x1f8);
    e.w32(model + 0x1c4, pending ? e.r32(e.r32(0xf8c274) + 0x28) : 0);
    e.w32(model + 0x1cc, e.r32(model + 0x1f0));
    e.w32(model + 0x1b8, e.r32(model + 0x1f4));
    e.w32(model + 0x1bc, pending);

    u32 mark = e.local_mark(), matrix;
    float inv_scale;
    if (e.r8(model + 0x1b0)) {
        if (!(e.r8(model + 0x5c) & 2)) call_v(e, 0xb6db70, model, {});
        u32 world = call_i(e, 0xb6fcb0, camera, {});
        matrix = e.local(64);
        call_v(e, 0x413920, model + 0xf0, {matrix, world});
        inv_scale = 1.0f / e.rf(camera + 0x1c4);
    } else {
        inv_scale = 1.0f / e.rf(camera + 0x1c4);
        matrix = call_i(e, 0xb6fcb0, camera, {});
    }
    call_v(e, 0xaf5e90, model, {matrix, bitsf(inv_scale)});
    e.local_release(mark);
    e.w8(model + 0x1d4, 1);
    visit_buffers<false>(e, model);

    u32 first = e.r32(model + 0x1f4) - e.r32(model + 0x1b8);
    u32 second = e.r32(model + 0x1f0) - e.r32(model + 0x1cc);
    u32 used = e.r32(model + 0x1f8) - e.r32(model + 0x1bc);
    e.w32(model + 0x1f8, used);
    if (used) call_v(e, 0xaf0540, e.r32(0xf8c274), {used * 4});
    auto set_counts = [&](u32 field, u32 quads) {
        u32 geometry = call_i(e, 0xb732c0, e.r32(model + field), {0});
        e.w32(geometry + 0x10, quads * 4);
        geometry = call_i(e, 0xb732c0, e.r32(model + field), {0});
        e.w32(geometry + 0x18, quads * 2);
    };
    set_counts(0x1b4, first);
    set_counts(0x1c8, second);
}
} // namespace guns
