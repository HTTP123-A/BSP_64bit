#pragma once
#include "../auto/auto_support.h"

namespace game::h4aed50 {
#pragma pack(push, 1)
struct LuaObject {
    u32 words[5];
};
struct ShipPart {
    s32 vtable;
    s32 partClass;
    s32 weight;
};
template <class T> struct PointerVector {
    u32 unknown_0;
    Ref<Ref<T>> begin;
    Ref<Ref<T>> end;
    u32 capacityEnd;
    u32 size() const { return begin ? u32(s32(end.address - begin.address) >> 2) : 0; }
    u32 capacity() const { return begin ? u32(s32(capacityEnd - begin.address) >> 2) : 0; }
};
struct ShipPartsTable {
    s32 vtable;
    s32 explosion;
    s32 fewestParts;
    s32 mostParts;
    s32 weight;                                                           // of all parts together
    PointerVector<ShipPart> parts;
};
static_assert(sizeof(ShipPartsTable) == 0x24);
#pragma pack(pop)
}
