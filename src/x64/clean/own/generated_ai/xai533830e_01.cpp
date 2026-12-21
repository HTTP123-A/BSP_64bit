#include "own/scene/world_state.h"
// xai533830e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xai533830e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xai533830e {
namespace {
// 533830
void HudFormationScreen_ShowFormationWidgets(HudFormationScreen* self) {
    callVirtual(self->field_D4.get(), 13, {0});
    callVirtual(self->field_D8.get(), 13, {0});
    callVirtual(self->field_DC.get(), 13, {0});
    callVirtual(self->field_E0.get(), 13, {1});
    callVirtual(self->field_E8.get(), 13, {1});
    callVirtual(self->field_E4.get(), 13, {1});
    callVirtual(self->field_EC.get(), 13, {1});
    callVirtual(self->field_FC.get(), 13, {0});
    callVirtual(self->field_108.get(), 13, {0});
    callVirtual(self->field_104.get(), 13, {0});
    callVirtual(self->field_100.get(), 13, {0});
    callVirtual(self->field_10C.get(), 13, {1});
    callVirtual(self->field_F0.get(), 13, {1});
    callVirtual(self->field_F4.get(), 13, {1});
    callVirtual(self->field_F8.get(), 13, {1});
}

// 533920
void HudFormationScreen_RefreshOrderWidgets(HudFormationScreen* self) {
    const s32 result = callVirtual<s32>(callVirtual<Object_2*>(self->field_138->entity_14.get(), 69), 20);
    auto* child_D8 = self->field_D8.get();
    s32 value{};
    if (result == 0) {
        callVirtual(child_D8, 13, {1});
        value = 0;
    }
    else {
        callVirtual(child_D8, 13, {0});
        value = 1;
    }
    callVirtual(self->field_D4.get(), 13, {value});
    callVirtual(self->field_E0.get(), 13, {0});
    callVirtual(self->field_E8.get(), 13, {0});
    callVirtual(self->field_E4.get(), 13, {0});
    callVirtual(self->field_DC.get(), 13, {1});
    callVirtual(self->field_EC.get(), 13, {1});
    callVirtual(self->field_FC.get(), 13, {0});
    callVirtual(self->field_108.get(), 13, {0});
    callVirtual(self->field_104.get(), 13, {0});
    callVirtual(self->field_100.get(), 13, {0});
    callVirtual(self->field_10C.get(), 13, {1});
    callVirtual(self->field_F0.get(), 13, {1});
    callVirtual(self->field_F4.get(), 13, {1});
    callVirtual(self->field_F8.get(), 13, {1});
}

// 533A30
void HudFormationScreen_HideAllWidgets(HudFormationScreen* self) {
    callVirtual(self->field_D8.get(), 13, {0});
    callVirtual(self->field_D4.get(), 13, {0});
    callVirtual(self->field_E0.get(), 13, {0});
    callVirtual(self->field_E8.get(), 13, {0});
    callVirtual(self->field_DC.get(), 13, {0});
    callVirtual(self->field_E4.get(), 13, {0});
    callVirtual(self->field_EC.get(), 13, {0});
    callVirtual(self->field_FC.get(), 13, {0});
    callVirtual(self->field_108.get(), 13, {0});
    callVirtual(self->field_104.get(), 13, {0});
    callVirtual(self->field_100.get(), 13, {0});
    callVirtual(self->field_10C.get(), 13, {0});
    callVirtual(self->field_F0.get(), 13, {0});
    callVirtual(self->field_F4.get(), 13, {0});
    callVirtual(self->field_F8.get(), 13, {0});
}

// 533B20
// to be polished: plain form, because: jump at the end, arguments unknown
void enter_533B20(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 4);
    { leaveTo(c, entry, eax); return; }
}

// 533D30
bool Vec2f_Equal(Vec2f* self, Object_6* b) {
    if (self->x == b->field_0 && self->y == b->field_4) return true;
    return false;
}

// 534BC0
// to polish: 3 places without a name
FrontEnd* HudFormationScreen_RefreshIfEnabled(HudFormationScreen* self, u32) {
    auto* frontEnd = g_E188A8.get();
    if (::world::stateOf(frontEnd->field_19CC.get()).active == 0 || !self->field_D4) return frontEnd;
    auto* object = as<Object_9>(advance(self, -100));
    call(u32(at<s32>(pointer<u8>(at<s32>(self, -100)), 28)), object);
    auto* result = callVirtual<FrontEnd*>(object, 6);
    return result;
}

// 534C00
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_534C00(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    ecx = memory<u32>(game::exe::var::view);
    word4 = 1;
    word8 = 0;
    enter(c, entry - 8, game::exe::fn::hud::collapseOverlays, game::exe::fn::ai::BSP_HudFormationScreen_RestoreUnitInputContexts + 0xF);  // InGameInterface_CollapseOverlays
    eax = memory<u32>(game::exe::var::playerObject);
    eax = memory<u32>(eax + 0xC4);
    { const u32 left = eax, right = 8, result = u32(left - right); zero = result == 0; }
    ecx = memory<u32>(game::exe::var::view);
    if (!zero) goto at534C2C;
    enter(c, entry, game::exe::fn::ships::BSP_InGameInterface_SetSubmarineInputContexts, game::exe::fn::ai::BSP_HudFormationScreen_RestoreUnitInputContexts + 0x2A);  // InGameInterface_SetSubmarineInputContexts
    goto at534C3D;
at534C2C:
    if (eax != 0xEu) goto at534C38;
    enter(c, entry, game::exe::fn::weapons::BSP_InGameInterface_SetTorpedoBoatInputContexts, game::exe::fn::ai::BSP_HudFormationScreen_RestoreUnitInputContexts + 0x36);  // InGameInterface_SetTorpedoBoatInputContexts
    goto at534C3D;
at534C38:
    enter(c, entry, game::exe::fn::ships::BSP_InGameInterface_SetShipInputContexts, game::exe::fn::ai::BSP_HudFormationScreen_RestoreUnitInputContexts + 0x3D);  // InGameInterface_SetShipInputContexts
at534C3D:
    ecx = memory<u32>(game::exe::var::view);
    word4 = 0;
    word8 = 0;
    enter(c, entry - 8, game::exe::fn::hud::collapseOverlays, game::exe::fn::ai::BSP_HudFormationScreen_RestoreUnitInputContexts + 0x4C);  // InGameInterface_CollapseOverlays
    ecx = memory<u32>(game::exe::var::view);
    { leaveTo(c, entry, game::exe::fn::hud::stopBeforeLeaving); return; }  // InGameInterface_LeaveUnitRequestLevel
}

// 5353A0
InGameInterface* HudFormationScreen_ReadNavigationActions(HudFormationScreen* self, u8* to, u8* to2) {
    auto* inGameInterface = g_E198C4.get();
    if (inGameInterface->hudFormationScreen_5C->field_170 != 296) return inGameInterface;
    self->field_0 = exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 282);
    *to = exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 283);
    *to2 = exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 74);
    auto* inGameInterface2 = g_F8BBF4.get();
    const s32 value_94 = inGameInterface2->field_94;
    if (value_94 == 0 || inGameInterface2->field_98 - value_94 >> 2 == 0) return inGameInterface2;
    checked::checkIndex<4>(advance(inGameInterface2, 0x90), 0);
    InGameInterface* inGameInterface3 = pointer<InGameInterface>(inGameInterface2->field_98 - value_94 >> 2);
    return inGameInterface3;
}

// 535B20
void HudFormationScreen_IssueMoveToMarker(HudFormationScreen* self) {
    auto* child_138 = self->field_138.get();
    Object_12 local{};
    local.field_8 = g_F87574;
    local.field_0 = 0;
    local.field_C = g_F87578;
    local.field_4 = 0;
    part<u8>(local.field_0, 0) = 0;
    local.field_2 = 0;
    local.field_10 = g_F8757C;
    local.field_14 = 0.0f;
    exe::Entity_IssueCommand(child_138->entity_14, game::exe::var::data::data_E08FB8, &local, 1);
    exe::InGameInterface_CollapseOverlays(g_E198C4, 1, 1);
}

// 535F30
void HudFormationScreen_OnMoveToMarkerConfirm(HudFormationScreen* self) {
    if (self == pointer<HudFormationScreen>(0x1)) exe::HudFormationScreen_IssueMoveToMarker(g_E198C4->hudFormationScreen_5C);
}

// 536100
// to polish: 2 places without a name
void HudFormationScreen_OnListboxSelectionChanged(HudFormationScreen* self, u32, GuiListbox* guiListbox) {
    auto* guiListbox_34 = self->guiListbox_34.get();
    if (guiListbox != guiListbox_34) return;
    const s32 selectedIndex = exe::GuiListbox_GetSelectedIndex(guiListbox_34);
    auto* unitGroup_C0 = self->unitGroup_C0.get();
    auto* memberRecordAt = exe::UnitGroup_MemberRecordAt(unitGroup_C0, selectedIndex);
    self->field_14 = selectedIndex;
    const float x = -memberRecordAt->field_10 / at<float>(self, -72) + 0.5f;
    const float x2 = 0.5f + memberRecordAt->field_20 / at<float>(self, -68);
    exe::GuiManager_SetCursorPosition(exe::GuiManager_GetOrCreate(unitGroup_C0), x, x2);
}

// 536310
// to polish: 31 places without a name
void HudFormationScreen_BuildQuadModel(HudFormationScreen* self, float x1) {
    auto* allocateCanonicalSlot = exe::NativeModelPool_AllocateCanonicalSlot();
    struct { String part; u8 rest[36]; } string_{};
    String& string = string_.part;
    string.length = addressOf(allocateCanonicalSlot);
    u32 value{};
    GeneratedModel* construct{};
    if (!allocateCanonicalSlot) {
        value = 0u;
        construct = nullptr;
    }
    else {
        construct = exe::GeneratedModel_Construct(allocateCanonicalSlot, exe::NativeString_ConstructPrefixedHeader(advance(&string, 8), kText_MeshQuad, 0, exe::NativeString_Assign(advance(&string, 16), kText_FormationGuikvad)));
        value = 3u;
    }
    self->generatedModel_174.address = addressOf(construct);
    if (value & 2) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(at<s32>(&string, 12));
        value &= 0xFDu;
        if (sizedStoragePool) {
            const s32 value2 = at<s32>(&string, 8) + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool, value2, 1);
        }
    }
    if (value & 1) advance(&string, 16)->destroy();
    auto* allocationContextEntry = exe::MeshObject_AllocationContextEntry();
    string.length = addressOf(allocationContextEntry);
    Geometry* construct2{};
    if (!allocationContextEntry) {
        construct2 = nullptr;
    }
    else {
        construct2 = exe::MeshObject_Construct(allocationContextEntry);
    }
    string.construct(pointer<char>(kText_pf43_mvfm));
    auto* result = callVirtual<Object_21*>(g_F8D394.get(), 14, {&string});
    string.destroy();
    auto* result2 = callVirtual<Object_22*>(g_F8D394.get(), 23, {4, 1, result});
    const s32 global_CE2220 = g_CE2220;
    if (call<s32>(u32(global_CE2220), 0, {advance(result, 4)}) == 0) callVirtual(result, 0);
    exe::Geometry_SetVertexStream(construct2, 0, result2);
    if (call<s32>(u32(global_CE2220), 0, {advance(result2, 4)}) == 0) callVirtual(result2, 0);
    auto* result3 = callVirtual<Object_23*>(result2, 4, {0, 0, 0});
    result3->field_4 = 0.0f;
    const float x = -x1 * 0.5f;
    result3->field_0 = x;
    const float x2 = x1 * 0.5f;
    result3->field_8 = x2;
    result3->field_C = x2;
    result3->field_10 = 0.0f;
    result3->field_14 = x2;
    result3->field_18 = x;
    result3->field_1C = 0.0f;
    result3->field_20 = x;
    result3->field_24 = x2;
    result3->field_28 = 0.0f;
    result3->field_2C = x;
    auto* create = exe::DrawSection_Create();
    string.construct(pointer<char>(kText_formation_gui_mshd));
    auto* forEffectName = exe::Material_CreateForEffectName(&string);
    string.destroy();
    advance(&string, 8)->construct(pointer<char>(kText_cCircleRadiusSquared));
    exe::Material_RegisterFloatParameter(forEffectName, advance(&string, 8), &self->field_184);
    advance(&string, 8)->destroy();
    advance(&string, 8)->construct(pointer<char>(kText_cCirclePosition));
    exe::Material_RegisterFloat2Parameter(forEffectName, advance(&string, 8), &self->field_17C);
    advance(&string, 8)->destroy();
    create->primitiveType = 5;
    create->adoptedSubstreams = 4;
    create->depth = 2;
    callVirtual(result2, 5);
    at<float>(&string, 16) = 1.0f;
    at<float>(&string, 20) = 1.0f;
    at<float>(&string, 24) = 1.0f;
    at<float>(&string, 28) = 1.0f;
    auto* diffuseColor = exe::Material_GetDiffuseColor(forEffectName, 0);
    const s32 value3 = at<s32>(&string, 20);
    diffuseColor->field_0 = at<s32>(&string, 16);
    const s32 value4 = at<s32>(&string, 24);
    diffuseColor->field_4 = value3;
    const s32 value5 = at<s32>(&string, 28);
    diffuseColor->field_8 = value4;
    diffuseColor->field_C = value5;
    exe::DrawSection_SetMaterial(create, forEffectName);
    const s32 global_CE22202 = g_CE2220;
    if (call<s32>(u32(global_CE22202), 0, {&forEffectName->references}) == 0) {
        callVirtual(forEffectName, 0 /* InvokeDeletingDestructor */);
    }
    exe::DrawSection_RebuildVertexLayout(create, construct2);
    exe::Geometry_AppendDrawSection(construct2, create);
    if (call<s32>(u32(global_CE22202), 0, {&create->references}) == 0) callVirtual(create, 0 /* InvokeDeletingDestructor */);
    exe::GeneratedModel_SetGeometry(self->generatedModel_174, 0, construct2, -1.0f, -1.0f);
    if (call<s32>(u32(global_CE22202), 0, {&construct2->field_4}) == 0) callVirtual(construct2, 0);
    auto* generatedModel_174 = self->generatedModel_174.get();
    at<float>(&string, 32) = 0.0f;
    at<float>(&string, 36) = 1.4e+03f;
    at<float>(&string, 40) = 0.0f;
    callVirtual(generatedModel_174, 12 /* SetWorldPosition */, {advance(&string, 32)});
    const s32 value_C = self->field_C;
    exe::Node_PropagateRootRegistration(self->generatedModel_174, value_C, value_C);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BSP_HudFormationScreen_ShowFormationWidgets), "auto_ai", "HudFormationScreen_ShowFormationWidgets", GAME_MEMBER(HudFormationScreen_ShowFormationWidgets)},
    {EXE_ROW(fn::ai::BSP_HudFormationScreen_RefreshOrderWidgets), "auto_ai", "HudFormationScreen_RefreshOrderWidgets", GAME_MEMBER(HudFormationScreen_RefreshOrderWidgets)},
    {EXE_ROW(fn::ai::BSP_HudFormationScreen_HideAllWidgets), "auto_ai", "HudFormationScreen_HideAllWidgets", GAME_MEMBER(HudFormationScreen_HideAllWidgets)},
    {s32(game::exe::fn::ai::BSP_HudFormationListener_CallOwnerSlot04), "auto_ai", "HudFormationListener_CallOwnerSlot04", enter_533B20},
    {EXE_ROW(fn::other::BSP_Vec2f_Equal), "auto_ai", "Vec2f_Equal", GAME_MEMBER(Vec2f_Equal)},
    {EXE_ROW(fn::ai::HudFormationScreen_RefreshIfEnabled), "auto_ai", "HudFormationScreen_RefreshIfEnabled", GAME_MEMBER(HudFormationScreen_RefreshIfEnabled)},
    {EXE_ROW(fn::ai::BSP_HudFormationScreen_RestoreUnitInputContexts), "auto_ai", "HudFormationScreen_RestoreUnitInputContexts", enter_534C00},
    {EXE_ROW(fn::ai::BSP_HudFormationScreen_ReadNavigationActions), "auto_ai", "HudFormationScreen_ReadNavigationActions", GAME_REGISTERS(HudFormationScreen_ReadNavigationActions)},
    {EXE_ROW(fn::ai::BSP_HudFormationScreen_IssueMoveToMarker), "auto_ai", "HudFormationScreen_IssueMoveToMarker", GAME_MEMBER(HudFormationScreen_IssueMoveToMarker)},
    {EXE_ROW(fn::ai::BSP_HudFormationScreen_OnMoveToMarkerConfirm), "auto_ai", "HudFormationScreen_OnMoveToMarkerConfirm", GAME_MEMBER(HudFormationScreen_OnMoveToMarkerConfirm)},
    {EXE_ROW(fn::ai::HudFormationScreen_OnListboxSelectionChanged), "auto_ai", "HudFormationScreen_OnListboxSelectionChanged", GAME_MEMBER(HudFormationScreen_OnListboxSelectionChanged)},
    {EXE_ROW(fn::models::BSP_HudFormationScreen_BuildQuadModel), "auto_ai", "HudFormationScreen_BuildQuadModel", GAME_MEMBER(HudFormationScreen_BuildQuadModel)},
};
extern "C" const x32::Fn k3a_00533830 = GAME_MEMBER(HudFormationScreen_ShowFormationWidgets); extern "C" void k3_00533830(x32::Cpu& c) { k3a_00533830(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00533920 = GAME_MEMBER(HudFormationScreen_RefreshOrderWidgets); extern "C" void k3_00533920(x32::Cpu& c) { k3a_00533920(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00533A30 = GAME_MEMBER(HudFormationScreen_HideAllWidgets); extern "C" void k3_00533A30(x32::Cpu& c) { k3a_00533A30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00534C00 = enter_534C00; extern "C" void k3_00534C00(x32::Cpu& c) { k3a_00534C00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00535B20 = GAME_MEMBER(HudFormationScreen_IssueMoveToMarker); extern "C" void k3_00535B20(x32::Cpu& c) { k3a_00535B20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00536310 = GAME_MEMBER(HudFormationScreen_BuildQuadModel); extern "C" void k3_00536310(x32::Cpu& c) { k3a_00536310(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00533D30 = GAME_MEMBER(Vec2f_Equal); extern "C" void k3_00533D30(x32::Cpu& c) { k3a_00533D30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
