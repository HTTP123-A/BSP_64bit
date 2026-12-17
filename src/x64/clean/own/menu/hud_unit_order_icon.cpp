// by hand: fix_menu, 15.12.2026; the judge: proven
#include "hud_unit_order_icon_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_hud_unit_order_icon {
namespace {
// the picture of an order; the orders are known by the address of their record
s32 orderPicture(u32 order) {
    switch (order) {
    case game::exe::var::data::orderRecords: case game::exe::var::ai::withValue: case game::exe::var::ai::cmdBomb: case game::exe::var::ai::cmdBombDive: case game::exe::var::ai::cmdBombKamikaze: case game::exe::var::ai::captureAttack:
    case game::exe::var::script::setTurnsValue: case game::exe::var::ai::withValue3: case game::exe::var::ai::withValue2: case game::exe::var::ai::land: case game::exe::var::attackMoveOrder: return 3;
    case game::exe::var::data::data_E08F60: case game::exe::var::ai::moveOrder: case game::exe::var::ai::followPath: return 1;
    case game::exe::var::script::setTurnsValue2: return 2;
    case game::exe::var::ship::moveCommand: return 4;
    default: return 0;
    }
}

// 534870
void Hud_UnitOrderIcon(HudUnitPanel* self) {
    const s32 selected = exe::GuiListbox_GetSelectedIndex(self->list);
    auto* unit = exe::UnitGroup_MemberRecordAt(self->group, selected)->get();
    if (!unit) return;
    s32 picture = 0;
    if (const u32 director = callVirtual<u32>(unit, 69)) picture = orderPicture(exe::WeaponDirector_CurrentCommand(director));
    callVirtual(self->orderIcon.get(), 34 /* SetState */, {picture, 0, 1.0f});
    exe::GuiText_SetLocalisedCString(self->nameText, callVirtual<u32>(unit, 5 /* GetName */), 1);
    if (unit->leader != 0) {
        callVirtual(self->guiWidget_C0.get(), 13 /* SetVisible */, {0});
        callVirtual(self->guiWidget_BC.get(), 13 /* SetVisible */, {1});
    }
    else {
        callVirtual(self->guiWidget_BC.get(), 13 /* SetVisible */, {0});
        callVirtual(self->guiWidget_C0.get(), 13 /* SetVisible */, {1});
    }
    if (callVirtual<bool>(unit, 23 /* IsKindOf */, {5})) {
        callVirtual(self->healthBar.get(), 13 /* SetVisible */, {1});
        BarFill health{exe::UnitInstance_GetHealth(unit), 1.0f};
        callVirtual(self->healthBar.get(), 18, {&health});
        if (callVirtual<bool>(unit, 23 /* IsKindOf */, {6})) {
            const s32 a = s32(exe::function_939F70(&unit->damage));
            const s32 b = s32(exe::function_939F80(&unit->damage));
            const s32 c = s32(exe::function_939FC0(&unit->damage));
            const s32 d = s32(exe::function_939FB0(&unit->damage));
            const float maxHealth = unit->maxHealth;
            const double now = exe::UnitInstance_GetHealth(unit);
            BarFill rest{float(now - double(d * b + c * a) / maxHealth), 1.0f};
            callVirtual(self->damageBar.get(), 18, {&rest});
        }
        else {
            BarFill rest{exe::UnitInstance_GetHealth(unit), 1.0f};
            callVirtual(self->damageBar.get(), 18, {&rest});
            BarFill nothing{0.0f, 1.0f};
            callVirtual(self->healthBar.get(), 18, {&nothing});
        }
    }
    const s32 payload = exe::Hud_PayloadIconFrame(unit->payload);
    callVirtual(self->payloadIcon.get(), 34 /* SetState */, {payload, 0, 1.0f});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_Hud_UnitOrderIcon), "menu_hud_unit_order_icon", "Hud_UnitOrderIcon", GAME_MEMBER(Hud_UnitOrderIcon)},
};
extern "C" const x32::Fn k3a_00534870 = GAME_MEMBER(Hud_UnitOrderIcon); extern "C" void k3_00534870(x32::Cpu& c) { k3a_00534870(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
