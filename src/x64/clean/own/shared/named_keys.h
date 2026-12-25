// named_keys.h - the list of the keys of a Lua table as LuaReader_EnumerateKeys (BD5F50) fills it: {kind, value}[250], then the count. Readers that expect names
// take the value for the address of a text; an entry without a name ({ {...}, a = {...} }) has its number there. dropUnnamedKeys leaves those out.
#pragma once
#include "own/hot.h"

namespace game {
struct KeyList {
    struct Key { uint32_t kind, value; } keys[250];                       // kind 0: value = address of the name, 1: whole number, 2: float
    int32_t count;
};
static_assert(sizeof(KeyList) == 0x7D4);
inline void dropUnnamedKeys(uint32_t list, const char* where) {
    KeyList& all = *x32::gp<KeyList>(list);
    int32_t kept = 0;
    for (int32_t i = 0; i < all.count && i < 250; ++i) if (all.keys[i].kind == 0 && all.keys[i].value != 0) all.keys[kept++] = all.keys[i];
    if (kept != all.count) x32::glog("%s: %d entries without a name are left out", where, all.count - kept);
    all.count = kept;
}
}  // namespace game
