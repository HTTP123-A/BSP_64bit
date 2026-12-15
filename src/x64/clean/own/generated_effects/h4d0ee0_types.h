#pragma once
#include "../auto/auto_support.h"

namespace game::h4d0ee0 {
#pragma pack(push, 1)
struct Effect {
    s32 vtable;
    s32 references;
};
struct EffectHandles {
    u8 unknown_0[0x10];
};
struct SceneRecord {
    u8 unknown_0[0xC6C];
    Ref<String> effectNames;
    s32 effectCount;
    u8 unknown_C74[0xDC];
    EffectHandles effects;
};
#pragma pack(pop)
}
