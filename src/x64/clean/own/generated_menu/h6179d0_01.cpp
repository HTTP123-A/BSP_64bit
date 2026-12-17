// by hand: fix_menu, 15.12.2026; the judge: weak
#include "h6179d0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h6179d0 {
namespace {
// 6179D0
// to polish: long
void HudPowerupCarousel_RebuildSlots(HudPowerupCarousel* self) {
    self->field_3F = 1;
    auto* child_100 = g_E198C4->field_BC->field_100.get();
    Object_2 local{};
    local.hudPowerupCarousel_4.address = addressOf(self);
    callVirtual(child_100, 13, {0});
    callVirtual(g_E198C4->field_BC->field_104.get(), 13, {0});
    auto* child_C0 = g_E198C4->field_C0.get();
    String string{};
    String string2{};
    String string3{};
    String string4{};
    String string5{};
    String string6{};
    String string7{};
    s32 length2{};
    char* characters{};
    if (self->field_3C == 0) {
        child_C0->guiWidget_21C.address = child_C0->guiWidget_28.address;
        auto* child_C02 = g_E198C4->field_C0.get();
        child_C02->guiWidget_220.address = child_C02->guiWidget_48.address;
        local.field_0 = 1;
        s32 value = 56;
        do {
            auto* child_C03 = g_E198C4->field_C0.get();
            at<s32>(child_C03, value + -16) = at<s32>(child_C03, value + -12);
            auto* child_C04 = g_E198C4->field_C0.get();
            at<s32>(child_C04, value + 64) = at<s32>(child_C04, value + 68);
            auto* child_C05 = g_E198C4->field_C0.get();
            at<s32>(child_C05, value + 16) = at<s32>(child_C05, value + 20);
            string.length = 0;
            string.characters.address = 0;
            exe::NativeString_Resize(&string, 8, 1);
            auto* characters2 = string.characters.get();
            const s32 length3 = string.length;
            if (characters2) std::memcpy(characters2, pointer<void>(kText_Section), u32(length3 + 1));
            exe::NativeString_Concat(exe::NativeString_ConstructPrefixedHeader(&string6, kText_circle_full, 0, exe::NativeString_FromInt(&string7, local.field_0 - 1)), &string5, &string);
            string6.destroy();
            string7.destroy();
            if (characters2) exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(0), characters2, length3 + 1, 1);
            callVirtual(pointer<void>(at<s32>(g_E198C4->field_C0, value)), 13, {0});
            auto* childByName = exe::GuiWidget_FindChildByName(at<s32>(g_E198C4->field_C0, value + -16), &string5, 1);
            at<s32>(g_E198C4->field_C0, value) = addressOf(childByName);
            callVirtual(pointer<void>(at<s32>(g_E198C4->field_C0, value)), 13, {1});
            callVirtual(pointer<void>(at<s32>(g_E198C4->field_C0, value)), 19, {0.5f});
            string5.destroy();
            ++local.field_0;
            value += 4;
        } while (value < 68);
        auto* cloneSubtree = exe::GuiWidget_CloneSubtree(g_E198C4->field_BC->guiWidget_138, 0);
        g_E198C4->field_C0->guiWidget_34.address = addressOf(cloneSubtree);
        callVirtual(g_E198C4->field_C0->guiWidget_34.get(), 13 /* SetVisible */, {1});
        string.construct(pointer<char>(kText_icon_L_Icon));
        auto* childByName2 = exe::GuiWidget_FindChildByName(g_E198C4->field_C0->guiWidget_34, &string, 1);
        g_E198C4->field_C0->guiWidget_54.address = addressOf(childByName2);
        string.destroy();
        string.construct(pointer<char>(kText_number_Text));
        callVirtual(exe::GuiWidget_FindChildByName(g_E198C4->field_C0->guiWidget_54, &string, 1), 13 /* SetVisible */, {0});
        string.destroy();
        callVirtual(g_E198C4->field_C0->guiWidget_54.get(), 34, {3, 0, 1.0f});
        const s32 result = callVirtual<s32>(g_E198C4->field_C0->guiWidget_54.get(), 38);
        auto* object_4 = g_E198C4.get();
        const s32 value2 = s16(result);
        auto* child_C06 = object_4->field_C0.get();
        for (s32 i = value2; u32(i) < u32(child_C06->field_1C8 + value2); ++i) {
            local.field_0 = i;
            string.length = i;
            auto* subscript = exe::STL_Map_Subscript(&child_C06->field_1C0, &local);
            auto* subscript2 = as<Ref<Object_11>>(exe::STL_Map_Subscript(&g_E198C4->field_C0->field_1C0, &string));
            auto* guiWidget_54 = g_E198C4->field_C0->guiWidget_54.get();
            exe::GuiIcon_AddState(guiWidget_54, (*subscript2)->field_D0, *subscript + 212);
            object_4 = g_E198C4.get();
            child_C06 = object_4->field_C0.get();
        }
        auto* child_C07 = object_4->field_C0.get();
        auto* child_4 = child_C07->field_144.field_4.get();
        auto* hudPowerupCarousel_4 = local.hudPowerupCarousel_4.get();
        const u32 value_4 = hudPowerupCarousel_4->field_4;
        auto* object = &child_C07->field_144;
        if (!child_4 || value_4 >= u32(object->field_8 - s32(addressOf(child_4)) >> 2)) object_4 = g_E198C4.get();
        void* p = &object_4->field_C0->field_1B4;
        s32* p2 = pointer<s32>(object_4->field_C0->guiWidget_54->table + 136);
        auto* subscript3 = exe::STL_StringMapCI_Subscript(p, object->field_4.get()[s32(value_4)]->field_4);
        call(u32(*p2), g_E198C4->field_C0->guiWidget_54, {*subscript3, 0, 1.0f});
        string.construct(pointer<char>(kText_circle_HL_Icon));
        auto* childByName3 = exe::GuiWidget_FindChildByName(g_E198C4->field_C0->guiWidget_34, &string, 1);
        g_E198C4->field_C0->guiWidget_84.address = addressOf(childByName3);
        string.destroy();
        callVirtual(g_E198C4->field_C0->guiWidget_84.get(), 13 /* SetVisible */, {0});
        string.construct(pointer<char>(kText_circle_small_01_Group));
        callVirtual(exe::GuiWidget_FindChildByName(g_E198C4->field_C0->guiWidget_34, &string, 1), 13 /* SetVisible */, {0});
        string.destroy();
        string.construct(pointer<char>(kText_circle_small_02_Group));
        callVirtual(exe::GuiWidget_FindChildByName(g_E198C4->field_C0->guiWidget_34, &string, 1), 13 /* SetVisible */, {0});
        string.destroy();
        auto* object_42 = g_E198C4.get();
        auto* child_BC = object_42->field_BC.get();
        auto* guiWidget_542 = object_42->field_C0->guiWidget_54.get();
        string.length = bitsOf(child_BC->field_2A8 * 5.0f - child_BC->field_2A4);
        callVirtual(guiWidget_542, 17 /* SetRotate */, {string.length});
        auto* object_43 = g_E198C4.get();
        auto* child_BC2 = object_43->field_BC.get();
        auto* guiWidget_34 = object_43->field_C0->guiWidget_34.get();
        string.length = bitsOf(child_BC2->field_2A8 * 5.0f + child_BC2->field_2A4);
        callVirtual(guiWidget_34, 17 /* SetRotate */, {string.length});
        string2.construct(pointer<char>(kText_circle_full_3_Section));
        callVirtual(g_E198C4->field_C0->guiWidget_44.get(), 13 /* SetVisible */, {0});
        auto* childByName4 = exe::GuiWidget_FindChildByName(g_E198C4->field_C0->guiWidget_34, &string2, 1);
        g_E198C4->field_C0->guiWidget_44.address = addressOf(childByName4);
        callVirtual(g_E198C4->field_C0->guiWidget_44.get(), 13 /* SetVisible */, {1});
        callVirtual(g_E198C4->field_C0->guiWidget_44.get(), 19 /* SetAlpha */, {0.5f});
        exe::HudRadialIcon_SetLargeIconAlpha(g_E198C4->field_C0->guiWidget_34, 0);
        characters = string2.characters.get();
        hudPowerupCarousel_4->field_40 = 1.0f;
        if (!characters) return;
        length2 = string2.length;
    }
    else {
        child_C0->guiWidget_21C.address = child_C0->guiWidget_34.address;
        auto* child_C08 = g_E198C4->field_C0.get();
        child_C08->guiWidget_220.address = child_C08->guiWidget_54.address;
        local.field_0 = 3;
        s32 value3 = 68;
        do {
            auto* child_C09 = g_E198C4->field_C0.get();
            at<s32>(child_C09, value3 + -16) = at<s32>(child_C09, value3 + -20);
            auto* child_C010 = g_E198C4->field_C0.get();
            at<s32>(child_C010, value3 + 64) = at<s32>(child_C010, value3 + 60);
            auto* child_C011 = g_E198C4->field_C0.get();
            at<s32>(child_C011, value3 + 16) = at<s32>(child_C011, value3 + 12);
            string2.length = 0;
            string2.characters.address = 0;
            exe::NativeString_Resize(&string2, 8, 1);
            auto* characters3 = string2.characters.get();
            const s32 length4 = string2.length;
            if (characters3) std::memcpy(characters3, pointer<void>(kText_Section), u32(length4 + 1));
            exe::NativeString_Concat(exe::NativeString_ConstructPrefixedHeader(&string7, kText_circle_full, 0, exe::NativeString_FromInt(&string6, local.field_0)), &string5, &string2);
            string7.destroy();
            string6.destroy();
            if (characters3) exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(0), characters3, length4 + 1, 1);
            callVirtual(pointer<void>(at<s32>(g_E198C4->field_C0, value3)), 13, {0});
            auto* childByName5 = exe::GuiWidget_FindChildByName(at<s32>(g_E198C4->field_C0, value3 + -16), &string5, 1);
            at<s32>(g_E198C4->field_C0, value3) = addressOf(childByName5);
            callVirtual(pointer<void>(at<s32>(g_E198C4->field_C0, value3)), 13, {1});
            callVirtual(pointer<void>(at<s32>(g_E198C4->field_C0, value3)), 19, {0.5f});
            string5.destroy();
            --local.field_0;
            value3 -= 4;
        } while (value3 > 56);
        auto* cloneSubtree2 = exe::GuiWidget_CloneSubtree(g_E198C4->field_BC->guiWidget_138, 0);
        g_E198C4->field_C0->guiWidget_28.address = addressOf(cloneSubtree2);
        callVirtual(g_E198C4->field_C0->guiWidget_28.get(), 13 /* SetVisible */, {1});
        string2.construct(pointer<char>(kText_icon_L_Icon));
        auto* childByName6 = exe::GuiWidget_FindChildByName(g_E198C4->field_C0->guiWidget_28, &string2, 1);
        g_E198C4->field_C0->guiWidget_48.address = addressOf(childByName6);
        string2.destroy();
        string2.construct(pointer<char>(kText_number_Text));
        callVirtual(exe::GuiWidget_FindChildByName(g_E198C4->field_C0->guiWidget_48, &string2, 1), 13 /* SetVisible */, {0});
        string2.destroy();
        callVirtual(g_E198C4->field_C0->guiWidget_48.get(), 34, {3, 0, 1.0f});
        const s32 result2 = callVirtual<s32>(g_E198C4->field_C0->guiWidget_48.get(), 38);
        auto* object_44 = g_E198C4.get();
        const s32 value4 = s16(result2);
        auto* child_C012 = object_44->field_C0.get();
        for (s32 j = value4; u32(j) < u32(child_C012->field_1C8 + value4); ++j) {
            string.length = j;
            local.field_0 = j;
            auto* subscript4 = exe::STL_Map_Subscript(&child_C012->field_1C0, &string);
            auto* subscript5 = as<Ref<Object_13>>(exe::STL_Map_Subscript(&g_E198C4->field_C0->field_1C0, &local));
            auto* guiWidget_48 = g_E198C4->field_C0->guiWidget_48.get();
            exe::GuiIcon_AddState(guiWidget_48, (*subscript5)->field_D0, *subscript4 + 212);
            object_44 = g_E198C4.get();
            child_C012 = object_44->field_C0.get();
        }
        auto* child_C013 = object_44->field_C0.get();
        auto* child_42 = child_C013->field_144.field_4.get();
        auto* hudPowerupCarousel_42 = local.hudPowerupCarousel_4.get();
        const u32 value_42 = hudPowerupCarousel_42->field_4;
        auto* object2 = &child_C013->field_144;
        if (!child_42 || value_42 >= u32(object2->field_8 - s32(addressOf(child_42)) >> 2)) object_44 = g_E198C4.get();
        void* p3 = &object_44->field_C0->field_1B4;
        s32* p4 = pointer<s32>(object_44->field_C0->guiWidget_48->table + 136);
        auto* subscript6 = exe::STL_StringMapCI_Subscript(p3, object2->field_4.get()[s32(value_42)]->field_4);
        call(u32(*p4), g_E198C4->field_C0->guiWidget_48, {*subscript6, 0, 1.0f});
        string2.construct(pointer<char>(kText_circle_HL_Icon));
        auto* childByName7 = exe::GuiWidget_FindChildByName(g_E198C4->field_C0->guiWidget_28, &string2, 1);
        g_E198C4->field_C0->guiWidget_78.address = addressOf(childByName7);
        string2.destroy();
        callVirtual(g_E198C4->field_C0->guiWidget_78.get(), 13 /* SetVisible */, {0});
        string2.construct(pointer<char>(kText_circle_small_01_Group));
        callVirtual(exe::GuiWidget_FindChildByName(g_E198C4->field_C0->guiWidget_28, &string2, 1), 13 /* SetVisible */, {0});
        string2.destroy();
        string3.construct(pointer<char>(kText_circle_small_02_Group));
        callVirtual(exe::GuiWidget_FindChildByName(g_E198C4->field_C0->guiWidget_28, &string3, 1), 13 /* SetVisible */, {0});
        string3.destroy();
        auto* object_45 = g_E198C4.get();
        callVirtual(object_45->field_C0->guiWidget_48.get(), 17 /* SetRotate */, {-0.0f - object_45->field_BC->field_2A4});
        auto* object_46 = g_E198C4.get();
        callVirtual(object_46->field_C0->guiWidget_28.get(), 17 /* SetRotate */, {object_46->field_BC->field_2A4});
        string4.construct(pointer<char>(kText_circle_full_0_Section));
        callVirtual(g_E198C4->field_C0->guiWidget_38.get(), 13 /* SetVisible */, {0});
        auto* childByName8 = exe::GuiWidget_FindChildByName(g_E198C4->field_C0->guiWidget_28, &string4, 1);
        g_E198C4->field_C0->guiWidget_38.address = addressOf(childByName8);
        callVirtual(g_E198C4->field_C0->guiWidget_38.get(), 13 /* SetVisible */, {1});
        callVirtual(g_E198C4->field_C0->guiWidget_38.get(), 19 /* SetAlpha */, {0.5f});
        exe::HudRadialIcon_SetLargeIconAlpha(g_E198C4->field_C0->guiWidget_28, 0);
        characters = string4.characters.get();
        hudPowerupCarousel_42->field_40 = 1.0f;
        if (!characters) return;
        length2 = string4.length;
    }
    SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(length2 + 1);
    exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(sizedStoragePool), characters, sizedStoragePool, 1);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_HudPowerupCarousel_RebuildSlots), "auto_menu", "HudPowerupCarousel_RebuildSlots", GAME_MEMBER(HudPowerupCarousel_RebuildSlots)},
};
extern "C" const x32::Fn k3a_006179D0 = GAME_MEMBER(HudPowerupCarousel_RebuildSlots); extern "C" void k3_006179D0(x32::Cpu& c) { k3a_006179D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
