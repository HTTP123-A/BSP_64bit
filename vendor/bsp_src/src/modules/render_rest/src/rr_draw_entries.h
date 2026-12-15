#pragma once
#include <cstdint>
#include <cstring>
namespace render_entries {
using Word = std::uint32_t;
struct DrawEntry {
    float value;
    Word object, context, positionSource, transformSource;
    float depth, opacity;
    Word tag, keyLow, keyHigh;
};
struct EntryList { Word slots, size, capacity; };
struct EntryArgs {
    float value;
    Word object, context, positionSource, transformSource;
    float opacity, depth;
    Word tag;
};
static_assert(sizeof(DrawEntry)==40 && sizeof(EntryArgs)==32 && sizeof(EntryList)==12);

template<class Services>
void initialize(DrawEntry& entry, EntryArgs args, Services& services) {
    entry.value=args.value;
    entry.opacity=args.opacity;
    entry.object=args.object;
    entry.context=args.context;
    entry.positionSource=args.positionSource;
    entry.transformSource=args.transformSource;
    entry.tag=args.tag;
    entry.depth=args.depth > 0.0f ? args.depth : services.computeDepth(args);
}

template<class Services>
Word append(EntryList& list, Word entry, Services& services) {
    if(list.size==list.capacity) {
        Word capacity=list.capacity*2;
        if(capacity<=256 || capacity>0x7fffffffu) capacity=256;
        services.reserve(list,capacity);
    }
    Word slot=list.slots+list.size*4;
    if(slot) services.store(slot,entry);
    ++list.size;
    return slot;
}
}

