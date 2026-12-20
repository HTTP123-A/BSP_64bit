// xmenu59d940e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu59d940e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu59d940e {
namespace {
// 59D940
// to polish: 4 places without a name
bool HudMapScreen_IsUnitShownAtZoom(HudMapScreen* self, Unit* unit2) {
    if (callVirtual<bool>(unit2, 23, {28})) return true;
    auto* object_5 = g_E188A8.get();
    if (exe::SzurkeNyil_ContainsUnit(object_5->szurkeNyil_21A4[object_5->field_18EC], unit2) && self->field_2C >= 1) return true;
    if (callVirtual<bool>(unit2, 23, {25}) || callVirtual<bool>(unit2, 23, {27}) || callVirtual<bool>(unit2, 23, {26}) || callVirtual<bool>(unit2, 23, {15})) {
        return self->field_2C >= 2;
    }
    if (callVirtual<bool>(unit2, 23, {24})) return self->field_2C < 2;
    if (callVirtual<bool>(unit2, 23, {6}) && exe::Unit_IsFormationFollower(unit2)) return self->field_2C >= 1;
    if (!callVirtual<bool>(unit2, 23, {43}) && !callVirtual<bool>(unit2, 23, {52})) return true;
    if (self->field_2C >= 2) {
        auto* object_52 = g_E188A8.get();
        const s32 value = at<s32>(pointer<u8>(at<s32>(object_52, object_52->field_18EC * 4 + 6348)), 40);
        if (exe::UnitPickRows_GetValue(&unit2->field_1E4, value) >= 2) return true;
    }
    return false;
}

// 59DA90
void HudMapLayer_Destruct(HudMapLayer* self) {
    self->field_0 = kTable_HudMapLayer;
    auto* child_4 = self->field_4.get();
    if (child_4) {
        callVirtual(child_4, 1, {1});
        self->field_4.address = 0;
    }
    auto* object = &self->field_8;
    s32 value = 8;
    for (;;) {
        auto* child_0 = object->field_0.get();
        if (child_0) {
            callVirtual(child_0, 1, {1});
            object->field_0.address = 0;
        }
        object = advance(object, 4);
        const s32 value2 = value - 1;
        if (value == 1) return;
        value = value2;
    }
}

// 59E0C0
void function_59E0C0(s32* to, s32* to2, s32 arg3) {
    if (arg3 != 0) {
        const s32 value = s32(std::sqrt(float(arg3)));
        *to = value;
        *to2 = value;
        const s32 to3 = *to;
        if (to3 * value < arg3) *to = to3 + 1;
        const s32 to22 = *to2;
        if (*to * to22 < arg3) *to2 = to22 + 1;
    }
}

// 59FAD0
void TMPL_PointerArray_PushBack(HudMapIconArray* self, s32* to) {
    auto* child_0 = self->field_0.get();
    const s32 value = !child_0 ? 0 : child_0->field_4;
    const s32 value2 = !child_0 ? 0 : child_0->field_8;
    if (value == value2) {
        const s32 value3 = !child_0 ? 0 : child_0->field_8;
        const s32 value4 = !child_0 ? 0 : child_0->field_8;
        s32 value5 = (value4 + s32((value4 >> 31) & 3) >> 2) + value3;
        if (value5 <= 32) value5 = 32;
        exe::HudMapIconArray_Reserve(self, value5);
    }
    auto* child_02 = self->field_0.get();
    auto* child_03 = child_02->field_0.get();
    const s32 value6 = !child_02 ? 0 : child_02->field_4;
    child_03[value6] = *to;
    auto* child_04 = self->field_0.get();
    if (!child_04) {
        child_04->field_4 = 1;
        return;
    }
    ++child_04->field_4;
}

// 5A1310
Object_19* HudMapScreen_PickNearestUnit(HudMapScreen* self, s32 flag) {
    self->field_520.address = 0;
    auto* child_0 = self->field_4F4.field_4->field_0.get();
    const float x = (self->field_554 - self->field_54C) / self->field_30;
    auto* child_02 = &self->field_4F4;
    Object_15 local{};
    local.field_4.address = addressOf(child_0);
    local.field_0.address = addressOf(child_02);
    const u32 value = u8(flag) != 0 ? g_E188D8 : 0u;
    const float x2 = x + g_E08890;
    const float x3 = (self->field_550 - self->field_558) / self->field_34 + g_E08894;
    Object_17* object = nullptr;
    float x4 = 0.0009f;
    u32 local2[3]{};
    u32 local3[3]{};
    for (;;) {
        auto* child_4 = self->field_4F4.field_4.get();
        checked::checkIteratorOwner(addressOf(child_02), addressOf(&self->field_4F4));
        if (child_0 == child_4) break;
        checked::checkIteratorNode(addressOf(child_02), addressOf(child_0));
        auto* child_10 = child_0->field_10.get();
        if (child_10 && child_10->field_8 != 0 && callVirtual<bool>(child_10->field_4.get(), 23, {2}) && (value == 0u || callVirtual<u32>(child_10->field_4.get(), 80) != value) && !callVirtual<bool>(child_10->field_4.get(), 23, {43}) && !callVirtual<bool>(child_10->field_4.get(), 23, {52})) {
            auto* result = callVirtual<float*>(child_10->field_4.get(), 49, {local2});
            const float x5 = (*result - self->field_54C) / self->field_30 + g_E08890;
            auto* result2 = callVirtual<Object_18*>(child_10->field_4.get(), 49, {local3});
            const float x6 = x5 - x2;
            const float x7 = (self->field_550 - result2->field_8) / self->field_34 + g_E08894 - x3;
            const float x8 = x7 * x7 + x6 * x6;
            if (x4 > x8) {
                object = child_10;
                x4 = x8;
            }
        }
        exe::function_535110(&local);
        child_0 = local.field_4.get();
        child_02 = local.field_0.get();
    }
    if (object) {
        auto* child_42 = object->field_4.get();
        if (!child_42 || !callVirtual<bool>(child_42, 23, {2})) child_42 = nullptr;
        self->field_520.address = addressOf(child_42);
        if (child_42) {
            auto* result3 = callVirtual<Object_19*>(child_42, 80);
            if (result3 && callVirtual<bool>(result3, 23, {2})) {
                auto* child_520 = self->field_520.get();
                if (result3 != child_520 && !callVirtual<bool>(child_520, 23, {25})) self->field_520.address = addressOf(result3);
            }
        }
    }
    if (object) {
        auto* child_43 = object->field_4.get();
        if (child_43) {
            if (callVirtual<bool>(child_43, 23, {5})) return child_43;
            if (callVirtual<bool>(child_43, 23, {24})) return child_43->field_3D0.get();
        }
    }
    return nullptr;
}

// 5A1800
Object_20* function_5A1800(Object_2* self, Object_20* outIterator, u32* key) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_15 == 0) {
        const u32 key2 = *key;
        do {
            if (child_42->field_C >= key2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_15 == 0);
    }
    auto* child_43 = self->field_4.get();
    Object_21 local{};
    local.field_4.address = addressOf(child_4);
    local.field_0.address = addressOf(self);
    Object_21 local2{};
    Object_21* object{};
    if (child_4 != child_43 && *key >= child_4->field_C) {
        object = &local;
    }
    else {
        local2.field_0.address = addressOf(self);
        local2.field_4.address = addressOf(child_43);
        object = &local2;
    }
    auto* child_44 = object->field_4.get();
    outIterator->field_0.address = object->field_0.address;
    outIterator->field_4.address = addressOf(child_44);
    return outIterator;
}

// 5A1B40
void HudMap_CreateAlphaBlendModel(HudMap* self, s32 extra, Ref<Object_23>* to, Ref<Node>* to2, Ref<Node>* to3, Ref<Material>* to4, s32 arg5) {
    auto* result = callVirtual<Object_23*>(self, 2, {6, 1.0f});
    (*to).address = addressOf(result);
    auto* node_C = result->node_C.get();
    (*to2).address = addressOf(node_C);
    exe::Node_PropagateRootRegistration(node_C, node_C, extra);
    auto* vtable = (*to2)->vtable.get();
    const s32 currentType = exe::GeneratedModel_GetCurrentType();
    Node* firstChild{};
    if (!call<bool>(u32(vtable->field_C), *to2, {currentType})) {
        firstChild = (*to2)->firstChild.get();
    }
    else {
        firstChild = (*to2).get();
    }
    (*to3).address = addressOf(firstChild);
    const s32 value = arg5 != 0 ? kText_alphablend : kText_mapmodel;
    String string{};
    exe::NativeString_Assign(&string, value);
    (*to4).address = addressOf(exe::GeneratedModel_FindMaterialByEffectName(*to3, &string));
    string.destroy();
    if (arg5 != 0) {
        String string2{};
        exe::NativeString_Assign(&string2, kText_cAlpha);
        exe::Material_RegisterFloatParameter(*to4, &string2, arg5);
        string2.destroy();
    }
}

// 5A21E0
void HudMapIcon_StartBlink(HudMapIcon* self) {
    self->field_118 = 5;
    self->field_110 = g_F876A4 + 0.0f;
    self->field_114 = g_F876A4;
    self->field_108 = self->field_100;
    self->field_10C = self->field_104;
    self->width = 0.0f;
    self->field_FC = 0.0f;
    exe::HudMapIcon_ReleaseWidgets(self, 0);
}

// 5A22D0
Object_17* HudMapScreen_FindUnitIcon(HudMapScreen* self, u32 arg1) {
    u32 local2{};
    local2 = arg1;
    auto* object = &self->field_4F4;
    Object_20 local{};
    exe::function_5A1800(object, &local, &local2);
    auto* child_4 = object->field_4.get();
    checked::checkIteratorOwner(at<u32>(&local, 0), addressOf(&self->field_4F4));
    auto* child_42 = local.field_4.get();
    if (child_42 == child_4) return nullptr;
    checked::checkIteratorNode(at<u32>(&local, 0), addressOf(child_42));
    return child_42->field_10.get();
}

// 5A2340
// to polish: 6 places without a name
Ref<GeneratedModel>* HudMap_CreateBuildingQuadModel() {
    auto* allocate2 = as<Ref<GeneratedModel>>(allocate(28u));
    auto* allocateCanonicalSlot = exe::NativeModelPool_AllocateCanonicalSlot();
    struct { String part; u8 rest[8]; } string_{};
    String& string = string_.part;
    GeneratedModel* construct{};
    u32 value{};
    if (!allocateCanonicalSlot) {
        value = 0u;
        construct = nullptr;
    }
    else {
        exe::NativeString_Assign(advance(&string, 8), kText_StoredQuad);
        construct = exe::GeneratedModel_Construct(allocateCanonicalSlot, advance(&string, 8));
        value = 1u;
    }
    if (value & 1) advance(&string, 8)->destroy();
    auto* allocationContextEntry = exe::MeshObject_AllocationContextEntry();
    Geometry* construct2{};
    if (!allocationContextEntry) {
        construct2 = nullptr;
    }
    else {
        construct2 = exe::MeshObject_Construct(allocationContextEntry);
    }
    string.construct(pointer<char>(kText_pf43_mvfm));
    auto* result = callVirtual<Object_32*>(g_F8D394.get(), 14, {&string});
    string.destroy();
    auto* result2 = callVirtual<Object_33*>(g_F8D394.get(), 23, {4, 1, result});
    const s32 global_CE2220 = g_CE2220;
    if (call<s32>(u32(global_CE2220), 0, {advance(result, 4)}) == 0) callVirtual(result, 0);
    exe::Geometry_SetVertexStream(construct2, 0, result2);
    if (call<s32>(u32(global_CE2220), 0, {advance(result2, 4)}) == 0) callVirtual(result2, 0);
    auto* result3 = callVirtual<Object_34*>(result2, 4, {0, 0, 0});
    result3->field_0 = -5.5e+02f;
    result3->field_4 = 0.0f;
    result3->field_8 = 5.5e+02f;
    result3->field_C = 5.5e+02f;
    result3->field_10 = 0.0f;
    result3->field_14 = 5.5e+02f;
    result3->field_18 = -5.5e+02f;
    result3->field_1C = 0.0f;
    result3->field_20 = -5.5e+02f;
    result3->field_24 = 5.5e+02f;
    result3->field_28 = 0.0f;
    result3->field_2C = -5.5e+02f;
    auto* create = exe::DrawSection_Create();
    string.construct(pointer<char>(kText_map_cmd_building_mshd));
    auto* forEffectName = exe::Material_CreateForEffectName(&string);
    string.destroy();
    create->primitiveType = 5;
    create->adoptedSubstreams = 4;
    create->depth = 2;
    callVirtual(result2, 5);
    exe::DrawSection_SetMaterial(create, forEffectName);
    if (call<s32>(u32(global_CE2220), 0, {advance(forEffectName, 4)}) == 0) callVirtual(forEffectName, 0);
    exe::DrawSection_RebuildVertexLayout(create, construct2);
    exe::Geometry_AppendDrawSection(construct2, create);
    if (call<s32>(u32(global_CE2220), 0, {&create->references}) == 0) callVirtual(create, 0 /* InvokeDeletingDestructor */);
    exe::GeneratedModel_SetGeometry(construct, 0, construct2, -1.0f, -1.0f);
    if (call<s32>(u32(global_CE2220), 0, {&construct2->field_4}) == 0) callVirtual(construct2, 0);
    (*allocate2).address = addressOf(construct);
    return allocate2;
}

// 5A2650
void HudMapScreen_SetSpeakingUnit(HudMapScreen* self, u32 arg1, u32 arg2, s32 arg3) {
    if (g_E188A8->field_19C4 == 0) {
        if (arg1 != 0u) arg2 = arg1;
        self->selectedUnit = arg2;
        self->selectedValue = g_F876A4;
        return;
    }
    if (arg1 != 0u) arg2 = arg1;
    auto* unitIcon = exe::HudMapScreen_FindUnitIcon(self, arg2);
    if (!unitIcon) {
        const u32 global_E188D8 = g_E188D8;
        if (global_E188D8 != 0u) exe::HudMapScreen_FindUnitIcon(self, global_E188D8);
        return;
    }
    auto* object = as<Object_37>(advance(unitIcon, 72));
    auto* object2 = object;
    s32 value = 0;
    do {
        if (object2->field_0 != 0) return;
        ++value;
        object2 = advance(object2, 4);
    } while (value < 7);
    s32 value2 = 7;
    for (;;) {
        object->field_0 = exe::GuiWidget_CloneSubtree(self->guiWidget_A0, 0);
        object = advance(object, 4);
        const s32 value3 = value2 - 1;
        if (value2 == 1) break;
        value2 = value3;
    }
    const float x = u8(arg3) == 0 ? 0.0f : 1.0f;
    unitIcon->field_74 = x + g_F876A4;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_HudMapScreen_IsUnitShownAtZoom), "auto_menu", "HudMapScreen_IsUnitShownAtZoom", GAME_MEMBER(HudMapScreen_IsUnitShownAtZoom)},
    {EXE_ROW(fn::menu::HudMapLayer_Destruct), "auto_menu", "HudMapLayer_Destruct", GAME_MEMBER(HudMapLayer_Destruct)},
    {EXE_ROW(fn::menu::fn_59E0C0), "auto_menu", "function_59E0C0", GAME_STDCALL(function_59E0C0)},
    {EXE_ROW(fn::menu::TMPL_PointerArray_PushBack), "auto_menu", "TMPL_PointerArray_PushBack", GAME_MEMBER(TMPL_PointerArray_PushBack)},
    {EXE_ROW(fn::hud::BSP_HudMapScreen_PickNearestUnit), "auto_menu", "HudMapScreen_PickNearestUnit", GAME_MEMBER(HudMapScreen_PickNearestUnit)},
    {EXE_ROW(fn::menu::fn_5A1800), "auto_menu", "function_5A1800", GAME_MEMBER(function_5A1800)},
    {EXE_ROW(fn::models::BSP_HudMap_CreateAlphaBlendModel), "auto_menu", "HudMap_CreateAlphaBlendModel", GAME_REGISTERS(HudMap_CreateAlphaBlendModel)},
    {EXE_ROW(fn::hud::BSP_HudMapIcon_StartBlink), "auto_menu", "HudMapIcon_StartBlink", GAME_MEMBER(HudMapIcon_StartBlink)},
    {EXE_ROW(fn::hud::BSP_HudMapScreen_FindUnitIcon), "auto_menu", "HudMapScreen_FindUnitIcon", GAME_MEMBER(HudMapScreen_FindUnitIcon)},
    {EXE_ROW(fn::models::BSP_HudMap_CreateBuildingQuadModel), "auto_menu", "HudMap_CreateBuildingQuadModel", GAME_STDCALL(HudMap_CreateBuildingQuadModel)},
    {EXE_ROW(fn::weapons::BSP_HudMapScreen_SetSpeakingUnit), "auto_menu", "HudMapScreen_SetSpeakingUnit", GAME_MEMBER(HudMapScreen_SetSpeakingUnit)},
};
extern "C" const x32::Fn k3a_0059D940 = GAME_MEMBER(HudMapScreen_IsUnitShownAtZoom); extern "C" void k3_0059D940(x32::Cpu& c) { k3a_0059D940(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005A1310 = GAME_MEMBER(HudMapScreen_PickNearestUnit); extern "C" void k3_005A1310(x32::Cpu& c) { k3a_005A1310(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005A1B40 = GAME_REGISTERS(HudMap_CreateAlphaBlendModel); extern "C" void k3_005A1B40(x32::Cpu& c) { k3a_005A1B40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005A21E0 = GAME_MEMBER(HudMapIcon_StartBlink); extern "C" void k3_005A21E0(x32::Cpu& c) { k3a_005A21E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005A22D0 = GAME_MEMBER(HudMapScreen_FindUnitIcon); extern "C" void k3_005A22D0(x32::Cpu& c) { k3a_005A22D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005A2340 = GAME_STDCALL(HudMap_CreateBuildingQuadModel); extern "C" void k3_005A2340(x32::Cpu& c) { k3a_005A2340(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005A2650 = GAME_MEMBER(HudMapScreen_SetSpeakingUnit); extern "C" void k3_005A2650(x32::Cpu& c) { k3a_005A2650(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005A1800 = GAME_MEMBER(function_5A1800); extern "C" void k3_005A1800(x32::Cpu& c) { k3a_005A1800(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
