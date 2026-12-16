// xmission44a5b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmission44a5b0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmission44a5b0e {
namespace {
// 44A5B0
s32 DialogCommandCallback_Read(DialogCommand* self, Object_2* object) {
    self->field_4 = 0;
    return callVirtual<s32>(object, 4, {0, kText_callback, 0, &self->value});
}

// 44B380
s32 DialogCommandMsg_GetType() {
    return 0;
}

// 44B3E0
s32 DialogCommandCallback_GetType() {
    return 4;
}

// 44B3F0
void DialogCommandMsg_Destruct(DialogCommandMsg* self) {
    self->field_8.destroy();
    self->field_0 = kTable_DialogCommandHidePanel;
}

// 44B4D0
void DialogCommandCallback_Destruct(DialogCommandCallback* self) {
    self->field_8.destroy();
    self->field_0 = kTable_DialogCommandHidePanel;
}

// 44C060
// to polish: block left with break
void DialogCommand_WriteBase(DialogCommandHidePanel* self, Object_7* object) {
    String string{};
    char* characters{};
    do {
        callVirtual(object, 3, {0, kText_panel, 1, self->field_4 + 1});
        const s32 result = callVirtual<s32>(self, 1);
        string.length = 0;
        string.characters.address = 0;
        s32 length2{};
        s32 value{};
        if (result == 0) {
            exe::NativeString_Resize(&string, 3, result);
            characters = string.characters.get();
            if (!characters) break;
            length2 = string.length;
            value = kText_msg;
        }
        else if (result == 1) {
            exe::NativeString_Resize(&string, 8, 0);
            characters = string.characters.get();
            if (!characters) break;
            length2 = string.length;
            value = kText_setpanel;
        }
        else if (result == 2) {
            exe::NativeString_Resize(&string, 9, 0);
            characters = string.characters.get();
            if (!characters) break;
            length2 = string.length;
            value = kText_hidepanel;
        }
        else if (result == 3) {
            exe::NativeString_Resize(&string, 5, 0);
            characters = string.characters.get();
            if (!characters) break;
            length2 = string.length;
            value = kText_pause;
        }
        else {
            if (result != 4) {
                characters = nullptr;
                break;
            }
            exe::NativeString_Resize(&string, 8, 0);
            characters = string.characters.get();
            if (!characters) break;
            length2 = string.length;
            value = kText_callback;
        }
        std::memcpy(characters, pointer<void>(value), u32(length2));
    } while (false);
    Object_8 local{};
    local.field_0 = 0;
    auto* p = characters ? characters : pointer<char>(game::exe::var::data::noText);
    local.field_4.address = addressOf(p);
    callVirtual(object, 3, {0, kText_type, local.field_0, local.field_4});
    if (characters) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string.length + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
    }
}

// 44C2F0
s32 DialogCommandPause_Write(DialogCommand* self, Object_7* object) {
    exe::DialogCommand_WriteBase(self, object);
    return callVirtual<s32>(object, 3, {0, kText_time, 2, self->value});
}

// 44C340
s32 DialogCommandCallback_Write(DialogCommand* self, Object_7* object) {
    exe::DialogCommand_WriteBase(self, object);
    Object_10 local{};
    local.field_0 = 0;
    s32 value_C = self->field_C;
    if (value_C == 0) value_C = game::exe::var::data::noText;
    local.field_4 = value_C;
    return callVirtual<s32>(object, 3, {0, kText_callback, local.field_0, local.field_4});
}

// 467170
Object_13* CommandRegistry_FindByName(CommandRegistry* self) {
    auto* object_12 = g_E19A70.get();
    while (object_12) {
        if (exe::CString_CompareInsensitive(self, callVirtual<s32>(object_12->field_8.get(), 1)) == 0) return object_12->field_8.get();
        object_12 = object_12->field_4.get();
    }
    return nullptr;
}

// 468560
CommandTarget* CommandTarget_InitPosition(CommandTarget* self, Vec3* to, float x2) {
    self->isUnit = 0;
    part<u8>(self->isUnit, 1) = 1;
    self->place = to->x;
    self->field_C = to->y;
    self->field_10 = to->z;
    self->unit = 0;
    part<u8>(self->isUnit, 0) = 0;
    self->unitId = 0;
    self->radius = x2;
    return self;
}

// 470440
float GameplayModifiers_PowerupMultiplier(GameplayModifiers* self, s32 arg1, s32 arg2) {
    if (g_E0C978 != 0 && at<s32>(self, arg1 * 12 + 136) != 0) return exe::GameplayModifiers_ProductForUnit(self, arg1, arg2);
    return 1.0f;
}

// 47D2E0
Record4C* Record4C_Copy(Record4C* self, Object_17* object) {
    self->field_0 = object->field_0;
    self->field_4 = object->field_4;
    self->field_8 = object->field_8;
    self->field_C = object->field_C;
    self->field_10 = object->field_10;
    self->field_14 = object->field_14;
    self->field_18 = object->field_18;
    self->field_1C = object->field_1C;
    self->field_20 = object->field_20;
    self->field_24 = object->field_24;
    self->field_28 = object->field_28;
    self->field_2C = object->field_2C;
    self->field_30 = object->field_30;
    self->field_34 = object->field_34;
    self->field_38 = object->field_38;
    self->field_3C = object->field_3C;
    self->field_40 = object->field_40;
    self->field_44 = object->field_44;
    self->field_48 = object->field_48;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mission::DialogCommandCallback_Read), "auto_mission", "DialogCommandCallback_Read", GAME_MEMBER(DialogCommandCallback_Read)},
    {EXE_ROW(fn::mission::DialogCommandMsg_GetType), "auto_mission", "DialogCommandMsg_GetType", GAME_STDCALL(DialogCommandMsg_GetType)},
    {EXE_ROW(fn::mission::DialogCommandCallback_GetType), "auto_mission", "DialogCommandCallback_GetType", GAME_STDCALL(DialogCommandCallback_GetType)},
    {EXE_ROW(fn::mission::DialogCommandMsg_Destruct), "auto_mission", "DialogCommandMsg_Destruct", GAME_MEMBER(DialogCommandMsg_Destruct)},
    {EXE_ROW(fn::mission::DialogCommandCallback_Destruct), "auto_mission", "DialogCommandCallback_Destruct", GAME_MEMBER(DialogCommandCallback_Destruct)},
    {EXE_ROW(fn::other::BSP_DialogCommand_WriteBase), "auto_mission", "DialogCommand_WriteBase", GAME_MEMBER(DialogCommand_WriteBase)},
    {EXE_ROW(fn::mission::DialogCommandPause_Write), "auto_mission", "DialogCommandPause_Write", GAME_MEMBER(DialogCommandPause_Write)},
    {EXE_ROW(fn::mission::DialogCommandCallback_Write), "auto_mission", "DialogCommandCallback_Write", GAME_MEMBER(DialogCommandCallback_Write)},
    {EXE_ROW(fn::commandRegistry::findByName), "auto_mission", "CommandRegistry_FindByName", GAME_MEMBER(CommandRegistry_FindByName)},
    {EXE_ROW(fn::planes::targetOfPlace), "auto_mission", "CommandTarget_InitPosition", GAME_MEMBER(CommandTarget_InitPosition)},
    {EXE_ROW(fn::sea::scatterModifier), "auto_mission", "GameplayModifiers_PowerupMultiplier", GAME_MEMBER(GameplayModifiers_PowerupMultiplier)},
    {EXE_ROW(fn::other::BSP_Record4C_Copy), "auto_mission", "Record4C_Copy", GAME_MEMBER(Record4C_Copy)},
};
extern "C" const x32::Fn k3a_0044C060 = GAME_MEMBER(DialogCommand_WriteBase); extern "C" void k3_0044C060(x32::Cpu& c) { k3a_0044C060(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00467170 = GAME_MEMBER(CommandRegistry_FindByName); extern "C" void k3_00467170(x32::Cpu& c) { k3a_00467170(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00470440 = GAME_MEMBER(GameplayModifiers_PowerupMultiplier); extern "C" void k3_00470440(x32::Cpu& c) { k3a_00470440(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0047D2E0 = GAME_MEMBER(Record4C_Copy); extern "C" void k3_0047D2E0(x32::Cpu& c) { k3a_0047D2E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
