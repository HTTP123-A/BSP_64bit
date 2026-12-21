#pragma once
#include "own/native64/embedded.h"
#include "own/native64/marshal_bot_aim.h"

namespace game::ai {
struct BotAimShell {
    std::uint8_t observerAndPosition[40];
    float offsetX, offsetY, offsetZ, errorX, errorY, errorZ;
    std::uint8_t ballistics[32];
    float elapsed;
};
struct BotAim {
    float offsetX, offsetY, offsetZ, errorX, errorY, errorZ;
    float elapsed;

    void write(void* target) const {
        native64::BotAimMarshal::exportTo(*this, *static_cast<BotAimShell*>(target));
    }
};
using AimRecords = native64::Embedded<BotAimShell, BotAim, native64::BotAimMarshal, 0>;
inline BotAim& aimOf(const void* target) {
    return AimRecords::read(AimRecords::key(target));
}
inline BotAim& startAim(void* target, float x, float y, float z, float elapsed) {
    auto& aim = *AimRecords::owners().make(AimRecords::key(target));
    aim = {x, y, z, x, y, z, elapsed};
    aim.write(target);
    return aim;
}
}  // namespace game::ai
