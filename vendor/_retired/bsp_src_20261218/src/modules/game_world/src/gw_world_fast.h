// gw_world_fast.h (claude3 modern_algos_1312, 13/12/2026; CHUA THU in game). [fast_lists] world=1: the walks of gw_world.h
// over the entity chain and the moved list with the nodes fetched ahead of time (fast_lists.h): same calls, same order,
// same writes. Own file so that the offline test runs exactly this code.
#pragma once
#include "gw_world.h"
#include "../../fast_lists/src/fast_lists.h"

namespace gw {
template <class E> void fast_world_update(E& e, u32 s, u32 dt) {     // 0x904BF0
    const u32 a = x87copy(dt);
    fast_lists::world_update(e, s, fast_lists::worldTrail, [&](u32 n) { call_v(e, vfn(e, n, 0xDC), n, {a}); },
                             [&] { call_v(e, ::game::exe::fn::other::BSP_World_UpdateMatrixInterpolators, s, {a}); });
}
template <class E> void fast_world_flush(E& e, u32 s) {               // 0x903670
    fast_lists::world_flush(e, s, fast_lists::worldTrail, fast_lists::world_on > 1, [&](u32 n) { call_v(e, ::game::exe::fn::other::BSP_SceneNode_Kill, n, {}); });
}
template <class E> void fast_world_release(E& e, u32 s) {             // 0x903610
    fast_lists::world_release(e, s, fast_lists::worldTrail, fast_lists::world_on > 1, [&](u32 n) {
        while (e.r32(n + 0x50)) call_v(e, ::game::exe::fn::other::BSP_SceneNode_DestroySubtree, e.r32(n + 0x48), {});
        call_v(e, vfn(e, n, 0), n, {1});
    });
}
}  // namespace gw
