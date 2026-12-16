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

// 718F50
// to be polished: plain form, because: plain form asked for
void enter_718F50(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_StructuredNode_ReadCharacterString;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word18 = ebx;
    word1C = edi;
    eax = entry - 0x14;
    word20 = eax;
    edi = edx;
    ebx = ecx;
    enter(c, entry - 0x20, game::exe::fn::scene::fileReadText, game::exe::fn::other::BSP_StructuredNode_ReadCharacterString + 0x28);  // StructuredNodeHandle_ReadString
    eax = memory<u32>(eax + 4);
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 0;
    edx = eax;
    if (!zero) goto at718F8E;
    edx = game::exe::var::data::data_E19B94;
at718F8E:
    eax = edx;
    word20 = esi;
    esi = eax + 1;
at718F94:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at718F94;
    eax -= esi;
    word24 = eax;
    word28 = edx;
    ecx = edi;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_CharacterString_AssignCounted, game::exe::fn::other::BSP_StructuredNode_ReadCharacterString + 0x58);  // CharacterString_AssignCounted
    eax = word10;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    esi = word20;
    if (zero) goto at718FD0;
    ecx = word14;
    word20 = 1;
    ecx += 1;
    word24 = ecx;
    word28 = eax;
    enter(c, entry - 0x28, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_StructuredNode_ReadCharacterString + 0x79);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_StructuredNode_ReadCharacterString + 0x80);  // SizedStoragePool_ReturnBlock
at718FD0:
    ecx = wordC;
    edi = word1C;
    eax = ebx;
    ebx = word18;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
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
    {s32(game::exe::fn::other::BSP_StructuredNode_ReadCharacterString), "auto_scene", "StructuredNode_ReadCharacterString", enter_718F50},
    {EXE_ROW(fn::scene::ZoneDescResourceParser_CreateItem), "auto_scene", "ZoneDescResourceParser_CreateItem", GAME_STDCALL(ZoneDescResourceParser_CreateItem)},
    {EXE_ROW(fn::scene::function_719E50), "auto_scene", "function_719E50", GAME_STDCALL(function_719E50)},
    {EXE_ROW(fn::scene::function_719EC0), "auto_scene", "function_719EC0", GAME_STDCALL(function_719EC0)},
    {EXE_ROW(fn::scene::function_719F30), "auto_scene", "function_719F30", GAME_STDCALL(function_719F30)},
};
extern "C" const x32::Fn k3a_00718C70 = GAME_MEMBER(ModelNoteNameEquals_Predicate); extern "C" void k3_00718C70(x32::Cpu& c) { k3a_00718C70(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
