#pragma once
#include <stdint.h>

enum LandState : uint8_t {
    S_MOVETO, S_FOLLOW, S_LINE, S_STANDBY, S_BEGIN, S_FINAL, S_PARK, S_ABORT,
    S_NONE = 0xFF
};

struct LandRuleIn {
    uint8_t state, done;
    int32_t mode, flight900;
    uint8_t abort66C, abort66D, isLeader, airborne, beginReady, finalReady;
};

struct LandAltIo {
    uint8_t flagBit0;
    float planeY, ownerY, hold, timer;
};

extern "C" {
uint8_t land_rule(const LandRuleIn* in);
void land_alt(LandAltIo* io, float dt);
int32_t land_pace(float* b0, float ac, float dt);
}
