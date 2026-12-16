// xmenu4648f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu4648f0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu4648f0e {
namespace {
// 4648F0
void MovieAction_ForceRelease_Run(Unit* unit2) {
    if (at<u8>(unit2, g_F876B8 * 8 + 2496) != 0) exe::Unit_RequestOrdnanceRelease(unit2);
}

// 4649B0
u8 MovieAction_TogglePeriscope_Run(MovieAction* self, Object_4* object) {
    auto* characters = self->enumText.characters.get();
    if (!characters) {
        object->field_1235 = 0;
        return 0;
    }
    const bool yes = exe::stricmp(characters, kText_Out) == 0;
    object->field_1235 = yes;
    return yes;
}

// 4649F0
u8 MovieAction_DontMove_Run(MovieAction* self, Object_5* object) {
    auto* characters = self->enumText.characters.get();
    if (characters) {
        characters = pointer<char>(exe::stricmp(characters, kText_Stay) == 0);
        if (u8(addressOf(characters)) != 0) {
            object->field_62 = 1;
            return u8(addressOf(object));
        }
    }
    object->field_62 = 0;
    return u8(addressOf(characters));
}

// 464A30
void MovieAction_SetGear_Run(MovieAction* self, Plane* plane) {
    auto* characters = self->enumText.characters.get();
    auto* string = &self->enumText;
    if (characters && exe::stricmp(characters, kText_Auto) == 0) {
        exe::Plane_SetGearMode(plane, 0, 0);
        return;
    }
    if (exe::NativeString_EqualsCStringInsensitive(string, kText_Down)) {
        exe::Plane_SetGearMode(plane, 1, 1);
        return;
    }
    if (exe::NativeString_EqualsCStringInsensitive(string, kText_Up)) exe::Plane_SetGearMode(plane, 2, 1);
}

// 464AB0
MovieCameraTrack* MovieAction_CameraShake_Run(MovieAction* self, u32) {
    auto* characters = self->enumText.characters.get();
    const s32 offsetX = self->offsetX;
    auto* string = &self->enumText;
    const s32 offsetY = self->offsetY;
    const s32 offsetZ = self->offsetZ;
    u32 value{};
    if ((!characters || exe::stricmp(characters, kText_CameraPos) != 0) && !exe::NativeString_EqualsCStringInsensitive(string, kText_CameraAndLookAt)) {
        value = 0u;
    }
    else {
        value = 0x1000000u;
    }
    auto* characters2 = string->characters.get();
    s32 value2{};
    if ((!characters2 || exe::stricmp(characters2, kText_LookAtPos) != 0) && !exe::NativeString_EqualsCStringInsensitive(string, kText_CameraAndLookAt)) {
        value2 = 0;
    }
    else {
        value2 = 1;
    }
    auto* movieCameraTrack = g_E188A8.get();
    auto* engineMovie_38 = movieCameraTrack->engineMovie_38.get();
    if (!engineMovie_38) return movieCameraTrack;
    auto* cameraTrack = exe::EngineMovie_FindCameraTrack(engineMovie_38);
    if (!cameraTrack) return cameraTrack;
    MovieCameraTrack* addShake{};
    if (value >> 24 == 0u) {
        addShake = cameraTrack;
    }
    else {
        float num = self->num;
        if (!(num > 0.0f)) num = 0.0f;
        addShake = exe::MovieCameraTrack_AddShake(cameraTrack, self->time, offsetX, offsetY, offsetZ, num, 1);
    }
    if (u8(value2) == 0) return addShake;
    float num2 = self->num;
    if (!(num2 > 0.0f)) num2 = 0.0f;
    auto* addShake2 = exe::MovieCameraTrack_AddShake(cameraTrack, self->time, offsetX, offsetY, offsetZ, num2, 0);
    return addShake2;
}

// 464C40
void MovieAction_Binocular_Run(MovieAction* self, u32) {
    auto* child_84 = g_E198C4->field_84.get();
    if (child_84->field_20 && child_84->field_70) {
        auto* string = &self->enumText;
        if (!exe::NativeString_EqualsCStringInsensitive(string, kText_Binocular)) {
            if (!exe::NativeString_EqualsCStringInsensitive(string, kText_Periscope)) {
                if (exe::NativeString_EqualsCStringInsensitive(string, kText_OFF)) {
                    callVirtual(g_E198C4->field_84->field_20.get(), 13, {0});
                    callVirtual(g_E198C4->field_84->field_70.get(), 13, {0});
                }
            }
            else {
                callVirtual(g_E198C4->field_84->field_6C.get(), 13, {1});
                callVirtual(g_E198C4->field_84->field_70.get(), 13, {1});
                callVirtual(g_E198C4->field_84->field_20.get(), 13, {0});
            }
        }
        else {
            callVirtual(g_E198C4->field_84->field_6C.get(), 13, {1});
            callVirtual(g_E198C4->field_84->field_20.get(), 13, {1});
            callVirtual(g_E198C4->field_84->field_70.get(), 13, {0});
        }
    }
}

// 464D70
Object_11* MovieAction_TakeOffHack_Run(MovieAction* self, Object_11* object) {
    object->field_64 = self->num;
    return object;
}

// 464DC0
u8 MovieAction_MoveToPoint_Run(MovieAction* self, Object_12* object) {
    auto* characters = self->enumText.characters.get();
    if (characters) {
        characters = pointer<char>(exe::stricmp(characters, kText_Enable) == 0);
        if (u8(addressOf(characters)) != 0) {
            object->field_748 = 1;
            return u8(addressOf(object));
        }
    }
    object->field_748 = 0;
    return u8(addressOf(characters));
}

// 464E00
void MovieAction_WideBlackBars_Run(MovieAction* self, u32) {
    auto* characters = self->enumText.characters.get();
    if (characters && exe::stricmp(characters, kText_Enable) == 0) {
        exe::HudEngineMovieScreen_ShowBlackBars(g_E198C4->hudEngineMovieScreen_A0);
        return;
    }
    exe::HudEngineMovieScreen_HideBlackBars(g_E198C4->hudEngineMovieScreen_A0);
}

// 464EE0
u8 MovieAction_HideEntity_Run(MovieAction* self, Object_13* object) {
    s32 result = callVirtual<s32>(object, 23, {5});
    if (u8(result) != 0) {
        result = exe::NativeString_EqualsCStringInsensitive(&self->enumText, kText_Hide);
        object->field_68 = u8(result);
    }
    return u8(result);
}

// 4650F0
void MovieAction_SetTarget_Run(MovieAction* self, Entity* entity) {
    auto* entity2 = self->entity.get();
    if (!entity2) return;
    s32 value{};
    if (!callVirtual<bool>(entity, 23 /* IsKindOf */, {6})) {
        value = game::exe::var::orders;
    }
    else {
        value = game::exe::var::attackMoveOrder;
    }
    Object_15 local{};
    local.field_8 = g_F87574;
    local.field_C = g_F87578;
    local.field_0 = 0;
    local.field_10 = g_F8757C;
    local.field_4.address = addressOf(entity2);
    part<u8>(local.field_0, 0) = 1;
    local.field_2 = entity2->field_174;
    local.field_14 = 0.0f;
    exe::Entity_IssueCommand(entity, value, &local, 1);
}

// 465850
MovieTimedItem* MovieTimedItem_Construct(MovieTimedItem* self, float x1) {
    auto* string = &self->field_4;
    string->length = 0;
    string->characters.address = 0;
    self->field_0 = x1;
    exe::NativeString_Resize(string, 0, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(game::exe::var::strings::empty), u32(string->length));
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::MovieAction_ForceRelease_Run), "auto_menu", "MovieAction_ForceRelease_Run", GAME_STDCALL(MovieAction_ForceRelease_Run)},
    {EXE_ROW(fn::menu::MovieAction_TogglePeriscope_Run), "auto_menu", "MovieAction_TogglePeriscope_Run", GAME_MEMBER(MovieAction_TogglePeriscope_Run)},
    {EXE_ROW(fn::menu::MovieAction_DontMove_Run), "auto_menu", "MovieAction_DontMove_Run", GAME_MEMBER(MovieAction_DontMove_Run)},
    {EXE_ROW(fn::menu::MovieAction_SetGear_Run), "auto_menu", "MovieAction_SetGear_Run", GAME_MEMBER(MovieAction_SetGear_Run)},
    {EXE_ROW(fn::menu::MovieAction_CameraShake_Run), "auto_menu", "MovieAction_CameraShake_Run", GAME_MEMBER(MovieAction_CameraShake_Run)},
    {EXE_ROW(fn::menu::MovieAction_Binocular_Run), "auto_menu", "MovieAction_Binocular_Run", GAME_MEMBER(MovieAction_Binocular_Run)},
    {EXE_ROW(fn::menu::MovieAction_TakeOffHack_Run), "auto_menu", "MovieAction_TakeOffHack_Run", GAME_MEMBER(MovieAction_TakeOffHack_Run)},
    {EXE_ROW(fn::menu::MovieAction_MoveToPoint_Run), "auto_menu", "MovieAction_MoveToPoint_Run", GAME_MEMBER(MovieAction_MoveToPoint_Run)},
    {EXE_ROW(fn::menu::MovieAction_WideBlackBars_Run), "auto_menu", "MovieAction_WideBlackBars_Run", GAME_MEMBER(MovieAction_WideBlackBars_Run)},
    {EXE_ROW(fn::menu::MovieAction_HideEntity_Run), "auto_menu", "MovieAction_HideEntity_Run", GAME_MEMBER(MovieAction_HideEntity_Run)},
    {EXE_ROW(fn::menu::MovieAction_SetTarget_Run), "auto_menu", "MovieAction_SetTarget_Run", GAME_MEMBER(MovieAction_SetTarget_Run)},
    {EXE_ROW(fn::other::BSP_MovieTimedItem_Construct), "auto_menu", "MovieTimedItem_Construct", GAME_MEMBER(MovieTimedItem_Construct)},
};
extern "C" const x32::Fn k3a_00465850 = GAME_MEMBER(MovieTimedItem_Construct); extern "C" void k3_00465850(x32::Cpu& c) { k3a_00465850(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
