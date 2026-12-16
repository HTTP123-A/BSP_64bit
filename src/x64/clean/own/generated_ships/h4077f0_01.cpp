// by hand: fix_rest, 15.12.2026; the judge: weak
#include "h4077f0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h4077f0 {
namespace {
// 4077F0
void* Mit_PoolAllocator_36_128_Allocate() {
    Guard guard(&g_109EA18);
    PageList& list = g_109EA34;
    if (list.current == -1) {
        list.current = list.count;
        auto* page = static_cast<Object_1*>(allocate(sizeof(Object_1)));
        if (page) page = exe::Mit_PoolAllocator_36_128_PageConstruct(page, list.current);
        if (list.count == list.capacity) {
            list.capacity = (list.capacity + 1) * 2;
            auto* larger = exe::operator_new(list.capacity * 4);
            for (u32 i = 0; i < static_cast<u32>(list.count); ++i) larger[i] = list.pages.get()[i];
            if (list.pages) exe::free(list.pages);
            setRef(list.pages, larger);
        }
        setRef(list.pages.get()[list.count], page);
        ++list.count;
    }
    Object_1* page = list.pages.get()[list.current].get();
    --page->freeCount;
    void* block = &page->blocks[page->free[page->freeCount]];
    if (page->freeCount == 0) {                                           // the next page that still has a free block
        u32 next = list.current + 1;
        list.current = -1;
        while (next < static_cast<u32>(list.count) && list.pages.get()[next]->freeCount == 0) ++next;
        if (next < static_cast<u32>(list.count)) list.current = next;
    }
    return block;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::Mit_PoolAllocator_36_128_Allocate_004077F0), "auto_ships", "Mit_PoolAllocator_36_128_Allocate", GAME_STDCALL(Mit_PoolAllocator_36_128_Allocate)},
};
extern "C" const x32::Fn k3a_004077F0 = GAME_STDCALL(Mit_PoolAllocator_36_128_Allocate); extern "C" void k3_004077F0(x32::Cpu& c) { k3a_004077F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
