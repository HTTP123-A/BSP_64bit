#pragma once
#include "../auto/auto_support.h"

namespace game::hb455c0 {
#pragma pack(push, 1)
struct Counted {
    s32 vtable;
    s32 references;
};
struct Rows {
    Ref<void> items;
    s32 count;
    s32 capacity;
};
struct MaterialStates {
    s32 vtable;
    s32 references;
    Rows rows;
};
struct MaterialPassBinding {
    s32 field_0;
    s32 field_4;
    s32 field_8[2];
};
struct MaterialPass {
    u8 unknown_0[0x14];
    s32 effectOwner;
    Ref<MaterialStates> renderStates;
    Ref<MaterialStates> thirdStates;
    Ref<MaterialStates> samplerStates;
    u8 pairs[0x30];
    Ref<Counted> field_54;
    Ref<Counted> field_58;
    Ref<MaterialPassBinding> bindings[4];
    u32 bindingCount;
    Ref<Counted> field_70;
    Ref<Counted> field_74;
    s32 field_78;
    s32 field_7C;
};
#pragma pack(pop)
}
