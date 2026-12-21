#pragma once
#include "../runtime/guest.h"
#include "../clean/own/exe/addresses.h"
#include "../clean/own/shared/attack_trace.h"
#include <cstdio>
#include <cstdarg>
#include <unordered_map>

namespace attack_trace {
using namespace x32;
inline void (*logLine)(const char*, ...) = nullptr;

struct Track {
    u32 order, state, target;
    float last, next, gateTime;
    char detail[1024];
};
inline auto& tracks() {
    static thread_local std::unordered_map<u32, Track> records;
    return records;
}

inline void event(uintptr_t id, const char* format, ...) {
    const u32 plane = static_cast<u32>(id);
    char text[2048];
    va_list args;
    va_start(args, format);
    std::vsnprintf(text, sizeof text, format, args);
    va_end(args);
    if ((!std::strncmp(text, "event=gun ", 10) || !std::strncmp(text, "event=rack ", 11)) &&
        !tracks().count(plane)) return;
    if (!std::strncmp(text, "event=gate ", 11)) {
        auto& track = tracks()[plane];
        const float now = mf(game::exe::var::gameTime);
        if (track.gateTime != now) track.detail[0] = 0;
        track.gateTime = now;
        const auto used = std::strlen(track.detail);
        std::snprintf(track.detail + used, sizeof track.detail - used, " %s", text + 11);
    }
    logLine("ATTACK t=%.9g plane=%u %s", mf(game::exe::var::gameTime), plane, text);
}

inline void retire(u32 plane, const char* caller) {
    auto& records = tracks();
    const auto it = records.find(plane);
    if (it == records.end()) return;
    event(plane, "event=order_left old=%u caller=%s", it->second.order, caller);
    records.erase(it);
}

// Read cached poses only. Never refresh a transform or call a game predicate.
__declspec(noinline) inline void tick(const void* taskObject) {
    const u32 order = ga(taskObject);
    using namespace game::exe::var::rdata;
    const u32 table = m32(order);
    const char* task;
    u32 ref;
    switch (table) {
    case rdata_D20210: task = "level"; ref = 0x30; break;
    case rdata_D20E18: task = "dive"; ref = 0x30; break;
    case rdata_D213C8: task = "torpedo"; ref = 0xB4; break;
    case rdata_D1F738: task = "depth"; ref = 0x7C; break;
    case rdata_D05918: task = "rocket"; ref = 0x58; break;
    default: {
        const u32 p = m32(order + 0x2F4);
        if (tracks().erase(p)) event(p, "event=order_left new=%u caller=PilotBot_Tick", order);
        return;
    }
    }
    const u32 bot = order + 0x3F8, p = m32(bot + 4);
    if (!p) return;
    const u32 s = m32(order + 0x310), state = s ? m32(s) : 0;
    const u32 target = m32(bot + ref + 0x18);
    const float now = mf(game::exe::var::gameTime);
    auto& old = tracks()[p];
    if (old.order == order && old.target == target && old.state == s && now >= old.last && now + 0.00001f < old.next) return;
    if (old.order && (old.order != order || old.target != target))
        event(p, "event=order_changed old=%u new=%u caller=PilotBot_Tick", old.order, order);
    const bool changed = old.order != order || old.target != target || old.state != s;
    old.next = changed || now < old.last || now - old.next >= 0.2f ? now + 0.2f : old.next + 0.2f;
    old.order = order;
    old.state = s;
    old.target = target;
    old.last = now;
    const u32 pos = target ? target + 0xFC : bot + ref + 0x1C;
    const float x = mf(p + 0xFC), z = mf(p + 0x104);
    const float dx = mf(pos) - x, dz = mf(pos + 8) - z;
    const float turn = std::remainder(std::atan2(dx, dz) - mf(p + 0xC6C), 6.2831855f);
    const u32 cls = m32(p + 0x538);
    if (state == rdata_D20CC8) task = "glide";
    char timers[256] = {};
    if (state == rdata_D21320)
        std::snprintf(timers, sizeof timers, " remaining98=%.9g D90=%.9g selector134=%.9g S=%.9g", mf(s + 0x98),
            mf(bot + 0x90), mf(bot + 0x134), mf(bot + (mf(bot + 0x134) < 15 ? 0x80 : 0x7C)));
    if (table == rdata_D05918)
        std::snprintf(timers, sizeof timers, " nextCheck=%.9g interval=%.9g inRange=%d", mf(bot + 0xD0), mf(bot + 0xCC), m8(bot + 0x4C));
    event(p, "event=sample order=%u class=%u task=%s state=%u slot=%u target=%u x=%.9g z=%.9g range=%.9g height=%.9g speed=%.9g pitch=%.9g roll=%.9g heading_error=%.9g cross_track=%.9g rounds=%d%s%s",
          order, cls ? m32(cls + 0x70) : 0, task, state, s, target, x, z, std::hypot(dx, dz), mf(p + 0x100),
          mf(p + 0xB1C), mf(p + 0xC64), mf(p + 0xC68), turn, std::hypot(dx, dz) * std::sin(turn), int(m32(bot + 0x2C)),
          timers, old.gateTime == now ? old.detail : "");
}

__declspec(noinline) inline void torpedo(const void* state, float time, double error, bool expiry) {
    const u32 s = ga(state);
    const u32 bot = m32(s + 4), p = m32(bot + 4);
    const float roll = mf(p + 0xC68);
    const double fraction = expiry ? time - 1.0 : (time - 0.5) / (1.2f - 0.5);
    const double limit = 1.0471976f + (expiry ? 0.5235988f : 0.7853982f) *
        (fraction < 0 ? 0 : fraction > 1 ? -1 : -fraction);
    const bool immediate = !expiry && (time > 2.5 || error > 1.3962634801864624);
    event(p, "event=gate gate=%s countdown98=%.9g D90=%.9g selector134=%.9g S=%.9g time=%.9g error=%.9g limit=%.9g roll=%.9g immediate=%d test.time=%d test.heading=%d test.roll=%d",
          expiry ? "expiry" : "prepare", mf(s + 0x98), mf(bot + 0x90), mf(bot + 0x134),
          mf(bot + (mf(bot + 0x134) < 15 ? 0x80 : 0x7C)), time, error, limit, roll, immediate,
          immediate || time < (expiry ? 2.f : 1.5f), immediate || error < limit, immediate || roll < (expiry ? 0.6108653f : 0.5235988f));
}

inline void level(const void* approach, int first, int second, int owner) {
    event(m32(ga(approach) + 4), "event=gate gate=level flag18=%d flag19=%d owner3AE=%d test.release_flags=%d",
          first, second, owner, first || (second && owner));
}

inline const Listener recorder{event, retire, tick, torpedo, level};
}
