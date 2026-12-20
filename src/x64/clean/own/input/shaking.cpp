// shaking.cpp - shaking of the game pads. A pad keeps its requests in a tree by key; every tick each request runs, the finished ones are
// deleted, and each motor gets the strongest strength asked of it. Requests are objects of the game (fading, alternating, ...).
#include "../shared/owners.h"
#include "input.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include <cmath>

namespace input {
namespace {
struct ByKey {
    bool operator()(const ShakeEntry& e, u32 key) const { return e.key < key; }
    bool operator()(u32 key, const ShakeEntry& e) const { return key < e.key; }
};
using ShakeNode = Tree<ShakeEntry>::Node;
ShakeRequest* requestOf(const ShakeNode* n) { return n->value.request.get(); }
bool shakesPads() { return global<u8>(exe::var::input::shakesPads) != 0; }
s32 activePads() { const ClassDevices& pads = owners::inputDevices<Ref<InputDevices>>().get()->classes[kPad]; return pads.active.first ? static_cast<s32>(pads.active.last.address - pads.active.first.address) >> 2 : 0; }
template <class F> void eachActivePad(F f) {                              // as many as at the start; the list is read again for every pad
    const s32 count = activePads();
    for (s32 i = 0; i < count; ++i) {
        if (i >= activePads()) continue;
        if (Pad* pad = reinterpret_cast<Pad*>(owners::inputDevices<Ref<InputDevices>>().get()->classes[kPad].active.first.get()[i].get())) if (f(pad)) return;
    }
}
}  // namespace

ShakeRequest* shakeOf(Pad* pad, u32 key) {                                // 0xA94B50
    const ShakeNode* n = pad->shakes.find(key, ByKey{});
    return n == pad->shakes.endNode() ? nullptr : requestOf(n);
}
ShakeRequest* currentShake(u32 key) {                                     // 0xA94D40: on any pad in use
    ShakeRequest* found = nullptr;
    eachActivePad([&](Pad* pad) { found = shakeOf(pad, key); return found != nullptr; });
    return found;
}
void forgetIfOver(u32* key) { if (*key && !currentShake(*key)) *key = 0; }   // 0xA957D0: a handle of the game
void refreshMotor(Pad* pad, u32 motor) {                                  // 0xA949A0
    if (!shakesPads()) return;
    float strongest = 0.0f;
    for (ShakeNode* n = pad->shakes.first(); n != pad->shakes.endNode(); n = Tree<ShakeEntry>::next(n)) {
        const float strength = callVirtualFloat(requestOf(n), kShakeStrength);
        if (callVirtual<u32>(requestOf(n), kShakeMotor) == motor && strength > strongest) strongest = strength;
    }
    if (pad->motors[motor] != strongest) {
        pad->motors[motor] = strongest;
        callVirtual(pad, kSetMotor, {motor, strongest});
    }
}
void tickShakes(Pad* pad, float seconds) {                                // 0xA954C0
    const float before[limits::kPadMotors] = {pad->motors[0], pad->motors[1]};
    ShakeNode* n = pad->shakes.first();
    pad->motors[0] = pad->motors[1] = 0.0f;
    while (n != pad->shakes.endNode()) {
        ShakeNode* const here = n;
        n = Tree<ShakeEntry>::next(here);
        callVirtual(requestOf(here), kShakeTick, {seconds});
        if (callVirtual<bool>(requestOf(here), kShakeIsOver)) {
            if (ShakeRequest* r = requestOf(here)) callVirtual(r, kShakeDelete, {1});
            u32 next[4] = {};                                             // the iterator erase answers
            call(exe::fn::input::eraseShake, &pad->shakes, {next, &pad->shakes, here});
        } else if (shakesPads()) {
            const u32 motor = callVirtual<u32>(requestOf(here), kShakeMotor);
            const float strength = callVirtualFloat(requestOf(here), kShakeStrength);
            if (strength > pad->motors[motor]) pad->motors[motor] = strength;
        }
    }
    if (!shakesPads()) return;
    for (u32 m = 0; m < limits::kPadMotors; ++m)
        if (pad->motors[m] != before[m]) callVirtual(pad, kSetMotor, {m, pad->motors[m]});
}
void tickAllPads(float seconds) { eachActivePad([&](Pad* pad) { tickShakes(pad, seconds); return false; }); }   // 0xA95960
void addShake(Pad* pad, u32 key, ShakeRequest* request) {                 // 0xA95780
    ShakeEntry entry{key, {addressOf(request)}};
    u32 answer[4] = {};
    call(exe::fn::input::insertShake, &pad->shakes, {answer, &entry});
    refreshMotor(pad, callVirtual<u32>(request, kShakeMotor));
}
// two kinds of requests
void tickFading(FadingShake* s, float seconds) { s->elapsed = seconds + s->elapsed; }                        // 0xA93FC0
bool fadingIsOver(FadingShake* s) { return s->elapsed >= s->seconds; }                                       // 0x8723D0
void tickAlternating(AlternatingShake* s, float seconds) {                                                   // 0xA94510
    s->clock = static_cast<float>(std::fmod(static_cast<double>(seconds + s->clock), static_cast<double>(s->offSeconds + s->onSeconds)));
}

namespace {
x32::Rep rows[] = {
    {0xA94B50, "input_shaking", "shakeOf", GAME_MEMBER(shakeOf)},
    {0xA94D40, "input_shaking", "currentShake", GAME_MEMBER(currentShake)},
    {0xA957D0, "input_shaking", "forgetIfOver", GAME_MEMBER(forgetIfOver)},
    {0xA949A0, "input_shaking", "refreshMotor", GAME_MEMBER(refreshMotor)},
    {0xA954C0, "input_shaking", "tickShakes", GAME_MEMBER(tickShakes)},
    {0xA95960, "input_shaking", "tickAllPads", GAME_STDCALL(tickAllPads)},
    {0xA95780, "input_shaking", "addShake", GAME_MEMBER(addShake)},
    {0xA93FC0, "input_shaking", "tickFading", GAME_MEMBER(tickFading)},
    {0x8723D0, "input_shaking", "fadingIsOver", GAME_MEMBER(fadingIsOver)},
    {0xA94510, "input_shaking", "tickAlternating", GAME_MEMBER(tickAlternating)},
};
extern "C" const x32::Fn k3a_00A949A0 = GAME_MEMBER(refreshMotor); extern "C" void k3_00A949A0(x32::Cpu& c) { k3a_00A949A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A954C0 = GAME_MEMBER(tickShakes); extern "C" void k3_00A954C0(x32::Cpu& c) { k3a_00A954C0(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace input
