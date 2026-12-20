// xmenu6d1f50e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu6d1f50e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu6d1f50e {
namespace {
// 6D1F50
Object_1* Unit_GetDefaultExtentZero(Object_1* out) {
    out->field_0 = 0.0f;
    out->field_4 = 0.0f;
    return out;
}

// 6D1F70
float function_6D1F70() {
    return 0.0f;
}

// 6DAE20
void MarkerManager_AddGuiHighlight(MarkerManager* self, s32 arg1, s32 arg2, s32 arg3) {
    Object_4& local2 = argumentObject<Object_4>(1);
    u32 local[3]{};
    if (local2.field_4 != 0) {
        exe::function_6DA5B0(&self->recursiveGuiHighlights, local, &local2);
        g_E19970 = g_E188A8->field_64C;
        return;
    }
    auto* out_of_range_std = local2.field_8 == 0 ? &self->guiHighlights : &self->tintedHighlights;
    exe::function_6DA5B0(out_of_range_std, local, &local2);
    g_E19970 = g_E188A8->field_64C;
}

// 6DC5A0
void MarkerManager_RemoveGuiHighlight(MarkerManager* self, GuiElement* guiElement) {
    Ref<GuiElement> local3{};
    local3.address = addressOf(guiElement);
    auto* out_of_range_std = &self->guiHighlights;
    Object_7 local{};
    exe::function_6D8870(out_of_range_std, &local, &local3);
    auto* out_of_range_std_0 = local.out_of_range_std_0.get();
    const s32 value_4 = out_of_range_std->field_4;
    checked::checkIteratorOwner(addressOf(out_of_range_std_0), addressOf(out_of_range_std));
    const s32 value_42 = local.field_4;
    auto* local32 = local3.get();
    Object_7 local2{};
    if (value_42 != value_4) {
        local32->field_94 = 0.0f * 0.28f;
        exe::function_6D9BF0(out_of_range_std, &local2, out_of_range_std_0, value_42);
    }
    auto* out_of_range_std2 = &self->recursiveGuiHighlights;
    auto* result = exe::function_6D8870(out_of_range_std2, &local2, &local3);
    auto* out_of_range_std_02 = result->out_of_range_std_0.get();
    s32 value_43 = result->field_4;
    const s32 value_44 = out_of_range_std2->field_4;
    local.field_4 = value_43;
    local2.field_4 = value_44;
    checked::checkIteratorOwner(addressOf(out_of_range_std_02), addressOf(out_of_range_std2));
    if (value_43 != local2.field_4) {
        exe::function_6D9BF0(out_of_range_std2, &local2, out_of_range_std_02, value_43);
        exe::GuiElement_ApplyHighlightPulse(local32, 0, 1, 0, 1.0f);
    }
    auto* out_of_range_std3 = &self->tintedHighlights;
    auto* result2 = exe::function_6D8870(out_of_range_std3, &local2, &local3);
    auto* out_of_range_std_03 = result2->out_of_range_std_0.get();
    const s32 value_45 = result2->field_4;
    local2.field_4 = out_of_range_std3->field_4;
    checked::checkIteratorOwner(addressOf(out_of_range_std_03), addressOf(out_of_range_std3));
    if (value_45 != local2.field_4) {
        exe::function_6D9BF0(out_of_range_std3, &local2, out_of_range_std_03, value_45);
        callVirtual(local32, 21, {&local2});
        local2.field_C = 1.0f;
        callVirtual(local32, 20, {&local2});
    }
}

// 6FB750
void UnitDebugInspector_PrintFlooded(UnitDebugInspector* self, Object_10* unit2) {
    const float floodedFraction = exe::LeakManager_FloodedFraction(advance(unit2, 4308));
    exe::DiagnosticPrintf(g_E188A8, self->field_4 + 5.5e+02f, self->field_0 + 5e+01f, kText_flooded_3_3f, lowWord(floodedFraction), highWord(floodedFraction));
    self->field_0 += 13.0f;
}

// 6FB7C0
void UnitDebugInspector_PrintLine(UnitDebugInspector* self, s32 arg1) {
    const float x = self->field_0 + 2.0f;
    self->field_0 = x;
    exe::DiagnosticPrintf(g_E188A8, self->field_4 + 5.5e+02f - 1e+01f, x + 5e+01f, kText_s, arg1);
    self->field_0 += 13.0f;
}

// 6FB880
Vtable_CFB978* function_6FB880(Vtable_CFB978* self, u32 arg1) {
    self->field_0 = kTable_vtable_CFB978;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 6FB920
UnitDebugInspector* UnitDebugInspector_Construct(UnitDebugInspector* self) {
    self->field_4 = 0.0f;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = kTable_UnitDebugInspector;
    self->field_0 = 1.907656e-38f;
    self->field_14 = kTable_UnitDebugInspector_;
    self->field_18 = 0;
    self->field_1C = 0;
    auto* allocate2 = as<s32>(allocate(4u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        *allocate2 = kTable_UnitDebugInspector__;
    }
    self->field_20.address = addressOf(allocate2);
    exe::function_4D63D0(g_E188A8, allocate2);
    return self;
}

// 6FBAD0
void UnitDebugInspector_PrintUnitPanel(UnitDebugInspector* self, Object_10* unit2) {
    exe::UnitDebugInspector_PrintLine(self, callVirtual<s32>(unit2, 4));
    if (callVirtual<bool>(unit2, 23, {6})) exe::UnitDebugInspector_PrintFlooded(self, unit2);
    u32 value = 0u;
    for (;;) {
        const s32 value_348 = unit2->field_348;
        if (value_348 == 0 || value >= u32(unit2->field_34C - value_348 >> 2)) break;
        checked::checkIndex<4>(advance(unit2, 836), value);
        ++value;
    }
    self->field_4 += 2e+01f;
    auto* child_48 = unit2->field_48.get();
    while (child_48) {
        if (callVirtual<bool>(child_48, 23, {4})) exe::UnitDebugInspector_PrintUnitPanel(self, child_48);
        child_48 = child_48->field_44.get();
    }
    self->field_4 -= 2e+01f;
}

// 71C060
bool Unit_DirectorFlagsAllow(Unit* self, Object_13* object) {
    auto* result = callVirtual<Object_14*>(object, 69);
    if (!result) return true;
    return (result->field_1CC & addressOf(self)) != 0;
}

// 733030
void MissionNarrative_Reset(MissionNarrative* self) {
    self->field_3C = 0;
    self->field_14 = 0;
}

// 733260
s32 MissionNarrative_Size(MissionNarrative* self) {
    return (self->field_14 != 0) + self->field_C;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::Unit_GetDefaultExtentZero), "auto_menu", "Unit_GetDefaultExtentZero", GAME_STDCALL(Unit_GetDefaultExtentZero)},
    {EXE_ROW(fn::menu::function_6D1F70), "auto_menu", "function_6D1F70", GAME_STDCALL(function_6D1F70)},
    {EXE_ROW(fn::markerManager::addGuiHighlight), "auto_menu", "MarkerManager_AddGuiHighlight", GAME_MEMBER(MarkerManager_AddGuiHighlight)},
    {EXE_ROW(fn::markerManager::removeGuiHighlight), "auto_menu", "MarkerManager_RemoveGuiHighlight", GAME_MEMBER(MarkerManager_RemoveGuiHighlight)},
    {EXE_ROW(fn::other::BSP_UnitDebugInspector_PrintFlooded), "auto_menu", "UnitDebugInspector_PrintFlooded", GAME_MEMBER(UnitDebugInspector_PrintFlooded)},
    {EXE_ROW(fn::other::BSP_UnitDebugInspector_PrintLine), "auto_menu", "UnitDebugInspector_PrintLine", GAME_MEMBER(UnitDebugInspector_PrintLine)},
    {EXE_ROW(fn::menu::function_6FB880), "auto_menu", "function_6FB880", GAME_MEMBER(function_6FB880)},
    {EXE_ROW(fn::other::BSP_UnitDebugInspector_Construct), "auto_menu", "UnitDebugInspector_Construct", GAME_MEMBER(UnitDebugInspector_Construct)},
    {EXE_ROW(fn::other::BSP_UnitDebugInspector_PrintUnitPanel), "auto_menu", "UnitDebugInspector_PrintUnitPanel", GAME_MEMBER(UnitDebugInspector_PrintUnitPanel)},
    {EXE_ROW(fn::unit::directorAllows), "auto_menu", "Unit_DirectorFlagsAllow", GAME_REGISTERS(Unit_DirectorFlagsAllow)},
    {EXE_ROW(fn::menu::MissionNarrative_Reset), "auto_menu", "MissionNarrative_Reset", GAME_MEMBER(MissionNarrative_Reset)},
    {EXE_ROW(fn::missionNarrative::size), "auto_menu", "MissionNarrative_Size", GAME_MEMBER(MissionNarrative_Size)},
};
extern "C" const x32::Fn k3a_006DC5A0 = GAME_MEMBER(MarkerManager_RemoveGuiHighlight); extern "C" void k3_006DC5A0(x32::Cpu& c) { k3a_006DC5A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006FB750 = GAME_MEMBER(UnitDebugInspector_PrintFlooded); extern "C" void k3_006FB750(x32::Cpu& c) { k3a_006FB750(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006FB7C0 = GAME_MEMBER(UnitDebugInspector_PrintLine); extern "C" void k3_006FB7C0(x32::Cpu& c) { k3a_006FB7C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006FB920 = GAME_MEMBER(UnitDebugInspector_Construct); extern "C" void k3_006FB920(x32::Cpu& c) { k3a_006FB920(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006FBAD0 = GAME_MEMBER(UnitDebugInspector_PrintUnitPanel); extern "C" void k3_006FBAD0(x32::Cpu& c) { k3a_006FBAD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0071C060 = GAME_REGISTERS(Unit_DirectorFlagsAllow); extern "C" void k3_0071C060(x32::Cpu& c) { k3a_0071C060(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
