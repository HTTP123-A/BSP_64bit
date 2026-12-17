// xships9741e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships9741e0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships9741e0e {
namespace {
// 9741E0
// to polish: block left with break
ReconWarning* ReconWarning_Construct(ReconWarning* self, EntityPose* entityPose, s32 arg2, s32 arg3) {
    exe::EntityWarning_ConstructBase(self, entityPose, 0);
    self->field_0 = game::exe::var::rdata::rdata_D1B2A8;
    self->field_6C = kTable_ReconWarning;
    self->field_84 = arg2;
    self->field_88 = arg3;
    if (entityPose->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose, arg3);
    self->field_8C = entityPose->field_FC;
    self->field_90 = entityPose->field_100;
    self->field_94 = entityPose->field_104;
    auto* object_4 = g_E188A8.get();
    Object_5* object = pointer<Object_5>(at<s32>(object_4, object_4->field_18EC * 4 + 6348));
    auto* recon_28 = object->recon_28.get();
    const s32 relationIfIdentified = exe::Recon_RelationIfIdentified(object->recon_28, entityPose);
    Object_7* object2 = pointer<Object_7>(at<s32>(entityPose, s32(addressOf(recon_28)) * 52 + 528));
    s32 value{};
    if (!object2) {
        value = 0;
    }
    else {
        bool yes{};
        if (!callVirtual<bool>(object2, 23, {15})) {
            yes = object2 == g_E188D8.get();
        }
        else {
            yes = object2->field_9D4.get() == g_E188D8.get();
        }
        value = yes;
    }
    auto* string2 = &self->field_4;
    self->field_98 = u8(value);
    exe::NativeString_Resize(string2, 5, 0);
    auto* characters = string2->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(kText_recon), u32(string2->length));
    if (arg2 >= 2 || arg3 < 2) return self;
    String string{};
    exe::NativeString_Assign(&string, kText_identified);
    const s32 length2 = string.length;
    if (length2 != 0) {
        const s32 length3 = string2->length;
        exe::NativeString_Resize(string2, length2 + length3, 1);
        std::memcpy(string2->characters.get() + length3, string.characters.get(), u32(length2));
    }
    auto* characters2 = string.characters.get();
    if (characters2) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters2, length2 + 1, 1);
    }
    exe::NativeString_Assign(&string, table_E0B080[relationIfIdentified]);
    const s32 length4 = string.length;
    if (length4 != 0) {
        const s32 length5 = string2->length;
        exe::NativeString_Resize(string2, length5 + length4, 1);
        std::memcpy(string2->characters.get() + length5, string.characters.get(), u32(length4));
    }
    auto* characters3 = string.characters.get();
    if (characters3) {
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters3, length4 + 1, 1);
    }
    SizedStoragePool* singleton3{};
    s32 value2{};
    char* characters4{};
    do {
        if (object2) {
            if (callVirtual<bool>(object2, 23, {6})) {
                exe::NativeString_Assign(&string, kText_ship);
                break;
            }
            if (callVirtual<bool>(object2, 23, {24}) || callVirtual<bool>(object2, 23, {15})) {
                exe::NativeString_Assign(&string, kText_plane);
                exe::NativeString_Append(string2, &string);
                characters4 = string.characters.get();
                if (characters4) {
                    value2 = string.length + 1;
                    singleton3 = exe::SizedStoragePool_GetSingleton(0);
                    exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters4, value2, 1);
                }
                return self;
            }
        }
        exe::NativeString_Assign(&string, kText_other);
    } while (false);
    exe::NativeString_Append(string2, &string);
    characters4 = string.characters.get();
    if (characters4) {
        value2 = string.length + 1;
        singleton3 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters4, value2, 1);
    }
    return self;
}

// 977050
void WarningManager_ReportSubmarineAirLow(WarningManager* self, Unit* unit2) {
    Ref<Unit> local{};
    local.address = addressOf(unit2);
    auto* child_24 = self->field_24.get();
    struct { String part; u8 rest[8]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 8) = kTable_WarningManager;
    at<s32>(&string, 12) = addressOf(child_24);
    if (child_24) {
        call(imported(kImport_EnterCriticalSection), 0, {child_24});
        ++child_24->field_18;
    }
    if (self->field_D0 == 0) {
        const s32 value_18EC = g_E188A8->field_18EC;
        if (value_18EC >= 0 && value_18EC <= 7 && g_F876A4 > 4.0f) {
            auto* local2 = local.get();
            const s32 inWorld = local2->inWorld;
            local.address = addressOf(local2);
            if (inWorld != 0 && local2->gone == 0 && local2->dying == 0 && local2->removed == 0) {
                auto* subscript = exe::STL_UnsignedByteMap_Subscript(&self->field_D4, &local);
                if (*subscript == 0 && exe::Unit_IsCurrentPlayerUnit(local2)) {
                    auto* allocate2 = as<Unit>(allocate(132u));
                    local.address = addressOf(allocate2);
                    u32 value{};
                    s32 constructWithId{};
                    if (!allocate2) {
                        constructWithId = 0;
                        value = 0u;
                    }
                    else {
                        exe::NativeString_Assign(&string, kText_submarineairlow);
                        constructWithId = exe::EntityWarning_ConstructWithId(allocate2, local2, &string);
                        value = 1u;
                    }
                    exe::WarningManager_Report(self, constructWithId);
                    if (value & 1) string.destroy();
                }
            }
        }
    }
    const bool yes = !child_24;
    if (!yes) {
        --child_24->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_24});
    }
}

// 9771E0
void WarningManager_ReportSubmarineAirCritical(WarningManager* self, Unit* unit2) {
    Ref<Unit> local{};
    local.address = addressOf(unit2);
    auto* child_24 = self->field_24.get();
    struct { String part; u8 rest[8]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 8) = kTable_WarningManager;
    at<s32>(&string, 12) = addressOf(child_24);
    if (child_24) {
        call(imported(kImport_EnterCriticalSection), 0, {child_24});
        ++child_24->field_18;
    }
    if (self->field_D0 == 0) {
        const s32 value_18EC = g_E188A8->field_18EC;
        if (value_18EC >= 0 && value_18EC <= 7 && g_F876A4 > 4.0f) {
            auto* local2 = local.get();
            const s32 inWorld = local2->inWorld;
            local.address = addressOf(local2);
            if (inWorld != 0 && local2->gone == 0 && local2->dying == 0 && local2->removed == 0) {
                auto* subscript = exe::STL_UnsignedByteMap_Subscript(&self->field_D4, &local);
                if (*subscript == 0 && exe::Unit_IsCurrentPlayerUnit(local2)) {
                    auto* allocate2 = as<Unit>(allocate(132u));
                    local.address = addressOf(allocate2);
                    s32 constructWithId{};
                    u32 value{};
                    if (!allocate2) {
                        constructWithId = 0;
                        value = 0u;
                    }
                    else {
                        exe::NativeString_Assign(&string, kText_submarineaircritical);
                        constructWithId = exe::EntityWarning_ConstructWithId(allocate2, local2, &string);
                        value = 1u;
                    }
                    exe::WarningManager_Report(self, constructWithId);
                    if (value & 1) string.destroy();
                }
            }
        }
    }
    const bool yes = !child_24;
    if (!yes) {
        --child_24->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_24});
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::ReconWarning_Construct), "auto_ships", "ReconWarning_Construct", GAME_MEMBER(ReconWarning_Construct)},
    {EXE_ROW(fn::ships::BSP_WarningManager_ReportSubmarineAirLow), "auto_ships", "WarningManager_ReportSubmarineAirLow", GAME_MEMBER(WarningManager_ReportSubmarineAirLow)},
    {EXE_ROW(fn::ships::BSP_WarningManager_ReportSubmarineAirCritical), "auto_ships", "WarningManager_ReportSubmarineAirCritical", GAME_MEMBER(WarningManager_ReportSubmarineAirCritical)},
};
extern "C" const x32::Fn k3a_009771E0 = GAME_MEMBER(WarningManager_ReportSubmarineAirCritical); extern "C" void k3_009771E0(x32::Cpu& c) { k3a_009771E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00977050 = GAME_MEMBER(WarningManager_ReportSubmarineAirLow); extern "C" void k3_00977050(x32::Cpu& c) { k3a_00977050(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
