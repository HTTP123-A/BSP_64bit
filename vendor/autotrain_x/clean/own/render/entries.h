// entries.h - what is to be drawn, one entry for each section of a model, and the order of the entries in a list.
#pragma once
#include <bit>
#include "card.h"

namespace game::render {
struct Entry {
    float unknown0; Ref<Section> section; u32 unknown8; Ref<Node> model; Ref<Camera> camera;
    float distance, unknown18; u32 unknown1C; u32 orderLow, orderHigh;
};
static_assert(sizeof(Entry) == 0x28);
struct EffectOrder { u8 a[0xB0]; s32 order; u8 b[0xC0 - 0xB4]; u8 group; };
enum List : s32 { kSolid = 0, kClear = 1 };                               // opaque things, by order; water, glass and smoke, the far ones first
struct Batch : CountedObject { u32 unknown8; Array<Ref<Entry>> entries; };
AT(Batch, entries, 0xC);

inline const EffectOrder& effectOf(const Entry& entry) { return *reinterpret_cast<const EffectOrder*>(entry.section->material->effect.get()); }
inline bool isBeforeByOrder(const Entry* a, const Entry* b) { return a->orderHigh != b->orderHigh ? a->orderHigh < b->orderHigh : a->orderLow < b->orderLow; }
inline bool isBeforeByDistance(const Entry* a, const Entry* b) {                 // the far ones first
    const s32 x = effectOf(*a).order, y = effectOf(*b).order;
    return x != y ? x < y : a->distance > b->distance;
}
inline constexpr u32 kByOrder = 0xB51B00, kByDistance = 0xB51AB0;               // the two ways, as the game names them: by address
inline void setOrder(Entry& entry) {                                             // effect, then texture, then group: fewest changes of state; then near to far
    constexpr u32 kNumberAt = 0x20;
    const Material& material = *entry.section->material.get();
    const u32 texture = material.textureCount > 0 && material.firstTexture ? global<u32>(material.firstTexture.address + kNumberAt) : 0;
    const EffectOrder& effect = effectOf(entry);
    const u64 order = ((static_cast<u64>(effect.order & 0x3F) << 12 | (texture & 0xFFF)) << 8) + effect.group;
    entry.orderLow = static_cast<u32>(static_cast<long long>(entry.distance));
    entry.orderHigh = static_cast<u32>(order << 5);
}
inline u64 keyByOrder(const Entry& entry) { return static_cast<u64>(entry.orderHigh) << 32 | entry.orderLow; }
inline u64 keyByDistance(const Entry& entry) {                                   // a greater number for less distance: the bits of a float, turned so that they count upwards
    constexpr u32 kSign = 0x80000000;
    const u32 bits = std::bit_cast<u32>(0.0f - entry.distance);
    const u32 rising = bits & kSign ? ~bits : bits | kSign;
    return static_cast<u64>(static_cast<u32>(effectOf(entry).order) ^ kSign) << 32 | rising;
}
inline u64 keyOf(const Entry& entry, s32 kind) { return kind == kSolid ? keyByOrder(entry) : keyByDistance(entry); }
inline bool isSorted(s32 kind) {                                          // the game may turn the sorting of a list off
    constexpr u32 kHowToSort = 0xB1CB30;
    u8 answer[4] = {};
    u32 unknown = 0;
    call(kHowToSort, call<void*>(calls::kCommandQueue, 0), {kind, answer, &unknown});
    return answer[0] != 0;
}
}  // namespace game::render
