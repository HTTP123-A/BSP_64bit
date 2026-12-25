// by hand: fix_rest, 15.12.2026; the judge: weak
#include "own/auto/checked_iterators.h"
#include "h4dfb70_calls.h"
#include "own/mission/day_clock.h"
#include "own/ships/radar_date.h"

namespace game::h4dfb70 {
namespace {
// 4DFB70
// the objects of this function, in the order in which they lie on the stack
struct Frame {
    LuaObject child;
    String fullName;
    String joinedName;
    union {                                                               // used one after the other, in one place
        FileBlock block;
        CharacterString line;
        struct { u32 before_globals[2]; LuaObject globals; };
        struct { u32 before_loaded; SessionMessage loaded; };
    };
    CharacterStringList lines;
    StringList languages;
    String folderName;
    String blockName;
    String textTables;
    String shortName;
    String language;
    String script;
    String prefix;
    String text;
};

Player* localPlayer(Game* self) { return self->players[self->localPlayer].get(); }

u32 sideName(Game* self) { return localPlayer(self)->team == 0 ? kText_Ally : kText_Jp; }

// the characters, never null
const char* textOf(const Ref<char>& characters) { return characters ? characters.get() : pointer<char>(kEmptyText); }

void emptyTree(Tree* tree) {
    auto* head = tree->head.get();
    head->parent.address = addressOf(head);
    tree->count = 0;
    head->left.address = addressOf(head);
    head->right.address = addressOf(head);
}

void stopSoundFade() {
    auto* sound = g_F8BBD8.get();
    if (sound->field_6C == 0.0f) return;
    sound->field_6C = 0.0f;
    exe::SoundManager_ApplyGlobalLevel(sound, sound->level);
}

// a single player has no lobby: the first place gets the name from the settings
void claimSinglePlayer(Game* self) {
    exe::Game_ResetParticipantTable(self);
    const auto& name = self->field_6A0.length != 0 ? self->field_6A0 : self->field_68C;
    auto* player = exe::Game_ClaimParticipantRecord(self, 0, 0, textOf(name.characters), textOf(g_F88A38), 0, 0, 0, 0, 0);
    self->players[0].address = addressOf(player);
    player->field_20 = 0;
    player->team = self->field_1030;
    player->field_24 = self->field_102C;
    self->localPlayer = 0;
    self->players[4]->team = self->players[0]->team == 0;
}

void resetParty(Game* self) {
    auto* names = pointer<Tree>(game::exe::var::data::data_E18A60);
    exe::NativeStringSet_EraseSubtree(names, names->head->parent);
    emptyTree(names);
    auto* others = pointer<Tree>(game::exe::var::data::data_E18A6C);
    exe::function_4C1FF0(others, others->head->parent);
    emptyTree(others);
    g_E188BD = 0;
    for (auto& slot : self->partySlots) {
        slot.field_E = 0;
        slot.field_10 = 0xFFFD;
        slot.field_18 = 0;
    }
    auto* records = g_E198AC->records.get();
    const s32 kind = exe::MenuRecords_FindForEntryKind(self->entryKind);
    ::game::checked::checkIndex<1076>(advance(records, 0x24), kind);
    exe::MissionStats_ResetForMission(records->first + u32(kind) * 0x434);
}

void closeMenus(Game* self) {
    if (g_E198AC) {
        callVirtual(g_E198AC.get(), 0, {1});
        g_E198AC.address = 0;
    }
    if (!g_E198B4) return;
    if (self->sessionMode != 0) {
        exe::FrontEndManager_DeactivateAndHideScreens(g_E198B4);
        return;
    }
    callVirtual(g_E198B4.get(), 0, {1});
    g_E198B4.address = 0;
}

void beginLoadingScreen(Game* self, Frame& frame) {
    const u32 name = self->state == 10 ? kText_loading_screen_scene : self->state == 11 ? kText_loading_screen_reload : kText_this_will_not_work;
    frame.text.construct(pointer<char>(name));
    exe::FileBlock_Construct(&frame.block, &frame.text, 1);
    frame.text.destroy();
    exe::function_57D0C0();
    exe::LoadingScreen_Begin(1);
    exe::FileBlock_Destroy(&frame.block);
}

// "1_" and the short name of the scene
FileBlock* createSceneBlock(Game* self, Frame& frame) {
    auto* block = as<FileBlock>(allocate(sizeof(FileBlock)));
    if (!block) return nullptr;
    auto* mission = self->mission.get();
    const String* fileName = mission ? &mission->fileName : exe::NativeString_Assign(&frame.folderName, kText_Empty);
    auto* shortName = exe::Scene_DeriveShortName(&frame.language, fileName, 1);
    frame.textTables.construct(pointer<char>(kText__1));
    block = exe::FileBlock_Construct(block, exe::NativeString_Concat(&frame.textTables, &frame.prefix, shortName), 1);
    frame.prefix.destroy();
    frame.textTables.destroy();
    frame.language.destroy();
    if (!mission) frame.folderName.destroy();
    return block;
}

// the same for the later parts, "3_" to "6_"
void beginBlock(Game* self, Frame& frame, u32 number) {
    auto* mission = self->mission.get();
    if (!mission) frame.text.construct(pointer<char>(kText_Empty));
    auto* shortName = exe::Scene_DeriveShortName(&frame.shortName, mission ? &mission->fileName : &frame.text, 1);
    frame.prefix.construct(pointer<char>(number));
    exe::FileBlock_Construct(&frame.block, exe::NativeString_Concat(&frame.prefix, &frame.folderName, shortName), 1);
    frame.folderName.destroy();
    frame.prefix.destroy();
    frame.shortName.destroy();
    if (!mission) frame.text.destroy();
}

void readScene(Game* self, Frame& frame) {
    g_E0AF20 = 0;
    frame.shortName.construct(pointer<char>(kText_Scene_initialization_failed));
    frame.shortName.destroy();
    exe::MissionClock_ResetState(0.0f);
    exe::Game_ClearMissionLuaGlobals();
    auto* mission = self->mission.get();
    exe::SceneFile_Read(g_E18680, textOf(mission->fileName.characters), 0, 0, mission, textOf(self->field_604), 0);
    exe::Game_ConstructWorld(self);
    exe::EntityIdTable_Reset(s32(game::exe::var::mission::entityIds));
    exe::EntityIdTable_Reset(s32(game::exe::var::mission::otherEntityIds));
}

void prepareLua(Game* self, Frame& frame) {
    const bool missing = exe::LuaObject_IsNil(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(self->lua, &frame.globals), &frame.child, kText_thisTable));
    exe::LuaObject_Destruct(&frame.child);
    exe::LuaObject_Destruct(&frame.globals);
    if (missing) {
        frame.text.construct(pointer<char>(kText_thisTable));
        exe::LuaObject_SetNewTable(exe::LuaStateOwner_GetGlobals(self->lua, &frame.globals), &frame.text);
        exe::LuaObject_Destruct(&frame.globals);
        frame.text.destroy();
    }
    exe::Game_SyncLobbySettingsFromLua();
    frame.text.construct(pointer<char>(kText_recon));
    exe::LuaObject_SetNil(exe::LuaStateOwner_GetGlobals(self->lua, &frame.globals), &frame.text);
    exe::LuaObject_Destruct(&frame.globals);
    frame.text.destroy();
}

void markPartyClasses(Game* self) {
    for (s32& vehicleClass : self->partyClasses) vehicleClass = -1;
    if (self->sessionMode == 0) return;
    for (s32 i = 0; i < 8; ++i) {
        const auto& slot = self->partySlots[i];
        self->partyClasses[i] = slot.vehicleClass;
        if (slot.vehicleClass != -1) exe::VehicleClass_MarkPartyRequired(slot.vehicleClass, slot.team);
    }
}

void createInterface(Frame& frame) {
    auto* interface = as<InGameInterface>(allocate(sizeof(InGameInterface)));
    g_E198C4.address = interface ? addressOf(exe::InGameInterface_Construct(interface)) : 0;
    frame.text.construct(pointer<char>(kText_GvSpace_Init));
    exe::FileBlock_Construct(&frame.block, &frame.text, 1);
    frame.text.destroy();
    exe::FrontEndFrame_SelectDefault();
    exe::FrontEndFrame_SelectLayoutSet(exe::FrontEndFrame_GetOrCreate(0), 3, 0);
    callVirtual(g_E198C4.get(), 1);
    callVirtual(g_E198C4.get(), 2);
    exe::FileBlock_Destroy(&frame.block);
}

void startRecon(Game* self) {
    g_F8BBCC->team = localPlayer(self)->team;
    for (s32 side = 0; side < 3; ++side) exe::Recon_EnsureSlot(side);
    exe::Recon_ForceRefreshNow();
    if (self->localPlayer < 0 || self->localPlayer > 7) return;
    localPlayer(self)->field_19 = 0;
    auto* player = localPlayer(self);
    player->recon.address = exe::Recon_EnsureSlot(player->team);
    exe::Recon_RebuildSlotLists(localPlayer(self)->recon);
    self->controlsUnit = 0;
    exe::Game_BuildLocalPlayerUnitLists(self);
    exe::InGameHudRoot_ForceSelectUnit(g_E198C4->hudRoot);
}

const char* textOf(const CharacterString& line) { return line.capacity < 16 ? line.inside : line.outside.get(); }

void release(CharacterString& line) {
    if (line.capacity >= 16) exe::free(line.outside);
    line.capacity = 15;
    line.length = 0;
    line.inside[0] = 0;
}

// the mission names its text tables in one line, with commas between them
void registerTextTables(Frame& frame) {
    if (frame.textTables.length == 0) return;
    const char* names = textOf(frame.textTables.characters);
    frame.line.capacity = 15;
    frame.line.length = 0;
    frame.line.inside[0] = 0;
    exe::CharacterString_AssignCounted(&frame.line, names, s32(std::strlen(names)));
    exe::split_command_line(&frame.lines, &frame.line, kText_Separator);
    release(frame.line);
    auto* line = frame.lines.first.get();
    ::game::checked::checkIteratorRange(addressOf(line), frame.lines.last.address);
    for (;;) {
        const u32 end = frame.lines.last.address;
        ::game::checked::checkIteratorRange(frame.lines.first.address, end);
        if (addressOf(line) == end) break;
        ::game::checked::checkIterator(addressOf(line) < frame.lines.last.address);
        frame.text.construct(textOf(*line));
        exe::Localization_RegisterTableName(g_F8BC4C, &frame.text);
        frame.text.destroy();
        ::game::checked::checkIterator(addressOf(line) < frame.lines.last.address);
        line = advance(line, 28);
    }
    exe::Localization_ReloadTables(g_F8BC4C, 0);
    if (!frame.lines.first) return;
    for (auto* line = frame.lines.first.get(); line != frame.lines.last.get(); ++line) release(*line);
    exe::free(frame.lines.first);
}

void resetClock(Game* self) {
    self->siteRevision = 0;
    self->clock = 0.0f;
    auto* tree = &self->field_5C8;
    for (auto* node = tree->head->parent.get(); !node->isNil;) {
        exe::STL_GameTree_DestroySubtree_N18(tree, node->right);
        auto* left = node->left.get();
        exe::free(node);
        node = left;
    }
    emptyTree(tree);
}

void tellLoaded(Game* self, Frame& frame) {
    if (self->sessionMode == 2) {
        exe::SessionMessage_ConstructBase(&frame.loaded, 12);
        frame.loaded.kind = 1;
        frame.loaded.table = kTable_LoadedMessage;
        exe::Session_SendMessageToSecondaryFirstPeer(self->session, &frame.loaded);
    }
    else if (self->sessionMode != 0) {
        auto* player = localPlayer(self);
        player->field_E = 1;
        player->field_10 = 0xFFFD;
        player->field_18 = 0;
    }
}

void collectGarbage(Game* self) {
    auto* lua = self->scriptHost->luaMachine.get();
    if (lua) exe::LuaMachine_RunString(lua, kText_collectgarbage_collect, 0, 0, 2);
}

void startStage(Game* self, Frame& frame) {
    ++g_E188A8->field_644;
    exe::Game_CallLuaEntryPointForced(self, kText_luaPrecacheUnits, 0);
    exe::VehicleClassRegistry_ClearLuaClassTables();
    exe::DeviceClassRegistry_ClearLuaClassTables();
    exe::BulletClasses_ReloadFromLua();
    exe::Stationary_ResetLuaClassTable();
    exe::WreckClass_ClearLuaGlobal();
    exe::SoldierClass_ClearLuaGlobal();
    exe::BuoyClass_ResetLuaTable();
    exe::CloudClass_ResetLuaTable();
    exe::PlanePartClass_ClearLuaGlobal();
    exe::MarkerClasses_ResetLuaTable();
    exe::Effects_ClearLuaTable();
    collectGarbage(self);
    beginBlock(self, frame, kText__4);
    exe::Game_CallLuaEntryPointForced(self, kText_luaStageInitMulti, 0);
    exe::Game_CallLuaEntryPointThreadSafe(self, kText_luaStageInit, 0);
    exe::FileBlock_Destroy(&frame.block);
    --g_E188A8->field_644;
}

void startMovie(Game* self, Frame& frame) {
    const bool exists = exe::LuaObject_IsFunction(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(self->lua, &frame.child), &frame.globals, kText_luaEngineMovieInit));
    exe::LuaObject_Destruct(&frame.globals);
    exe::LuaObject_Destruct(&frame.child);
    if (!exists) return;
    beginBlock(self, frame, kText__5);
    exe::Game_CallLuaEntryPointThreadSafe(self, kText_luaEngineMovieInit, 0);
    exe::FileBlock_Destroy(&frame.block);
}

// the mission has one script for each mode of the game; a single player and the movie mode use number 8
void runScripts(Game* self, Frame& frame) {
    const bool single = self->oneSlotAlways == 0 && self->sessionMode == 0;
    const s32 mode = single || self->gameMode == 9 ? 8 : self->gameMode;
    frame.script.length = 0;
    frame.script.characters.address = 0;
    frame.script.assign(self->mission->scripts[mode]);
    exe::Game_RefillScriptedNameList(self);
    if (frame.script.length != 0) {
        beginBlock(self, frame, kText__3);
        exe::MissionScript_RunFile(self->scriptHost, textOf(frame.script.characters));
        exe::FileBlock_Destroy(&frame.block);
        if (self->gameMode == 9) startMovie(self, frame);
        else startStage(self, frame);
    }
    beginBlock(self, frame, kText__6);
    callVirtual(g_F8D394.get(), 57);
    exe::FileBlock_Destroy(&frame.block);
    frame.script.destroy();
}

bool isCurrentLanguage(const Frame& frame) {
    if (frame.language.length == 0) return frame.script.length == 0;
    return frame.script.length != 0 && exe::stricmp(frame.language.characters, frame.script.characters) == 0;
}

void loadWarnings(Game* self, Frame& frame) {
    exe::GameSettings_SelectLanguageByName(kGameSettings, textOf(frame.script.characters));
    frame.prefix.construct(pointer<char>(sideName(self)));
    frame.shortName.construct(pointer<char>(kText_Warnings));
    auto* name = exe::NativeString_Concat(&frame.shortName, &frame.joinedName, &frame.script);
    exe::FileBlock_Construct(&frame.block, exe::NativeString_Concat(name, &frame.folderName, &frame.prefix), 1);
    frame.folderName.destroy();
    frame.joinedName.destroy();
    frame.shortName.destroy();
    frame.prefix.destroy();
    exe::MessageManager_LoadMessages(self->messageManager, 1);
    exe::FileBlock_Destroy(&frame.block);
    frame.text.construct(pointer<char>(kText_dummy_DO_NOT_USE));
    exe::FileBlock_Construct(&frame.block, &frame.text, 1);
    frame.text.destroy();
    exe::MessageManager_LoadMessages(self->messageManager, 0);
    exe::FileBlock_Destroy(&frame.block);
}

// loads the warnings of all other languages once for each side, then goes back to the language of the player
void loadWarningsOfAllLanguages(Game* self, Frame& frame) {
    if (exe::ProfileHintsOwner_GetSingleton(0)->field_8 != 2) return;
    const s32 team = localPlayer(self)->team;
    if (exe::ProfileHintsOwner_GetSingleton(0)->warningsLoaded[team]) return;
    frame.language.construct(pointer<char>(exe::GameSettings_GetLanguageName(kGameSettings)));
    auto& languages = frame.languages;
    languages = {};
    exe::GameSettings_CollectLanguageNames(&languages);
    while (languages.count != 0) {
        auto& last = languages.items.get()[languages.count - 1];
        frame.script.length = 0;
        frame.script.characters.address = 0;
        frame.script.assign(last);
        last.destroy();
        --languages.count;
        if (!isCurrentLanguage(frame)) loadWarnings(self, frame);
        frame.script.destroy();
    }
    const s32 loadedTeam = localPlayer(self)->team;
    exe::ProfileHintsOwner_GetSingleton(0)->warningsLoaded[loadedTeam] = 1;
    exe::GameSettings_SelectLanguageByName(kGameSettings, textOf(frame.language.characters));
    exe::NativeStringVector_Resize(&languages, 0);
    exe::free_BF6989(languages.items);
    frame.language.destroy();
}

// who owns the authentic voices hears them in place of those of his language
FileBlock* createWarningsBlock(Game* self, Frame& frame, bool authentic) {
    auto* block = as<FileBlock>(allocate(sizeof(FileBlock)));
    if (!block) return nullptr;
    if (authentic) {
        frame.language.construct(pointer<char>(sideName(self)));
        frame.text.construct(pointer<char>(kText_Warnings_englishauthentic));
        block = exe::FileBlock_Construct(block, exe::NativeString_Concat(&frame.text, &frame.joinedName, &frame.language), 1);
        frame.joinedName.destroy();
        frame.text.destroy();
        frame.language.destroy();
        return block;
    }
    frame.text.construct(pointer<char>(sideName(self)));
    frame.language.construct(pointer<char>(exe::GameSettings_GetLanguageName(kGameSettings)));
    frame.prefix.construct(pointer<char>(kText_Warnings));
    auto* name = exe::NativeString_Concat(&frame.prefix, &frame.blockName, &frame.language);
    block = exe::FileBlock_Construct(block, exe::NativeString_Concat(name, &frame.fullName, &frame.text), 1);
    frame.fullName.destroy();
    frame.blockName.destroy();
    frame.prefix.destroy();
    frame.language.destroy();
    frame.text.destroy();
    return block;
}

void loadPlayerWarnings(Game* self, Frame& frame) {
    frame.text.construct(pointer<char>(kText_DL_Content_0000062));
    const bool authentic = exe::Profile_OwnsContentId(g_E188A8->profile_650, &frame.text);
    frame.text.destroy();
    auto* block = createWarningsBlock(self, frame, authentic);
    exe::MessageManager_LoadMessages(self->messageManager, 1);
    if (block) callVirtual(block, 1 /* dtor */, {1});
}

bool hasComputerPlayer(Game* self) {
    for (auto& player : self->players)
        if (player->used && player->field_9 && player->field_A) return true;
    return false;
}

// 4DFB70
void Game_LoadMissionScene(Game* self) {
    Frame frame{};
    self->field_1EE7 = 0;
    stopSoundFade();
    exe::Game_SetCinematicMode(self, 1, 0, 1);
    g_F874FD = 0;
    g_E08178 = 1.0f;
    g_E0E35C = 1.0f;
    g_E0E2FC = 1;
    self->field_610 = 0;
    exe::Session_PurgeNetEntityMessages(self->session);
    if (self->sessionMode == 0) claimSinglePlayer(self);
    else resetParty(self);
    closeMenus(self);
    beginLoadingScreen(self, frame);
    if (auto* old = self->reloadName.get()) {
        old->name.destroy();
        exe::free(old);
        self->reloadName.address = 0;
    }

    exe::Game_ConstructGlobalSubsystems(self);
    auto* sceneBlock = createSceneBlock(self, frame);
    readScene(self, frame);
    ::day_clock::startFromScene();                                        // ours: a night scene starts at night, not at 12:00
    ::radar_date::startFromScene();                                       // ours: the radar of the day of the battle
    prepareLua(self, frame);
    exe::SceneDatabase_RegisterEntityClasses();
    self->controlsUnit = 0;
    if (sceneBlock) callVirtual(sceneBlock, 1 /* dtor */, {1});
    frame.textTables.length = 0;
    frame.textTables.characters.address = 0;
    markPartyClasses(self);
    exe::Game_LoadSceneContents(self);
    for (auto& player : self->players)
        if (player) exe::NoseArt_LoadTextures(player);
    frame.textTables.assign(self->mission->textTables);
    if (self->sessionMode == 1) exe::Game_AssignPartyPlayerSlots(self, 0);
    createInterface(frame);
    startRecon(self);
    registerTextTables(frame);
    resetClock(self);
    exe::AvoidZoneManager_RebuildFromScene(exe::AvoidZoneManager_GetSingleton(0));
    g_F8BBF4->loading = 1;
    exe::InputManager_Update(exe::InputManager_GetSingleton(0), 1.0f / 30.0f);
    exe::InputManager_Update(exe::InputManager_GetSingleton(0), 1.0f / 30.0f);
    g_F8BBF4->loading = 0;
    tellLoaded(self, frame);
    exe::Replication_DrainChildQueues();
    g_E0AF20 = 1;
    self->state = 12;

    runScripts(self, frame);
    if (self->sessionMode != 2) collectGarbage(self);
    loadWarningsOfAllLanguages(self, frame);
    loadPlayerWarnings(self, frame);
    if ((self->sessionMode == 1 || self->oneSlotAlways != 0) && hasComputerPlayer(self)) exe::AiController_Create();
    g_F8A2FC->field_48 = self->mission->field_1098;
    g_F1B038 = 0;
    exe::LoadingScreen_End();
    exe::GuiAnimatedValue_Restart(exe::GuiManager_GetOrCreate(0), 0);
    exe::Game_ApplyInGameInterface(self, 1);
    exe::InputManager_Update(exe::InputManager_GetSingleton(0), 0.0f);
    exe::MissionClock_ResetState(0.0f);
    exe::Game_SetCinematicMode(self, 1, 0, 1);
    frame.textTables.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::Game_LoadMissionScene), "auto_scene", "Game_LoadMissionScene", GAME_MEMBER(Game_LoadMissionScene)},
};
const bool installed = install(rows);
}  // namespace
}
