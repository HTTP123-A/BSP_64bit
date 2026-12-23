// xmenu639230y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/ships/repair_orders.h"
#include "xmenu639230y_calls.h"
#include "../weapons/parts/weapon_groups.h"

namespace game::xmenu639230y {
namespace {
// 639230
void HudColourIconSet_ShowForKind(HudColourIconSet* self, s32 arg1, s32 arg2, s32 arg3, Object_2* object, Ref<Object_3>* to, s32 arg6, Object_3* object2) {
    HudMarker hudMarker{};
    hudMarker.table = arg1;
    Object_6& local2 = argumentObject<Object_6>(2);
    local2.field_4 -= 1.5707964f;
    exe::HudMarker_ClampToScreenMargins(&hudMarker, &local2);
    callVirtual(self->yellow.get(), 13 /* SetVisible */, {0});
    callVirtual(self->white.get(), 13 /* SetVisible */, {0});
    callVirtual(self->coffee.get(), 13 /* SetVisible */, {0});
    callVirtual(self->red.get(), 13 /* SetVisible */, {0});
    callVirtual(self->blue.get(), 13 /* SetVisible */, {0});
    const s32 value_18 = local2.field_8->field_18;
    GuiWidget* yellow{};
    if (value_18 == 0) {
        yellow = self->yellow.get();
    }
    else if (value_18 == 1) {
        yellow = self->white.get();
    }
    else if (value_18 != 3 && value_18 != 4 && value_18 != 5) {
        yellow = nullptr;
    }
    else {
        yellow = self->coffee.get();
    }
    auto* child_C = local2.field_C.get();
    auto* child_C2 = (*child_C).get();
    if (child_C2) {
        auto* object_8 = g_E188A8.get();
        const s32 value_54 = child_C2->field_54;
        const s32 value = at<s32>(pointer<u8>(at<s32>(object_8, object_8->field_18EC * 4 + 6348)), 40);
        if (value_54 == value) yellow = value_54 != 0 ? self->red.get() : self->blue.get();
    }
    callVirtual(yellow, 13 /* SetVisible */, {1});
    callVirtual(yellow, 17 /* SetRotate */, {local2.field_4});
    const s32 value2 = part<u8>(local2.field_10, 0);
    Object_4 local{};
    if (u8(value2) == 0) {
        auto* child_C3 = (*child_C).get();
        if (child_C3 && child_C3 == local2.field_14.get()) {
            local2.field_10 = 1.0f;
            local.field_0 = 0.053124f;
            local.field_4 = 0.116666995f;
            callVirtual(yellow, 22 /* SetSize */, {&local});
        }
        else {
            local2.field_10 = 1.0f;
            local.field_0 = 0.035416f;
            local.field_4 = 0.077778f;
            callVirtual(yellow, 22 /* SetSize */, {&local});
        }
    }
    else {
        local.field_0 = 0.020833f;
        local.field_4 = 0.027778f;
        callVirtual(yellow, 22 /* SetSize */, {&local});
        local2.field_10 = g_F88A00 + 0.5f;
    }
    local.field_0 = 1.0f;
    local.field_4 = 1.0f;
    local.field_8 = 1.0f;
    local.field_C = local2.field_10;
    callVirtual(yellow, 20 /* SetColor */, {&local});
    exe::GuiWidget_SetLocalXYAndBounds(yellow, hudMarker.table, local2.field_0);
    if (u8(value2) == 0) {
        callVirtual(yellow, 34, {1, 0, 1.0f});
        return;
    }
    callVirtual(yellow, 34, {2, 0, 1.0f});
}

// 648C20
// to polish: 55 places without a name, block left with break, long
void InGameHudRootScreen_UpdateUnitRowWidgets(InGameHudRootScreen* self) {
    exe::InGameHudRootScreen_RebuildUnitLists(self);
    auto* unit2 = g_E188D8.get();
    if (!unit2) unit2 = exe::InGameHudRootScreen_GetSelectedListUnit(self);
    auto* child_74 = g_E198C4->field_74.get();
    if (child_74->field_5 != 0) {
        auto* child_20 = child_74->field_20.get();
        if (child_20 && child_20->unit_9D4) unit2 = child_20->unit_9D4.get();
    }
    String string{};
    String string2{};
    String string3{};
    struct { String part; u8 rest[20]; } string4_{};
    String& string4 = string4_.part;
    String* assign{};
    do {
        if (unit2) {
            if (callVirtual<bool>(unit2, 23, {24}) && !unit2->planes) return;
            if (g_E198C4->field_54->field_5 == 0) {
                bool leave{};
                u32 value{};
                bool leave2{};
                do {
                    exe::NativeString_Assign(advance(&string4, 16), kText_ingame_selector_noweapon);
                    leave = false;
                    leave2 = false;
                    if (!callVirtual<bool>(unit2, 23, {24}) && !callVirtual<bool>(unit2, 23, {15})) {
                        auto* child_50 = g_E198C4->field_50.get();
                        if (child_50->field_5 != 0) {
                            const s32 value_44 = child_50->field_44;
                            switch (value_44) {
                            case 0: {
                                exe::NativeString_AssignCString(advance(&string4, 16), kText_ingame_selector_noweapon);
                                value = 0u;
                                assign = nullptr;
                                leave = true;
                                leave2 = true;
                                break;
                            }
                            case 1: {
                                exe::NativeString_AssignCString(advance(&string4, 16), kText_ingame_selector_aagun);
                                value = 0u;
                                assign = nullptr;
                                leave = true;
                                leave2 = true;
                                break;
                            }
                            case 2: {
                                exe::NativeString_AssignCString(advance(&string4, 16), kText_ingame_selector_aaflak);
                                value = 0u;
                                assign = nullptr;
                                leave = true;
                                leave2 = true;
                                break;
                            }
                            case 3: {   // ours ([scale_fire] shells=1): "^ARTILLERY  HE", the kind of shell loaded (weapon_groups.cpp)
                                exe::NativeString_AssignCString(advance(&string4, 16), weapon_groups::artilleryHudLine(child_50, kText_ingame_selector_atrillery));
                                value = 0u;
                                assign = nullptr;
                                leave = true;
                                leave2 = true;
                                break;
                            }
                            case 4: {
                                String* assign2{};
                                if (!callVirtual<bool>(unit2, 23, {6})) {
                                    assign2 = exe::NativeString_Assign(&string4, kText_ingame_selector_torpedo);
                                    assign = pointer<String>(0x10);
                                }
                                else {
                                    exe::NativeString_Assign(advance(&string4, 8), kText_x_ingame_selector_torpedo);
                                    auto* assign3 = exe::NativeString_Assign(&string, s32(game::exe::var::strings::dot));
                                    assign2 = exe::NativeString_Concat(exe::NativeString_ConcatInt(assign3, &string2, exe::Unit_TorpedoStockTotal(unit2)), &string3, advance(&string4, 8));
                                    assign = pointer<String>(0xF);
                                }
                                exe::NativeString_AssignHeader(advance(&string4, 16), assign2);
                                if (addressOf(assign) & 0x10u) {
                                    assign = pointer<String>(addressOf(assign) & 0xFFFFFFEFu);
                                    exe::NativeString_DestroyStorage(&string4);
                                }
                                if (addressOf(assign) & 8) {
                                    assign = pointer<String>(addressOf(assign) & 0xFFFFFFF7u);
                                    exe::NativeString_DestroyStorage(&string3);
                                }
                                if (addressOf(assign) & 4) {
                                    assign = pointer<String>(addressOf(assign) & 0xFFFFFFFBu);
                                    exe::NativeString_DestroyStorage(&string2);
                                }
                                if (addressOf(assign) & 2) {
                                    assign = pointer<String>(addressOf(assign) & 0xFFFFFFFDu);
                                    exe::NativeString_DestroyStorage(&string);
                                }
                                if (!(addressOf(assign) & 1)) {
                                    value = 0u;
                                    leave = true;
                                    leave2 = true;
                                }
                                else {
                                    value = 0u;
                                    leave2 = true;
                                }
                                break;
                            }
                            case 5: {
                                exe::NativeString_AssignCString(advance(&string4, 16), kText_ingame_selector_depthcharge);
                                value = 0u;
                                assign = nullptr;
                                leave = true;
                                leave2 = true;
                                break;
                            }
                            case 6:
                            case 7: {   // missile groups (msl_groups 16/12): "^ANTI-SHIP  <type>" / "^SAM  <type>", shown as written
                                if (const char* text = weapon_groups::missileHudText(addressOf(child_50))) exe::NativeString_AssignCString(advance(&string4, 16), addressOf(text));
                                value = 0u;
                                assign = nullptr;
                                leave = true;
                                leave2 = true;
                                break;
                            }
                            }
                        }
                    }
                    else {
                        Unit* planes{};
                        if (!callVirtual<bool>(unit2, 23, {24})) {
                            planes = unit2;
                        }
                        else {
                            planes = unit2->planes.get();
                        }
                        if (planes) {
                            auto* child_6C = g_E198C4->field_6C.get();
                            const bool yes = child_6C->field_5 != 0 && child_6C->field_BD != 0;
                            value = yes * 0x1000000;
                            if (yes) {
                                if (exe::WeaponController_HasGeneralBombOrdnance(planes, 0)) {
                                    exe::NativeString_Assign(advance(&string4, 8), kText_x_ingame_selector_bomb);
                                    assign = exe::NativeString_Assign(&string2, s32(game::exe::var::strings::dot));
                                    exe::NativeString_AssignHeader(advance(&string4, 16), exe::NativeString_Concat(exe::NativeString_ConcatInt(assign, &string3, exe::Unit_CountRemainingOrdnanceRounds(planes)), &string4, advance(&string4, 8)));
                                    exe::NativeString_DestroyStorage(&string4);
                                    exe::NativeString_DestroyStorage(&string3);
                                    exe::NativeString_DestroyStorage(&string2);
                                    leave2 = true;
                                    break;
                                }
                                if (exe::WeaponController_HasTorpedoOrdnance(planes, 0)) {
                                    exe::NativeString_Assign(advance(&string4, 8), kText_x_ingame_selector_torpedo);
                                    auto* assign4 = exe::NativeString_Assign(&string2, s32(game::exe::var::strings::dot));
                                    auto* concatInt = exe::NativeString_ConcatInt(assign4, &string3, exe::Unit_CountRemainingOrdnanceRounds(planes));
                                    assign = pointer<String>((addressOf(assign4) & 0xFFFFFF00u) | 7);
                                    exe::NativeString_AssignHeader(advance(&string4, 16), exe::NativeString_Concat(concatInt, &string4, advance(&string4, 8)));
                                    exe::NativeString_DestroyStorage(&string4);
                                    exe::NativeString_DestroyStorage(&string3);
                                    exe::NativeString_DestroyStorage(&string2);
                                    leave2 = true;
                                    break;
                                }
                                if (exe::WeaponController_HasDepthChargeOrdnance(planes, 0)) {
                                    exe::NativeString_Assign(advance(&string4, 8), kText_x_ingame_selector_depthcharge);
                                    auto* assign5 = exe::NativeString_Assign(&string2, s32(game::exe::var::strings::dot));
                                    auto* concatInt2 = exe::NativeString_ConcatInt(assign5, &string3, exe::Unit_CountRemainingOrdnanceRounds(planes));
                                    assign = pointer<String>((addressOf(assign5) & 0xFFFFFF00u) | 0xBu);
                                    exe::NativeString_AssignHeader(advance(&string4, 16), exe::NativeString_Concat(concatInt2, &string4, advance(&string4, 8)));
                                    exe::NativeString_DestroyStorage(&string4);
                                    exe::NativeString_DestroyStorage(&string3);
                                    exe::NativeString_DestroyStorage(&string2);
                                    leave2 = true;
                                    break;
                                }
                                if (exe::WeaponController_HasRocketKind33(planes, 0)) {
                                    exe::NativeString_Assign(advance(&string4, 8), kText_x_ingame_selector_rocket);
                                    assign = exe::NativeString_Assign(&string2, s32(game::exe::var::strings::dot));
                                    exe::NativeString_AssignHeader(advance(&string4, 16), exe::NativeString_Concat(exe::NativeString_ConcatInt(assign, &string3, exe::Plane_RocketRoundCount(planes)), &string4, advance(&string4, 8)));
                                    exe::NativeString_DestroyStorage(&string4);
                                    exe::NativeString_DestroyStorage(&string3);
                                    exe::NativeString_DestroyStorage(&string2);
                                    leave2 = true;
                                    break;
                                }
                            }
                            if (planes->hasMachineGun == 0) {
                                exe::NativeString_AssignCString(advance(&string4, 16), s32(game::exe::var::strings::dot));
                                assign = nullptr;
                                leave = true;
                                leave2 = true;
                            }
                            else {
                                exe::NativeString_AssignCString(advance(&string4, 16), kText_ingame_selector_machinegun);
                                assign = nullptr;
                                leave = true;
                                leave2 = true;
                            }
                        }
                    }
                } while (false);
                if (!leave2) {
                    value = 0u;
                    assign = nullptr;
                    leave = true;
                }
                if (!leave) exe::NativeString_DestroyStorage(advance(&string4, 8));
                if (unit2 != self->shownUnit.get() || exe::NativeString_NotEqualCaseInsensitive(&self->shownWeapon, advance(&string4, 16))) {
                    if (!callVirtual<bool>(unit2, 23, {69}) && !callVirtual<bool>(unit2, 23, {70})) {
                        callVirtual(self->weaponText.get(), 19, {1.0f});
                        if (value >> 24 == 0u) {
                            auto* orCreate = exe::GuiTimedEntry_GetOrCreate(self->weaponText, assign, 0);
                            exe::InGameHudTicker_SetRange(orCreate, 0, 1.0f);
                            orCreate->field_4 = 1.0f;
                        }
                    }
                    else {
                        exe::GuiWidget_DeleteTimedEntry(self->weaponText, assign, 0);
                        callVirtual(self->weaponText.get(), 19, {0});
                    }
                }
                exe::GuiText_SetLocalisedSource(self->weaponText, assign, advance(&string4, 16), 1);
                auto* string5 = &self->shownWeapon;
                string5->assign(*advance(&string4, 16));
                SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(at<s32>(&string4, 20));
                if (!sizedStoragePool) break;
                const s32 value2 = at<s32>(&string4, 16) + 1;
                auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool, value2, 1);
                break;
            }
        }
        assign = nullptr;
    } while (false);
    self->shownUnit.address = addressOf(unit2);
    string.length = 3;
    if (unit2) {
        do {
            assign = pointer<String>(addressOf(assign) & 0xFFFFFF00u);
            Unit* planes2{};
            if (!callVirtual<bool>(unit2, 23, {24})) {
                if (!callVirtual<bool>(unit2, 23, {15})) break;
                planes2 = unit2;
            }
            else {
                planes2 = unit2->planes.get();
            }
            assign = pointer<String>((addressOf(assign) & 0xFFFFFF00u) | exe::UnitInstance_IsLocalPlayerRole(planes2, 1));
        } while (false);
        s32 value3{};
        do {
            if (u8(addressOf(assign)) == 0) {
                auto* result = callVirtual<WeaponDirector*>(unit2, 69);
                if (!result) {
                    value3 = 0;
                }
                else {
                    const s32 currentCommand = exe::WeaponDirector_CurrentCommand(result);
                    if (currentCommand == 0) {
                        value3 = 0;
                    }
                    else if (currentCommand != game::exe::var::data::orderRecords && currentCommand != game::exe::var::ai::withValue && currentCommand != game::exe::var::ai::cmdBomb && currentCommand != game::exe::var::ai::cmdBombDive && currentCommand != game::exe::var::ai::captureAttack && currentCommand != game::exe::var::script::setTurnsValue && currentCommand != game::exe::var::ai::withValue3 && currentCommand != game::exe::var::ai::withValue2 && currentCommand != game::exe::var::ai::cmdBombKamikaze && currentCommand != game::exe::var::ai::land) {
                        if (currentCommand != game::exe::var::data::data_E08F60 && currentCommand != game::exe::var::ai::moveOrder) {
                            if (currentCommand == game::exe::var::script::setTurnsValue2) {
                                value3 = 2;
                                break;
                            }
                            if (currentCommand == game::exe::var::attackMoveOrder) {
                                value3 = 3;
                                break;
                            }
                            if (currentCommand != game::exe::var::ai::followPath) {
                                if (currentCommand != game::exe::var::ai::patrol && currentCommand != game::exe::var::ai::returnToMap && currentCommand == game::exe::var::ship::moveCommand) {
                                    value3 = 4;
                                    break;
                                }
                                value3 = 0;
                                break;
                            }
                        }
                        value3 = 1;
                    }
                    else {
                        value3 = 3;
                    }
                }
            }
            else {
                value3 = 2;
            }
        } while (false);
        callVirtual(self->orderIcon.get(), 34, {value3, 0, 1.0f});
        exe::NativeString_Assign(advance(&string4, 16), callVirtual<s32>(unit2, 5));
        exe::GuiText_SetEllipsizedSource(self->nameText, assign, advance(&string4, 16), -1.0f, 1);
        advance(&string4, 16)->destroy();
        auto* unit3 = g_E188D8.get();
        if (unit3) {
            Object_21* widgetSide0{};
            if (unit3->side == 0) {
                callVirtual(self->widgetSide1.get(), 13, {0});
                widgetSide0 = self->widgetSide0.get();
            }
            else {
                callVirtual(self->widgetSide0.get(), 13, {0});
                widgetSide0 = self->widgetSide1.get();
            }
            callVirtual(widgetSide0, 13, {1});
        }
        if (!callVirtual<bool>(unit2, 23, {28})) {
            s32 unitClass{};
            if (!callVirtual<bool>(unit2, 23, {24})) {
                unitClass = unit2->unitClass;
            }
            else {
                unitClass = unit2->planes->unitClass;
            }
            string.length = exe::Hud_PayloadIconFrame(unitClass);
        }
        else {
            string.length = 0;
        }
        Unit* planes3{};
        if (!callVirtual<bool>(unit2, 23, {24})) {
            planes3 = unit2;
        }
        else {
            planes3 = unit2->planes.get();
        }
        if (planes3) {
            if (!callVirtual<bool>(planes3, 23, {69})) {
                if (callVirtual<bool>(planes3, 23, {5})) {
                    callVirtual(self->healthBar.get(), 13, {1});
                    at<float>(&string4, 16) = exe::UnitInstance_GetHealth(planes3);
                    auto* healthBar = self->healthBar.get();
                    at<float>(&string4, 20) = 1.0f;
                    callVirtual(healthBar, 18, {advance(&string4, 16)});
                    if (!callVirtual<bool>(planes3, 23, {6})) {
                        at<float>(&string4, 16) = exe::UnitInstance_GetHealth(planes3);
                        auto* secondBar = self->secondBar.get();
                        at<float>(&string4, 20) = 1.0f;
                        callVirtual(secondBar, 18, {advance(&string4, 16)});
                        auto* healthBar2 = self->healthBar.get();
                        string4.length = bitsOf(0.0f);
                        string4.characters.address = bitsOf(1.0f);
                        callVirtual(healthBar2, 18, {&string4});
                    }
                    else {
                        assign = &unit2->damageControl;
                        string2.length = bitsOf(exe::function_939F70(assign));
                        string3.length = bitsOf(exe::function_939F80(assign));
                        at<float>(&string4, 8) = exe::function_939FC0(assign);
                        string4.length = bitsOf(exe::function_939FB0(assign));
                        const s32 damageControlOrder = ::ships::vehicleRepair(unit2).first;
                        float x_3C8{};
                        float x_3CC{};
                        if (damageControlOrder == 4) {
                            auto* singleton2 = exe::GameSettings_GetSingleton(assign);
                            x_3C8 = singleton2->field_3C8;
                            x_3CC = 1.0f;
                        }
                        else if (damageControlOrder == 3) {
                            auto* singleton3 = exe::GameSettings_GetSingleton(assign);
                            x_3CC = singleton3->field_3CC;
                            x_3C8 = 1.0f;
                        }
                        else {
                            x_3CC = 1.0f;
                            x_3C8 = 1.0f;
                        }
                        const float powerupMultiplier = exe::GameplayModifiers_PowerupMultiplier(g_F88C30, 3, unit2);
                        const float powerupMultiplier2 = exe::GameplayModifiers_PowerupMultiplier(g_F88C30, 3, unit2);
                        at<float>(&string4, 16) = unit2->fullHealth;
                        const float health = exe::UnitInstance_GetHealth(planes3);
                        const float x = at<float>(&string4, 16);
                        const float x2 = health - (floatOf(string4.length) * floatOf(string3.length) / (powerupMultiplier * x_3C8) + at<float>(&string4, 8) * floatOf(string2.length) / (powerupMultiplier2 * x_3CC)) / x;
                        if (floatOf(string2.length) == 0.0f && floatOf(string3.length) == 0.0f) {
                            at<float>(&string4, 16) = exe::UnitInstance_GetHealth(planes3);
                            auto* secondBar2 = self->secondBar.get();
                            at<float>(&string4, 20) = 1.0f;
                            callVirtual(secondBar2, 18, {advance(&string4, 16)});
                        }
                        else {
                            if (self->shownReserve != x2) {
                                auto* secondBar3 = self->secondBar.get();
                                at<float>(&string4, 16) = x2;
                                at<float>(&string4, 20) = 1.0f;
                                callVirtual(secondBar3, 18, {advance(&string4, 16)});
                            }
                            self->shownReserve = x2;
                        }
                    }
                }
            }
            else {
                at<float>(&string4, 16) = exe::AirField_HealthFraction(planes3);
                auto* healthBar3 = self->healthBar.get();
                at<float>(&string4, 20) = 1.0f;
                callVirtual(healthBar3, 18, {advance(&string4, 16)});
            }
        }
    }
    callVirtual(self->payloadIcon.get(), 34, {string.length, 0, 1.0f});
    if (g_E198C4->field_54->field_4 != 0) {
        exe::GuiWidget_DeleteTimedEntry(self->weaponText, assign, 0);
        callVirtual(self->weaponText.get(), 19, {0});
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::showArrow), "auto_menu", "HudColourIconSet_ShowForKind", GAME_MEMBER(HudColourIconSet_ShowForKind)},
    {EXE_ROW(fn::menu::InGameHudRootScreen_UpdateUnitRowWidgets), "auto_menu", "InGameHudRootScreen_UpdateUnitRowWidgets", GAME_MEMBER(InGameHudRootScreen_UpdateUnitRowWidgets)},
};
const bool installed = install(rows);
}  // namespace
}
