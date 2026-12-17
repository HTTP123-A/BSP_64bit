#pragma once
#include "../auto/auto_support.h"

namespace game::scene_entity_layers_reset_all {
#pragma pack(push, 1)
struct Object_2;
struct EntityLayer {                                                      // a vector
    u8 unknown_0[0x4];
    Ref<Ref<Object_2>> first;
    Ref<Ref<Object_2>> last;
    u8 unknown_C[0x4];
};
struct SceneEntityLayers {
    u8 unknown_0[0x18C];
    EntityLayer layers[4];
};
#pragma pack(pop)
}
