#pragma once
#include "../auto/auto_support.h"

namespace game::render_std_use_facet {
#pragma pack(push, 1)
struct Facet;
struct FacetTable {                                                       // std::locale::_Locimp
    u8 unknown_0[0x8];
    Ref<Ref<Facet>> facets;
    u32 count;
    u8 unknown_10[0x4];
    bool alsoGlobal;
};
struct Locale {
    Ref<FacetTable> table;
};
struct Lock {
    u32 kind;
};
struct Bad_cast_std {
    u32 words[3];
};
#pragma pack(pop)
}
