#pragma once
#include "../auto/auto_support.h"

namespace game::had7fe0 {
#pragma pack(push, 1)
struct FoliageSystem {
    u8 unknown_0[0x4];
    u8 field_4;                                                           // 1 = load the textures again
    u8 unknown_5[0x77];
    String bushTexture;
    String bushNormalTexture;
    String bushAtlas;
    String bushNormalAtlas;
};
#pragma pack(pop)
}
