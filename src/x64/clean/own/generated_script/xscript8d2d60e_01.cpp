// xscript8d2d60e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript8d2d60e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript8d2d60e {
namespace {
// 8D2D60
// to polish: 2 places without a name
s32 LuaBinding_ScoringClearAllMissionsScore(LuaBinding* self) {
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 8) = addressOf(self);
    string.construct(pointer<char>(kText_luaMW_Scoring_ClearAllMissionsScore_fail));
    string.destroy();
    if (!(g_F88948 & 1)) {
        global<u32>(game::exe::var::data::data_F88948) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F88944 = 0;
        if (characters) {
            LuaBinding* luaBinding = pointer<LuaBinding>(string.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, luaBinding, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, at<s32>(&string, 8));
    LuaObject luaObject{};
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    auto* child_6B4 = g_E188A8->field_6B4.get();
    exe::STL_MissionScoreMapNode_EraseSubtree(child_6B4, child_6B4->field_4->field_4);
    auto* child_4 = child_6B4->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = child_6B4->field_4.get();
    child_6B4->field_8 = 0;
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = child_6B4->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    exe::MissionPlayerRecords_Reset(g_E188A8->missionPlayerRecords_21A0);
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 8E6850
// to polish: 3 places without a name
void PowerupFaction_LoadLua(PowerupFaction* self, LuaReader* luaReader) {
    Object_13 local2{};
    local2.powerupFaction_C.address = addressOf(self);
    local2.field_8 = 0;
    at<s32>(&local2, 0) = 0;
    local2.field_4 = kText_name;
    String string{};
    string.length = addressOf(&local2);
    callVirtual(luaReader, 4, {at<s32>(&local2, 0), local2.field_4, local2.field_8, local2.powerupFaction_C});
    callVirtual(luaReader, 4, {0, kText_description, 0, &self->field_8});
    callVirtual(luaReader, 3, {0, kText_unitClassIndex, 1, &self->field_18, 1, 0});
    self->field_20 = 0;
    callVirtual(luaReader, 3, {0, kText_equipmentIndex, 1, &self->field_1C, 1, 0});
    struct { String part; u8 rest[8]; } string2_{};
    String& string2 = string2_.part;
    string2.length = 0;
    string2.characters.address = 0;
    callVirtual(luaReader, 3, {0, kText_mapIconPicture, 0, &string2, 0, s32(game::exe::var::strings::empty)});
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 0, 1);
    auto* characters = string.characters.get();
    Object_13* length2 = pointer<Object_13>(string.length);
    if (characters) std::memcpy(characters, pointer<void>(game::exe::var::strings::empty), addressOf(as<LuaBinding>(length2->items_1)));
    s32 stricmp{};
    if (string2.length == 0) {
        stricmp = length2 ? -1 : 0;
    }
    else if (!length2) {
        stricmp = 1;
    }
    else {
        stricmp = exe::stricmp(string2.characters, characters);
    }
    const bool yes = stricmp != 0;
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, as<LuaBinding>(length2->items_1), 1);
    }
    if (yes) {
        exe::GuiManager_GetOrCreate(0);
        self->field_24 = exe::GUI_ResolveTextureAndAtlasUV(&string2, &self->field_28, advance(&string2, 8), 1.0f);
    }
    string2.destroy();
}

// 8E7350
// to polish: 17 places without a name, block left with break
void PowerupClass_LoadLua(PowerupClass* self, LuaReader* luaReader) {
    Object_16 local{};
    local.luaReader_0.address = addressOf(luaReader);
    auto* luaReader_0 = local.luaReader_0.get();
    callVirtual(luaReader_0, 1, {0, kText_allied});
    exe::PowerupFaction_LoadLua(&self->support, luaReader_0);
    callVirtual(luaReader_0, 2);
    callVirtual(luaReader_0, 1, {0, kText_japanese});
    exe::PowerupFaction_LoadLua(&self->field_44, luaReader_0);
    callVirtual(luaReader_0, 2);
    callVirtual(luaReader_0, 3, {0, kText_duration, 2, &self->duration, 2, 0});
    LuaReader luaReader2{};
    luaReader2.field_10 = 2;
    luaReader2.field_14.word00 = bitsOf(0.0f);
    luaReader2.field_8 = 2;
    luaReader2.field_C.address = addressOf(&self->cooldown);
    luaReader2.table = 0u;
    luaReader2.field_4.field_0 = kText_cooldown;
    local.luaReader_0.address = addressOf(&luaReader2);
    callVirtual(luaReader_0, 3, {luaReader2.table, luaReader2.field_4.field_0, luaReader2.field_8, luaReader2.field_C, luaReader2.field_10, luaReader2.field_14.word00});
    callVirtual(luaReader_0, 4, {0, kText_targetType, 1, &local});
    self->cooldown.characters.address = local.luaReader_0.address;
    callVirtual(luaReader_0, 3, {0, kText_targetFilter, 1, &local, 1, 15});
    self->unitKinds.address = local.luaReader_0.address;
    callVirtual(luaReader_0, 3, {0, kText_random, 3, &self->field_CC, 3, 1});
    struct { String part; u8 rest[8]; } string_{};
    String& string = string_.part;
    string.length = 0;
    string.characters.address = 0;
    luaReader2.field_10 = 0;
    luaReader2.field_14.word00 = game::exe::var::strings::empty;
    luaReader2.field_8 = 0;
    luaReader2.field_C.address = addressOf(&string);
    luaReader2.table = 0u;
    luaReader2.field_4.field_0 = kText_PUMicon;
    local.luaReader_0.address = addressOf(&luaReader2);
    callVirtual(luaReader_0, 3, {luaReader2.table, luaReader2.field_4.field_0, luaReader2.field_8, luaReader2.field_C, luaReader2.field_10, luaReader2.field_14.word00});
    advance(&string, 8)->construct(pointer<char>(game::exe::var::strings::empty));
    char* p = pointer<char>(at<s32>(&string, 12));
    s32 stricmp{};
    if (string.length == 0) {
        stricmp = at<s32>(&string, 8) != 0 ? -1 : 0;
    }
    else if (at<s32>(&string, 8) == 0) {
        stricmp = 1;
    }
    else {
        stricmp = exe::stricmp(string.characters, p);
    }
    part<u8>(local.luaReader_0, 0) = stricmp != 0;
    if (p) {
        LuaBinding* luaBinding = pointer<LuaBinding>(at<s32>(&string, 8) + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, p, luaBinding, 1);
    }
    if (part<u8>(local.luaReader_0, 0) == 0) {
        do {
            auto* object_5 = g_E188A8.get();
            auto* object = object_5->items_18CC[s32(object_5->items_18CC[8].address)].get();
            if (object->field_28 == 0) {
                luaReader2.field_10 = 0;
                luaReader2.field_14.word00 = game::exe::var::strings::empty;
                luaReader2.field_8 = 0;
                luaReader2.field_C.address = addressOf(&string);
                luaReader2.field_4.field_0 = kText_USPUMicon;
            }
            else {
                if (object->field_28 != 1) break;
                luaReader2.field_10 = 0;
                luaReader2.field_14.word00 = game::exe::var::strings::empty;
                luaReader2.field_8 = 0;
                luaReader2.field_C.address = addressOf(&string);
                luaReader2.field_4.field_0 = kText_JapPUMicon;
            }
            luaReader2.table = 0u;
            local.luaReader_0.address = addressOf(&luaReader2);
            callVirtual(luaReader_0, 3, {luaReader2.table, luaReader2.field_4.field_0, luaReader2.field_8, luaReader2.field_C, luaReader2.field_10, luaReader2.field_14.word00});
        } while (false);
        exe::NativeString_Assign(advance(&string, 8), s32(game::exe::var::strings::empty));
        const bool notEqualCaseInsensitive = exe::NativeString_NotEqualCaseInsensitive(&string, advance(&string, 8));
        char* p2 = pointer<char>(at<s32>(&string, 12));
        part<u8>(local.luaReader_0, 0) = notEqualCaseInsensitive;
        if (p2) {
            LuaBinding* luaBinding2 = pointer<LuaBinding>(at<s32>(&string, 8) + 1);
            auto* singleton2 = exe::SizedStoragePool_GetSingleton(p2);
            exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, p2, luaBinding2, 1);
        }
        if (part<u8>(local.luaReader_0, 0) == 0) {
            self->picture = 0;
        }
        else {
            exe::GuiManager_GetOrCreate(0);
            self->picture = exe::GUI_ResolveTextureAndAtlasUV(&string, &self->color, advance(&string, 8), 1.0f);
        }
    }
    else {
        exe::GuiManager_GetOrCreate(0);
        self->picture = exe::GUI_ResolveTextureAndAtlasUV(&string, &self->color, advance(&string, 8), 1.0f);
    }
    self->factors.field_0 = 0x3f800000;
    auto* object2 = &self->factors;
    object2->field_4 = 0x3f800000;
    object2->field_8 = 0x3f800000;
    object2->field_C = 0x3f800000;
    object2->field_10 = 0x3f800000;
    object2->field_14 = 0x3f800000;
    object2->field_18 = 0x3f800000;
    object2->field_1C = 0x3f800000;
    object2->field_20 = 0x3f800000;
    object2->field_24 = 0x3f800000;
    object2->field_28 = 0x3f800000;
    object2->field_2C = 0x3f800000;
    object2->field_30 = 0x3f800000;
    object2->field_34 = 0x3f800000;
    object2->field_38 = 0x3f800000;
    object2->field_3C = 0x3f800000;
    if (callVirtual<bool>(luaReader_0, 5, {0, kText_multipliers})) {
        callVirtual(luaReader_0, 1, {0, kText_multipliers});
        s32 value = 0;
        do {
            callVirtual(luaReader_0, 3, {1, value, 2, object2, 2, 1.0f});
            ++value;
            object2 = advance(object2, 4);
        } while (value < 16);
        callVirtual(luaReader_0, 2);
    }
    string.destroy();
}

// 8E7820
void PowerupItem_LoadLua(PowerupItem* self, Object_18* luaReader) {
    String string{};
    string.length = 0;
    string.characters.address = 0;
    callVirtual(luaReader, 4, {0, kText_classID, 0, &string});
    self->cls = exe::PowerUpManager_FindClassByName(g_F88C30, &string);
    callVirtual(luaReader, 3, {0, kText_useLimit, 1, &self->useLimit, 1, -1});
    string.destroy();
}

// 8E9FD0
void PowerUpManager_PrepareFromLua(LuaObject* luaObject) {
    struct { LuaReader part; u8 rest[44]; } luaReader_{};
    LuaReader& luaReader = luaReader_.part;
    luaReader.field_14.word00 = 0;
    luaReader.field_14.cls = 0;
    luaReader.field_14.binding = 0;
    luaReader.field_14.useLimit = -1;
    luaReader.field_28 = exe::STL_List_BuyHeadNode();
    luaReader.field_2C = 0;
    OnGameStack<LuaObject, 20> luaObject2_;   // built in the argument slot (exe): the callee destroys it there; B66DE0 finds objects by address, a 5-word copy left this one listed (USN06)
    LuaObject& luaObject2 = *luaObject2_.get();
    exe::LuaObject_CopyConstruct(&luaObject2, luaObject);
    exe::PowerupItem_LoadLua(&luaReader.field_14, exe::LuaReader_Construct_placed(&luaReader, &luaObject2));
    luaReader.table = kTable_LuaReader;
    exe::LuaObjectVector_Tidy(&luaReader.field_4);
    if (g_E188A8->field_1FE4 == 1) {
        const s32 constructFromClass = exe::SessionMessage67_ConstructFromClass(&luaReader.field_30, 0, &luaReader.field_14, 3, 0, 0);
        exe::function_76A9F0(&g_E188A8->field_1EF0, constructFromClass, 0);
        exe::SessionMessage67_Destroy(&luaReader.field_30);
    }
    exe::STL_List_Clear(&luaReader.field_24);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LuaBinding_ScoringClearAllMissionsScore), "auto_script", "LuaBinding_ScoringClearAllMissionsScore", GAME_MEMBER(LuaBinding_ScoringClearAllMissionsScore)},
    {EXE_ROW(fn::script::BSP_PowerupFaction_LoadLua), "auto_script", "PowerupFaction_LoadLua", GAME_MEMBER(PowerupFaction_LoadLua)},
    {EXE_ROW(fn::script::BSP_PowerupClass_LoadLua), "auto_script", "PowerupClass_LoadLua", GAME_MEMBER(PowerupClass_LoadLua)},
    {EXE_ROW(fn::script::BSP_PowerupItem_LoadLua), "auto_script", "PowerupItem_LoadLua", GAME_MEMBER(PowerupItem_LoadLua)},
    {EXE_ROW(fn::powerUpManager::prepareFromLua), "auto_script", "PowerUpManager_PrepareFromLua", GAME_STDCALL(PowerUpManager_PrepareFromLua)},
};
extern "C" const x32::Fn k3a_008E6850 = GAME_MEMBER(PowerupFaction_LoadLua); extern "C" void k3_008E6850(x32::Cpu& c) { k3a_008E6850(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E7350 = GAME_MEMBER(PowerupClass_LoadLua); extern "C" void k3_008E7350(x32::Cpu& c) { k3a_008E7350(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E7820 = GAME_MEMBER(PowerupItem_LoadLua); extern "C" void k3_008E7820(x32::Cpu& c) { k3a_008E7820(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
