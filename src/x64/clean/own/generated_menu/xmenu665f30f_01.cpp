// xmenu665f30f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu665f30f_calls.h"

namespace game::xmenu665f30f {
namespace {
// 665F30
// to polish: 109 places without a name, block left with break, long
void HudSupportManager_BuildLoadoutRing(HudSupportManager* self) {
    exe::HudSupportManager_ClearLoadoutIcons(self);
    if (callVirtual<bool>(self->field_3A4.get(), 6, {15}) && exe::function_951F10(self->field_3A4) != 0) {
        String string{};
        s32 local3{};
        String string3{};
        if (!callVirtual<bool>(self->field_3A4.get(), 6, {16})) {
            const s32 cloneSubtree = exe::GuiWidget_CloneSubtree(*advance(&self->guiWidget_108[0], s32(u32(self->field_314) * 4)), 0);
            auto* length_error_std = &self->field_15C;
            local3 = cloneSubtree;
            exe::STL_List_PushBack(length_error_std, &local3);
            exe::NativeString_Assign(&string, kText_icon_s_Icon);
            char* p = pointer<char>(part<s32>(length_error_std->items_1, 3));
            char* p2 = pointer<char>(at<s32>(p, 0));
            checked::checkIterator(p2 != p);
            callVirtual(exe::GuiWidget_FindChildByName(at<s32>(p2, 8), &string, 1), 34 /* SelectState */, {0, 0, 1.0f});
            string.destroy();
            exe::NativeString_Assign(&string, kText_circle_HL_Icon);
            char* p3 = pointer<char>(part<s32>(length_error_std->items_1, 3));
            char* p4 = pointer<char>(at<s32>(p3, 0));
            checked::checkIterator(p4 != p3);
            callVirtual(exe::GuiWidget_FindChildByName(at<s32>(p4, 8), &string, 1), 19 /* SetAlpha */, {0});
            string.destroy();
            exe::NativeString_Assign(&string, kText_circle_s_Icon);
            char* p5 = pointer<char>(part<s32>(length_error_std->items_1, 3));
            char* p6 = pointer<char>(at<s32>(p5, 0));
            checked::checkIterator(p6 != p5);
            callVirtual(exe::GuiWidget_FindChildByName(at<s32>(p6, 8), &string, 1), 19 /* SetAlpha */, {0});
            string.destroy();
            exe::NativeString_Assign(&string, kText_icon_s_Icon);
            char* p7 = pointer<char>(part<s32>(length_error_std->items_1, 3));
            char* p8 = pointer<char>(at<s32>(p7, 0));
            checked::checkIterator(p8 != p7);
            callVirtual(exe::GuiWidget_FindChildByName(at<s32>(p8, 8), &string, 1), 19 /* SetAlpha */, {0});
            string.destroy();
            s32 value{};
            GuiIcon* childByName{};
            if (self->field_334 == 0) {
                exe::NativeString_Assign(&string, kText_circle_HL_Icon);
                string3.characters.address = at<s32>(pointer<u8>(part<s32>(length_error_std->items_1, 3)), 0);
                string3.length = addressOf(length_error_std);
                auto* result = exe::function_659070(&string3);
                childByName = exe::GuiWidget_FindChildByName(*result, &string, 1);
                value = 1;
            }
            else {
                exe::NativeString_Assign(&string, kText_circle_HL_Icon);
                string3.characters.address = at<s32>(pointer<u8>(part<s32>(length_error_std->items_1, 3)), 0);
                string3.length = addressOf(length_error_std);
                auto* result2 = exe::function_659070(&string3);
                childByName = exe::GuiWidget_FindChildByName(*result2, &string, 1);
                value = 0;
            }
            callVirtual(childByName, 13 /* SetVisible */, {value});
            string.destroy();
            char* p9 = pointer<char>(part<s32>(length_error_std->items_1, 3));
            char* p10 = pointer<char>(at<s32>(p9, 0));
            checked::checkIterator(p10 != p9);
            callVirtual(pointer<void>(at<s32>(p10, 8)), 13, {1});
        }
        auto* child_3A4 = self->field_3A4.get();
        local3 = 1;
        if (exe::function_951F10(child_3A4) >= 1) {
            auto* length_error_std2 = &self->field_15C;
            s32 local32 = 1;
            float local{};
            float local2{};
            String string2{};
            Vec3 place{};
            String string4{};
            String string5{};
            String string6{};
            String string7{};
            String string8{};
            String string9{};
            String string10{};
            String string11{};
            String string12{};
            String string13{};
            String string14{};
            String string15{};
            Vec3 place2{};
            Vec3 place3{};
            Vec3 place4{};
            Vec3 place5{};
            Object_5 local4{};
            Object_5 local5{};
            SizedStoragePool* sizedStoragePool{};
            char* p11{};
            Object_9* resolveAndActivate{};
            char* p12{};
            s32 cloneSubtree2{};
            char* p13{};
            char* characters{};
            char* p14{};
            char* p15{};
            SizedStoragePool* singleton{};
            char* result3{};
            char* p16{};
            Object_9* resolveAndActivate2{};
            char* p17{};
            char* p18{};
            char* p19{};
            char* p20{};
            char* result4{};
            Length_error_std* length2{};
            char* p21{};
            Object_10* child_4{};
            Object_12* child_34{};
            Object_14* record2{};
            SizedStoragePool* sizedStoragePool2{};
            s32 value_314{};
            char* p22{};
            s32 value_78{};
            Ref<GuiWidget>* result5{};
            GuiIcon* childByName2{};
            char* characters2{};
            Object_15* record3{};
            char* p23{};
            char* p24{};
            GuiWidget* result52{};
            SizedStoragePool* singleton2{};
            char* p26{};
            char* p25{};
            Vec3* p27{};
            Object_8* child_3A42{};
            Object_9* resolveAndActivate3{};
            char* p28{};
            Object_9* resolveAndActivate4{};
            GuiIcon* childByName3{};
            char* p29{};
            char* p30{};
            s32 local33{};
            char* p31{};
            char* p32{};
            float local6{};
            char* p33{};
            Object_16* record4{};
            float local7{};
            float local8{};
            float local9{};
            Object_17* child_42{};
            Object_12* child_342{};
            s32 value_782{};
            s32 cloneSubtree3{};
            Object_11* record{};
            Length_error_std* length3{};
            for (;;) {
                do {
                    if (callVirtual<bool>(self->field_3A4.get(), 6, {16}) && local32 == 1) {
                        cloneSubtree3 = exe::GuiWidget_CloneSubtree(*advance(&self->guiWidget_108[0], s32(u32(self->field_314) * 4)), 0);
                        p11 = pointer<char>(part<s32>(length_error_std2->items_1, 3));
                        local = floatOf(cloneSubtree3);
                        result3 = exe::function_659BE0(p11, at<s32>(p11, 4), &local);
                        exe::function_662FB0(length_error_std2, 1);
                        at<s32>(p11, 4) = addressOf(result3);
                        at<s32>(pointer<u8>(at<s32>(result3, 4)), 0) = addressOf(result3);
                        record2 = exe::class_loadout_record(self->field_3A4, 1);
                        resolveAndActivate3 = exe::DeviceClass_ResolveAndActivate(record2->field_4->field_8->deviceClass_4, 0);
                        value_782 = resolveAndActivate3->field_74->field_34->field_78;
                        record = as<Object_11>(exe::class_loadout_record(self->field_3A4, 1));
                        child_4 = record->field_4.get();
                        resolveAndActivate2 = exe::DeviceClass_ResolveAndActivate(child_4->field_8->deviceClass_4, addressOf(child_4) & 0xFFFFFF00u);
                        child_34 = resolveAndActivate2->field_74->field_34.get();
                        local4.field_0 = child_34->field_80;
                        local4.field_4 = child_34->field_84;
                        local4.field_8 = child_34->field_88;
                        local4.field_C = child_34->field_8C;
                        exe::NativeString_Assign(&string10, kText_icon_s_Icon);
                        p29 = pointer<char>(part<s32>(length_error_std2->items_1, 3));
                        p32 = pointer<char>(at<s32>(p29, 0));
                        checked::checkIterator(p32 != p29);
                        exe::GuiIcon_AddState(exe::GuiWidget_FindChildByName(at<s32>(p32, 8), &string10, 1), value_782, &local4);
                        string10.destroy();
                        exe::NativeString_Assign(&string13, kText_icon_s_Icon);
                        p23 = pointer<char>(part<s32>(length_error_std2->items_1, 3));
                        p26 = pointer<char>(at<s32>(p23, 0));
                        checked::checkIterator(p26 != p23);
                        callVirtual(exe::GuiWidget_FindChildByName(at<s32>(p26, 8), &string13, 1), 34 /* SelectState */, {1, 0, 1.0f});
                        string13.destroy();
                        exe::NativeString_Assign(&string9, kText_circle_HL_Icon);
                        p21 = pointer<char>(part<s32>(length_error_std2->items_1, 3));
                        p22 = pointer<char>(at<s32>(p21, 0));
                        checked::checkIterator(p22 != p21);
                        callVirtual(exe::GuiWidget_FindChildByName(at<s32>(p22, 8), &string9, 1), 19 /* SetAlpha */, {0});
                        string9.destroy();
                        exe::NativeString_Assign(&string15, kText_circle_s_Icon);
                        p17 = pointer<char>(part<s32>(length_error_std2->items_1, 3));
                        p19 = pointer<char>(at<s32>(p17, 0));
                        checked::checkIterator(p19 != p17);
                        callVirtual(exe::GuiWidget_FindChildByName(at<s32>(p19, 8), &string15, 1), 19 /* SetAlpha */, {0});
                        string15.destroy();
                        exe::NativeString_Assign(&string12, kText_icon_s_Icon);
                        p13 = pointer<char>(part<s32>(length_error_std2->items_1, 3));
                        p15 = pointer<char>(at<s32>(p13, 0));
                        checked::checkIterator(p15 != p13);
                        callVirtual(exe::GuiWidget_FindChildByName(at<s32>(p15, 8), &string12, 1), 19 /* SetAlpha */, {0});
                        string12.destroy();
                        do {
                            if (self->field_334 == 1) {
                                exe::NativeString_Assign(&string14, kText_circle_HL_Icon);
                                p31 = pointer<char>(part<s32>(length_error_std2->items_1, 3));
                                p33 = pointer<char>(at<s32>(p31, 0));
                                checked::checkIterator(p33 != p31);
                                callVirtual(exe::GuiWidget_FindChildByName(at<s32>(p33, 8), &string14, 1), 13 /* SetVisible */, {1});
                                characters2 = string14.characters.get();
                                if (!characters2) break;
                                length2 = pointer<Length_error_std>(string14.length);
                            }
                            else {
                                exe::NativeString_Assign(&string11, kText_circle_HL_Icon);
                                p12 = pointer<char>(part<s32>(length_error_std2->items_1, 3));
                                p14 = pointer<char>(at<s32>(p12, 0));
                                checked::checkIterator(p14 != p12);
                                callVirtual(exe::GuiWidget_FindChildByName(at<s32>(p14, 8), &string11, 1), 13 /* SetVisible */, {0});
                                characters2 = string11.characters.get();
                                if (!characters2) break;
                                length2 = pointer<Length_error_std>(string11.length);
                            }
                            sizedStoragePool2 = as<SizedStoragePool>(length2->items_1);
                            singleton2 = exe::SizedStoragePool_GetSingleton(sizedStoragePool2);
                            exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, sizedStoragePool2, 1);
                        } while (false);
                        p28 = pointer<char>(part<s32>(length_error_std2->items_1, 3));
                        p30 = pointer<char>(at<s32>(p28, 0));
                        checked::checkIterator(p30 != p28);
                        callVirtual(pointer<void>(at<s32>(p30, 8)), 13, {1});
                        exe::NativeString_Assign(&string3, kText_circle_HL_Icon);
                        p18 = pointer<char>(part<s32>(length_error_std2->items_1, 3));
                        p20 = pointer<char>(at<s32>(p18, 0));
                        checked::checkIterator(p20 != p18);
                        childByName2 = exe::GuiWidget_FindChildByName(at<s32>(p20, 8), &string3, 1);
                        callVirtual(childByName2, 13 /* SetVisible */, {self->field_334 == 1});
                        characters = string3.characters.get();
                        if (!characters) break;
                        length3 = pointer<Length_error_std>(string3.length);
                    }
                    else {
                        child_3A42 = self->field_3A4.get();
                        local = floatOf(local32);
                        if (callVirtual<bool>(child_3A42, 6, {16})) local = floatOf(local32 - 1);
                        cloneSubtree2 = exe::GuiWidget_CloneSubtree(at<s32>(self, self->field_314 * 4 + 280), 0);
                        p16 = pointer<char>(part<s32>(length_error_std2->items_1, 3));
                        local2 = floatOf(cloneSubtree2);
                        result4 = exe::function_659BE0(p16, at<s32>(p16, 4), &local2);
                        exe::function_662FB0(length_error_std2, 1);
                        at<s32>(p16, 4) = addressOf(result4);
                        at<s32>(pointer<u8>(at<s32>(result4, 4)), 0) = addressOf(result4);
                        p24 = pointer<char>(part<s32>(length_error_std2->items_1, 3));
                        p25 = pointer<char>(at<s32>(p24, 4));
                        string2.characters.address = addressOf(p24);
                        string2.length = addressOf(length_error_std2);
                        string2.characters.address = addressOf(p25);
                        checked::checkIterator(addressOf(p25) != at<u32>(length_error_std2, 4));
                        record4 = as<Object_16>(exe::class_loadout_record(self->field_3A4, local3));
                        child_42 = record4->field_4.get();
                        resolveAndActivate = exe::DeviceClass_ResolveAndActivate(child_42->field_8->deviceClass_4, addressOf(child_42) & 0xFFFFFF00u);
                        value_78 = resolveAndActivate->field_74->field_34->field_78;
                        record3 = as<Object_15>(exe::class_loadout_record(self->field_3A4, local3));
                        resolveAndActivate4 = exe::DeviceClass_ResolveAndActivate(record3->field_4->field_8->deviceClass_4, 0);
                        child_342 = resolveAndActivate4->field_74->field_34.get();
                        local5.field_0 = child_342->field_80;
                        local5.field_4 = child_342->field_84;
                        local5.field_8 = child_342->field_88;
                        local5.field_C = child_342->field_8C;
                        string7.construct(pointer<char>(kText_icon_s_Icon));
                        checked::checkIterator(addressOf(p25) != at<u32>(length_error_std2, 4));
                        exe::GuiIcon_AddState(exe::GuiWidget_FindChildByName(at<s32>(p25, 8), &string7, 1), value_78, &local5);
                        string7.destroy();
                        string4.construct(pointer<char>(kText_icon_s_Icon));
                        checked::checkIterator(addressOf(p25) != at<u32>(length_error_std2, 4));
                        callVirtual(exe::GuiWidget_FindChildByName(at<s32>(p25, 8), &string4, 1), 34 /* SelectState */, {1, 0, 1.0f});
                        string4.destroy();
                        do {
                            exe::GuiWidget_GetResolvedPosition(*advance(&self->guiWidget_108[0], s32(u32(self->field_314) * 4)), &place);
                            value_314 = self->field_314;
                            if (value_314 == 0) {
                                local2 = floatOf(s32(bitsOf(local)) - 1);
                                local = float(s32(bitsOf(local2)));
                                place2.z = place.z;
                                local6 = local;
                                local2 = self->field_290 * local6 + place.x;
                                local = local6 * self->field_294 + place.y;
                                place2.x = local2;
                                place2.y = local;
                                checked::checkIterator(addressOf(p25) != at<u32>(length_error_std2, 4));
                                result52 = pointer<GuiWidget>(at<s32>(p25, 8));
                                p27 = &place2;
                            }
                            else if (value_314 == 1) {
                                local2 = floatOf(s32(bitsOf(local)) - 1);
                                place4.z = place.z;
                                local = float(s32(bitsOf(local2)));
                                local7 = local;
                                place4.x = 0.045f * local7 + place.x;
                                place4.y = local7 * 0.019f + place.y;
                                checked::checkIterator(addressOf(p25) != at<u32>(length_error_std2, 4));
                                result52 = pointer<GuiWidget>(at<s32>(p25, 8));
                                p27 = &place4;
                            }
                            else if (value_314 == 2) {
                                local2 = floatOf(s32(bitsOf(local)) - 1);
                                place5.z = place.z;
                                local = float(s32(bitsOf(local2)));
                                local8 = local;
                                place5.x = 0.045f * local8 + place.x;
                                place5.y = place.y - local8 * 0.019f;
                                checked::checkIterator(addressOf(p25) != at<u32>(length_error_std2, 4));
                                result52 = pointer<GuiWidget>(at<s32>(p25, 8));
                                p27 = &place5;
                            }
                            else {
                                if (value_314 != 3) break;
                                local2 = floatOf(s32(bitsOf(local)) - 1);
                                local = float(s32(bitsOf(local2)));
                                place3.z = place.z;
                                local9 = local;
                                local2 = self->field_290 * local9 + place.x;
                                local = place.y - local9 * self->field_294;
                                place3.x = local2;
                                place3.y = local;
                                result5 = exe::function_659070(&string2);
                                result52 = (*result5).get();
                                p27 = &place3;
                            }
                            exe::GuiWidget_SetResolvedPosition(result52, p27);
                        } while (false);
                        checked::checkIterator(addressOf(p25) != at<u32>(length_error_std2, 4));
                        callVirtual(pointer<void>(at<s32>(p25, 8)), 13, {1});
                        string6.construct(pointer<char>(kText_circle_HL_Icon));
                        checked::checkIterator(addressOf(p25) != at<u32>(length_error_std2, 4));
                        childByName3 = exe::GuiWidget_FindChildByName(at<s32>(p25, 8), &string6, 1);
                        local33 = local3;
                        callVirtual(childByName3, 13 /* SetVisible */, {(local33 & 0xFFFFFF00u) | (local33 == self->field_334)});
                        string6.destroy();
                        string8.construct(pointer<char>(kText_circle_HL_Icon));
                        checked::checkIterator(addressOf(p25) != at<u32>(length_error_std2, 4));
                        callVirtual(exe::GuiWidget_FindChildByName(at<s32>(p25, 8), &string8, 1), 19 /* SetAlpha */, {0});
                        string8.destroy();
                        string.construct(pointer<char>(kText_circle_s_Icon));
                        checked::checkIterator(addressOf(p25) != at<u32>(length_error_std2, 4));
                        callVirtual(exe::GuiWidget_FindChildByName(at<s32>(p25, 8), &string, 1), 19 /* SetAlpha */, {0});
                        string.destroy();
                        string5.construct(pointer<char>(kText_icon_s_Icon));
                        checked::checkIterator(addressOf(p25) != at<u32>(length_error_std2, 4));
                        callVirtual(exe::GuiWidget_FindChildByName(at<s32>(p25, 8), &string5, 1), 19 /* SetAlpha */, {0});
                        characters = string5.characters.get();
                        if (!characters) break;
                        length3 = pointer<Length_error_std>(string5.length);
                    }
                    sizedStoragePool = as<SizedStoragePool>(length3->items_1);
                    singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
                    exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
                } while (false);
                auto* child_3A43 = self->field_3A4.get();
                const s32 value2 = local3 + 1;
                local3 = value2;
                if (value2 > exe::function_951F10(child_3A43)) break;
                local32 = local3;
            }
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_HudSupportManager_BuildLoadoutRing), "auto_menu", "HudSupportManager_BuildLoadoutRing", GAME_MEMBER(HudSupportManager_BuildLoadoutRing)},
};
const bool installed = install(rows);
}  // namespace
}
