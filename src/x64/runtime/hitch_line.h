// hitch_line.h - the "hitch:" line of a long frame, whose time it was, how many lines a session may have, and the summary (ng2_hitch, 25.12.2026).
// Text and arithmetic only: hitch_host_frame.inl feeds it on the renderer's thread, tests/frame_owner checks it.
//   hitch: frame 5505 64.9 ms in play, most: game step 45.1 ms | game thread 66.0 ms: step 48.1 (script 3.0), draw 2.0, load 9.2 (files 7.9 in 12 reads 1 opens, longest 6.1 models/x.mmod), sound 1.0,
//   log 0.0, window 0.1, waits 2.2 (sleep 0.0, threads 0.0, locks 0.0, jobs 0.0, renderer 2.2, longest 2.2 renderer), not named 3.4, page faults 312 major 4 | renderer 64.9 ms: shaders 0.0 (0), screen 0.3, draws 5.1 (op7 ..), waited for the game 59.5
// A number in front of brackets holds what is in them. "game thread": its frame N, the sum of its parts; "renderer": from picture N-1 to picture N, the sum of its parts.
// Why these two belong together stands in frame_owner.h.
#pragma once
#include "frame_owner.h"
#include <cstdarg>
namespace x32::whose {
enum Owner : uint8_t { Shaders = kParts, Screen, Draws, kOwners };         // after the parts of the game's thread: those of the renderer
inline const char* owner_name(int o) {
    static const char* const n[kOwners] = {"not named", "game step", "script", "game draw", "loading", "sound", "log", "file", "sleep", "other threads", "locks", "jobs", "renderer thread", "window",
                                           "shader creation", "screen", "renderer draws"};
    return o >= 0 && o < kOwners ? n[o] : "?";
}
struct Picture {                                                           // the renderer's side: from the last picture to this one
    uint32_t frame; double ms, shaders, screen, idle;                      // idle: it waited for the game
    uint32_t made; const char* ops;                                        // made: shaders, variants and layouts; ops: the longest kinds of records
    double draws() const { const double d = ms - shaders - screen - idle; return d > 0 ? d : 0; }
};
struct Blame { uint8_t owner; double ms; };
// The part with the most time in this picture. A part of the game counts only as far as the renderer waited for the game: what it did beside a busy renderer delayed
// nothing. The game's wait for the renderer is no owner while the renderer works: then the renderer's own part is.
inline Blame blame(const Picture& p, const Record* r) {
    Blame b{Draws, p.draws()};
    if (p.shaders > b.ms) b = {Shaders, p.shaders};
    if (p.screen > b.ms) b = {Screen, p.screen};
    if (!r || r->foreign) { if (p.idle > b.ms) b = {Rest, p.idle}; return b; }
    for (uint8_t k = 0; k < kParts; ++k) {
        double ms = static_cast<double>(r->part_ns[k]) * 1e-6;
        if (k == Renderer) ms -= p.ms - p.idle;
        if (ms > p.idle) ms = p.idle;
        if (ms > b.ms) b = {k, ms};
    }
    return b;
}
struct Text {
    char* b; size_t size, n = 0;
#if defined(__GNUC__)
    __attribute__((format(printf, 2, 3)))
#endif
    void add(const char* f, ...) { if (n + 1 >= size) return; va_list a; va_start(a, f); const int k = vsnprintf(b + n, size - n, f, a); va_end(a); if (k > 0) n += static_cast<size_t>(k) < size - n ? static_cast<size_t>(k) : size - n - 1; }
};
inline const char* phase_text(uint8_t p) { return p == Play ? "in play" : p == Loading ? "loading" : "in the menu"; }
inline void hitch_text(char* to, size_t size, const Picture& p, const Record* r, const Blame& b) {
    Text t{to, size}; to[0] = 0; t.add("hitch: frame %u %.1f ms %s, most: %s %.1f ms", p.frame, p.ms, r ? phase_text(r->phase) : "", owner_name(b.owner), b.ms);
    const auto ms = [&](int k) { return static_cast<double>(r->part_ns[k]) * 1e-6; };
    if (!r) t.add(" | game thread: no record");
    else if (r->foreign) t.add(" | game thread: picture of another thread, its own frame takes %.1f ms so far, now in %s", static_cast<double>(r->all_ns) * 1e-6, name_of(r->inside));
    else {
        t.add(" | game thread %.1f ms: step %.1f (script %.1f), draw %.1f, load %.1f (files %.1f in %u reads %u opens", static_cast<double>(r->all_ns) * 1e-6, ms(Step) + ms(Script), ms(Script), ms(Draw), ms(Load) + ms(File), ms(File), r->reads, r->opens);
        if (r->read_ns) t.add(", longest %.1f %s", static_cast<double>(r->read_ns) * 1e-6, r->read_name[0] ? r->read_name : "(no name)");
        t.add("), sound %.1f, log %.1f, window %.1f, waits %.1f (sleep %.1f, threads %.1f, locks %.1f, jobs %.1f, renderer %.1f", ms(Sound), ms(Log), ms(Window), ms(Nap) + ms(Threads) + ms(Locks) + ms(Jobs) + ms(Renderer), ms(Nap), ms(Threads), ms(Locks), ms(Jobs), ms(Renderer));
        if (r->wait_ns) t.add(", longest %.1f %s", static_cast<double>(r->wait_ns) * 1e-6, name_of(r->wait_part));
        if (r->wait_ns && r->wait_from) t.add(" from %08X", r->wait_from);
#ifdef _WIN32
        t.add("), not named %.1f, page faults %u (all threads)", ms(Rest), r->minor);
#else
        t.add("), not named %.1f, page faults %u major %u", ms(Rest), r->minor, r->major);
#endif
    }
    t.add(" | renderer %.1f ms: shaders %.1f (%u), screen %.1f, draws %.1f", p.ms, p.shaders, p.made, p.screen, p.draws());
    if (p.ops && *p.ops) t.add(" (%s)", *p.ops == ' ' ? p.ops + 1 : p.ops);
    t.add(", waited for the game %.1f", p.idle);
}
// Lines per session: 60 at once, then one for every 5 s that pass, so hours of play never go blind and a bad minute does not fill the log. A frame of 250 ms or
// more may borrow 20 more. What gets no line is counted in the summary.
struct Budget {
    double have = 60; int64_t last = 0;
    bool take(int64_t now_us, double ms) {
        if (last) { have += static_cast<double>(now_us - last) / 5e6; if (have > 60) have = 60; }
        last = now_us; if (have < (ms >= 250 ? -19 : 1)) return false;
        have -= 1; return true;
    }
};
struct Totals {
    uint32_t frames[kOwners], in_phase[3], all, silent, said; double ms[kOwners], phase_ms[3], sum;   // said: `all` at the last summary
    void count(const Blame& b, uint8_t phase, double frame_ms, bool has_line) {
        ++all; sum += frame_ms; ++frames[b.owner]; ms[b.owner] += frame_ms; const int k = phase < 3 ? phase : 0; ++in_phase[k]; phase_ms[k] += frame_ms; silent += !has_line;
    }
    void text(char* to, size_t size, int limit_ms) const {
        Text t{to, size}; to[0] = 0; t.add("hitch summary: %u frames of %d ms and more, %.0f ms in all", all, limit_ms, sum);
        bool used[kOwners] = {}; const char* sep = " | by owner: ";
        for (int n = 0; n < kOwners; ++n) {
            int best = -1; for (int k = 0; k < kOwners; ++k) if (!used[k] && frames[k] && (best < 0 || ms[k] > ms[best])) best = k;
            if (best < 0) break; used[best] = true; t.add("%s%s %u (%.0f ms)", sep, owner_name(best), frames[best], ms[best]); sep = ", ";
        }
        t.add(" | in play %u (%.0f ms), loading %u (%.0f ms), menu %u (%.0f ms) | %u without a line", in_phase[Play], phase_ms[Play], in_phase[Loading], phase_ms[Loading], in_phase[Menu], phase_ms[Menu], silent);
    }
};
}
