// xmenu910570e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu910570e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu910570e {
namespace {
// 910570
s32 ScoreTable_SuicidePoints(ScoreTable* self, s32 arg1, s32 arg2, s32 arg3) {
    Object_3& local = argumentObject<Object_3>(1);
    if (bitsOf(local.field_8) == 0u) local.field_8 = 1e-45f;
    auto* result = exe::function_90E740(&self->field_1428, &local);
    local.field_8 = self->field_146C * float(s32(bitsOf(local.field_8))) * *result;
    const s32 singleton = exe::GlobalConfig_GetSingleton(0);
    const s32 value_4 = local.field_4;
    Object_4* object = pointer<Object_4>(singleton + 44);
    checked::checkIndex<4>(object, value_4);
    local.field_8 = at<float>(object->field_4.get(), s32(u32(value_4) * 4)) * local.field_8;
    local.field_0 = s32(std::rint(local.field_8));
    return local.field_0;
}

// 9119E0
void* function_9119E0(Object_2* self, s32* key) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_1D == 0) {
        const s32 key2 = *key;
        do {
            if (child_42->field_C >= key2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_1D == 0);
    }
    u32 local[2]{};
    u32 local2[2]{};
    Object_5 local3{};
    if (child_4 == self->field_4.get() || *key < child_4->field_C) {
        auto* result = exe::function_582840();
        local3.field_4.address = addressOf(result);
        result->field_15 = 1;
        auto* child_43 = local3.field_4.get();
        child_43->field_4.address = addressOf(child_43);
        auto* child_44 = local3.field_4.get();
        child_44->field_0.address = addressOf(child_44);
        auto* child_45 = local3.field_4.get();
        child_45->field_8.address = addressOf(child_45);
        local3.field_8 = 0;
        local3.field_C = *key;
        exe::function_58D540(&local3.field_10, &local3);
        auto* result2 = exe::function_9116A0(self, local, self, child_4, &local3.field_C);
        self = result2->field_0.get();
        child_4 = result2->field_4.get();
        auto* child_14 = local3.field_14.get();
        exe::STL_MissionFloatTree_EraseRange(&local3.field_10, local2, &local3.field_10, *child_14, &local3.field_10, child_14);
        exe::free(local3.field_14);
        auto* child_46 = local3.field_4.get();
        local3.field_14.address = 0;
        local3.field_18 = 0;
        exe::STL_MissionFloatTree_EraseRange(&local3, local2, &local3, child_46->field_0, &local3, child_46);
        exe::free(local3.field_4);
        local3.field_4.address = 0;
        local3.field_8 = 0;
    }
    checked::checkIteratorNode(addressOf(self), addressOf(child_4));
    return &child_4->field_10;
}

// 911C00
// to polish: block left with break
s32 ScoreTable_KillPoints(ScoreTable* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    s32 local{};
    local = arg2;
    Object_9& local2 = argumentObject<Object_9>(3);
    do {
        auto* result = exe::function_90E740(exe::function_9119E0(&self->field_1434, &local), &local2);
        local2.field_0 = *result;
        float x_144C{};
        if (arg1 == 0) {
            x_144C = self->field_144C;
        }
        else {
            if (arg1 != 2) break;
            x_144C = self->field_1458;
        }
        local2.field_0 = x_144C * local2.field_0;
    } while (false);
    float x_1474{};
    if (part<u8>(local2.field_C, 0) == 0) {
        auto* object_10 = g_E188A8.get();
        x_1474 = object_10->field_21A0->field_1474;
    }
    else {
        x_1474 = g_E188A8->field_21A0->field_1478;
    }
    local2.field_C = x_1474;
    const s32 singleton = exe::GlobalConfig_GetSingleton(0);
    const s32 value_8 = local2.field_8;
    Object_12* object = pointer<Object_12>(singleton + 44);
    const float x_C = local2.field_C;
    checked::checkIndex<4>(object, value_8);
    const float x = at<float>(object->field_4.get(), s32(u32(value_8) * 4)) * local2.field_0 * local2.field_4 * x_C;
    local2.field_0 = x;
    local2.field_C = floatOf(s32(std::rint(local2.field_0)));
    return bitsOf(local2.field_C);
}

// 911CE0
// to polish: block left with break
s32 ScoreTable_DamagePoints(ScoreTable* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    s32 local{};
    local = arg1;
    Object_13& local2 = argumentObject<Object_13>(2);
    do {
        auto* result = exe::function_90E740(exe::function_9119E0(&self->field_1440, &local), &local2);
        const s32 value_4 = local2.field_4;
        local2.field_0 = float(local2.field_8) * *result;
        float x_1454{};
        if (value_4 == 0) {
            x_1454 = self->field_1454;
        }
        else {
            if (value_4 != 2) break;
            x_1454 = self->field_1460;
        }
        local2.field_0 = x_1454 * local2.field_0;
    } while (false);
    float x_1474{};
    if (part<u8>(local2.field_10, 0) == 0) {
        auto* object_10 = g_E188A8.get();
        x_1474 = object_10->field_21A0->field_1474;
    }
    else {
        x_1474 = g_E188A8->field_21A0->field_1478;
    }
    local2.field_10 = x_1474;
    const s32 singleton = exe::GlobalConfig_GetSingleton(0);
    const s32 value_C = local2.field_C;
    Object_14* object = pointer<Object_14>(singleton + 44);
    checked::checkIndex<4>(object, value_C);
    const float x = at<float>(object->field_4.get(), s32(u32(value_C) * 4)) * local2.field_0 * local2.field_10;
    local2.field_0 = x;
    local2.field_10 = floatOf(s32(std::rint(local2.field_0)));
    return bitsOf(local2.field_10);
}

// 913AB0
void MissionScoring_SpawnAwards(MissionScoring* self, s32 arg1, s32 arg2) {
    String string2{};
    if (arg2 == 15) {
        exe::NativeString_Assign(&string2, kText_Counter_RUA_MU);
        auto* index = exe::STL_CaseInsensitiveStringIntMap_Index(advance(&self->items_70[0], s32(u32(arg1) * 644)), &string2);
        ++*index;
        string2.destroy();
    }
    String string{};
    string.construct(pointer<char>(kText_Counter_RUA_MU));
    string2.construct(pointer<char>(kText_RUA_MU));
    auto* characters = string2.characters.get();
    auto* record = exe::AwardTable_FindRecord(g_E19900 + 16, &string2);
    checked::checkIndex<4>(advance(record, 68), 0);
    auto* child_48 = record->field_48.get();
    auto* object = advance(&self->items_70[0], s32(u32(arg1) * 644));
    auto* index2 = exe::STL_CaseInsensitiveStringIntMap_Index(object, &string);
    const bool yes = *index2 == *child_48;
    if (characters) {
        const s32 value = string2.length + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
    }
    string.destroy();
    if (yes) {
        exe::NativeString_Assign(&string2, kText_RUA_MU);
        exe::MissionScoring_GrantAward(self, arg1, &string2, 1, 0);
        string2.destroy();
    }
    string2.construct(pointer<char>(kText_GA_SL));
    auto* characters2 = string2.characters.get();
    const s32 value_4 = object->field_4;
    String string3{};
    auto* result = exe::function_4C8B80(object, &string3, &string2);
    checked::checkIteratorOwner(at<u32>(result, 0), addressOf(object));
    const bool yes2 = result->field_4 == value_4;
    if (characters2) {
        const s32 value2 = string2.length + 1;
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, value2, 1);
    }
    if (yes2) {
        exe::NativeString_Assign(&string3, kText_GA_SL);
        exe::MissionScoring_GrantAward(self, arg1, &string3, 1, 0);
        string3.destroy();
    }
}

// 927CC0
void UnitRoleMaskFor(BSP* self, s32 arg1) {
    auto* object = &self->field_18C;
    s32 value = 3;
    for (;;) {
        object = advance(object, 12);
        const s32 value2 = value - 1;
        if (value == 1) return;
        value = value2;
    }
}

// 939FB0
float function_939FB0(Object_23* self) {
    return self->field_2C;
}

// 939FC0
float function_939FC0(Object_24* self) {
    return self->field_30;
}

// 94C900
void spawn_manager_send_single(s32 value, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) {
    Object_26& local2 = argumentObject<Object_26>(2);
    Object_25 local{};
    local.field_24 = 0;
    local.field_28 = 0;
    local.field_2C = 0;
    exe::function_947FD0(&local.field_20, &local2);
    local.field_14 = 0;
    local.field_18 = 0;
    local.field_1C = 0;
    exe::function_442190(&local.field_10, &local2.field_C);
    local.field_4 = 0;
    local.field_8 = 0;
    local.field_C = 0;
    exe::function_442190(&local, &local2.field_10);
    exe::spawn_manager_send_spawn_request(value, arg1, &local.field_20, local2.field_4, local2.field_8, &local.field_10, &local, local2.field_14, local2.field_18);
    const s32 value_4 = local.field_4;
    if (value_4 != 0) exe::free(value_4);
    const s32 value_14 = local.field_14;
    local.field_4 = 0;
    local.field_8 = 0;
    local.field_C = 0;
    if (value_14 != 0) exe::free(value_14);
    const s32 value_24 = local.field_24;
    local.field_14 = 0;
    local.field_18 = 0;
    local.field_1C = 0;
    if (value_24 != 0) exe::free(value_24);
}

// 94FDC0
void scene_text_writer_write_indent(Object_27* self) {
    if (self->field_4 == 0) {
        const s32 value_8 = self->field_8;
        if (value_8 > 0) {
            const s32 value = self->field_C * value_8;
            std::memset(pointer<void>(game::exe::var::data::numberBuffer), s8(self->field_10), u32(value));
            callVirtual(self, 0, {game::exe::var::data::numberBuffer, value});
        }
    }
    self->field_4 = 1;
}

// 94FF10
// to polish: 2 places without a name
Object_27* scene_text_writer_write_string(Object_27* self, Object_28* text2) {
    exe::scene_text_writer_write_indent(self);
    if (!text2 || text2->field_0 == 0) return self;
    auto* object = advance(text2, 1);
    auto* object2 = text2;
    for (;;) {
        auto* object3 = advance(object2, 1);
        if (object2->field_0 == 0) {
            callVirtual(self, 0, {text2, s32(addressOf(object3) - addressOf(object))});
            return self;
        }
        object2 = object3;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mission::suicidePoints), "auto_menu", "ScoreTable_SuicidePoints", GAME_MEMBER(ScoreTable_SuicidePoints)},
    {EXE_ROW(fn::menu::fn_9119E0), "auto_menu", "function_9119E0", GAME_MEMBER(function_9119E0)},
    {EXE_ROW(fn::mission::killPoints), "auto_menu", "ScoreTable_KillPoints", GAME_MEMBER(ScoreTable_KillPoints)},
    {EXE_ROW(fn::mission::damagePoints), "auto_menu", "ScoreTable_DamagePoints", GAME_MEMBER(ScoreTable_DamagePoints)},
    {EXE_ROW(fn::script::BSP_MissionScoring_SpawnAwards), "auto_menu", "MissionScoring_SpawnAwards", GAME_MEMBER(MissionScoring_SpawnAwards)},
    {EXE_ROW(fn::other::BSP_UnitRoleMaskFor), "auto_menu", "UnitRoleMaskFor", GAME_MEMBER(UnitRoleMaskFor)},
    {EXE_ROW(fn::menu::fn_939FB0), "auto_menu", "function_939FB0", GAME_MEMBER(function_939FB0)},
    {EXE_ROW(fn::menu::fn_939FC0), "auto_menu", "function_939FC0", GAME_MEMBER(function_939FC0)},
    {EXE_ROW(fn::other::spawn_manager_send_single_0094c900), "auto_menu", "spawn_manager_send_single", GAME_MEMBER(spawn_manager_send_single)},
    {EXE_ROW(fn::hud::scene_text_writer_write_indent_0094fdc0), "auto_menu", "scene_text_writer_write_indent", GAME_MEMBER(scene_text_writer_write_indent)},
    {EXE_ROW(fn::menu::scene_text_writer_write_string), "auto_menu", "scene_text_writer_write_string", GAME_MEMBER(scene_text_writer_write_string)},
};
extern "C" const x32::Fn k3a_00911CE0 = GAME_MEMBER(ScoreTable_DamagePoints); extern "C" void k3_00911CE0(x32::Cpu& c) { k3a_00911CE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00910570 = GAME_MEMBER(ScoreTable_SuicidePoints); extern "C" void k3_00910570(x32::Cpu& c) { k3a_00910570(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009119E0 = GAME_MEMBER(function_9119E0); extern "C" void k3_009119E0(x32::Cpu& c) { k3a_009119E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00911C00 = GAME_MEMBER(ScoreTable_KillPoints); extern "C" void k3_00911C00(x32::Cpu& c) { k3a_00911C00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0094C900 = GAME_MEMBER(spawn_manager_send_single); extern "C" void k3_0094C900(x32::Cpu& c) { k3a_0094C900(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0094FDC0 = GAME_MEMBER(scene_text_writer_write_indent); extern "C" void k3_0094FDC0(x32::Cpu& c) { k3a_0094FDC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00939FB0 = GAME_MEMBER(function_939FB0); extern "C" void k3_00939FB0(x32::Cpu& c) { k3a_00939FB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00939FC0 = GAME_MEMBER(function_939FC0); extern "C" void k3_00939FC0(x32::Cpu& c) { k3a_00939FC0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
