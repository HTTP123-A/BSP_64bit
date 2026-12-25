// time_compression.h - the rules of SetTimeCompression(factor) / GetTimeCompression(): how much faster than the clock on the wall a mission runs.
// Plain C++ without the game; time_compression.cpp gives it the facts of every frame. Tested by tests/time_compression.
#pragma once
#include <cstdint>

namespace script::time_compression {
constexpr float kNormal = 1.0f, kMost = 8.0f;

struct Facts {                                                                // of this frame
    bool inMission = false;                                                   // a mission runs: not a menu, not a load
    bool isNetwork = false;                                                   // several players share the clock
    bool hasEnded = false;                                                    // it has its result
    bool playTimeRuns = false;                                                // the clock of the score: scripts start it in the first moments and stop it when they decide the end
    bool showsFilm = false;                                                   // a film, or a scene shown by a movie camera
    bool isPaused = false;
    uint32_t mission = 0;                                                     // which start or load of a mission this is
};

// what a script asked for, inside the limits. No number at all is the normal pace
inline float clamped(float wanted) {
    if (!(wanted > kNormal)) return kNormal;
    return wanted < kMost ? wanted : kMost;
}
class Pace {
public:
    // why the mission has to run at the normal pace now; null: any pace is allowed. The pause is not here: it keeps the factor and stands still
    const char* refusal(const Facts& now) const {
        if (!now.inMission) return "no mission";
        if (now.isNetwork) return "multiplayer";
        if (now.hasEnded || (hasPlayed_ && !now.playTimeRuns)) return "mission end";
        if (now.showsFilm) return "film";
        return nullptr;
    }
    // The one place that ends a compression. Answers why it did, null: nothing changed
    const char* settle(const Facts& now) {
        const bool isNew = now.mission != mission_;
        mission_ = now.mission;
        if (isNew || !now.inMission) hasPlayed_ = false;
        hasPlayed_ = hasPlayed_ || now.playTimeRuns;
        const char* why = refusal(now);
        if (!why && isNew) why = "new mission";
        if (factor_ == kNormal) return nullptr;
        if (why) factor_ = kNormal;
        return why;
    }
    // answers the factor that holds from now on: 1 where it is refused
    float set(float wanted, const Facts& now) {
        settle(now);
        return factor_ = refusal(now) ? kNormal : clamped(wanted);
    }
    float factor() const { return factor_; }
    // the length of this frame's step: `seconds` is what the game made of it (0 in a pause, one short step when the pause is stepped by key)
    float step(float seconds, const Facts& now) const { return now.isPaused ? seconds : seconds * factor_; }

private:
    float factor_ = kNormal;
    uint32_t mission_ = 0;
    bool hasPlayed_ = false;                                                  // playTimeRuns was seen in this mission
};
}  // namespace script::time_compression
