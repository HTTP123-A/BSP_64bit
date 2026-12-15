// mission_progress.h - the part of a profile that remembers all missions: for each one the sum of its scores and how often it was played.
#pragma once
#include "score_record.h"

namespace mission {
struct PlayedMission { String name; ScoreRecord sum; s32 count; };
struct PlayedMissionOrder {
    static const String& name(const PlayedMission& item) { return item.name; }
    static const String& name(const String& name) { return name; }
    template <class A, class B> bool operator()(const A& a, const B& b) const { return game::compareNames(name(a), name(b)) < 0; }
};
struct MissionProgress {
    Tree<PlayedMission> missions;
    NamedNumbers bestAlone, sumOnline;

    MissionProgress* construct();
    void destruct();
    void write(const Archive& archive) const;
    void read(const Archive& archive);
    void commit(const String& name, const ScoreRecord& record);           // at the end of a mission
    s32 onlineScore() const;                                              // sum of all
    bool isCompleted(const String& name) const;
    PlayedMission& missionOf(const String& name);
private:
    void readMissions(const Archive& archive);
};
}  // namespace mission

namespace game {
template <> struct Element<mission::PlayedMission> {
    static void copy(mission::PlayedMission& to, const mission::PlayedMission& from) {
        to.name.construct(from.name.view());
        to.sum.copyFrom(from.sum);
        to.count = from.count;
    }
    static void end(mission::PlayedMission& item) { item.sum.destruct(); item.name.destroy(); }
};
}  // namespace game
