// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h91b2e0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h91b2e0 {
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
        exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&lua, &globals), &scoring, kText_Scoring);
    }
    LuaValue key, value;
    exe::LuaObject_Construct(&key);
    exe::LuaObject_Construct(&value);
    LuaValue kill(scoring, kText_kill);
    readPairs(kill, key, value, self->kill);
    LuaValue remaining(scoring, kText_remaining);
    forEntries(remaining, key, value, [&] {
        UnitClass unitClass(key);
        float* place = exe::PointsByClass_At(&self->remaining, &unitClass.index);
        *place = exe::LuaObject_GetNumber(&value);
    });
    LuaValue damage(scoring, kText_damage);
    readPairs(damage, key, value, self->damage);

    readNumber(self->allyKill, scoring, kText_AllyKillMultiplier);
    readNumber(self->allyHit, scoring, kText_AllyHitMultiplier);
    readNumber(self->allyDamage, scoring, kText_AllyDamageMultiplier);
    readNumber(self->neutralKill, scoring, kText_NeutralKillMultiplier);
    readNumber(self->neutralHit, scoring, kText_NeutralHitMultiplier);
    readNumber(self->neutralDamage, scoring, kText_NeutralDamageMultiplier);
    readNumber(self->remainingMultiplier, scoring, kText_RemainingMultiplier);
    readNumber(self->suicide, scoring, kText_SuicideMultiplier);
    readNumber(self->commandMapUsage, scoring, kText_CommandMapUsageMultiplier);
    readNumber(self->commandViewTimeLimit, scoring, kText_CommandVienTimeLimit);
    readNumber(self->updateInterval, scoring, kText_InGameScoreUpdateTimeInterval, 1.0f);
    readNumber(self->recalcInterval, scoring, kText_ReCalcTimeInterval, 5.0f);
    readNumber(self->actionScore, scoring, kText_ActionScoreMultiplier, 1.0f);
    readNumber(self->skirmishScore, scoring, kText_SkirmishScoreMultiplier, 1.0f);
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
        path.construct(pointer<char>(kText_Scripts_datatables_Scoring_lua));
        exe::LuaStateOwner_RunScriptWithOverrides(&lua, &path, 0);
    }
    readScoring(self, lua);
    exe::LuaStateOwner_Close(&lua);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mission::MissionPlayerRecords_LoadScoring), "auto_mission", "MissionPlayerRecords_LoadScoring", GAME_MEMBER(MissionPlayerRecords_LoadScoring)},
};
extern "C" const x32::Fn k3a_0091B2E0 = GAME_MEMBER(MissionPlayerRecords_LoadScoring); extern "C" void k3_0091B2E0(x32::Cpu& c) { k3a_0091B2E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
