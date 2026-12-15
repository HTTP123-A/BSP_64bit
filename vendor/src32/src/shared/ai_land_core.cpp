// Codex (MOD\agents\codex\a3_land, 08/12): land task rule + hold altitude + pacing; rule truth table 27648/27648,
// floats bit-exact vs the exe at PC24 (6008 cases, 5/5 mutations caught). Copied by L; edit there, not here.
#include "ai_land_core.h"
#include <cmath>

// PC24 rounds the significand after arithmetic, but retains the x87
// exponent until FSTP. This matters when the next operation cancels.
static double pc24(double value) {
    if (!std::isfinite(value)) return value;
    int exponent;
    const float fraction = static_cast<float>(std::frexp(value, &exponent));
    return std::ldexp(static_cast<double>(fraction), exponent);
}

static LandState pick(const LandRuleIn& in) {
    if (!in.airborne) return S_PARK;
    return in.isLeader ? S_MOVETO : S_FOLLOW;
}

uint8_t land_rule(const LandRuleIn* in) {
    uint8_t state = in->state;
    if (state == S_NONE) return S_NONE;
    if (in->done && state != S_MOVETO && state != S_FOLLOW) {
        state = (state == S_LINE || state == S_STANDBY) ? pick(*in) : S_ABORT;
    }
    if ((in->flight900 == 4 || in->flight900 == 5) &&
        state != S_ABORT && state != S_PARK) return S_PARK;

    switch (state) {
    case S_BEGIN:
        if (in->mode != 4) return S_ABORT;
        return in->beginReady ? S_FINAL : S_BEGIN;
    case S_FINAL:
        if (in->mode != 4) return S_ABORT;
        return in->finalReady ? S_PARK : S_FINAL;
    case S_ABORT:
        if (in->abort66C) return S_STANDBY;
        return in->abort66D ? S_PARK : S_ABORT;
    case S_PARK:
        return S_PARK;
    default:
        switch (in->mode) {
        case 1: return pick(*in);
        case 2: return in->isLeader ? S_STANDBY : S_LINE;
        case 3: return S_STANDBY;
        case 4: return S_BEGIN;
        default: return state;
        }
    }
}

void land_alt(LandAltIo* io, float dt) {
    if (io->flagBit0 & 1) {
        const double gain = pc24(50.0 * dt);
        const float raised = static_cast<float>(gain + io->hold);
        const float cap = (io->planeY + 50.0f) - io->ownerY;
        io->hold = cap > raised ? raised : cap;
        io->timer = 0.0f;
    } else {
        io->timer += dt;
        if (io->timer > 6.0f && io->hold > 0.0f) {
            const double drop = pc24(60.0 * dt);
            io->hold = static_cast<float>(io->hold - drop);
            if (io->hold < 0.0f) io->hold = 0.0f;
        }
    }
}

int32_t land_pace(float* b0, float ac, float dt) {
    if (!(dt >= *b0)) {
        *b0 -= dt;
        return 0;
    }
    *b0 = static_cast<float>(*b0 + pc24(static_cast<double>(ac) - dt));
    return 1;
}

