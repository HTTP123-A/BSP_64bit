// xmenu5c0810e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu5c0810e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu5c0810e {
namespace {
// 5C0810
HudMinimapScreen* HudMinimapScreen_Construct(HudMinimapScreen* self) {
    exe::FrontEndScreen_Construct(self);
    self->observer = kTable_EntityWarning;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_18 = 0;
    auto* object = &self->markers;
    self->widget1c = kTable_HudMinimapScreen;
    self->observer = kTable_HudMinimapScreen_;
    auto* result = exe::function_5BDD40();
    object->field_4.address = addressOf(result);
    result->field_15 = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    self->field_108 = 0;
    self->field_10C = 0;
    self->field_110 = 0;
    self->field_118 = 0;
    self->field_11C = 0;
    self->field_120 = 0;
    self->field_128 = 0;
    self->field_12C = 0;
    self->field_130 = 0;
    self->field_138 = 0;
    self->field_13C = 0;
    self->field_140 = 0;
    self->field_148 = 0;
    self->field_14C = 0;
    self->field_150 = 0;
    self->field_180 = 0;
    self->field_184 = 0;
    return self;
}

// 5C3470
Object_5* MissionTreeScreen_FindMissionByName(MissionTreeScreen* self, Object_5* out, Object_6* name) {
    out->field_0 = -1;
    out->field_4 = 0u;
    u32 value = 0u;
    s32 value2 = 0;
    s32 value4{};
    Object_8* child_282{};
    u32 value5{};
    s32 stricmp{};
    s32 value_0{};
    Object_8* child_28{};
    Object_9* object2{};
    for (;;) {
        const s32 groups = self->groups;
        if (groups == 0) break;
        const u32 value6 = (self->field_1C - groups) / 52;
        if (value >= value6) break;
        checked::checkIndex<52>(advance(self, 20), value);
        Object_7* object = pointer<Object_7>(self->groups + value2);
        s32 value7 = 0;
        s32 value3 = 0;
        for (;;) {
            child_282 = object->field_28.get();
            if (!child_282) break;
            value5 = (object->field_2C - s32(addressOf(child_282))) / 1076;
            if (u32(value7) >= value5) break;
            checked::checkIndex<1076>(advance(object, 36), value7);
            child_28 = object->field_28.get();
            value4 = at<s32>(child_28, value3);
            value_0 = name->field_0;
            object2 = as<Object_9>(&child_28->items_0[value3]);
            if (value4 == value_0) {
                if (value4 == 0) {
                    stricmp = value_0 != 0 ? -1 : 0;
                }
                else if (value_0 == 0) {
                    stricmp = value_0 + 1;
                }
                else {
                    stricmp = exe::stricmp(object2->field_4, name->field_4);
                }
                if (stricmp == 0) {
                    out->field_0 = value7;
                    out->field_4 = value;
                }
            }
            ++value7;
            value3 += 1076;
        }
        ++value;
        value2 += 52;
    }
    return out;
}

// 5C3BE0
bool MissionTreeScreen_IsGroupCompleted(MissionTreeScreen* self, Object_6* object) {
    Object_5 local{};
    exe::MissionTreeScreen_FindMissionByName(self, &local, object);
    const u32 value_4 = local.field_4;
    checked::checkIndex<52>(advance(self, 20), value_4);
    Object_10* object2 = pointer<Object_10>(s32(value_4 * 52) + self->groups);
    u32 value = 0u;
    s32 value2 = 0;
    for (;;) {
        const s32 value_28 = object2->field_28;
        if (value_28 == 0) break;
        const u32 value3 = (object2->field_2C - value_28) / 1076;
        if (value >= value3) break;
        checked::checkIndex<1076>(advance(object2, 36), value);
        if (!exe::MissionProgress_IsCompleted(g_E188A8->missionProgress_6B4, object2->field_28 + value2)) return false;
        ++value;
        value2 += 1076;
    }
    return true;
}

// 5C5B40
void MissionTree_AppendBriefingLayerNames(MissionTree* self, s32 arg1) {
    auto* groups = self->groups.get();
    checked::checkIteratorRange(addressOf(groups), self->field_1C.address);
    s32 value{};
    Object_16* child_8{};
    void* p{};
    for (;;) {
        auto* child_1C = self->field_1C.get();
        checked::checkIteratorRange(self->groups.address, addressOf(child_1C));
        checked::checkIteratorOwner(addressOf(advance(self, 20)), addressOf(advance(self, 20)));
        if (groups == child_1C) break;
        checked::checkIterator(addressOf(advance(self, 20)) != 0);
        checked::checkIterator(addressOf(groups) < at<u32>(advance(self, 20), 8));
        auto* child_4 = groups->field_24.field_4.get();
        auto* object = &groups->field_24;
        checked::checkIteratorRange(addressOf(child_4), object->field_8.address);
        for (;;) {
            checked::checkIterator(addressOf(groups) < at<u32>(advance(self, 20), 8));
            child_8 = object->field_8.get();
            checked::checkIteratorRange(object->field_4.address, addressOf(child_8));
            checked::checkIterator(addressOf(object) == addressOf(object));
            if (child_4 == child_8) break;
            checked::checkIterator(addressOf(child_4) < at<u32>(object, 8));
            value = (child_4->field_B8 == 0) * 340;
            p = as<void>(&child_4->items_BC[value]);
            if (at<s32>(child_4, value + 188) != 0) exe::STL_CheckedNativeStringVector_Append(arg1, p);
            checked::checkIterator(addressOf(child_4) < at<u32>(object, 8));
            child_4 = advance(child_4, 1076);
        }
        checked::checkIterator(addressOf(groups) < at<u32>(advance(self, 20), 8));
        groups = advance(groups, 52);
    }
    auto* child_42 = self->field_24.field_4.get();
    auto* object2 = &self->field_24;
    checked::checkIteratorRange(addressOf(child_42), object2->field_8.address);
    for (;;) {
        auto* child_82 = object2->field_8.get();
        checked::checkIteratorRange(object2->field_4.address, addressOf(child_82));
        checked::checkIteratorOwner(addressOf(object2), addressOf(object2));
        if (child_42 == child_82) return;
        checked::checkIterator(addressOf(object2) != 0);
        checked::checkIterator(addressOf(child_42) < at<u32>(object2, 8));
        const s32 value2 = addressOf(&child_42->field_BC);
        if (child_42->field_BC != 0) exe::STL_CheckedNativeStringVector_Append(arg1, value2);
        auto* p2 = &child_42->field_210;
        if (child_42->field_210 != 0) exe::STL_CheckedNativeStringVector_Append(arg1, p2);
        checked::checkIterator(addressOf(child_42) < at<u32>(object2, 8));
        child_42 = advance(child_42, 1076);
    }
}

// 5CA520
void function_5CA520(Object_18* self) {
    auto* missionTree_4 = self->missionTree_4.get();
    if (missionTree_4) {
        auto* missionTree_8 = self->missionTree_8.get();
        for (; missionTree_4 != missionTree_8; missionTree_4 = advance(missionTree_4, 52)) exe::MissionTree_DestroyGroup(missionTree_4);
        exe::free(self->missionTree_4);
    }
    self->missionTree_4.address = 0;
    self->missionTree_8.address = 0;
    self->field_C = 0;
}

// 5CBC30
void HudMovieScreen_ShowBlackBars(HudMovieScreen* self) {
    self->barsGoingOut = 0;
    self->barsComingIn = 1;
    if (0.0f > self->barHeight) self->barHeight = 0.0f;
    if (g_E188A8->sessionMode != 1) return;
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 52);
    sessionMessage.field_4 = 1;
    sessionMessage.vtable = kTable_HudMovieScreen;
    sessionMessage.name = 1;
    exe::function_76A9F0(&g_E188A8->session, &sessionMessage, 0);
}

// 5CBCC0
void HudMovieScreen_HideBlackBars(HudMovieScreen* self) {
    self->barsComingIn = 0;
    const float fullBarHeight = self->fullBarHeight;
    self->barsGoingOut = 1;
    if (self->barHeight > fullBarHeight) self->barHeight = fullBarHeight;
    if (g_E188A8->sessionMode != 1) return;
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 52);
    sessionMessage.field_4 = 1;
    sessionMessage.vtable = kTable_HudMovieScreen;
    sessionMessage.name = 0;
    exe::function_76A9F0(&g_E188A8->session, &sessionMessage, 0);
}

// 5CC170
void HudMovieScreen_EnsureCamera(HudMovieScreen* self) {
    if (self->entity) return;
    auto* new_ = exe::operator_new(1392);
    std::memset(new_, 0, 1392u);
    struct { Object_21 part; u8 rest[60]; } local_{};
    Object_21& local = local_.part;
    local.hudMovieCamera_40.address = addressOf(new_);
    BSP* construct{};
    if (!new_) {
        construct = nullptr;
    }
    else {
        construct = exe::HudMovieCamera_Construct(new_);
    }
    self->entity.address = addressOf(construct);
    local.field_0 = 1.0f;
    local.field_4 = 0.0f;
    local.field_8 = 0.0f;
    local.field_C = 0.0f;
    local.field_10 = 0.0f;
    local.field_14 = 1.0f;
    local.field_18 = 0.0f;
    local.field_1C = 0.0f;
    local.field_20 = 0.0f;
    local.field_24 = 0.0f;
    local.field_28 = 1.0f;
    local.field_2C = 0.0f;
    local.field_30 = 0.0f;
    local.field_34 = 0.0f;
    local.field_38 = 0.0f;
    local.field_3C = 1.0f;
    exe::EntityPlaceAndCommit(construct, 0, g_E188A8->world, &local);
    auto* camera = g_E188A8->camera.get();
    if (!(camera->flags & 2)) exe::Transform_RefreshWorldMatrix(camera);
    std::memcpy(&local.field_44, &camera->world, 64u);
    exe::HudMovieCamera_SeedFromMatrix(self->entity, &local.field_44);
    exe::Game_SetCameraMover(g_E188A8, self->entity);
    exe::Observer_RegisterPair(self->entity, &self->callbackVtable);
}

// 5CC5E0
void MovCam_ShowModeText(MovCam* self, s32 extra, s32 arg1, s32 arg2) {
    Object_27& local2 = argumentObject<Object_27>(1);
    exe::GuiText_SetLocalisedSource(self->guiText_24, extra, &local2, 1);
    auto* guiText_24 = self->guiText_24.get();
    Object_26 local{};
    local.field_0 = 1.0f;
    local.field_4 = 0.75f;
    local.field_8 = 1.0f;
    local.field_C = 1.0f;
    callVirtual(guiText_24, 20 /* SetColor */, {&local});
    callVirtual(self->guiText_24.get(), 13 /* SetVisible */, {1});
    const s32 value_4 = local2.field_4;
    self->field_7C = 1.5f;
    if (value_4 != 0) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(local2.field_0 + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, value_4, sizedStoragePool, 1);
    }
}

// 5CC770
// to polish: 19 places without a name
void HudMovieCameraDebugScreen_Register(HudMovieCameraDebugScreen* self, s32 extra) {
    exe::FrontEndScreen_Register(self);
    struct { String part; u8 rest[60]; } string_{};
    String& string = string_.part;
    string.construct(pointer<char>(kText_GUI_moviecamera_debug));
    self->guiWidget_1C.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), extra, &string, 1, 0));
    string.destroy();
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_Construct(&luaStateOwner);
    exe::LuaStateOwner_Open(&luaStateOwner, 1);
    string.construct(pointer<char>(kText_Scripts_datatables_MovieCamera_lua));
    exe::LuaStateOwner_RunScriptWithOverrides(&luaStateOwner, &string, 0);
    string.destroy();
    exe::LuaObject_Destruct(advance(&string, 48), exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&luaStateOwner, advance(&string, 48)), advance(&string, 28), kText_MovieCamera));
    string.length = bitsOf(exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 28), advance(&string, 8), kText_MoveSpeedDefaultLimit)));
    const float length2 = floatOf(string.length);
    self->field_34 = length2;
    self->field_3C = length2;
    exe::LuaObject_Destruct(advance(&string, 8), 0);
    string.length = bitsOf(exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 28), advance(&string, 8), kText_RotationSpeedDefaultLimit)));
    const float length3 = floatOf(string.length);
    self->field_38 = length3;
    self->field_40 = length3;
    exe::LuaObject_Destruct(advance(&string, 8), 0);
    string.length = bitsOf(exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 28), advance(&string, 8), kText_GeneralAccelerationDefaultTime)));
    const float length4 = floatOf(string.length);
    self->field_44 = length4;
    self->field_48 = length4;
    exe::LuaObject_Destruct(advance(&string, 8), 0);
    string.length = bitsOf(exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 28), advance(&string, 8), kText_DefaultDeviationFactor)));
    const float length5 = floatOf(string.length);
    self->field_54 = length5;
    self->field_58 = length5;
    exe::LuaObject_Destruct(advance(&string, 8), 0);
    string.length = bitsOf(exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 28), advance(&string, 8), kText_OverviewModeDefaultHeight)));
    const float length6 = floatOf(string.length);
    self->field_5C = length6;
    self->field_60 = length6;
    auto* destruct = exe::LuaObject_Destruct(advance(&string, 8), 0);
    string.length = bitsOf(self->field_44);
    const float length7 = floatOf(string.length);
    self->field_4C = self->field_34 / length7;
    self->field_50 = self->field_38 / length7;
    exe::LuaObject_Destruct(advance(&string, 28), destruct);
    exe::LuaStateOwner_Close(&luaStateOwner);
}

// 5CCA80
void HudMovieCameraDebugScreen_BindWidgets(HudMovieCameraDebugScreen* self) {
    String string{};
    string.construct(pointer<char>(kText_TargetNames_Text));
    self->field_20.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_1C, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_DeckPosName_Text));
    self->field_24.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_1C, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_TempEditCursor_Icon));
    self->field_28.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_1C, &string, 1));
    string.destroy();
    String string2{};
    string2.construct(pointer<char>(kText_TempEditArrow_Icon));
    self->field_2C.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_1C, &string2, 1));
    string2.destroy();
    callVirtual(self->field_20.get(), 13, {0});
    callVirtual(self->field_24.get(), 13, {0});
    callVirtual(self->field_28.get(), 13, {0});
    callVirtual(self->field_2C.get(), 13, {0});
    exe::HudMovieScreen_EnsureMovCam(self);
    self->field_7C = 0.0f;
}

// 5CCE70
Object_38* HudEngineMovieScreen_Register(HudEngineMovieScreen* self) {
    exe::FrontEndScreen_Register(self);
    self->field_9 = 0;
    self->field_8 = 0;
    String string{};
    string.construct(pointer<char>(kText_GUI_movie));
    self->guiWidget_18.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), 0, &string, 1, 0));
    string.destroy();
    string.construct(pointer<char>(kText_up_Icon));
    self->field_10.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_18, &string, 1));
    string.destroy();
    String string2{};
    string2.construct(pointer<char>(kText_down_Icon));
    self->field_14.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_18, &string2, 1));
    string2.destroy();
    auto* object_38 = g_109CF04.get();
    const float x = object_38->field_D == 0 ? 0.18f : 0.14f;
    self->field_1C = x;
    return object_38;
}

// ---- functions whose arguments come in registers
void enter_5CC5E0(Cpu& c) { enterPrivate(c, 2, [&] { return MovCam_ShowModeText(incoming<MovCam*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1)); }); }
void enter_5CC770(Cpu& c) { enterPrivate(c, 0, [&] { return HudMovieCameraDebugScreen_Register(incoming<HudMovieCameraDebugScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_HudMinimapScreen_Construct), "auto_menu", "HudMinimapScreen_Construct", GAME_MEMBER(HudMinimapScreen_Construct)},
    {EXE_ROW(fn::missionTreeScreen::findMissionByName), "auto_menu", "MissionTreeScreen_FindMissionByName", GAME_MEMBER(MissionTreeScreen_FindMissionByName)},
    {EXE_ROW(fn::script::BSP_MissionTreeScreen_IsGroupCompleted), "auto_menu", "MissionTreeScreen_IsGroupCompleted", GAME_MEMBER(MissionTreeScreen_IsGroupCompleted)},
    {EXE_ROW(fn::menu::MissionTree_AppendBriefingLayerNames), "auto_menu", "MissionTree_AppendBriefingLayerNames", GAME_MEMBER(MissionTree_AppendBriefingLayerNames)},
    {EXE_ROW(fn::menu::function_5CA520), "auto_menu", "function_5CA520", GAME_MEMBER(function_5CA520)},
    {EXE_ROW(fn::hudMovieScreen::showBlackBars), "auto_menu", "HudMovieScreen_ShowBlackBars", GAME_MEMBER(HudMovieScreen_ShowBlackBars)},
    {EXE_ROW(fn::hudMovieScreen::hideBlackBars), "auto_menu", "HudMovieScreen_HideBlackBars", GAME_MEMBER(HudMovieScreen_HideBlackBars)},
    {EXE_ROW(fn::movieCamera::make), "auto_menu", "HudMovieScreen_EnsureCamera", GAME_MEMBER(HudMovieScreen_EnsureCamera)},
    {s32(game::exe::fn::hud::BSP_MovCam_ShowModeText), "auto_menu", "MovCam_ShowModeText", enter_5CC5E0},
    {s32(game::exe::fn::camera::BSP_HudMovieCameraDebugScreen_Register), "auto_menu", "HudMovieCameraDebugScreen_Register", enter_5CC770},
    {EXE_ROW(fn::menu::HudMovieCameraDebugScreen_BindWidgets), "auto_menu", "HudMovieCameraDebugScreen_BindWidgets", GAME_MEMBER(HudMovieCameraDebugScreen_BindWidgets)},
    {EXE_ROW(fn::menu::HudEngineMovieScreen_Register), "auto_menu", "HudEngineMovieScreen_Register", GAME_MEMBER(HudEngineMovieScreen_Register)},
};
extern "C" const x32::Fn k3a_005CC170 = GAME_MEMBER(HudMovieScreen_EnsureCamera); extern "C" void k3_005CC170(x32::Cpu& c) { k3a_005CC170(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005C0810 = GAME_MEMBER(HudMinimapScreen_Construct); extern "C" void k3_005C0810(x32::Cpu& c) { k3a_005C0810(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005C3470 = GAME_MEMBER(MissionTreeScreen_FindMissionByName); extern "C" void k3_005C3470(x32::Cpu& c) { k3a_005C3470(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005C3BE0 = GAME_MEMBER(MissionTreeScreen_IsGroupCompleted); extern "C" void k3_005C3BE0(x32::Cpu& c) { k3a_005C3BE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005CBC30 = GAME_MEMBER(HudMovieScreen_ShowBlackBars); extern "C" void k3_005CBC30(x32::Cpu& c) { k3a_005CBC30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005CBCC0 = GAME_MEMBER(HudMovieScreen_HideBlackBars); extern "C" void k3_005CBCC0(x32::Cpu& c) { k3a_005CBCC0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_005CC5E0 = &::game::xmenu5c0810e::enter_5CC5E0; extern "C" void k3_005CC5E0(x32::Cpu& c) { k3a_005CC5E0(c); }   // K3 direct target (batch 6: adapter of this module)
