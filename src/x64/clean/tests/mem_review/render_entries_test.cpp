// render_entries_test.cpp - more surfaces in one frame than the list of draw records has places (render/render_entries.h; scene/scene_walk.cpp newEntry had no bound).
#include "guest_test.h"
#include "../../own/shared/memory.h"
#include "../../own/scene/scene_walk.cpp"
TEST("the records of a frame stay in their list") {
    guest_test::place(0xBED000, 0x1000); word(0xBED20F) = 101;               // 100 places and a spare one
    const u32 pool = block(12), entries = block(101 * sizeof(hot::DrawEntry)); static_assert(sizeof(hot::DrawEntry) == 40); word(pool + 4) = entries;
    owners::renderEntries<u32>() = pool;
    for (int i = 0; i < 100; ++i) CHECK(u32(uintptr_t(&hot::newEntry())) == entries + 40u * i);
    for (int i = 0; i < 5; ++i) { hot::DrawEntry& e = hot::newEntry(); e.size = 1.0f; CHECK(u32(uintptr_t(&e)) == entries + 40u * 100); } CHECK(word(pool + 8) == 100);
}
