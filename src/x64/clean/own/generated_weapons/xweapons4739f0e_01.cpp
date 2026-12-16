// xweapons4739f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons4739f0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xweapons4739f0e {
namespace {
// 4739F0
BulletVisualClassRegistry* BulletVisualClassRegistry_Construct(BulletVisualClassRegistry* self) {
    auto* object = &self->field_4;
    self->field_0 = kTable_BulletVisualClassRegistry;
    auto* result = exe::function_472E10();
    object->field_4.address = addressOf(result);
    result->field_15 = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    return self;
}

// 473A60
void BulletVisualClassRegistry_DestructBody(BulletVisualClassRegistry* self) {
    auto* child_4 = self->field_4.field_4.get();
    auto* object = &self->field_4;
    u32 local[2]{};
    exe::function_4735F0(object, local, object, child_4->field_0, object, child_4);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    g_E18690 = 0;
    self->field_0 = kText_A;
}

// 473BC0
// to polish: 6 places without a name
Object_7* BulletVisualClass_GetOrCreate(BulletVisualClass* self) {
    Object_5 local{};
    local.bulletVisualClass_0.address = addressOf(self);
    auto* index = exe::BulletVisualClassRegistry_Index(exe::BulletVisualClassRegistry_GetSingleton(self) + 4, &local);
    auto* index2 = (*index).get();
    if (index2) return index2;
    auto* allocate2 = as<BulletVisualClass>(allocate(44u));
    local.bulletVisualClass_4.address = addressOf(allocate2);
    Object_7* result{};
    if (!allocate2) {
        result = nullptr;
    }
    else {
        result = exe::BulletVisualClass_ConstructFromBulletClass(allocate2, self);
    }
    (*exe::BulletVisualClassRegistry_Index(exe::BulletVisualClassRegistry_GetSingleton(0) + 4, &local)).address = addressOf(result);
    struct { LuaObject part; u8 rest[56]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, advance(&luaObject, 40));
    exe::LuaObject_GetByName(advance(&luaObject, 40), advance(&luaObject, 20), kText_Bullets);
    exe::LuaObject_ArgumentAt(advance(&luaObject, 20), &luaObject, self->field_C);
    exe::LuaObject_Destruct(advance(&luaObject, 40), exe::LuaObject_Destruct(advance(&luaObject, 20), exe::LuaObject_Destruct(&luaObject, callVirtual<s32>(result, 1, {&luaObject}))));
    return result;
}

// 500860
// to polish: 22 places without a name
void TacticalLibraryScreen_BuildUnitsWeaponsList(TacticalLibraryScreen* self) {
    auto* listbox = self->listbox.get();
    struct { String part; u8 rest[8]; } string2_{};
    String& string2 = string2_.part;
    at<s32>(&string2, 8) = addressOf(self);
    callVirtual(listbox, 13 /* SetVisible */, {1});
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 8) = 0;
    at<s32>(&string2, 12) = addressOf(&self->field_31C);
    struct { String part; u8 rest[260]; } string3_{};
    String& string3 = string3_.part;
    for (;;) {
        exe::function_BF93A4(advance(&string3, 8), 200, at<s32>(pointer<u8>(at<s32>(&string2, 12)), 0));
        auto* cloneSubtree = exe::GuiWidget_CloneSubtree(self->rowTemplate, 0);
        string.construct(pointer<char>(kText_MenuItem_Text));
        auto* childByName = exe::GuiWidget_FindChildByName(cloneSubtree, &string, 1);
        string.destroy();
        exe::NativeString_FromInt(&string3, at<s32>(&string, 8));
        callVirtual(cloneSubtree, 11 /* AssignNodeName */, {&string3});
        cloneSubtree->field_77 = 0;
        callVirtual(childByName, 13 /* SetVisible */, {1});
        string2.construct(as<char>(advance(&string3, 8)));
        exe::GuiText_SetEllipsizedSource(childByName, 0, &string2, -1.0f, 1);
        string2.destroy();
        exe::GuiListbox_InsertRow(at<s32>(pointer<u8>(at<s32>(&string2, 8)), 184), cloneSubtree, 0, 0);
        string3.destroy();
        at<s32>(&string2, 12) += 8;
        TacticalLibraryScreen* tacticalLibraryScreen = pointer<TacticalLibraryScreen>(at<s32>(&string, 8) + 1);
        at<s32>(&string, 8) = addressOf(tacticalLibraryScreen);
        if (s32(addressOf(tacticalLibraryScreen)) >= 5) {
            exe::GuiListbox_ResetHighlight(at<s32>(pointer<u8>(at<s32>(&string2, 8)), 184), 1, 1);
            return;
        }
        self = pointer<TacticalLibraryScreen>(at<s32>(&string2, 8));
    }
}

// 519120
void HudBomberScreen_Enter(HudBomberScreen* self) {
    exe::HudWeaponGroupScreen_BindUnit(g_E198C4->hudWeaponGroupScreen_50, self->observer_1C, self->field_28);
    auto* observer_1C = self->observer_1C.get();
    if (observer_1C) {
        void* p = &self->field_8;
        if (!exe::Observer_IsPairRegistered(observer_1C, p)) exe::Observer_RegisterPair(self->observer_1C, p);
    }
}

// 519160
void HudBomberScreen_Exit(HudBomberScreen* self) {
    exe::HudWeaponGroupScreen_Release(g_E198C4->hudWeaponGroupScreen_50);
    auto* observer_1C = self->observer_1C.get();
    if (observer_1C) {
        exe::UnitInstance_SendRoleTransfer(observer_1C, 510, 0);
        auto* unitInstance_9D4 = self->observer_1C->unitInstance_9D4.get();
        if (unitInstance_9D4) exe::UnitInstance_SendRoleTransfer(unitInstance_9D4, 4, 0);
    }
    exe::HudBinoculars_Reset(g_E198C4->hudBinoculars_4C);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BulletVisualClassRegistry_Construct), "auto_weapons", "BulletVisualClassRegistry_Construct", GAME_MEMBER(BulletVisualClassRegistry_Construct)},
    {EXE_ROW(fn::weapons::BulletVisualClassRegistry_DestructBody), "auto_weapons", "BulletVisualClassRegistry_DestructBody", GAME_MEMBER(BulletVisualClassRegistry_DestructBody)},
    {EXE_ROW(fn::weapons::BSP_BulletVisualClass_GetOrCreate), "auto_weapons", "BulletVisualClass_GetOrCreate", GAME_MEMBER(BulletVisualClass_GetOrCreate)},
    {EXE_ROW(fn::weapons::BSP_TacticalLibraryScreen_BuildUnitsWeaponsList), "auto_weapons", "TacticalLibraryScreen_BuildUnitsWeaponsList", GAME_MEMBER(TacticalLibraryScreen_BuildUnitsWeaponsList)},
    {EXE_ROW(fn::weapons::HudBomberScreen_Enter), "auto_weapons", "HudBomberScreen_Enter", GAME_MEMBER(HudBomberScreen_Enter)},
    {EXE_ROW(fn::weapons::HudBomberScreen_Exit), "auto_weapons", "HudBomberScreen_Exit", GAME_MEMBER(HudBomberScreen_Exit)},
};
extern "C" const x32::Fn k3a_00473BC0 = GAME_MEMBER(BulletVisualClass_GetOrCreate); extern "C" void k3_00473BC0(x32::Cpu& c) { k3a_00473BC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00500860 = GAME_MEMBER(TacticalLibraryScreen_BuildUnitsWeaponsList); extern "C" void k3_00500860(x32::Cpu& c) { k3a_00500860(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
