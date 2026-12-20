// xmenu63ee50e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu63ee50e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu63ee50e {
namespace {
// 63EE50
void function_63EE50() {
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

// 63EEC0
void function_63EEC0() {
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

// 6404A0
void HudMarkersScreen_Destruct(HudMarkersScreen* self) {
    auto* callbackOwner = &self->field_8;
    self->page = kTable_HudMarkersScreen;
    callbackOwner->field_0 = kTable_HudMarkersScreen_;
    auto* orCreate = exe::GuiManager_GetOrCreate(self);
    exe::GuiManager_RemoveAndDestroyPage(orCreate, self->field_8C);
    auto* child_4 = self->field_A4.field_4.get();
    auto* object = &self->field_A4;
    u32 local[2]{};
    exe::function_63FB30(object, local, object, child_4->field_0, object, child_4);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    const s32 value_94 = self->field_94;
    if (value_94 != 0) exe::free(value_94);
    self->field_94 = 0;
    self->field_98 = 0;
    self->field_9C = 0;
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
    const s32 value_38 = self->field_38;
    if (value_38 != 0) exe::free(value_38);
    self->field_38 = 0;
    self->field_3C = 0;
    self->field_40 = 0;
    exe::CallbackOwner_Destroy(callbackOwner);
    exe::FrontEndScreen_Destruct(self);
}

// 640C80
HudMarkersScreen* HudMarkersScreen_Construct(HudMarkersScreen* self) {
    exe::FrontEndScreen_Construct(self);
    self->field_8.field_0 = kTable_EntityWarning;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_18 = 0;
    self->page = kTable_HudMarkersScreen;
    self->field_8.field_0 = kTable_HudMarkersScreen_;
    self->field_38 = 0;
    self->field_3C = 0;
    self->field_40 = 0;
    self->field_50 = 0;
    self->field_54 = 0;
    self->field_58 = 0;
    self->field_60 = 0;
    self->field_64 = 0;
    self->field_68 = 0;
    self->field_70 = 0;
    self->field_74 = 0;
    self->field_78 = 0;
    self->field_94 = 0;
    self->field_98 = 0;
    self->field_9C = 0;
    auto* object = &self->field_A4;
    auto* result = exe::function_63B110();
    object->field_4.address = addressOf(result);
    result->field_11 = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    return self;
}

// 642C20
void InGameHudMarkers_AddCommandUnitMarker(InGameHudMarkers* self, EntityPose* entityPose) {
    const s32 worldValid = entityPose->worldValid;
    Object_29 local3{};
    local3.inGameHudMarkers_4.address = addressOf(self);
    if (worldValid == 0) exe::EntityPose_RefreshWorld(entityPose, 0);
    HudMarker hudMarker{};
    hudMarker.table = entityPose->field_FC;
    hudMarker.isPlain = entityPose->field_100;
    hudMarker.closeParts = entityPose->field_104;
    if (callVirtual<bool>(entityPose, 23, {8}) && exe::Entity_IsBelowAltitudeThird(entityPose)) {
        auto* globalConfig = g_E188A8.get();
        auto* entityPose_1ED4 = globalConfig->entityPose_1ED4.get();
        if (entityPose_1ED4->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_1ED4, globalConfig);
        if (entityPose_1ED4->field_100 > 0.0f) hudMarker.isPlain = 0.0f;
    }
    Object_26 local{};
    Object_28 local2{};
    String string{};
    String string2{};
    String string3{};
    String string4{};
    String string5{};
    String string6{};
    String string7{};
    String string8{};
    Vec3 place{};
    Object_30 local4{};
    if (exe::HudMarker_ProjectAndClip(&hudMarker, &place) != 0) {
        local.field_20 = addressOf(&string);
        local.field_1C = addressOf(&string2);
        local.field_18.address = addressOf(&local3);
        local.field_14.address = addressOf(&string3);
        local.field_10.address = addressOf(&local2.field_3);
        local.entityPose_C.address = addressOf(entityPose);
        at<float>(&local, 0) = hudMarker.table;
        part<float>(local.items_1, 3) = hudMarker.isPlain;
        string3.length = addressOf(&local);
        local.field_8 = hudMarker.closeParts;
        auto* child_18 = local.field_18.get();
        const s32 value_1C = local.field_1C;
        const s32 value_20 = local.field_20;
        exe::HudMarker_ProjectUnitScreenBounds(self, at<s32>(&local, 0), part<s32>(local.items_1, 3), local.field_8, local.entityPose_C, local.field_10, local.field_14, child_18, value_1C, value_20);
        const s32 value_1AC = entityPose->field_1AC;
        place.y = local3.field_0;
        Object_31* object = pointer<Object_31>(at<s32>(g_E188A8, value_1AC * 4 + 6348));
        string4.length = 0;
        string4.characters.address = 0;
        auto* object2 = &object->field_78;
        auto* object3 = advance(object2, 1);
        auto* object4 = object2;
        Object_32* object5{};
        for (;;) {
            object5 = advance(object4, 1);
            if (object4->field_0 == 0) break;
            object4 = object5;
        }
        if (object5 == object3) {
            exe::NativeString_AssignCString(&string4, &object->field_58);
        }
        else {
            exe::NativeString_Assign(&string, &object->field_58);
            exe::NativeString_Assign(&string2, kText_x);
            exe::NativeString_Assign(&string3, object2);
            auto* concat = exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Assign(&string8, s32(game::exe::var::rdata::rdata_CF5980)), &string7, &string3), &string6, &string2);
            self = pointer<InGameHudMarkers>((addressOf(self) & 0xFFFFFF00u) | 6);
            auto* concat2 = exe::NativeString_Concat(concat, &string5, &string);
            string4.assign(*concat2);
            string5.destroy();
            string6.destroy();
            string7.destroy();
            string8.destroy();
            string3.destroy();
            string2.destroy();
            string.destroy();
        }
        auto* globalConfig2 = g_E188A8.get();
        const s32 value_18EC = globalConfig2->field_18EC;
        s32 value_C{};
        if (value_18EC >= 0 && value_18EC <= 7) {
            Object_33* object6{};
            if (object->field_28 == 0) {
                object6 = pointer<Object_33>(exe::GlobalConfig_GetSingleton(globalConfig2) + 264);
            }
            else {
                object6 = pointer<Object_33>(exe::GlobalConfig_GetSingleton(globalConfig2) + 296);
            }
            local4.field_0 = object6->field_0;
            local4.field_4 = object6->field_4;
            local4.field_8 = object6->field_8;
            value_C = object6->field_C;
        }
        else {
            if (!(g_E197B8 & 1)) {
                global<u32>(game::exe::var::data::data_E197B8) |= 1;
                g_E197A8 = 1.0f;
                g_E197AC = 1.0f;
                g_E197B0 = 1.0f;
                g_E197B4 = 1.0f;
            }
            local4.field_0 = global<s32>(game::exe::var::data::data_E197A8);
            value_C = global<s32>(game::exe::var::data::data_E197B4);
            local4.field_4 = global<s32>(game::exe::var::data::data_E197AC);
            local4.field_8 = global<s32>(game::exe::var::data::data_E197B0);
        }
        local3.field_0 = place.y;
        local4.field_C = value_C;
        string.length = bitsOf(place.x);
        auto* result = exe::InGameHudMarkers_AcquireCommandUnitMarker(local3.inGameHudMarkers_4);
        local.field_20 = bitsOf(local3.field_0);
        auto* guiWidget_4 = result->guiWidget_4.get();
        local.field_1C = string.length;
        exe::GuiWidget_SetLocalXYAndBounds(guiWidget_4, local.field_1C, local.field_20);
        callVirtual(result->guiWidget_4.get(), 20 /* SetColor */, {&local4});
        exe::GuiText_SetLocalisedSource(result->guiWidget_4, self, &string4, 0);
        callVirtual(result->guiWidget_4.get(), 13 /* SetVisible */, {1});
        string4.destroy();
    }
}

// 643E80
void HudSpectatorScreen_Register(HudSpectatorScreen* self, s32 extra) {
    exe::FrontEndScreen_Register(self);
    String string{};
    string.construct(pointer<char>(kText_GUI_spectator));
    const s32 page = exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), extra, &string, 1, 0);
    auto* characters = string.characters.get();
    self->root = page;
    if (characters) {
        Object_27* object = pointer<Object_27>(string.length + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, object, 1);
    }
    self->active = 1;
}

// 644220
void InGameInterface_StoreField1C(InGameInterface* self, s32 arg1) {
    self->field_1C = arg1;
}

// 644A60
// to polish: block left with break
s32 InGameHudRootScreen_GetSelectedListUnit(InGameHudRootScreen* self) {
    const s32 value_C4 = self->field_C4;
    if (u16(value_C4) != 65535) {
        u32 value{};
        Object_38* object{};
        do {
            Ref<Unit>* child_4{};
            if (self->selection == 0) {
                child_4 = self->units.field_4.get();
                object = &self->units;
                if (child_4) {
                    value = object->field_8 - s32(addressOf(child_4)) >> 2;
                    break;
                }
            }
            else {
                child_4 = self->formation.field_4.get();
                object = &self->formation;
                if (child_4) {
                    value = object->field_8 - s32(addressOf(child_4)) >> 2;
                    break;
                }
            }
            value = 0u;
        } while (false);
        const u32 value2 = s16(value_C4);
        if (value > value2) {
            auto* result = exe::function_644290(object, value2);
            return *result;
        }
    }
    return 0;
}

// 644C20
Object_39* InGameHudRootScreen_FindPrimaryUnitSelection(InGameHudRootScreen* self, Object_39* object, Unit* formationLeader) {
    part<u8>(object->field_0, 0) = 0;
    part<u16>(object->field_0, 2) = 65535;
    if (formationLeader) {
        if (exe::Unit_IsFormationFollower(formationLeader)) {
            formationLeader = exe::Unit_FormationLeader(formationLeader);
        }
        s32 value = 0;
        for (;;) {
            auto* child_4 = self->units.field_4.get();
            const u32 value2 = child_4 ? u32(self->units.field_8 - s32(addressOf(child_4)) >> 2) : 0u;
            const u32 value3 = s16(value);
            if (value3 >= value2) break;
            checked::checkIndex<4>(&self->units, value3);
            if (advance(self->units.field_4.get(), s32(value3 * 4))->get() == formationLeader) {
                part<u16>(object->field_0, 2) = u16(value);
                return object;
            }
            ++value;
        }
    }
    return object;
}

// 644CC0
Object_39* InGameHudRootScreen_FindUnitSelection(InGameHudRootScreen* self, Object_39* object, UnitInstance* unitInstance) {
    const s32 value = (addressOf(self) & 0xFF00u) | 0xFFFF0000u;
    if (!unitInstance) {
        object->field_0 = value;
        return object;
    }
    if (exe::UnitInstance_IsOccupantOwner(unitInstance)) {
        exe::InGameHudRootScreen_FindPrimaryUnitSelection(self, object, unitInstance);
        return object;
    }
    if (!exe::Unit_IsFormationFollower(unitInstance)) {
        object->field_0 = value;
        return object;
    }
    s32 value2 = 0;
    Ref<Unit>* child_4{};
    for (;;) {
        auto* child_42 = self->formation.field_4.get();
        const u32 value3 = child_42 ? u32(self->formation.field_8 - s32(addressOf(child_42)) >> 2) : 0u;
        const u32 value4 = s16(value2);
        if (value4 >= value3) {
            object->field_0 = value;
            return object;
        }
        checked::checkIndex<4>(&self->formation, value4);
        child_4 = self->formation.field_4.get();
        if (addressOf(advance(child_4, s32(value4 * 4))->get()) == addressOf(unitInstance)) break;
        ++value2;
    }
    const u32 value5 = u16(value) | u16(value2) * 65536;
    const u32 value6 = child_4 ? u32(self->formation.field_8 - s32(addressOf(child_4)) >> 2) : 0u;
    object->field_0 = (value5 & 0xFFFFFF00u) | (value6 > 1u);
    return object;
}

// ---- functions whose arguments come in registers
void enter_643E80(Cpu& c) { enterPrivate(c, 0, [&] { return HudSpectatorScreen_Register(incoming<HudSpectatorScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::function_63EE50), "auto_menu", "function_63EE50", GAME_STDCALL(function_63EE50)},
    {EXE_ROW(fn::menu::function_63EEC0), "auto_menu", "function_63EEC0", GAME_STDCALL(function_63EEC0)},
    {EXE_ROW(fn::hud::BSP_HudMarkersScreen_Destruct), "auto_menu", "HudMarkersScreen_Destruct", GAME_MEMBER(HudMarkersScreen_Destruct)},
    {EXE_ROW(fn::hud::BSP_HudMarkersScreen_Construct), "auto_menu", "HudMarkersScreen_Construct", GAME_MEMBER(HudMarkersScreen_Construct)},
    {EXE_ROW(fn::menu::InGameHudMarkers_AddCommandUnitMarker), "auto_menu", "InGameHudMarkers_AddCommandUnitMarker", GAME_MEMBER(InGameHudMarkers_AddCommandUnitMarker)},
    {s32(game::exe::fn::hud::BSP_HudSpectatorScreen_Register), "auto_menu", "HudSpectatorScreen_Register", enter_643E80},
    {EXE_ROW(fn::other::BSP_InGameInterface_StoreField1C), "auto_menu", "InGameInterface_StoreField1C", GAME_MEMBER(InGameInterface_StoreField1C)},
    {EXE_ROW(fn::hud::BSP_InGameHudRootScreen_GetSelectedListUnit), "auto_menu", "InGameHudRootScreen_GetSelectedListUnit", GAME_MEMBER(InGameHudRootScreen_GetSelectedListUnit)},
    {EXE_ROW(fn::hud::BSP_InGameHudRootScreen_FindPrimaryUnitSelection), "auto_menu", "InGameHudRootScreen_FindPrimaryUnitSelection", GAME_MEMBER(InGameHudRootScreen_FindPrimaryUnitSelection)},
    {EXE_ROW(fn::menu::InGameHudRootScreen_FindUnitSelection), "auto_menu", "InGameHudRootScreen_FindUnitSelection", GAME_MEMBER(InGameHudRootScreen_FindUnitSelection)},
};
extern "C" const x32::Fn k3a_00640C80 = GAME_MEMBER(HudMarkersScreen_Construct); extern "C" void k3_00640C80(x32::Cpu& c) { k3a_00640C80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00644A60 = GAME_MEMBER(InGameHudRootScreen_GetSelectedListUnit); extern "C" void k3_00644A60(x32::Cpu& c) { k3a_00644A60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00644C20 = GAME_MEMBER(InGameHudRootScreen_FindPrimaryUnitSelection); extern "C" void k3_00644C20(x32::Cpu& c) { k3a_00644C20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00644220 = GAME_MEMBER(InGameInterface_StoreField1C); extern "C" void k3_00644220(x32::Cpu& c) { k3a_00644220(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
