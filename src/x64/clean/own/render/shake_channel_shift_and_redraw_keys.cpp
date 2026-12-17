// by hand: fix_scene, 15.12.2026; the judge: proven
#include "shake_channel_shift_and_redraw_keys_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::render_shake_channel_shift_and_redraw_keys {
namespace {
// 454A50
float between(float low, float high) { return exe::Random_UniformFloatRange(1, low, high); }
float drawTurn(float strength, bool isQuiet) { return isQuiet ? 0.0f : between(-strength, strength); }
void drawTurns(ShakeChannel* self, ShakeKey& key, bool isOver) {
    key.turn.x = drawTurn(self->strength.x, self->isQuiet || isOver);
    key.turn.y = drawTurn(self->strength.y, self->isQuiet || isOver);
    key.turn.z = drawTurn(self->strength.z, self->isQuiet || isOver);
}

// moves the keys by so many places and makes new ones behind or before the place given
void ShakeChannel_ShiftAndRedrawKeys(ShakeChannel* self, s32 place, bool later, s32 shift) {
    ShakeKey* keys = self->keys;
    if (shift > 0) {
        for (s32 i = kKeys - 1; i >= shift; --i) keys[i] = keys[i - shift];
    }
    else if (shift < 0) {
        for (s32 i = 0; i < kKeys + shift; ++i) keys[i] = keys[i - shift];
    }
    if (later) {
        for (s32 i = place + 1; i < kKeys; ++i) {
            keys[i].time = between(0.25f, 1.0f) * self->step + keys[i - 1].time;
            drawTurns(self, keys[i], false);
        }
    }
    else {
        for (s32 i = place - 1; i >= 0; --i) {
            const float next = keys[i + 1].time;
            keys[i].time = next - between(0.25f, 1.0f) * self->step;
            drawTurns(self, keys[i], keys[i].time <= 0.0f);
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_ShakeChannel_ShiftAndRedrawKeys), "render_shake_channel_shift_and_redraw_keys", "ShakeChannel_ShiftAndRedrawKeys", GAME_MEMBER(ShakeChannel_ShiftAndRedrawKeys)},
};
extern "C" const x32::Fn k3a_00454A50 = GAME_MEMBER(ShakeChannel_ShiftAndRedrawKeys); extern "C" void k3_00454A50(x32::Cpu& c) { k3a_00454A50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
