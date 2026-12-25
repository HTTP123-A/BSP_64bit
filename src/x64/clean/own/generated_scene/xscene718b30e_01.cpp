// xscene718b30e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene718b30e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscene718b30e {
namespace {
// 718B30
void GameResourceInstance_Destroy(GameResourceInstance* self) {
    self->field_0 = kTable_GameResourceInstance;
    const s32 value_C = self->field_C;
    if (value_C != 0 && g_E188DC == value_C) exe::ControlledListener_Publish(0);
    const s32 value_80 = self->field_80;
    if (value_80 != 0) exe::free(value_80);
    self->field_80 = 0;
    self->field_84 = 0;
    self->field_88 = 0;
    const s32 value_70 = self->field_70;
    if (value_70 != 0) exe::free(value_70);
    self->field_70 = 0;
    self->field_74 = 0;
    self->field_78 = 0;
    const s32 value_60 = self->field_60;
    if (value_60 != 0) exe::free(value_60);
    self->field_60 = 0;
    self->field_64 = 0;
    self->field_68 = 0;
    const s32 value_50 = self->field_50;
    if (value_50 != 0) exe::free(value_50);
    self->field_50 = 0;
    self->field_54 = 0;
    self->field_58 = 0;
    const s32 value_40 = self->field_40;
    if (value_40 != 0) exe::free(value_40);
    self->field_40 = 0;
    self->field_44 = 0;
    self->field_48 = 0;
    exe::ResourceInstance_Destroy(self);
}

// 718C70
u8 ModelNoteNameEquals_Predicate(ModelNoteNameEquals* self, Ref<PartNamedRecord>* elementPair) {
    Object_5 local{};
    auto* copyLegacyName = exe::PartNamedRecord_CopyLegacyName(*elementPair, &local);
    const s32 value_14 = self->field_14;
    auto* object = self->field_18 < 16u ? &self->field_4 : self->field_4.field_0.get();
    const bool yes = exe::STL_LegacySboString_CompareSubstring(copyLegacyName, 0, copyLegacyName->field_14, object, value_14) == 0;
    if (local.field_18 >= 16u) exe::free(local.field_4);
    return yes;
}

// 718D20
void function_718D20() {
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

// 718D90
void function_718D90() {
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

// 718E00
void function_718E00() {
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

// 718E70
void function_718E70() {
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

// 718EE0
void function_718EE0() {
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

// 719240
ResourceItem* ZoneDescResourceParser_CreateItem(s32 arg1) {
    auto* allocate2 = as<ResourceItem>(allocate(64u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        exe::ResourceItem_ConstructReferenceBase(allocate2);
        allocate2->table = kTable_ResourceItemZoneDesc;
        allocate2->field_30 = 15;
        allocate2->field_2C = 0;
        allocate2->field_1C = 0;
    }
    exe::ZoneDescResourceParser_ReadItem(allocate2, arg1);
    return allocate2;
}

// 719E50
void function_719E50() {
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

// 719EC0
void function_719EC0() {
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

// 719F30
void function_719F30() {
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

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::GameResourceInstance_Destroy), "auto_scene", "GameResourceInstance_Destroy", GAME_MEMBER(GameResourceInstance_Destroy)},
    {EXE_ROW(fn::models::BSP_ModelNoteNameEquals_Predicate), "auto_scene", "ModelNoteNameEquals_Predicate", GAME_MEMBER(ModelNoteNameEquals_Predicate)},
    {EXE_ROW(fn::scene::function_718D20), "auto_scene", "function_718D20", GAME_STDCALL(function_718D20)},
    {EXE_ROW(fn::scene::function_718D90), "auto_scene", "function_718D90", GAME_STDCALL(function_718D90)},
    {EXE_ROW(fn::scene::function_718E00), "auto_scene", "function_718E00", GAME_STDCALL(function_718E00)},
    {EXE_ROW(fn::scene::function_718E70), "auto_scene", "function_718E70", GAME_STDCALL(function_718E70)},
    {EXE_ROW(fn::scene::function_718EE0), "auto_scene", "function_718EE0", GAME_STDCALL(function_718EE0)},
    {EXE_ROW(fn::scene::ZoneDescResourceParser_CreateItem), "auto_scene", "ZoneDescResourceParser_CreateItem", GAME_STDCALL(ZoneDescResourceParser_CreateItem)},
    {EXE_ROW(fn::scene::function_719E50), "auto_scene", "function_719E50", GAME_STDCALL(function_719E50)},
    {EXE_ROW(fn::scene::function_719EC0), "auto_scene", "function_719EC0", GAME_STDCALL(function_719EC0)},
    {EXE_ROW(fn::scene::function_719F30), "auto_scene", "function_719F30", GAME_STDCALL(function_719F30)},
};
extern "C" const x32::Fn k3a_00718C70 = GAME_MEMBER(ModelNoteNameEquals_Predicate); extern "C" void k3_00718C70(x32::Cpu& c) { k3a_00718C70(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
