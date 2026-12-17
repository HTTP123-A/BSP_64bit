// by hand: fix_scene, 15.12.2026; the judge: proven
#include "traffic_config_load_party_pairs_calls.h"

namespace game::scene_traffic_config_load_party_pairs {
namespace {
// 49D690
TrafficGroups* newGroups() {
    auto* groups = as<TrafficGroups>(allocate(sizeof(TrafficGroups)));
    if (!groups) return nullptr;
    groups->vtable = game::exe::var::rdata::rdata_CE6600;
    groups->groups = exe::STL_TrafficGroupList_AllocateSentinel();
    groups->groupCount = 0;
    groups->field_18 = -1e+10f;
    groups->field_8 = 0;
    groups->field_4 = 0;
    groups->field_1C = 1.0f;
    return groups;
}

// every "name = name of the other party" of a Lua table
void readPairs(StringMap& pairs, LuaObject& table, LuaObject& key, LuaObject& value) {
    exe::LuaObject_IterateFirst(&table, &key, &value);
    while (!exe::LuaObject_IsUnbound(&key)) {
        const OwnedString name(exe::LuaObject_GetString(&key));
        const char* other = exe::LuaObject_GetString(&value);
        exe::TrafficPairMap_LookupOrInsert(&pairs, &name)->assign(other ? std::string_view(other) : std::string_view());
        exe::LuaObject_IterateNext(&table, &key, &value);
    }
}

void TrafficConfig_LoadPartyPairs(TrafficConfig* self) {
    self->groups.address = addressOf(newGroups());
    self->field_C = 0;
    LuaState state{};
    exe::LuaStateOwner_Construct(&state);
    exe::LuaStateOwner_Open(&state, 1);
    {
        const OwnedString path(pointer<char>(game::exe::var::text::Scripts_datatables_TrafficGlobals_lua));
        exe::LuaStateOwner_RunScriptWithOverrides(&state, &path, 0);
    }
    LuaObject globals{}, parties{}, key{}, value{}, pairs{}, vehicles{};
    exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&state, &globals), &parties, game::exe::var::text::PartyPairs);
    exe::LuaObject_Destruct(&globals);
    exe::LuaObject_Construct(&key);
    exe::LuaObject_Construct(&value);
    exe::LuaObject_GetByName(&parties, &pairs, game::exe::var::text::Soldiers);
    readPairs(self->soldierPairs, pairs, key, value);
    exe::LuaObject_Assign(&pairs, exe::LuaObject_GetByName(&parties, &vehicles, game::exe::var::text::Vehicles));
    exe::LuaObject_Destruct(&vehicles);
    readPairs(self->vehiclePairs, pairs, key, value);
    exe::LuaObject_Destruct(&pairs);
    exe::LuaObject_Destruct(&value);
    exe::LuaObject_Destruct(&key);
    exe::LuaObject_Destruct(&parties);
    exe::LuaStateOwner_Close(&state);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::TrafficConfig_LoadPartyPairs), "scene_traffic_config_load_party_pairs", "TrafficConfig_LoadPartyPairs", GAME_MEMBER(TrafficConfig_LoadPartyPairs)},
};
const bool installed = install(rows);
}  // namespace
}
