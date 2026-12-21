// xmenu73c960e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "own/ships/role_state.h"   // the visibility of a unit lives in the owner of the role owner layer
#include "xmenu73c960e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu73c960e {
namespace {
// 73C960
LocaleTableManager* LocaleTableManager_Construct(LocaleTableManager* self) {
    exe::Singleton_Register(self);
    self->vtable = kTable_LocaleTableManager;
    self->tableNames.field_4 = 0;
    self->tableNames.field_8 = 0;
    self->tableNames.field_C = 0;
    auto* stringMap = &self->buckets;
    std::memset(stringMap, 0, 16384u);
    stringMap->field_4000 = 0;
    self->languageName.length = 0;
    self->languageName.characters.address = 0;
    self->field_4024 = 0;
    self->field_4028 = 0;
    self->field_402C = 0;
    self->field_4034 = 0;
    self->field_4038 = 0;
    self->field_403C = 0;
    return self;
}

// 73C9F0
void LocaleTableManager_Destroy(LocaleTableManager* self) {
    self->vtable = kTable_LocaleTableManager;
    const s32 value_4034 = self->field_4034;
    if (value_4034 != 0) exe::free(value_4034);
    self->field_4034 = 0;
    self->field_4038 = 0;
    self->field_403C = 0;
    const s32 value_4024 = self->field_4024;
    if (value_4024 != 0) exe::free(value_4024);
    self->field_4024 = 0;
    self->field_4028 = 0;
    self->field_402C = 0;
    self->languageName.destroy();
    exe::StringMap_Clear(&self->buckets);
    const s32 value_4 = self->tableNames.field_4;
    auto* object = &self->tableNames;
    if (value_4 != 0) {
        exe::STL_NativeStringRange_Destroy(value_4, object->field_8, object, self);
        exe::free(object->field_4);
    }
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    exe::Singleton_Unregister(self);
}

// 779C60
void Unit_UpdateOwnerHudState(Unit* self, float x1) {
    ::units::RoleState& role = ::units::roleOf(self);                        // the unit's visibility lives in the owner of the role owner layer
    if (exe::EntityAncestor(self, 1) && callVirtual<bool>(exe::EntityAncestor(self, 1), 23, {2})) {
        const ::units::RoleState& carrier = ::units::roleOf(exe::EntityAncestor(self, 1));   // the unit it is part of (a role owner too): it is seen as that one is
        float x_2F4{};
        if (g_F87152 == 0 && carrier.forcedVisible == 0) {
            x_2F4 = carrier.visibility;
        }
        else {
            x_2F4 = 1.0f;
        }
        role.visibility = x_2F4;
        if (g_F87152 == 0 && carrier.forcedVisible == 0) {
            role.visibilityTarget = carrier.visibilityTarget;
            return;
        }
        x1 = 1.0f;
    }
    else {
        role.visibility = x1;
    }
    role.visibilityTarget = x1;
}

// 77D3F0
// to polish: 6 places without a name
void Entity_SetGuiName(LargeReconPlaneUnitInstance* self, String* string, s32 arg2) {
    auto* string3 = &self->field_15C;
    string3->assign(*string);
    auto* characters = string3->characters.get();
    if (!characters) characters = pointer<char>(game::exe::var::data::data_F87158);
    struct { String part; u8 rest[8]; } string2_{};
    String& string2 = string2_.part;
    at<s32>(&string2, 12) = addressOf(characters);
    const s32 result = callVirtual<s32>(self, 4);
    at<s32>(&string2, 8) = result;
    string2.characters.address = addressOf(pointer<char>(kText_SETGUINAME_s_s));
    exe::function_4254B0(result);
    if (g_E188A8->field_1FE4 != 1) return;
    at<s32>(&string2, 12) = 0;
    at<s32>(&string2, 8) = arg2;
    string2.length = 0;
    string2.characters.address = 0;
    string2.assign(*string);
    struct { SessionMessage part; u8 rest[40]; } sessionMessage_{};
    SessionMessage& sessionMessage = sessionMessage_.part;
    const s32 construct = exe::SessionMessage_SETGUINAME_Construct(&sessionMessage, string2.length, string2.characters, at<s32>(&string2, 8));
    exe::SessionOwner_BroadcastMessage(self, construct, at<s32>(&string2, 12));
    exe::SessionMessage84_Destroy(&sessionMessage);
}

// 78E470
s32 function_78E470(Object_10* self) {
    return self->field_38C;
}

// 78E540
void MovieKeyframe_SetEvent(MovieKeyframe* self, Object_12* object) {
    auto* child_EC = self->field_EC.get();
    if (child_EC != object) {
        if (child_EC) callVirtual(child_EC, 0, {1});
        self->field_EC.address = addressOf(object);
    }
}

// 78E630
void MovieKeyframe_Tick(MovieKeyframe* self, float x1) {
    if (self->field_E4) callVirtual(self->field_E4.get(), 5, {x1});
    const s32 value_F8 = self->field_F8;
    if (value_F8 != 0 && value_F8 != 3 && x1 > 0.0f && self->field_EC && callVirtual<bool>(self->field_EC.get(), 1)) {
        callVirtual(self->field_EC.get(), 2);
        exe::MovieKeyframe_SetEvent(self, 0);
    }
}

// 78FCC0
Vec3* MovieCameraKeyframe_GetPosition(MovieCameraKeyframe* self, Vec3* out) {
    out->x = self->field_810;
    out->y = self->field_814;
    out->z = self->field_818;
    return out;
}

// 7911E0
// to polish: block left with break
bool MovieCameraKeyframe_Step(MovieCameraKeyframe* self, Object_14* camera) {
    u32 local[7]{};
    s32 value{};
    float x_3B0{};
    do {
        auto* child_74 = camera->field_74.get();
        auto* idDa = self->idDa.get();
        x_3B0 = child_74->field_3B0;
        std::memcpy(local, &child_74->field_394, 28u);
        if (idDa) {
            auto* child_742 = idDa->field_74.get();
            if (child_742 && child_742->field_390 != 0) {
                value = 1;
                break;
            }
        }
        value = 0;
    } while (false);
    if (self->field_F8 == 0) {
        if (self->field_F0 > x_3B0) return false;
        exe::MovieCameraKeyframe_Begin(self, camera, 0);
    }
    auto* child_E4 = self->field_E4.get();
    self->field_C8 = self->field_C4;
    if (child_E4) callVirtual(child_E4, 2, {x_3B0 - self->field_F0, local});
    if (self->field_F8 == 1 && x_3B0 >= self->field_F4 + self->field_F0) {
        auto* p = &self->field_FC;
        if (self->field_FC != 0 && u8(value) == 0) exe::MissionLuaHost_CallNamedThreadSafe(g_E188A8->missionLuaHost_1A08, 0, p, 0, 0, -1);
        self->field_F8 = 2;
    }
    return true;
}

// 791360
void MovieKeyframe_WriteBits(MovieKeyframe* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteBoolean(bitCursor, self->field_D9);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_CC, 0, 0, 8.0f, 16);
    exe::BitCursor_WriteNumericFloatArray(bitCursor, &self->field_34, 3, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloatArray(bitCursor, &self->zoomC4, 3, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_C4, 0, 0, 64.0f, 16);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_F4, 0, 1, 256.0f, 16);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_F0, 0, 1, 256.0f, 16);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_D4, 1, 0, 8.0f, 10);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_28);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_25);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_26);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_2C, 4);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_D8);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_27);
    exe::BitCursor_WriteBoolean(bitCursor, self->up58);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_DC);
    if (self->eval4c != 0 && self->field_1C) {
        exe::BitCursor_WriteBoolean(bitCursor, 1);
        exe::BitCursor_WriteWordBits(bitCursor, self->field_1C->field_174, 12);
    }
    else {
        exe::BitCursor_WriteBoolean(bitCursor, 0);
    }
    if (!self->field_E4) {
        exe::BitCursor_WriteUnsignedDwordBits(bitCursor, 0, 4);
        return;
    }
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, callVirtual<s32>(self->field_E4.get(), 12), 4);
    callVirtual(self->field_E4.get(), 9, {bitCursor});
}

// 793400
Object_21* function_793400(Object_21* self, s32 arg1, Object_22* object) {
    self->field_0 = arg1;
    self->field_4.address = addressOf(object);
    checked::checkIteratorNode(arg1, self->field_4.address);
    self->field_4.address = self->field_4->field_0.address;
    return self;
}

// 795BD0
void MovieCameraKeyframe_SetFixedPosition(MovieCameraKeyframe* self, Vec3* to) {
    if (self->field_E4) return;
    self->field_40 = to->x;
    self->field_44 = to->y;
    self->field_48 = to->z;
    self->field_34 = self->field_40;
    self->field_38 = self->field_44;
    self->field_3C = self->field_48;
    exe::MovieCameraKeyframe_EvaluatePosition(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_LocaleTableManager_Construct), "auto_menu", "LocaleTableManager_Construct", GAME_MEMBER(LocaleTableManager_Construct)},
    {EXE_ROW(fn::menu::LocaleTableManager_Destroy), "auto_menu", "LocaleTableManager_Destroy", GAME_MEMBER(LocaleTableManager_Destroy)},
    {EXE_ROW(fn::planes::updateHud), "auto_menu", "Unit_UpdateOwnerHudState", GAME_MEMBER(Unit_UpdateOwnerHudState)},
    {EXE_ROW(fn::planes::setNameOfUnit), "auto_menu", "Entity_SetGuiName", GAME_MEMBER(Entity_SetGuiName)},
    {EXE_ROW(fn::menu::fn_78E470), "auto_menu", "function_78E470", GAME_MEMBER(function_78E470)},
    {EXE_ROW(fn::app::BSP_MovieKeyframe_SetEvent), "auto_menu", "MovieKeyframe_SetEvent", GAME_MEMBER(MovieKeyframe_SetEvent)},
    {EXE_ROW(fn::app::BSP_MovieKeyframe_Tick), "auto_menu", "MovieKeyframe_Tick", GAME_MEMBER(MovieKeyframe_Tick)},
    {EXE_ROW(fn::camera::MovieCameraKeyframe_GetPosition), "auto_menu", "MovieCameraKeyframe_GetPosition", GAME_MEMBER(MovieCameraKeyframe_GetPosition)},
    {EXE_ROW(fn::camera::MovieCameraKeyframe_Step), "auto_menu", "MovieCameraKeyframe_Step", GAME_MEMBER(MovieCameraKeyframe_Step)},
    {EXE_ROW(fn::app::BSP_MovieKeyframe_WriteBits), "auto_menu", "MovieKeyframe_WriteBits", GAME_MEMBER(MovieKeyframe_WriteBits)},
    {EXE_ROW(fn::menu::fn_793400), "auto_menu", "function_793400", GAME_MEMBER(function_793400)},
    {EXE_ROW(fn::menu::MovieCameraKeyframe_SetFixedPosition), "auto_menu", "MovieCameraKeyframe_SetFixedPosition", GAME_MEMBER(MovieCameraKeyframe_SetFixedPosition)},
};
extern "C" const x32::Fn k3a_007911E0 = GAME_MEMBER(MovieCameraKeyframe_Step); extern "C" void k3_007911E0(x32::Cpu& c) { k3a_007911E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0073C960 = GAME_MEMBER(LocaleTableManager_Construct); extern "C" void k3_0073C960(x32::Cpu& c) { k3a_0073C960(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0078E540 = GAME_MEMBER(MovieKeyframe_SetEvent); extern "C" void k3_0078E540(x32::Cpu& c) { k3a_0078E540(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0078E630 = GAME_MEMBER(MovieKeyframe_Tick); extern "C" void k3_0078E630(x32::Cpu& c) { k3a_0078E630(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00791360 = GAME_MEMBER(MovieKeyframe_WriteBits); extern "C" void k3_00791360(x32::Cpu& c) { k3a_00791360(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00793400 = GAME_MEMBER(function_793400); extern "C" void k3_00793400(x32::Cpu& c) { k3a_00793400(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0078E470 = GAME_MEMBER(function_78E470); extern "C" void k3_0078E470(x32::Cpu& c) { k3a_0078E470(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0078FCC0 = GAME_MEMBER(MovieCameraKeyframe_GetPosition); extern "C" void k3_0078FCC0(x32::Cpu& c) { k3a_0078FCC0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
