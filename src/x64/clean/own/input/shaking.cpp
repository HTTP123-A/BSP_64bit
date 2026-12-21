// shaking.cpp - shaking of the game pads. A pad keeps its requests in a tree by key; every tick each request runs, the finished ones are
// deleted, and each motor gets the strongest strength asked of it. Requests are objects of the game (fading, alternating, ...).
#include "../shared/owners.h"
#include "input.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include <cmath>

namespace input {
namespace {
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
    auto& requests = padState(pad).requests;
    auto found = requests.find(key);
    return found == requests.end() ? nullptr : found->second;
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
    for (auto [key, request] : padState(pad).requests) {
        const float strength = callVirtualFloat(request, kShakeStrength);
        if (callVirtual<u32>(request, kShakeMotor) == motor && strength > strongest) strongest = strength;
    }
    auto& motors = padState(pad).motors;
    if (motors[motor] != strongest) {
        motors[motor] = strongest;
        callVirtual(pad, kSetMotor, {motor, strongest});
    }
}
void tickShakes(Pad* pad, float seconds) {                                // 0xA954C0
    auto& state = padState(pad);
    auto& motors = state.motors;
    const auto before = motors;
    auto& requests = state.requests;
    motors[0] = motors[1] = 0.0f;
    for (auto n = requests.begin(); n != requests.end();) {
        auto here = n++;
        auto* request = here->second;
        callVirtual(request, kShakeTick, {seconds});
        if (callVirtual<bool>(request, kShakeIsOver)) {
            if (ShakeRequest* r = request) callVirtual(r, kShakeDelete, {1});
            requests.erase(here);
        } else if (shakesPads()) {
            const u32 motor = callVirtual<u32>(request, kShakeMotor);
            const float strength = callVirtualFloat(request, kShakeStrength);
            if (strength > motors[motor]) motors[motor] = strength;
        }
    }
    if (!shakesPads()) return;
    for (u32 m = 0; m < limits::kPadMotors; ++m)
        if (motors[m] != before[m]) callVirtual(pad, kSetMotor, {m, motors[m]});
}
void pumpRequests(void* pad, float seconds) { tickShakes(static_cast<Pad*>(pad), seconds); }
void refreshChannel(void* pad, u32 motor) { refreshMotor(static_cast<Pad*>(pad), motor); }
void tickAllPads(float seconds) { eachActivePad([&](Pad* pad) { tickShakes(pad, seconds); return false; }); }   // 0xA95960
void addShake(Pad* pad, u32 key, ShakeRequest* request) {                 // 0xA95780
    padState(pad).requests.emplace(key, request);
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
