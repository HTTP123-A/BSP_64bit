// by hand: fix_scene, 15.12.2026; the judge: proven
#include "h73c240_calls.h"

namespace game::h73c240 {
namespace {
// 73C240
void giveBack(StringMapNode* node) {
    call(imported(kImport_EnterCriticalSection), 0, {0xE17698u});
    ++g_E176B0;
    const u32 number = node->block;
    NodeBlock* block = g_E176B4.get()[number].get();
    block->freeNodes[block->freeCount] = u16(node - block->nodes);
    ++block->freeCount;
    if (number < g_E176C0) g_E176C0 = number;                             // the first block with a free node
    --g_E176B0;
    call(imported(kImport_LeaveCriticalSection), 0, {0xE17698u});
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
    {0x73C240, "auto_scene", "StringMap_Clear", GAME_MEMBER(StringMap_Clear)},
};
const bool installed = install(rows);
}  // namespace
}
