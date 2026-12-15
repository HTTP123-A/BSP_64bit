#pragma once
#include "../auto/auto_support.h"

namespace game::had7b90 {
#pragma pack(push, 1)
struct LandscapeModel {
    u8 unknown_0[0x20];
    String name;
};
struct BushGroup {
    Ref<LandscapeModel> landscape;
    u8 unknown_4[0x10];
    s32 field_14;
};
struct TreeGroup {
    Ref<LandscapeModel> landscape;
    u8 unknown_4[0x4];
    s32 field_8;
};
struct FoliageRefObject {
    u8 unknown_0[0x44];
    s32 users;
};
template <class T> struct PointerVector {
    u8 unknown_0[0x4];
    Ref<Ref<T>> first;
    Ref<Ref<T>> last;
    u32 room;

    u32 size() const { return first ? u32(last.get() - first.get()) : 0; }
};
struct FoliageSystem {
    u8 unknown_0[0x24];
    u32 field_24;
    u8 unknown_28[0x8];
    u32 field_30;
    u8 unknown_34[0x14];
    Ref<Ref<FoliageRefObject>> objects;
    s32 objectCount;
    u8 unknown_50[0x4];
    PointerVector<BushGroup> bushes;
    PointerVector<TreeGroup> trees;
    u8 unknown_74[0x8];
    String names[2];
    String loadedNames[2];
    s32 isLoaded[2];
};
static_assert(offsetof(FoliageSystem, isLoaded) == 0x9C);
struct TextureAtlas {
    u8 unknown_0[0x4];
};
#pragma pack(pop)
}
