// by hand: fix_scene, 15.12.2026; the judge: proven
#include "string_map_clear_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::scene_string_map_clear {
namespace {
// 73C240
void giveBack(StringMapNode* node) {
    call(imported(game::exe::var::imports::enterCriticalSection), 0, {game::exe::var::data::data_E17698});
    ++g_E176B0;
    const u32 number = node->block;
    NodeBlock* block = g_E176B4.get()[number].get();
    block->freeNodes[block->freeCount] = u16(node - block->nodes);
    ++block->freeCount;
    if (number < g_E176C0) g_E176C0 = number;                             // the first block with a free node
    --g_E176B0;
    call(imported(game::exe::var::imports::leaveCriticalSection), 0, {game::exe::var::data::data_E17698});
}

void StringMap_Clear(StringMap* self) {
    for (auto& bucket : self->buckets) {
        StringMapNode* node = bucket.get();
        while (node) {
            StringMapNode* next = node->next.get();
            exe::StringMapNode_DestroyPayloads(node);
            giveBack(node);
            node = next;
        }
    }
    std::memset(self->buckets, 0, sizeof(self->buckets));
    self->count = 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_StringMap_Clear), "scene_string_map_clear", "StringMap_Clear", GAME_MEMBER(StringMap_Clear)},
};
extern "C" const x32::Fn k3a_0073C240 = GAME_MEMBER(StringMap_Clear); extern "C" void k3_0073C240(x32::Cpu& c) { k3a_0073C240(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
