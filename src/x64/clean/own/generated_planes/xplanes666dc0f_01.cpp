// xplanes666dc0f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xplanes666dc0f_calls.h"

namespace game::xplanes666dc0f {
namespace {
// 666DC0
// to polish: 120 places without a name, block left with break, long
void HudSupportManager_BuildHangarLoadoutRing(HudSupportManager* self) {
    exe::HudSupportManager_ClearLoadoutIcons(self);
    if (callVirtual<bool>(self->field_2A0.get(), 6, {15}) && exe::function_951F10(self->field_2A0) != 0) {
        struct { String part; u8 rest[4]; } string_{};
        String& string = string_.part;
        s32 local3{};
        String string2{};
        if (!callVirtual<bool>(self->field_2A0.get(), 6, {16})) {
            const s32 cloneSubtree = exe::GuiWidget_CloneSubtree(at<s32>(self, s32(u32(self->field_314) * 4 + 0x108)), 0);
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
            GuiIcon* childByName{};
            s32 value{};
            if (self->field_334 == 0) {
                exe::NativeString_Assign(&string, kText_circle_HL_Icon);
                string2.characters.address = at<s32>(pointer<u8>(part<s32>(length_error_std->items_1, 3)), 0);
                string2.length = addressOf(length_error_std);
                auto* result = exe::function_659070(&string2);
                childByName = exe::GuiWidget_FindChildByName(*result, &string, 1);
                value = 1;
            }
            else {
                exe::NativeString_Assign(&string, kText_circle_HL_Icon);
                string2.characters.address = at<s32>(pointer<u8>(part<s32>(length_error_std->items_1, 3)), 0);
                string2.length = addressOf(length_error_std);
                auto* result2 = exe::function_659070(&string2);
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
        auto* child_2A0 = self->field_2A0.get();
        local3 = 1;
        if (exe::function_951F10(child_2A0) >= 1) {
            auto* length_error_std2 = &self->field_15C;
            s32 local32 = 1;
            float local{};
            float local2{};
            Vec3 place{};
            String string3{};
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
            GuiIcon* childByName2{};
            s32 local22{};
            float local6{};
            char* p11{};
            char* p12{};
            float local7{};
            float local8{};
            float local9{};
            Length_error_std* length2{};
            Length_error_std* length3{};
            SizedStoragePool* sizedStoragePool{};
            SizedStoragePool* sizedStoragePool2{};
            char* characters{};
            char* characters2{};
            SizedStoragePool* singleton{};
            SizedStoragePool* singleton2{};
            char* p13{};
            GuiWidget* result32{};
            GuiIcon* childByName3{};
            char* p16{};
            Vec3* p17{};
            s32 local33{};
            Ref<GuiWidget>* result3{};
            s32 value_314{};
            for (;;) {
                if (callVirtual<bool>(self->field_2A0.get(), 6, {16}) && local32 == 1) {
                    const s32 cloneSubtree2 = exe::GuiWidget_CloneSubtree(at<s32>(self, s32(u32(self->field_314) * 4 + 0x108)), 0);
                    char* p18 = pointer<char>(part<s32>(length_error_std2->items_1, 3));
                    local2 = floatOf(cloneSubtree2);
                    auto* result4 = exe::function_659BE0(p18, at<s32>(p18, 4), &local2);
                    exe::function_662FB0(length_error_std2, 1);
                    at<s32>(p18, 4) = addressOf(result4);
                    at<s32>(pointer<u8>(at<s32>(result4, 4)), 0) = addressOf(result4);
                    auto* record = exe::class_loadout_record(self->field_2A0, 1);
                    auto* resolveAndActivate = exe::DeviceClass_ResolveAndActivate(record->field_4->field_8->deviceClass_4, 0);
                    const s32 value_78 = resolveAndActivate->field_74->field_34->field_78;
                    auto* record2 = as<Object_15>(exe::class_loadout_record(self->field_2A0, 1));
                    auto* child_4 = record2->field_4.get();
                    auto* resolveAndActivate2 = exe::DeviceClass_ResolveAndActivate(child_4->field_8->deviceClass_4, addressOf(child_4) & 0xFFFFFF00u);
                    auto* child_34 = resolveAndActivate2->field_74->field_34.get();
                    local4.field_0 = child_34->field_80;
                    local4.field_4 = child_34->field_84;
                    local4.field_8 = child_34->field_88;
                    local4.field_C = child_34->field_8C;
                    exe::NativeString_Assign(&string9, kText_icon_s_Icon);
                    char* p19 = pointer<char>(part<s32>(length_error_std2->items_1, 3));
                    char* p20 = pointer<char>(at<s32>(p19, 0));
                    checked::checkIterator(p20 != p19);
                    exe::GuiIcon_AddState(exe::GuiWidget_FindChildByName(at<s32>(p20, 8), &string9, 1), value_78, &local4);
                    string9.destroy();
                    exe::NativeString_Assign(&string13, kText_icon_s_Icon);
                    char* p21 = pointer<char>(part<s32>(length_error_std2->items_1, 3));
                    char* p22 = pointer<char>(at<s32>(p21, 0));
                    checked::checkIterator(p22 != p21);
                    callVirtual(exe::GuiWidget_FindChildByName(at<s32>(p22, 8), &string13, 1), 34 /* SelectState */, {1, 0, 1.0f});
                    string13.destroy();
                    exe::NativeString_Assign(&string8, kText_circle_HL_Icon);
                    char* p23 = pointer<char>(part<s32>(length_error_std2->items_1, 3));
                    char* p24 = pointer<char>(at<s32>(p23, 0));
                    checked::checkIterator(p24 != p23);
                    callVirtual(exe::GuiWidget_FindChildByName(at<s32>(p24, 8), &string8, 1), 19 /* SetAlpha */, {0});
                    string8.destroy();
                    exe::NativeString_Assign(&string10, kText_circle_s_Icon);
                    char* p25 = pointer<char>(part<s32>(length_error_std2->items_1, 3));
                    char* p26 = pointer<char>(at<s32>(p25, 0));
                    checked::checkIterator(p26 != p25);
                    callVirtual(exe::GuiWidget_FindChildByName(at<s32>(p26, 8), &string10, 1), 19 /* SetAlpha */, {0});
                    string10.destroy();
                    exe::NativeString_Assign(&string15, kText_icon_s_Icon);
                    char* p27 = pointer<char>(part<s32>(length_error_std2->items_1, 3));
                    char* p28 = pointer<char>(at<s32>(p27, 0));
                    checked::checkIterator(p28 != p27);
                    callVirtual(exe::GuiWidget_FindChildByName(at<s32>(p28, 8), &string15, 1), 19 /* SetAlpha */, {0});
                    string15.destroy();
                    do {
                        if (self->field_334 == 1) {
                            exe::NativeString_Assign(&string12, kText_circle_HL_Icon);
                            p13 = pointer<char>(part<s32>(length_error_std2->items_1, 3));
                            p16 = pointer<char>(at<s32>(p13, 0));
                            checked::checkIterator(p16 != p13);
                            callVirtual(exe::GuiWidget_FindChildByName(at<s32>(p16, 8), &string12, 1), 13 /* SetVisible */, {1});
                            characters = string12.characters.get();
                            if (!characters) break;
                            length2 = pointer<Length_error_std>(string12.length);
                        }
                        else {
                            exe::NativeString_Assign(&string14, kText_circle_HL_Icon);
                            p11 = pointer<char>(part<s32>(length_error_std2->items_1, 3));
                            p12 = pointer<char>(at<s32>(p11, 0));
                            checked::checkIterator(p12 != p11);
                            callVirtual(exe::GuiWidget_FindChildByName(at<s32>(p12, 8), &string14, 1), 13 /* SetVisible */, {0});
                            characters = string14.characters.get();
                            if (!characters) break;
                            length2 = pointer<Length_error_std>(string14.length);
                        }
                        sizedStoragePool = as<SizedStoragePool>(length2->items_1);
                        singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
                        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
                    } while (false);
                    char* p29 = pointer<char>(part<s32>(length_error_std2->items_1, 3));
                    char* p30 = pointer<char>(at<s32>(p29, 0));
                    checked::checkIterator(p30 != p29);
                    callVirtual(pointer<void>(at<s32>(p30, 8)), 13, {1});
                }
                else {
                    auto* child_2A02 = self->field_2A0.get();
                    local2 = floatOf(local32);
                    if (callVirtual<bool>(child_2A02, 6, {16})) local2 = floatOf(local32 - 1);
                    const s32 cloneSubtree3 = exe::GuiWidget_CloneSubtree(at<s32>(self, self->field_314 * 4 + 280), 0);
                    char* p31 = pointer<char>(part<s32>(length_error_std2->items_1, 3));
                    char* p32 = pointer<char>(at<s32>(p31, 4));
                    local = floatOf(cloneSubtree3);
                    auto* result5 = exe::function_659BE0(p31, p32, &local);
                    exe::function_662FB0(length_error_std2, 1);
                    at<s32>(p31, 4) = addressOf(result5);
                    at<s32>(pointer<u8>(at<s32>(result5, 4)), 0) = addressOf(result5);
                    char* p14 = pointer<char>(part<s32>(length_error_std2->items_1, 3));
                    char* p15 = pointer<char>(at<s32>(p14, 4));
                    string.characters.address = addressOf(p14);
                    string.length = addressOf(length_error_std2);
                    string.characters.address = addressOf(p15);
                    checked::checkIterator(addressOf(p15) != at<u32>(length_error_std2, 4));
                    auto* record3 = as<Object_18>(exe::class_loadout_record(self->field_2A0, local3));
                    auto* resolveAndActivate3 = exe::DeviceClass_ResolveAndActivate(record3->field_4->field_8->deviceClass_4, 0);
                    const s32 value_782 = resolveAndActivate3->field_74->field_34->field_78;
                    auto* record4 = as<Object_21>(exe::class_loadout_record(self->field_2A0, local3));
                    auto* resolveAndActivate4 = exe::DeviceClass_ResolveAndActivate(record4->field_4->field_8->deviceClass_4, 0);
                    auto* child_342 = resolveAndActivate4->field_74->field_34.get();
                    local5.field_0 = child_342->field_80;
                    local5.field_4 = child_342->field_84;
                    local5.field_8 = child_342->field_88;
                    local5.field_C = child_342->field_8C;
                    string4.construct(pointer<char>(kText_icon_s_Icon));
                    checked::checkIterator(addressOf(p15) != at<u32>(u32(string.length), 4));
                    exe::GuiIcon_AddState(exe::GuiWidget_FindChildByName(at<s32>(p15, 8), &string4, 1), value_782, &local5);
                    string4.destroy();
                    string3.construct(pointer<char>(kText_icon_s_Icon));
                    const u32 owner = u32(string.length);
                    checked::checkIterator(addressOf(p15) != at<u32>(owner, 4));
                    callVirtual(exe::GuiWidget_FindChildByName(at<s32>(p15, 8), &string3, 1), 34 /* SelectState */, {1, 0, 1.0f});
                    string3.destroy();
                    do {
                        exe::GuiWidget_GetResolvedPosition(at<s32>(self, s32(u32(self->field_314) * 4 + 0x108)), &place);
                        value_314 = self->field_314;
                        if (value_314 == 0) {
                            local = floatOf(s32(bitsOf(local2)) - 1);
                            place2.z = place.z;
                            local = float(s32(bitsOf(local)));
                            local6 = local;
                            local = self->field_290 * local6 + place.x;
                            at<float>(&string, 8) = local6 * self->field_294 + place.y;
                            place2.x = local;
                            place2.y = at<float>(&string, 8);
                            checked::checkIterator(addressOf(p15) != at<u32>(owner, 4));
                            result32 = pointer<GuiWidget>(at<s32>(p15, 8));
                            p17 = &place2;
                        }
                        else if (value_314 == 1) {
                            at<s32>(&string, 8) = s32(bitsOf(local2)) - 1;
                            place4.z = place.z;
                            local = float(at<s32>(&string, 8));
                            local7 = local;
                            place4.x = 0.045f * local7 + place.x;
                            place4.y = local7 * 0.019f + place.y;
                            checked::checkIterator(addressOf(p15) != at<u32>(owner, 4));
                            result32 = pointer<GuiWidget>(at<s32>(p15, 8));
                            p17 = &place4;
                        }
                        else if (value_314 == 2) {
                            at<s32>(&string, 8) = s32(bitsOf(local2)) - 1;
                            place5.z = place.z;
                            local = float(at<s32>(&string, 8));
                            local8 = local;
                            place5.x = 0.045f * local8 + place.x;
                            place5.y = place.y - local8 * 0.019f;
                            checked::checkIterator(addressOf(p15) != at<u32>(owner, 4));
                            result32 = pointer<GuiWidget>(at<s32>(p15, 8));
                            p17 = &place5;
                        }
                        else {
                            if (value_314 != 3) break;
                            at<s32>(&string, 8) = s32(bitsOf(local2)) - 1;
                            place3.z = place.z;
                            local = float(at<s32>(&string, 8));
                            local9 = local;
                            at<float>(&string, 8) = self->field_290 * local9 + place.x;
                            local = place.y - local9 * self->field_294;
                            place3.x = at<float>(&string, 8);
                            place3.y = local;
                            result3 = exe::function_659070(&string);
                            result32 = (*result3).get();
                            p17 = &place3;
                        }
                        exe::GuiWidget_SetResolvedPosition(result32, p17);
                    } while (false);
                    do {
                        checked::checkIterator(addressOf(p15) != at<u32>(owner, 4));
                        callVirtual(pointer<void>(at<s32>(p15, 8)), 13, {1});
                        if (!callVirtual<bool>(self->field_2A0.get(), 6, {16})) {
                            exe::NativeString_Assign(&string2, kText_circle_HL_Icon);
                            checked::checkIterator(addressOf(p15) != at<u32>(owner, 4));
                            childByName2 = exe::GuiWidget_FindChildByName(at<s32>(p15, 8), &string2, 1);
                            local22 = bitsOf(local2);
                            callVirtual(childByName2, 13 /* SetVisible */, {(local22 & 0xFFFFFF00u) | (local22 == self->field_334)});
                            characters2 = string2.characters.get();
                            if (!characters2) break;
                            length3 = pointer<Length_error_std>(string2.length);
                        }
                        else {
                            exe::NativeString_Assign(&string11, kText_circle_HL_Icon);
                            checked::checkIterator(addressOf(p15) != at<u32>(owner, 4));
                            childByName3 = exe::GuiWidget_FindChildByName(at<s32>(p15, 8), &string11, 1);
                            local33 = local3;
                            callVirtual(childByName3, 13 /* SetVisible */, {(local33 & 0xFFFFFF00u) | (local33 == self->field_334)});
                            characters2 = string11.characters.get();
                            if (!characters2) break;
                            length3 = pointer<Length_error_std>(string11.length);
                        }
                        sizedStoragePool2 = as<SizedStoragePool>(length3->items_1);
                        singleton2 = exe::SizedStoragePool_GetSingleton(sizedStoragePool2);
                        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, sizedStoragePool2, 1);
                    } while (false);
                    string5.construct(pointer<char>(kText_circle_HL_Icon));
                    checked::checkIterator(addressOf(p15) != at<u32>(owner, 4));
                    callVirtual(exe::GuiWidget_FindChildByName(at<s32>(p15, 8), &string5, 1), 19 /* SetAlpha */, {0});
                    string5.destroy();
                    string7.construct(pointer<char>(kText_circle_s_Icon));
                    checked::checkIterator(addressOf(p15) != at<u32>(owner, 4));
                    callVirtual(exe::GuiWidget_FindChildByName(at<s32>(p15, 8), &string7, 1), 19 /* SetAlpha */, {0});
                    string7.destroy();
                    string6.construct(pointer<char>(kText_icon_s_Icon));
                    checked::checkIterator(addressOf(p15) != at<u32>(owner, 4));
                    callVirtual(exe::GuiWidget_FindChildByName(at<s32>(p15, 8), &string6, 1), 19 /* SetAlpha */, {0});
                    string6.destroy();
                }
                auto* child_2A03 = self->field_2A0.get();
                const s32 value2 = local3 + 1;
                local3 = value2;
                if (value2 > exe::function_951F10(child_2A03)) break;
                local32 = local3;
            }
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_HudSupportManager_BuildHangarLoadoutRing), "auto_planes", "HudSupportManager_BuildHangarLoadoutRing", GAME_MEMBER(HudSupportManager_BuildHangarLoadoutRing)},
};
const bool installed = install(rows);
}  // namespace
}
