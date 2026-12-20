// ocean_settings.h - what the exe kept about the sea in fixed data (Bước 2a S3a): one object, filled where the exe reads the word (a sea is made), read by the native sea only here.
#pragma once
#include "../shared/game.h"

namespace game::ocean {
struct OceanSettings {
    u8 hasHalfFloats = 0;                                                 // the card can draw into small floats: the pictures of the sea get them
    s32 askedQuality = 0;                                                 // the quality last asked for; nothing reads it
};
OceanSettings& settings();
}  // namespace game::ocean
