// xscene4ccb70e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene4ccb70e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene4ccb70e {
namespace {
// 4CCB70
void Unknown_Dtor(Unknown* self) {
    exe::destroyArray(&self->field_3C, 24, 18, kFunction_StreamedDialogRecord_Destroy);
    exe::destroyArray(self, 20, 3, kFunction_SoundRetainedSourceRecord_Destruct);
}

// 4CD7F0
// to polish: block left with break
Scene* Scene_DeriveShortName(Scene* self, String* string, s32 arg1) {
    self->field_0 = 0u;
    self->field_4 = 0;
    as<String>(self)->assign(*string);
    String string2{};
    string2.construct(pointer<char>(game::exe::var::rdata::rdata_CE7898));
    auto* characters = string2.characters.get();
    String string3{};
    string3.length = 0;
    string3.characters.address = 0;
    exe::NativeString_Resize(&string3, 1, 1);
    auto* characters2 = string3.characters.get();
    const s32 length2 = string3.length;
    if (characters2) std::memcpy(characters2, pointer<void>(game::exe::var::rdata::rdata_CE7894), u32(length2 + 1));
    exe::String_ReplaceSubstrings(self, &string3, &string2, 0x7fffffff);
    if (characters2) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters2, length2 + 1, 1);
    }
    if (characters) {
        const s32 value = string2.length + 1;
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters, value, 1);
    }
    const s32 reverseFindAnyByte = exe::NativeString_ReverseFindAnyByte(self, s32(game::exe::var::rdata::rdata_CE7898), 0x7fffffff);
    if (reverseFindAnyByte != -1) {
        auto* substring = exe::NativeString_Substring(self, &string3, reverseFindAnyByte + 1, 0x7fffffff);
        as<String>(self)->assign(*substring);
        string3.destroy();
    }
    do {
        const s32 value_4 = self->field_4;
        if (value_4 != 0) {
            const s32 strstr = exe::strstr(value_4, s32(game::exe::var::rdata::rdata_CE7890));
            if (strstr != 0) {
                const s32 value_42 = self->field_4;
                const s32 value2 = strstr - value_42;
                if (value2 != -1) {
                    s32 value3 = value2 + 1;
                    if (value_42 != 0) {
                        if (value3 >= 0) {
                            if (u32(value3) > self->field_0) break;
                        }
                        else {
                            value3 = 0;
                        }
                        const s32 strstr2 = exe::strstr(value3 + value_42, s32(game::exe::var::rdata::rdata_CE7890));
                        if (strstr2 != 0) {
                            const s32 value4 = strstr2 - self->field_4;
                            if (value4 != -1) {
                                auto* substring2 = exe::NativeString_Substring(self, &string3, 0, value4);
                                as<String>(self)->assign(*substring2);
                                string3.destroy();
                            }
                        }
                    }
                }
            }
        }
    } while (false);
    auto* substring3 = exe::NativeString_Substring(self, &string3, self->field_0 - 4, 0x7fffffff);
    auto* characters3 = substring3->characters.get();
    bool yes{};
    if (!characters3) {
        yes = false;
    }
    else {
        yes = exe::stricmp(characters3, kText_scn) == 0;
    }
    string3.destroy();
    if (yes) {
        auto* substring4 = exe::NativeString_Substring(self, &string3, 0, self->field_0 - 4);
        as<String>(self)->assign(*substring4);
        string3.destroy();
    }
    if (u8(arg1) != 0) {
        auto* object_5 = g_E188A8.get();
        s32 value_614{};
        if (object_5->field_61C == 0) {
            value_614 = object_5->field_614;
            if (object_5->field_1FE4 == 0 && value_614 != 9 && value_614 != 8) value_614 = 8;
        }
        else {
            value_614 = object_5->field_614;
        }
        exe::NativeString_Assign(&string3, table_E08240[value_614]);
        const s32 length3 = string3.length;
        auto* characters4 = string3.characters.get();
        if (length3 != 0) {
            const u32 value_0 = self->field_0;
            exe::NativeString_Resize(self, length3 + s32(value_0), 1);
            std::memcpy(pointer<void>(self->field_4 + s32(value_0)), characters4, u32(length3));
        }
        if (characters4) {
            auto* singleton3 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters4, length3 + 1, 1);
        }
    }
    return self;
}

// 4CF3F0
void GameSmallStringNodeList_ClearActualStorage(GameSmallStringNodeList* self) {
    auto* child_4 = self->field_4.get();
    auto* child_0 = child_4->field_0.get();
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    self->field_8 = 0;
    if (child_0 != self->field_4.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            if (child_0->field_20 >= 16u) exe::free(child_0->field_C);
            child_0->field_20 = 15u;
            child_0->field_1C = 0;
            part<u8>(child_0->field_C, 0) = 0;
            exe::free(child_0);
            if (child_02 == self->field_4.get()) break;
            child_0 = child_02;
        }
    }
}

// 4D0490
void function_4D0490() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 4D0500
void function_4D0500() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 4D0570
void function_4D0570() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 4D20D0
// to polish: block left with break
void Game_GrowStateRequestMap(Game* self, u32 count) {
    const u32 value_4 = self->field_4.field_4;
    if (u32(s32(maxItems(16)) - s32(value_4)) < count) exe::STL_xlen_throw();
    u32 value = value_4 >> 1;
    if (value < 8u) value = 8u;
    if (count >= value || value_4 > u32(s32(maxItems(16)) - s32(value))) value = count;
    u32 value2 = self->field_C >> 2;
    const s32 result = exe::function_4B8C90(value_4 + value);
    const s32 value_0 = self->field_4.field_0;
    const s32 value3 = value2 * 4;
    const s32 value4 = value3 + result;
    const s32 value5 = value3 + value_0;
    const s32 value6 = s32(self->field_4.field_4 * 4) - value5 + value_0 >> 2;
    const s32 value7 = value6 * 4;
    const s32 value8 = value7 + value4;
    if (value6 != 0) exe::memmove_s(value4, value7, value5, value7);
    do {
        s32 value9{};
        if (value2 > value) {
            const s32 value_02 = self->field_4.field_0;
            const s32 value10 = value * 4;
            const s32 value11 = value10 >> 2;
            if (value11 != 0) {
                const s32 value12 = value11 * 4;
                exe::memmove_s(value8, value12, value_02, value12);
            }
            const s32 value_03 = self->field_4.field_0;
            const s32 value13 = value_03 + value10;
            const s32 value14 = value3 - value13 + value_03 >> 2;
            const s32 value15 = value14 * 4;
            value9 = value15 + result;
            if (value14 != 0) exe::memmove_s(result, value15, value13, value15);
            if (value == 0u) break;
            value2 = value;
        }
        else {
            const s32 value_04 = self->field_4.field_0;
            const s32 value16 = value3 >> 2;
            const s32 value17 = value16 * 4;
            const s32 value18 = value17 + value8;
            if (value16 != 0) exe::memmove_s(value8, value17, value_04, value17);
            const s32 value19 = value - value2;
            if (value != value2) std::memset(pointer<void>(value18), 0, u32(value19 * 4));
            if (value2 == 0u) break;
            value9 = result;
        }
        std::memset(pointer<void>(value9), 0, value2 * 4);
    } while (false);
    const s32 value_05 = self->field_4.field_0;
    if (value_05 != 0) exe::free(value_05);
    self->field_4.field_4 += value;
    self->field_4.field_0 = result;
}

// 4D28A0
void PooledStringList_Destruct(PooledStringList* self) {
    auto* pooledStringList = advance(self, 8);
    exe::PooledStringList_ClearStorage(pooledStringList);
    exe::free(pooledStringList->field_4);
    pooledStringList->field_4 = 0;
    as<String>(self)->destroy();
}

// 4D2B10
// to polish: block left with break
void Game_DestroyWorldContainers(Game* self, s32 extra) {
    do {
        exe::RaceRecords_DeleteAll();
        exe::BulletClassCache_Clear(extra);
        exe::GameReferenceSlots_ResizeActualStorage(&self->field_7178, 0);
        exe::DeviceClassRegistry_Clear(extra);
        exe::VehicleClassRegistry_Clear(extra);
        if (self->field_5E8 != 0) {
            auto* result = exe::function_4C80A0(&self->field_5D8);
            if (*result == 11) break;
        }
        Object_14* object = pointer<Object_14>(exe::VehicleClassRegistry_GetSingleton(0) + 8208);
        u32 value = 0u;
        do {
            at<s32>(object, -8192) = value;
            object->field_0 = value;
            ++value;
            object = advance(object, 4);
        } while (value < 2048u);
    } while (false);
    exe::function_6F7B60();
    exe::StationaryClassMap_DestroyAll();
    exe::WreckClassRegistry_Clear();
    exe::SoldierRegistry_Destroy();
    exe::BuoyClassRegistry_DeleteAllClasses();
    exe::CloudClassRegistry_DeleteAllClasses();
    exe::AnimClassRegistry_DeleteAllClasses();
    exe::VehicleVisualClassRegistry_DeleteAllClasses();
    exe::clear_robot_registry();
}

// 4D38E0
void GameSmallStringNodeList_Tidy(GameSmallStringNodeList* self) {
    exe::GameSmallStringNodeList_ClearActualStorage(self);
    exe::free(self->field_4);
    self->field_4.address = 0;
}

// 4D45A0
void StringAliasRecord_Destroy(StringAliasRecord* self) {
    auto* pooledStringList = &self->field_8;
    exe::PooledStringList_ClearStorage(pooledStringList);
    exe::free(pooledStringList->field_4);
    pooledStringList->field_4 = 0;
    as<String>(self)->destroy();
}

// 4D4CE0
// to polish: 3 places without a name
void Game_ReceiveContactWorldPoints(Game* self, s32 arg1, s32 arg2) {
    auto* object = &self->field_4;
    exe::STL_CheckedVector12_Resize(object, arg2, 0, 0, 0);
    Object_16* object2 = pointer<Object_16>(arg1 + 8);
    s32 value = 0;
    s32 value2 = 0;
    while (value < arg2) {
        ::game::checked::checkIndex<12>(object, value);
        Vec3* p = pointer<Vec3>(u32(object->field_4) + u32(value2));
        p->x = at<float>(object2, -8);
        ++value;
        value2 += 12;
        p->y = at<float>(object2, -4);
        object2 = advance(object2, 88);
        p->z = at<float>(object2, -88);
    }
}

// ---- functions whose arguments come in registers
void enter_4D2B10(Cpu& c) { enterPrivate(c, 0, [&] { return Game_DestroyWorldContainers(incoming<Game*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::other::Unknown_Dtor_004ccb70), "auto_scene", "Unknown_Dtor", GAME_MEMBER(Unknown_Dtor)},
    {EXE_ROW(fn::other::BSP_Scene_DeriveShortName), "auto_scene", "Scene_DeriveShortName", GAME_REGISTERS(Scene_DeriveShortName)},
    {EXE_ROW(fn::other::BSP_GameSmallStringNodeList_ClearActualStorage), "auto_scene", "GameSmallStringNodeList_ClearActualStorage", GAME_MEMBER(GameSmallStringNodeList_ClearActualStorage)},
    {EXE_ROW(fn::scene::fn_4D0490), "auto_scene", "function_4D0490", GAME_STDCALL(function_4D0490)},
    {EXE_ROW(fn::scene::fn_4D0500), "auto_scene", "function_4D0500", GAME_STDCALL(function_4D0500)},
    {EXE_ROW(fn::scene::fn_4D0570), "auto_scene", "function_4D0570", GAME_STDCALL(function_4D0570)},
    {EXE_ROW(fn::scene::Game_GrowStateRequestMap), "auto_scene", "Game_GrowStateRequestMap", GAME_MEMBER(Game_GrowStateRequestMap)},
    {EXE_ROW(fn::other::BSP_PooledStringList_Destruct), "auto_scene", "PooledStringList_Destruct", GAME_MEMBER(PooledStringList_Destruct)},
    {s32(game::exe::fn::other::BSP_Game_DestroyWorldContainers), "auto_scene", "Game_DestroyWorldContainers", enter_4D2B10},
    {EXE_ROW(fn::scene::GameSmallStringNodeList_Tidy), "auto_scene", "GameSmallStringNodeList_Tidy", GAME_MEMBER(GameSmallStringNodeList_Tidy)},
    {EXE_ROW(fn::other::BSP_StringAliasRecord_Destroy), "auto_scene", "StringAliasRecord_Destroy", GAME_MEMBER(StringAliasRecord_Destroy)},
    {EXE_ROW(fn::scene::Game_ReceiveContactWorldPoints), "auto_scene", "Game_ReceiveContactWorldPoints", GAME_MEMBER(Game_ReceiveContactWorldPoints)},
};
extern "C" const x32::Fn k3a_004CD7F0 = GAME_REGISTERS(Scene_DeriveShortName); extern "C" void k3_004CD7F0(x32::Cpu& c) { k3a_004CD7F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CCB70 = GAME_MEMBER(Unknown_Dtor); extern "C" void k3_004CCB70(x32::Cpu& c) { k3a_004CCB70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CF3F0 = GAME_MEMBER(GameSmallStringNodeList_ClearActualStorage); extern "C" void k3_004CF3F0(x32::Cpu& c) { k3a_004CF3F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D0490 = GAME_STDCALL(function_4D0490); extern "C" void k3_004D0490(x32::Cpu& c) { k3a_004D0490(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D0500 = GAME_STDCALL(function_4D0500); extern "C" void k3_004D0500(x32::Cpu& c) { k3a_004D0500(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D0570 = GAME_STDCALL(function_4D0570); extern "C" void k3_004D0570(x32::Cpu& c) { k3a_004D0570(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D28A0 = GAME_MEMBER(PooledStringList_Destruct); extern "C" void k3_004D28A0(x32::Cpu& c) { k3a_004D28A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D45A0 = GAME_MEMBER(StringAliasRecord_Destroy); extern "C" void k3_004D45A0(x32::Cpu& c) { k3a_004D45A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
