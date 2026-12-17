// by hand: fix_scene, 15.12.2026; the judge: proven
#include "mit_pool_allocator_532_128_allocate_calls.h"

namespace game::physics_mit_pool_allocator_532_128_allocate {
namespace {
// 407ED0
// to polish: 2 places without a name
void* Mit_PoolAllocator_532_128_Allocate() {
    call(imported(game::exe::var::imports::enterCriticalSection), 0, {game::exe::var::data::data_109ECFC});
    ++g_109ED14;
    if (g_109ED24 == -1) {
        g_109ED24 = g_109ED1C;
        s32 allocate2 = addressOf(allocate(68868u));
        if (allocate2 == 0) {
            allocate2 = 0;
        }
        else {
            allocate2 = exe::Mit_PoolAllocator_532_128_PageConstruct(allocate2, g_109ED24);
        }
        const s32 global_109ED20 = g_109ED20;
        if (g_109ED1C == global_109ED20) {
            const s32 value = (global_109ED20 + 1) * 2;
            g_109ED20 = value;
            auto* new_ = exe::operator_new(value * 4);
            auto* p = new_;
            for (u32 i = 0u; i < u32(g_109ED1C); ++i) {
                if (p) p[i].address = g_109ED18.get()[i].address;
            }
            auto* global_109ED18 = g_109ED18.get();
            if (global_109ED18) exe::free(global_109ED18);
            g_109ED18.address = addressOf(new_);
        }
        auto* p2 = as<s32>(g_109ED18.get() + g_109ED1C);
        if (p2) *p2 = allocate2;
        ++g_109ED1C;
    }
    auto* object = g_109ED18.get()[g_109ED24].get();
    object->field_10D00 = u16(object->field_10D00 + 65535);
    const s32 value_10D00 = object->field_10D00;
    void* p3 = as<void>(advance(object, at<u16>(object, u16(value_10D00) * 2 + 68608) * 536));
    if (u16(value_10D00) != 0) {
        --g_109ED14;
        call(imported(game::exe::var::imports::leaveCriticalSection), 0, {game::exe::var::data::data_109ECFC});
        return p3;
    }
    const s32 global_109ED1C = g_109ED1C;
    s32 value2 = g_109ED24 + 1;
    g_109ED24 = -1;
    if (u32(value2) >= u32(global_109ED1C)) {
        --g_109ED14;
        call(imported(game::exe::var::imports::leaveCriticalSection), 0, {game::exe::var::data::data_109ECFC});
        return p3;
    }
    auto* global_109ED182 = g_109ED18.get();
    while (global_109ED182[value2]->field_10D00 == 0) {
        ++value2;
        if (u32(value2) >= u32(global_109ED1C)) {
            --g_109ED14;
            call(imported(game::exe::var::imports::leaveCriticalSection), 0, {game::exe::var::data::data_109ECFC});
            return p3;
        }
    }
    g_109ED24 = value2;
    --g_109ED14;
    call(imported(game::exe::var::imports::leaveCriticalSection), 0, {game::exe::var::data::data_109ECFC});
    return p3;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::physics::takeHull), "physics_mit_pool_allocator_532_128_allocate", "Mit_PoolAllocator_532_128_Allocate", GAME_STDCALL(Mit_PoolAllocator_532_128_Allocate)},
};
const bool installed = install(rows);
}  // namespace
}
