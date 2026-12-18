// profile.cpp - the content of quick, player and game. Each table is described once, in Describe(); Reader and Writer both follow that list.
#include "save_profile.h"
#include "save_common.h"
#include <climits>
#include <cmath>

namespace save {
namespace {

using Type = Value::Type;

// ---- single values ---------------------------------------------------------------------------------------------------------------
Value Make(bool v) { Value r; r.type = Type::Bool; r.flag = v; return r; }
Value Make(int v) { Value r; r.type = Type::Int; r.integer = v; return r; }
Value Make(float v) { Value r; r.type = Type::Float; r.number = v; return r; }
Value Make(const std::string& v) { Value r; r.type = Type::String; r.text = v; return r; }
Value MakeTable() { Value r; r.type = Type::Table; return r; }

// false = another type: the caller keeps its default
bool Take(const Value& v, bool& out) {
    if (v.type != Type::Bool) return false;
    out = v.flag;
    return true;
}
bool Take(const Value& v, int& out) {
    if (v.type == Type::Int) out = v.integer;
    else if (v.type == Type::Float && std::fabs(v.number) < double(INT_MAX)) out = int(v.number);
    else return false;
    return true;
}
bool Take(const Value& v, float& out) {
    if (v.type == Type::Float) out = float(v.number);
    else if (v.type == Type::Int) out = float(v.integer);
    else return false;
    return true;
}
bool Take(const Value& v, std::string& out) {
    if (v.type != Type::String) return false;
    out = v.text;
    return true;
}

Value& Add(Value& table, const char* key, Value v) {
    Field& f = table.fields.emplace_back();
    f.name = key;
    f.value = std::move(v);
    return f.value;
}
Value& Add(Value& table, int index, Value v) {
    Field& f = table.fields.emplace_back();
    f.kind = Field::Key::Index;
    f.index = index;
    f.value = std::move(v);
    return f.value;
}

// ---- Writer and Reader: the same calls, opposite directions -----------------------------------------------------------------------
class Writer {
public:
    static constexpr bool kReads = false;
    explicit Writer(Value& table) : t_(table) {}

    template <class K, class T> void Always(K key, const T& v, const T& = {}) { Add(t_, key, Make(v)); }
    template <class T> void Unless(const char* key, const T& v, const T& leftOut) { if (!(v == leftOut)) Add(t_, key, Make(v)); }
    // `write`: whether the game writes the table now
    template <class K, class F> bool Table(K key, bool write, F fields) {
        if (!write) return false;
        Value inner = MakeTable();
        Writer w(inner);
        fields(w);
        Add(t_, key, std::move(inner));
        return true;
    }
    void List(const char* key, const std::vector<std::string>& v, bool write = true) {
        Table(key, write, [&](Writer& w) { for (size_t i = 0; i < v.size(); ++i) w.Always(int(i), v[i]); });
    }
    template <class T> void Map(const char* key, const Named<T>& m, bool write = true) {
        if (write) Add(t_, key, FromMap(m));
    }
    template <class T> void MapIfAny(const char* key, const Named<T>& m) { Map(key, m, !m.empty()); }
    // values of 0 are not written
    void Points(const char* key, const Counts& m) {
        if (m.empty()) return;
        Value inner = MakeTable();
        for (const auto& e : m) if (e.second) Add(inner, e.first.c_str(), Make(e.second));
        Add(t_, key, std::move(inner));
    }
private:
    template <class T> static Value ToValue(const T& v) {
        if constexpr (std::is_arithmetic_v<T>) return Make(v);
        else if constexpr (std::is_same_v<T, ObjectivePoints>) return FromMap(Counts{{v.player, v.points}});
        else return FromMap(v);
    }
    template <class T> static Value FromMap(const Named<T>& m) {
        Value inner = MakeTable();
        for (const auto& e : m) Add(inner, e.first.c_str(), ToValue(e.second));
        return inner;
    }
    Value& t_;
};

class Reader {
public:
    static constexpr bool kReads = true;
    explicit Reader(const Value& table) : t_(table) {}

    template <class K, class T> void Always(K key, T& v, const T& missing = {}) {
        const Value* f = t_.Find(key);
        if (!f || !Take(*f, v)) v = missing;
    }
    template <class T> void Unless(const char* key, T& v, const T& leftOut) { Always(key, v, leftOut); }
    template <class K, class F> bool Table(K key, bool, F fields) {
        const Value* f = t_.Find(key);
        if (!f || f->type != Type::Table) return false;
        Reader r(*f);
        fields(r);
        return true;
    }
    void List(const char* key, std::vector<std::string>& v, bool = true) {      // up to the first gap, as the exe
        v.clear();
        const Value* f = t_.Find(key);
        if (!f || f->type != Type::Table) return;
        std::string s;
        size_t next = 0;                                                        // normally the fields stand in order
        for (int i = 0;; ++i) {
            const Value* e = nullptr;
            if (next < f->fields.size() && f->fields[next].kind == Field::Key::Index && f->fields[next].index == i) e = &f->fields[next++].value;
            else if (f->fields.size() < 4096) e = f->Find(i);                   // out of order; a huge list made up like that is cut here
            if (!e || !Take(*e, s)) return;
            v.push_back(s);
        }
    }
    template <class T> void Map(const char* key, Named<T>& m, bool = true) {
        m.clear();
        const Value* f = t_.Find(key);
        if (f && f->type == Type::Table) ToMap(*f, m);
    }
    template <class T> void MapIfAny(const char* key, Named<T>& m) { Map(key, m); }
    void Points(const char* key, Counts& m) {
        Map(key, m);
        if (m.empty() && Table(key, true, [](Reader&) {})) m.emplace_back("", 0);   // the game had only zeros: remember that the table is there
    }
private:
    template <class T> static void ToMap(const Value& table, Named<T>& m) {
        for (const Field& f : table.fields) {
            if (f.kind != Field::Key::Name) continue;
            T v{};
            if constexpr (std::is_arithmetic_v<T>) { if (!Take(f.value, v)) continue; }
            else if (f.value.type != Type::Table) continue;
            else if constexpr (std::is_same_v<T, ObjectivePoints>) {
                Counts players;
                ToMap(f.value, players);
                if (players.empty()) continue;
                v = {players.back().first, players.back().second};
            } else ToMap(f.value, v);
            m.emplace_back(f.name, std::move(v));
        }
    }
    const Value& t_;
};

// A table whose values are structures: { name = {...}, ... }
template <class T> void Each(Writer& a, const char* key, Named<T>& m) {
    a.Table(key, true, [&](Writer& w) { for (auto& e : m) w.Table(e.first.c_str(), true, [&](Writer& x) { Describe(x, e.second); }); });
}
template <class T> void EachOf(const Value& table, Named<T>& m) {
    m.clear();
    for (const Field& f : table.fields) {
        if (f.kind != Field::Key::Name || f.value.type != Type::Table) continue;
        Reader r(f.value);
        Describe(r, m.emplace_back(f.name, T{}).second);
    }
}

// ---- quick -------------------------------------------------------------------------------------------------------------------------
template <class A> void Describe(A& a, KeyBinding& k) {
    a.Always("deviceType", k.deviceType);
    a.Always("deviceIdx", k.deviceIndex);
    a.Always("key", k.key);
    a.Unless("slider", k.slider, false);
    a.Unless("reverse", k.reverse, false);
}
template <class A> void Describe(A& a, std::array<std::optional<KeyBinding>, 2>& keys) {
    for (int i = 0; i < 2; ++i) {
        KeyBinding k = keys[size_t(i)].value_or(KeyBinding{});
        [[maybe_unused]] const bool there = a.Table(i, k.deviceType != -1, [&](A& t) { Describe(t, k); });
        if constexpr (A::kReads) { if (there) keys[size_t(i)] = k; }
    }
}
void Describe(Writer& a, ControlSet& c) {
    Each(a, "inputSettings", c.actions);
    a.Map("sensitivitySettings", c.sensitivity);
}
void Describe(Reader& a, ControlSet& c);

template <class A, class Controls> void Describe(A& a, QuickOptions& q, Controls controls) {
    a.Unless("imperial", q.imperial, true);
    a.Unless("subtitle", q.subtitle, false);
    a.Unless("hints", q.hints, 2);
    a.Unless("cameraShake", q.cameraShake, true);
    a.Unless("TargetIndicator", q.targetIndicator, true);
    a.Always("masterVolume", q.masterVolume, 1.0f);
    a.Always("musicVol", q.musicVolume, 1.0f);
    a.Always("sfxVol", q.effectsVolume, 1.0f);
    a.Always("speechVol", q.speechVolume, 1.0f);
    a.Always("rumbleOff", q.rumbleOff);
    a.Unless("swapSticks", q.swapSticks, false);
    a.Unless("invertCameraY", q.invertCameraY, true);
    a.Unless("invertPlaneY", q.invertPlaneY, true);
    a.Unless("swapMapSticks", q.swapMapSticks, false);
    controls();
    a.Unless("HardwareReported", q.hardwareReported, false);
    a.Unless("waterDrops", q.waterDrops, true);
    a.Unless("oldFilmEffect", q.oldFilmEffect, 1);
    a.Unless("MotionBlur", q.motionBlur, true);
    a.Always("gamma", q.gamma);
    a.Always("markerAlpha", q.markerAlpha);
    a.Always("XboxCompatibilityMode", q.xboxCompatibility);
    a.Always("ShowSafeArea", q.showSafeArea);
    a.Always("CockpitMode", q.cockpitMode, true);
    a.Always("ClanText", q.clanText);
    a.List("DownloadedContent", q.downloadedContent);
}

// ---- player ------------------------------------------------------------------------------------------------------------------------
template <class A> void Describe(A& a, MissionRecord& r) {
    a.Always("play_time", r.playTime);
    const bool done = A::kReads || r.completed;
    if (done) {
        a.Always("mission_completed", r.completed);
        a.Unless("ranking", r.ranking, 0);
        a.Unless("completion_time", r.completionTime, 0.0f);
    }
    a.Unless("difficulty", r.difficulty, 0);
    a.Table("TotalScores", true, [&](A& t) {
        for (int i = 0; i < 3; ++i)
            t.Table(i, true, [&](A& p) {
                p.Always("completed", r.totals[size_t(i)].completed);
                p.Always("score", r.totals[size_t(i)].score);
            });
        t.Always("winnerMode", r.winnerMode);
    });
    a.Table("total", true, [&](A& t) {
        t.Always("mission", r.mission);
        t.Always("action", r.action);
        t.Always("ship", r.ship);
        t.Always("plane", r.plane);
        t.Always("command", r.command);
        t.Always("badge", r.badge);
        t.Always("total", r.total);
    });
    a.Table("ScoreMaps", true, [&](A& t) {
        t.Points("mission", r.missionPoints);
        t.Points("action", r.actionPoints);
        t.Points("plane", r.planePoints);
        t.Points("ship", r.shipPoints);
        t.Points("command", r.commandPoints);
        t.Points("actionMedals", r.actionMedals);
        t.Points("missionMedals", r.missionMedals);
    });
    a.Table("trace", true, [&](A& t) {
        t.MapIfAny("player_kills", r.playerKills);
        t.MapIfAny("player_damages", r.playerDamage);
        t.MapIfAny("party_kills", r.partyKills);
        t.MapIfAny("party_damages", r.partyDamage);
        t.MapIfAny("unit_remaining", r.unitsLeft);
        t.MapIfAny("unit_suicide", r.suicides);
        t.MapIfAny("unit_usage", r.unitUse);
    });
    a.Table("objective", true, [&](A& t) {
        t.Unless("allied_party", r.alliedParty, 0);
        t.Unless("japanese_party", r.japaneseParty, 0);
        t.Points("allied_losses", r.alliedLosses);
        t.Points("japanese_losses", r.japaneseLosses);
        t.MapIfAny("allied_primary_objectives", r.alliedPrimary);
        t.MapIfAny("allied_secondary_objectives", r.alliedSecondary);
        t.MapIfAny("allied_hidden_objectives", r.alliedHidden);
        t.MapIfAny("japanese_primary_objectives", r.japanesePrimary);
        t.MapIfAny("japanese_secondary_objectives", r.japaneseSecondary);
        t.MapIfAny("japanese_hidden_objectives", r.japaneseHidden);
    });
    a.Always("map_usage", r.mapUse);
    a.Always("usedSlot", r.usedSlot);
    CheckpointUse c = r.checkpoint.value_or(CheckpointUse{});
    [[maybe_unused]] const bool there = a.Table("ChackPointData", r.checkpoint.has_value(), [&](A& t) {
        t.Always("repairuses", c.repair);
        t.Always("formationuses", c.formation);
        t.Always("shipvsShip", c.shipVsShip);
        t.Always("islandCapture", c.islandCapture);
    });
    if constexpr (A::kReads) { if (there) r.checkpoint = c; }
}
template <class A> void Describe(A& a, MissionScore& m) {
    a.Table("sum", true, [&](A& t) { Describe(t, m.sum); });
    a.Always("count", m.count);
}
template <class A> void Describe(A& a, LobbyFilters& f) {
    int count = int(f.flags.size());
    a.Always("filterPlayerCount", f.playerCount);
    a.Always("filterFreeSlots", f.freeSlots);
    a.Always("filterLatency", f.latency);
    a.Always("arraySize", count);
    if constexpr (A::kReads) f.flags.assign(size_t(count < 0 ? 0 : count > 64 ? 64 : count), false);
    for (size_t i = 0; i < f.flags.size(); ++i) {
        bool flag = f.flags[i];
        a.Always(int(i), flag);
        f.flags[i] = flag;
    }
}
template <class A, class Score> void Describe(A& a, PlayerProfile& p, Score score) {
    a.Always("Name", p.name);
    a.Always("Version", p.version);
    a.Always("Voice", p.voice);
    a.Always("Difficulty", p.difficulty);
    a.Always("SelectedDifficulty", p.selectedDifficulty, p.difficulty);
    a.Always("JapanNoseArt", p.japaneseNoseArt, 1);
    a.Always("AlliedNoseArt", p.alliedNoseArt, 1);
    a.Always("DropRateTC", p.dropRateTC);
    a.Always("DropRateDC", p.dropRateDC);
    a.Always("SelectedMissionID", p.selectedMission);
    a.List("Bonus", p.bonus);
    a.List("Unlocks", p.unlocks);
    a.List("SeenUnlocks", p.seenUnlocks, !p.seenUnlocks.empty());
    a.List("AllSeenHints", p.seenHints, !p.seenHints.empty());
    LobbyFilters lobby = p.lobby.value_or(LobbyFilters{});
    [[maybe_unused]] const bool there = a.Table("SavedLobbyFilters", !lobby.flags.empty(), [&](A& t) { Describe(t, lobby); });
    if constexpr (A::kReads) { if (there) p.lobby = std::move(lobby); }
    a.Map("Achievements", p.achievements);
    score();
}

void Describe(Reader& a, ControlSet& c) {
    a.Map("sensitivitySettings", c.sensitivity);
}

// ---- game --------------------------------------------------------------------------------------------------------------------------
template <class A> void Describe(A& a, Checkpoint& c) {
    a.Always("__difficulty", c.difficulty);
    a.Always("__unlockFrom", c.unlockFrom, -1);
    a.Always("__unlockTo", c.unlockTo, -1);
    a.Always("__unlockName", c.unlockName);
    a.Always("__playTime", c.playTime);
}
bool OwnField(const Field& f) {
    static constexpr const char* names[] = {"__difficulty", "__unlockFrom", "__unlockTo", "__unlockName", "__playTime"};
    if (f.kind == Field::Key::Name) for (const char* n : names) if (f.name == n) return true;
    return false;
}

const Value* Root(const LuaText& doc, const char* name, std::string& err) {
    err.clear();
    const Value* v = doc.Global(name);
    if (v && v->type == Type::Table) return v;
    Fail(err, "the table is not in the file");
    return nullptr;
}
const Value* Table(const Value& t, const char* name) {
    const Value* v = t.Find(name);
    return v && v->type == Type::Table ? v : nullptr;
}
LuaText Doc(const char* name, Value table) {
    LuaText d;
    d.globals.emplace_back(name, std::move(table));
    return d;
}

}  // namespace

// ---- whole files -------------------------------------------------------------------------------------------------------------------
bool ReadQuick(const LuaText& doc, QuickOptions& out, std::string& err) {
    const Value* t = Root(doc, "Options", err);
    if (!t) return false;
    out = {};
    Reader a(*t);
    Describe(a, out, [&] {
        const Value* devices = Table(*t, "keyboardSetup");
        if (!devices) return;
        for (const Field& f : devices->fields) {
            if (f.kind != Field::Key::Name || f.value.type != Type::Table) continue;
            ControlSet& c = out.controls.emplace_back(f.name, ControlSet{}).second;
            Reader r(f.value);
            Describe(r, c);
            if (const Value* actions = Table(f.value, "inputSettings")) EachOf(*actions, c.actions);
        }
    });
    return true;
}
LuaText WriteQuick(const QuickOptions& q) {
    Value t = MakeTable();
    Writer a(t);
    QuickOptions copy = q;                                     // Describe() is shared with the reader and takes it writable
    Describe(a, copy, [&] { Each(a, "keyboardSetup", copy.controls); });
    return Doc("Options", std::move(t));
}

bool ReadPlayer(const LuaText& doc, PlayerProfile& out, std::string& err) {
    const Value* t = Root(doc, "PlayerProfile", err);
    if (!t) return false;
    out = {};
    Reader a(*t);
    Describe(a, out, [&] {
        const Value* score = Table(*t, "Score");
        if (!score) return;
        Reader s(*score);
        s.Map("singleBestScores", out.bestScores);
        s.Map("MultiScores", out.multiScores);
        if (const Value* missions = Table(*score, "missionScores")) EachOf(*missions, out.missions);
    });
    return true;
}
LuaText WritePlayer(const PlayerProfile& p) {
    Value t = MakeTable();
    Writer a(t);
    PlayerProfile copy = p;
    if (copy.version < 2) copy.version = 2;                    // as the exe
    if (copy.achievements.empty()) copy.achievements.emplace_back("RANK", 1);
    Describe(a, copy, [&] {
        a.Table("Score", true, [&](Writer& s) {
            s.Map("singleBestScores", copy.bestScores);
            s.Map("MultiScores", copy.multiScores);
            Each(s, "missionScores", copy.missions);
        });
    });
    return Doc("PlayerProfile", std::move(t));
}

bool ReadGame(const LuaText& doc, Checkpoints& out, std::string& err) {
    const Value* t = Root(doc, "BSP_Chk_Save", err);
    if (!t) return false;
    EachOf(*t, out);
    size_t i = 0;
    for (const Field& f : t->fields) {
        if (f.kind != Field::Key::Name || f.value.type != Type::Table) continue;
        Value& data = out[i++].second.data;
        data = MakeTable();
        for (const Field& e : f.value.fields) if (!OwnField(e)) data.fields.push_back(e);
    }
    return true;
}
LuaText WriteGame(const Checkpoints& c) {
    Value t = MakeTable();
    for (const auto& e : c) {
        Value one = MakeTable();
        Writer w(one);
        Checkpoint copy = e.second;
        Describe(w, copy);
        for (Field& f : copy.data.fields) one.fields.push_back(std::move(f));
        Add(t, e.first.c_str(), std::move(one));
    }
    return Doc("BSP_Chk_Save", std::move(t));
}

bool RebuildTyped(FileKind k, std::string_view text, std::string& again, std::string& about, std::string& err) {
    again.clear();
    about.clear();
    try {
        LuaText doc;
        if (!ParseLua(text, doc, err)) return false;
        if (k == FileKind::Quick) {
            QuickOptions q;
            if (!ReadQuick(doc, q, err)) return false;
            again = WriteLua(WriteQuick(q));
            size_t actions = 0;
            for (const auto& d : q.controls) actions += d.second.actions.size();
            about = std::to_string(q.controls.size()) + " control sets with " + std::to_string(actions) + " actions";
        } else if (k == FileKind::Player) {
            PlayerProfile p;
            if (!ReadPlayer(doc, p, err)) return false;
            again = WriteLua(WritePlayer(p));
            about = std::to_string(p.missions.size()) + " missions, " + std::to_string(p.unlocks.size()) + " unlocks and medals, " +
                    std::to_string(p.achievements.size()) + " achievements";
        } else if (k == FileKind::Game) {
            Checkpoints c;
            if (!ReadGame(doc, c, err)) return false;
            again = WriteLua(WriteGame(c));
            about = std::to_string(c.size()) + " checkpoints";
        } else {
            return Fail(err, "not one of the save files");
        }
        return true;
    } catch (...) {
        again.clear();
        return Fail(err, "out of memory");
    }
}

}  // namespace save
