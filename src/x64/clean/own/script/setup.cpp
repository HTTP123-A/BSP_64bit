// setup.cpp - script functions that prepare a mission: loading, classes of units, light, sky, rain, things in the water, message maps, powerups, kept scores.
#include "../shared/owners.h"
#include "call.h"
#include "calls_setup.h"

namespace script {
namespace {
constexpr float kRadians = 3.14159274f / 180.0f;

// ---- loading screen
bool isRunning() { return owners::game<Ref<Game>>().get()->isLoaded > 0; }
void loadingStart(Call&) {
    if (isRunning()) return;
    clearWaitingMessages();
    takeControl(true);
    placeListener();
    updateEffects(0.0f, owners::game<Ref<Game>>().get()->sceneCamera.get());
    showWait(owners::pleaseWait<Ref<WaitScreen>>().get());
}
void loadingFinish(Call&) {
    if (isRunning()) return;
    hideWait(owners::pleaseWait<Ref<WaitScreen>>().get());
    takeControl(false);
}
void addLockitPath(Call& call) { registerTexts(Text(call, 0)); }
void loadSelectedPaths(Call&) { reloadTexts(); }
void mpak(Call& call) { enterFileBlock(Text(call, 0)); }
void showSafeZoneOf(Call&) { showSafeZone(); }
void regionOf(Call& call) { call.pushText(region()); }

// ---- classes of units
// PrepareClass(numbers ...): loads them now. The voices of a side are needed too: side 1 for the nations 1 and 4, side 0 for the others.
// As the exe (8C9075..8C92F3): each argument is read three times; the nation is the path "VehicleClass.<number>.Race" in the mission's
// globals (ResolveDotPath: a field first, then the entry of that number), taken when it is a whole number, found or not
void prepareClass(Call& call) {
    for (int32_t k = 0; k < call.count(); ++k) {
        (void)call.integer(k);                                               // for the "Prepare class %d" line (4254B0), whose body is empty
        const int32_t number = call.integer(k);
        LuaValue nation;
        {
            const game::OwnedString tail(".Race"), head("VehicleClass.");
            game::String withNumber, path;
            thiscall<game::String*, ::game::exe::fn::other::BSP_NativeString_ConcatInt>(&head, &withNumber, number);
            thiscall<game::String*, ::game::exe::fn::other::BSP_NativeString_Concat>(&withNumber, &path, &tail);
            {
                LuaValue globals;
                uint8_t found = 0;
                lua_cpp::getGlobals(reinterpret_cast<lua_cpp::LuaStateOwner*>(&owners::game<Ref<Game>>().get()->missionLua), &globals);
                thiscall<LuaObject*, ::game::exe::fn::script::BSP_LuaObject_ResolveDotPath>(&globals, &nation, &path, &found);
            }
            path.destroy();
            withNumber.destroy();
        }
        if (thiscall<bool, ::game::exe::fn::mission::isWhole>(&nation)) {
            const int32_t race = lua_cpp::toInteger(&nation);
            needClassFor(number, race == 1 || race == 4 ? 1 : 0);
        }
        vehicleClass(call.integer(k));
    }
}
void unloadClass(Call& call) {
    for (int32_t k = 0; k < call.count(); ++k) {
        ClassList* const list = classList();
        const int32_t number = call.place(k, game::limits::kUnitClasses);
        if (number < 0) continue;
        const int32_t place = list->placeOf[number];
        if (place >= list->count) growClassList(list, place + 1);
        list->loaded.get()[place].set(nullptr);
    }
}
void isClassChanged(Call& call) {
    const int32_t number = call.place(0, game::limits::kUnitClasses);
    call.push(number >= 0 && classList()->usedInstead[number] != number);
}

// ---- light, sky, water. SetLight({Ambient = {r, g, b}, Diffuse = {r, g, b}, HorizontalAngle, VerticalAngle}): colours 0 .. 255, degrees
Colour colourOf(const LuaObject* table, const char* name) {
    LuaValue colour, part[3];
    lua_cpp::getByName(table, &colour, name);
    const auto share = [&](int32_t i) { return lua_cpp::toFloat(lua_cpp::getByIndex(&colour, &part[i], i + 1)) / 255.0f; };
    const float red = share(0), green = share(1), blue = share(2);
    return {red, green, blue, 1.0f};
}
void setLight(Call& call) {
    SceneLight& light = *owners::game<Ref<Game>>().get()->light.get();
    call.read(0, [&](const LuaObject* table) {
        light.ambient = colourOf(table, "Ambient");
        light.diffuse = colourOf(table, "Diffuse");
        LuaValue horizontal, vertical;
        light.horizontal = thiscall<float, ::game::exe::fn::luaReference::getFloatOrDefault>(lua_cpp::getByName(table, &horizontal, "HorizontalAngle"), 0.0f) * kRadians;
        light.vertical = thiscall<float, ::game::exe::fn::luaReference::getFloatOrDefault>(lua_cpp::getByName(table, &vertical, "VerticalAngle"), 0.0f) * kRadians;
    });
    ensureLight();
}
void setSkyOf(Call& call) { setSky(Text(call, 0)); }
void setShallowWaterOf(Call& call) {
    if (void* const water = world()->waters->shallow.get()) setShallowWater(water, Text(call, 0));
}
void setRainDropPercent(Call& call) {
    const float share = call.number(0) / 100.0f;
    setRainDrops(share);
    field<float>(owners::sounds<Ref<Sound>>().get()->rain.get(), 0x70) = share;                         // how loud the rain is
}
// SetOldCloudAlpha(alpha): the clouds, the clouds in them, and everything in these
void setOldCloudAlpha(Call& call) {
    const float alpha = call.number(0);
    const auto fade = [&](CloudNode* node) { if (node->isOf(cloudKind())) setCloudAlpha(node, alpha); };
    for (CloudNode* outer = owners::game<Ref<Game>>().get()->clouds->first.get(); outer != nullptr; outer = outer->next.get()) {
        fade(outer);
        for (CloudNode* inner = outer->firstChild.get(); inner != nullptr; inner = inner->next.get()) {
            fade(inner);
            for (CloudNode* node = inner->firstChild.get(); node != nullptr; node = node->next.get()) setAlphaOfAll(node, alpha);
        }
    }
}
void insertFishSchool(Call& call) { addFish(call.integer(0), call.vector(1)); }
void tempAddFloatsam(Call& call) { call.read(0, [](const LuaObject* o) { addFloatsam(*o); }); }
void tempAddAnim(Call& call) { call.read(0, [](const LuaObject* o) { addTraffic(*o); }); }
void removeTempAdded(Call& call) { removeAdded(Text(call, 0)); }

// ---- message maps. LoadMessageMap(name, number): the host tells the other machines
template <void (*change)(const String&, int32_t), bool unload> void messageMap(Call& call) {
    constexpr int32_t kHost = 1;
    const Text name(call, 0);
    const int32_t number = call.integer(1);
    change(name, number);
    if (owners::game<Ref<Game>>().get()->sessionMode == kHost) sendToAll(MapMessage(name, number, unload));
}

// ---- rules
void disableBoatFormations(Call& call) { owners::game<Ref<Game>>().get()->noBoatFormations = call.boolean(0); }
void columnsNearIslands(Call& call) { owners::game<Ref<Game>>().get()->columnsNearIslands = call.boolean(0); }
void avoidAllShips(Call& call) { field<uint8_t>(cdecl_<void*, ::game::exe::fn::settings::get>(), 4) = call.boolean(0); }

// ---- kept scores and powerups
void ignoreOwnLosses(Call&) { owners::game<Ref<Game>>().get()->scoring->ignoresOwnLosses = 1; }
void addPartyLoss(Call& call) { addSideLoss(call.integer(0), Text(call, 1), call.integer(2, 1)); }
void grantUnlock(Call& call) { unlock(Text(call, 0)); }
// ScoringGetUnitTypeShotDown(by this player ?, kind of unit) -> number
void getShotDown(Call& call) {
    constexpr uint32_t kByPlayer = 0x1EC, kByAll = 0x1F8;
    // DIFFS1219: 8D0263 reads the flag before 4B4750 is asked for the lists. The exe then copies the whole map (58D930), finds the name in the copy and frees it;
    // the name is looked up in the map itself here: same number, only the blocks given back differ
    const bool byPlayer = call.boolean(0);
    const uint32_t lists = game::addressOf(commit());
    call.push(ptr<const NameCounts>(lists + (byPlayer ? kByPlayer : kByAll))->at(Text(call, 1)));
}
void clearAllMissionsScore(Call&) {
    ScoreSet& set = *owners::game<Ref<Game>>().get()->missionScores.get();
    ScoreNode* const end = set.end.get();
    eraseAll(&set, end->root.get());
    end->root.address = end->left.address = end->right.address = game::addressOf(end);
    set.count = 0;
    resetRecords(owners::game<Ref<Game>>().get()->scoring.get());
}
void preparePowerupOf(Call& call) { if (call.count() == 1) call.read(0, [](const LuaObject* o) { preparePowerup(o); }); }
// the exe reads the local player before it looks at the arguments (8EB3F4)
void getAvailablePowerups(Call& call) {
    const int32_t local = owners::game<Ref<Game>>().get()->localPlayer;
    pushPowerupNames(call.has(0) ? call.integer(0) : local, &call.frame);
}
// AddPowerup([player,] table)
void addPowerup(Call& call) {
    const bool named = call.count() != 1;
    const int32_t player = named ? call.integer(0) : owners::game<Ref<Game>>().get()->localPlayer;
    call.read(named ? 1 : 0, [&](const LuaObject* o) { grantPowerup(player, o); });
}
void nothing(Call&) {}                                                       // the publisher took the body out

const Row kRows[] = {
    ROW(0x8CC850, "Loading_Start", loadingStart),
    ROW(0x8C77F0, "Loading_Finish", loadingFinish),
    ROW(0x8C76C0, "Loading_Progress", nothing),
    ROW(0x8C5040, "AddLockitPathToSelection", addLockitPath),
    ROW(0x8C5230, "LoadSelectedPaths", loadSelectedPaths),
    ROW(0x8C5820, "Mpak", mpak),
    ROW(0x8C59D0, "ShowSafeZone", showSafeZoneOf),
    ROW(0x8C7D20, "Region", regionOf),
    ROW(0x8C8F70, "PrepareClass", prepareClass),
    ROW(0x8CC630, "UnloadClass", unloadClass),
    ROW(0x8CC4B0, "IsClassChanged", isClassChanged),
    ROW(0x8C44B0, "SetLight", setLight),
    ROW(0x8C49A0, "SetSky", setSkyOf),
    ROW(0x8C4B50, "SetShallowWater", setShallowWaterOf),
    ROW(0x8C7F50, "SetRainDropNumPercent", setRainDropPercent),
    ROW(0x8C8090, "SetOldCloudAlpha", setOldCloudAlpha),
    ROW(0x8C2970, "InsertFishSchool", insertFishSchool),
    ROW(0x8C5B80, "TempAddFloatsam", tempAddFloatsam),
    ROW(0x8C5CD0, "TempAddAnim", tempAddAnim),
    ROW(0x8C5E20, "RemoveTempAddedStuff", removeTempAdded),
    ROW(0x8C61C0, "LoadMessageMap", (messageMap<loadMessageMap, false>)),
    ROW(0x8C6490, "UnloadMessageMap", (messageMap<unloadMessageMap, true>)),
    ROW(0x8BE010, "Hack_DisableBoatFormations", disableBoatFormations),
    ROW(0x8BE180, "Hack_ForceColumnFormationNearIslands", columnsNearIslands),
    ROW(0x8D0740, "NavigatorSetAvoidAllShipCollision", avoidAllShips),
    ROW(0x8C3EA0, "Scoring_IgnorePlayersPartyLosses", ignoreOwnLosses),
    ROW(0x8C3FE0, "Scoring_AddPartyLoss", addPartyLoss),
    ROW(0x8CB920, "ScoringGrantUnlock", grantUnlock),
    ROW(0x8D0140, "ScoringGetUnitTypeShotDown", getShotDown),
    ROW(0x8D2D60, "ScoringClearAllMissionsScore", clearAllMissionsScore),
    ROW(0x8EA610, "PreparePowerup", preparePowerupOf),
    ROW(0x8EB350, "GetAvailablePowerups", getAvailablePowerups),
    ROW(0x8EE410, "AddPowerup", addPowerup),
    ROW(0x8C5360, "TompiAction", nothing),
    ROW(0x8C5490, "TSetCamMode", nothing),
    ROW(0x8C55C0, "TAddCamPos", nothing),
    ROW(0x8C56F0, "TAddLookatPos", nothing),
};
}  // namespace
SCRIPT_MODULE(script_setup, kRows)
}  // namespace script
