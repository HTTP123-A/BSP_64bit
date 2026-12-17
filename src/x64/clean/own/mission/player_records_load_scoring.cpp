// by hand: fix_ai, 15.12.2026; the judge: proven
#include "player_records_load_scoring_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::mission_player_records_load_scoring {
namespace {
class LuaValue : public LuaObject {
public:
    LuaValue() : LuaObject{} {}
    LuaValue(LuaObject& table, u32 name) : LuaObject{} { exe::LuaObject_GetByName(&table, this, name); }
    LuaValue(const LuaValue&) = delete;
    LuaValue& operator=(const LuaValue&) = delete;
    ~LuaValue() { exe::LuaObject_Destruct(this); }
};

// the class of units that a key of the script names
struct UnitClass {
    OwnedString name;
    s32 index{};
    explicit UnitClass(LuaObject& key) {
        name.construct(exe::LuaObject_GetString(&key));
        index = exe::ReconCategory_IndexFromName(&name);
    }
};

// calls body(key, value) for every entry of the table; key and value belong to the caller
template <class Body> void forEntries(LuaObject& table, LuaObject& key, LuaObject& value, Body body) {
    for (exe::LuaObject_IterateFirst(&table, &key, &value); !exe::LuaObject_IsUnbound(&table, &key); exe::LuaObject_IterateNext(&table, &key, &value)) body();
}

// points for a pair of classes: {first = {second = points}}
void readPairs(LuaObject& table, LuaObject& first, LuaObject& row, PointsByPair& points) {
    forEntries(table, first, row, [&] {
        LuaValue second, number;
        exe::LuaObject_Construct(&second);
        exe::LuaObject_Construct(&number);
        forEntries(row, second, number, [&] {
            UnitClass secondClass(second), firstClass(first);
            float* place = exe::PointsByClass_At(exe::PointsByPair_At(&points, &firstClass.index), &secondClass.index);
            *place = exe::LuaObject_GetNumber(&number);
        });
    });
}

void readNumber(float& number, LuaObject& table, u32 name) {
    LuaValue value;
    number = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(&table, &value, name));
}

void readNumber(float& number, LuaObject& table, u32 name, float otherwise) {
    LuaValue value;
    number = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(&table, &value, name), otherwise);
}

void readScoring(MissionPlayerRecords* self, LuaStateOwner& lua) {
    LuaValue scoring;
    {
        LuaValue globals;
        exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&lua, &globals), &scoring, game::exe::var::text::Scoring);
    }
    LuaValue key, value;
    exe::LuaObject_Construct(&key);
    exe::LuaObject_Construct(&value);
    LuaValue kill(scoring, game::exe::var::text::kill);
    readPairs(kill, key, value, self->kill);
    LuaValue remaining(scoring, game::exe::var::text::remaining);
    forEntries(remaining, key, value, [&] {
        UnitClass unitClass(key);
        float* place = exe::PointsByClass_At(&self->remaining, &unitClass.index);
        *place = exe::LuaObject_GetNumber(&value);
    });
    LuaValue damage(scoring, game::exe::var::text::damage);
    readPairs(damage, key, value, self->damage);

    readNumber(self->allyKill, scoring, game::exe::var::text::AllyKillMultiplier);
    readNumber(self->allyHit, scoring, game::exe::var::text::AllyHitMultiplier);
    readNumber(self->allyDamage, scoring, game::exe::var::text::AllyDamageMultiplier);
    readNumber(self->neutralKill, scoring, game::exe::var::text::NeutralKillMultiplier);
    readNumber(self->neutralHit, scoring, game::exe::var::text::NeutralHitMultiplier);
    readNumber(self->neutralDamage, scoring, game::exe::var::text::NeutralDamageMultiplier);
    readNumber(self->remainingMultiplier, scoring, game::exe::var::text::RemainingMultiplier);
    readNumber(self->suicide, scoring, game::exe::var::text::SuicideMultiplier);
    readNumber(self->commandMapUsage, scoring, game::exe::var::text::CommandMapUsageMultiplier);
    readNumber(self->commandViewTimeLimit, scoring, game::exe::var::text::CommandVienTimeLimit);
    readNumber(self->updateInterval, scoring, game::exe::var::text::InGameScoreUpdateTimeInterval, 1.0f);
    readNumber(self->recalcInterval, scoring, game::exe::var::text::ReCalcTimeInterval, 5.0f);
    readNumber(self->actionScore, scoring, game::exe::var::text::ActionScoreMultiplier, 1.0f);
    readNumber(self->skirmishScore, scoring, game::exe::var::text::SkirmishScoreMultiplier, 1.0f);
    exe::MissionPlayerRecords_Reset(self);
    self->field_1424 = 0;
}

// 91B2E0
// reads the points and the multipliers from Scripts/datatables/Scoring.lua with a Lua state of its own
void MissionPlayerRecords_LoadScoring(MissionPlayerRecords* self) {
    LuaStateOwner lua{};
    exe::LuaStateOwner_Construct(&lua);
    exe::LuaStateOwner_Open(&lua, 1);
    {
        OwnedString path;
        path.construct(pointer<char>(game::exe::var::text::Scripts_datatables_Scoring_lua));
        exe::LuaStateOwner_RunScriptWithOverrides(&lua, &path, 0);
    }
    readScoring(self, lua);
    exe::LuaStateOwner_Close(&lua);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mission::MissionPlayerRecords_LoadScoring), "mission_player_records_load_scoring", "MissionPlayerRecords_LoadScoring", GAME_MEMBER(MissionPlayerRecords_LoadScoring)},
};
extern "C" const x32::Fn k3a_0091B2E0 = GAME_MEMBER(MissionPlayerRecords_LoadScoring); extern "C" void k3_0091B2E0(x32::Cpu& c) { k3a_0091B2E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
