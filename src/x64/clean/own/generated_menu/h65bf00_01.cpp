// by hand: fix_menu, 15.12.2026; the judge: weak
#include "own/auto/checked_iterators.h"
#include "h65bf00_calls.h"

namespace game::h65bf00 {
namespace {
// 65BF00
// to polish: 66 places without a name, block left with break, long
void HudSupportManagerScreen_UpdateMapIcons(HudSupportManagerScreen* self) {
    auto* guiWidget_6C = self->icon.guiWidget_6C.get();
    Object_3 local{};
    if (self->field_5C == 0) {
        local.field_8 = 1;
    }
    else {
        local.field_8 = 0;
    }
    callVirtual(guiWidget_6C, 13 /* SetVisible */, {local.field_8});
    if (self->icon.field_220 != 0 && self->icon.field_221 == 0) return;
    if (self->icon.field_221 != 0) self->icon.field_221 = 0;
    const s32 effectiveGameMode = exe::Game_GetEffectiveGameMode(g_E188A8);
    Object_4 local2{};
    Object_4 local3{};
    Object_4 local4{};
    if (at<s32>(&self->icon, 656) != 0) {
        self->field_448 = self->icon.field_37C;
        self->field_44C = self->field_43C;
        self->icon.field_37C = 0;
        self->field_43C = 0;
        self->field_450 = self->field_440;
        self->field_440 = 0;
        self->field_454 = self->field_444;
        self->field_444 = 0;
        part<s32>(self->items_6C, 0) = 0;
        const u32 value = at<s32>(&self->icon, 812);
        self->icon.field_1DC = value;
        if (value == 0u) {
            if (effectiveGameMode == 4 || effectiveGameMode == 5 || effectiveGameMode == 6 || effectiveGameMode == 7) {
                callVirtual(pointer<void>(self->icon.field_0), 13, {0});
                return;
            }
            auto* object = &self->icon;
            s32 value2 = 4;
            for (;;) {
                callVirtual(pointer<void>(object->field_0), 13, {0});
                object = advance(object, 4);
                const s32 value3 = value2 - 1;
                if (value2 == 1) return;
                value2 = value3;
            }
        }
        if (effectiveGameMode == 4 || effectiveGameMode == 5 || effectiveGameMode == 6 || effectiveGameMode == 7) {
            callVirtual(pointer<void>(self->icon.field_0), 13, {1});
            const s32 value_0 = self->icon.field_0;
            local.field_8 = value_0;
            local.field_8 = bitsOf(0.6f);
            callVirtual(pointer<void>(value_0), 19, {local.field_8});
            const float x = floatOf(at<s32>(&self->icon, 808));
            const float x_0 = pointer<Object_7>(bitsOf(x))->field_0;
            checked::checkIterator(bitsOf(x_0) != bitsOf(x));
            const s32 value_02 = self->icon.field_0;
            Object_10* table = pointer<Object_10>(pointer<Object_9>(value_02)->table);
            const s32 value_03 = pointer<Object_7>(bitsOf(x_0))->field_8.field_0;
            local.field_8 = bitsOf(1.0f);
            local2.field_10.address = addressOf(table);
            Object_8* object2 = pointer<Object_8>(s32(bitsOf(x_0)) + 8);
            auto* entityPose_10 = object2->entityPose_10.get();
            const s32 unitIconFrame = exe::Hud_UnitIconFrame(self, value_03, object2->field_4, object2->field_8, object2->field_C, entityPose_10);
            call(u32(local2.field_10->field_88), value_02, {unitIconFrame, 0, local.field_8});
            return;
        }
        float x_02 = floatOf(at<s32>(pointer<u8>(at<s32>(&self->icon, 808)), 0));
        auto* object3 = as<Object_13>(advance(&self->icon, 804));
        if (u32(self->icon.field_208) >= value) self->icon.field_208 = value - 1;
        for (s32 i = 0; i < self->icon.field_208; ++i) {
            checked::checkIterator(bitsOf(x_02) != bitsOf(object3->field_4));
            x_02 = pointer<Object_7>(bitsOf(x_02))->field_0;
        }
        self->field_68.address = at<s32>(&self->icon, 616);
        checked::checkIterator(bitsOf(x_02) != bitsOf(object3->field_4));
        const s32 value_C = pointer<Object_7>(bitsOf(x_02))->field_8.field_C;
        auto* entityPose_102 = pointer<Object_7>(bitsOf(x_02))->field_8.entityPose_10.get();
        const s32 unitIconFrame2 = exe::Hud_UnitIconFrame(self, pointer<Object_7>(bitsOf(x_02))->field_8.field_0, pointer<Object_7>(bitsOf(x_02))->field_8.field_4, pointer<Object_7>(bitsOf(x_02))->field_8.field_8, value_C, entityPose_102);
        local2.items_0[at<s32>(&self->icon, 616)] = unitIconFrame2;
        checked::checkIterator(bitsOf(x_02) != bitsOf(object3->field_4));
        if (part<u8>(pointer<Object_7>(bitsOf(x_02))->field_8.field_C, 0) == 0) {
            at<s32>(&self->icon, at<s32>(&self->icon, 616) * 4 + 892) = -1;
            callVirtual(self->icon.guiWidget_6C.get(), 13 /* SetVisible */, {0});
        }
        else {
            checked::checkIterator(bitsOf(x_02) != bitsOf(object3->field_4));
            at<s32>(&self->icon, at<s32>(&self->icon, 616) * 4 + 892) = pointer<Object_7>(bitsOf(x_02))->field_8.entityPose_10->field_174;
            checked::checkIterator(bitsOf(x_02) != bitsOf(object3->field_4));
            auto* entityPose_103 = pointer<Object_7>(bitsOf(x_02))->field_8.entityPose_10.get();
            if (entityPose_103->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_103);
            local.field_0 = entityPose_103->field_FC;
            const float x_100 = entityPose_103->field_100;
            local3.items_0[0] = addressOf(&local);
            local.field_4 = x_100;
            local.field_8 = bitsOf(entityPose_103->field_104);
            exe::HudSupportManagerScreen_WorldToMap(self, &local3, local.field_0, local.field_4, local.field_8);
            auto* guiWidget_6C2 = self->icon.guiWidget_6C.get();
            local.field_8 = local3.items_0[1];
            local.field_4 = floatOf(local3.items_0[0]);
            exe::GuiWidget_SetLocalXYAndBounds(guiWidget_6C2, local.field_4, local.field_8);
            callVirtual(self->icon.guiWidget_6C.get(), 13 /* SetVisible */, {1});
        }
        Object_10* object4 = pointer<Object_10>(at<s32>(&self->icon, 616));
        auto* object5 = advance(object4, -1);
        s32 value4{};
        if (s32(addressOf(advance(object4, -1))) < 0) {
            value4 = 1;
        }
        else {
            auto* object6 = as<Object_14>(advance(self, s32(addressOf(object5)) * 4 + 1080));
            value4 = addressOf(advance(object5, 2));
            do {
                local4.items_0[1] = at<s32>(pointer<u8>(bitsOf(object3->field_4)), 0);
                checked::checkIteratorOwner(addressOf(object3), addressOf(object3));
                if (bitsOf(x_02) == u32(local4.items_0[1])) x_02 = object3->field_4;
                checked::checkIterator(addressOf(object3) != 0);
                x_02 = pointer<Object_7>(bitsOf(x_02))->field_4;
                checked::checkIterator(bitsOf(x_02) != bitsOf(object3->field_4));
                self->field_68.address = addressOf(object5);
                checked::checkIterator(bitsOf(x_02) != bitsOf(object3->field_4));
                const s32 value_C2 = pointer<Object_7>(bitsOf(x_02))->field_8.field_C;
                auto* entityPose_104 = pointer<Object_7>(bitsOf(x_02))->field_8.entityPose_10.get();
                local2.items_0[s32(addressOf(object5))] = exe::Hud_UnitIconFrame(self, pointer<Object_7>(bitsOf(x_02))->field_8.field_0, pointer<Object_7>(bitsOf(x_02))->field_8.field_4, pointer<Object_7>(bitsOf(x_02))->field_8.field_8, value_C2, entityPose_104);
                checked::checkIterator(bitsOf(x_02) != bitsOf(object3->field_4));
                if (part<u8>(pointer<Object_7>(bitsOf(x_02))->field_8.field_C, 0) == 0) {
                    object6->field_0 = -1;
                }
                else {
                    checked::checkIterator(bitsOf(x_02) != bitsOf(object3->field_4));
                    object6->field_0 = pointer<Object_7>(bitsOf(x_02))->field_8.entityPose_10->field_174;
                }
                object6 = advance(object6, -4);
                object5 = advance(object5, -1);
            } while (s32(addressOf(object5)) >= 0);
        }
        const u32 value5 = at<s32>(&self->icon, 812);
        float x_03 = floatOf(at<s32>(pointer<u8>(bitsOf(object3->field_4)), 0));
        if (u32(self->icon.field_208) >= value5) self->icon.field_208 = value5 - 1;
        const s32 value_208 = self->icon.field_208;
        local2.field_10.address = 0;
        if (value_208 > 0) {
            s32 value_2082{};
            Object_10* object7{};
            do {
                checked::checkIteratorNode(addressOf(object3), bitsOf(x_03));
                x_03 = pointer<Object_7>(bitsOf(x_03))->field_0;
                object7 = advance(local2.field_10.get(), 1);
                value_2082 = self->icon.field_208;
                local2.field_10.address = addressOf(object7);
            } while (s32(addressOf(object7)) < value_2082);
        }
        Object_10* object8 = pointer<Object_10>(at<s32>(&self->icon, 616) + 1);
        if (s32(addressOf(object8)) <= 3) {
            auto* object9 = as<Object_14>(advance(self, s32(addressOf(object8)) * 4 + 1080));
            while (addressOf(object8) < u32(at<s32>(&self->icon, 812))) {
                checked::checkIteratorNode(addressOf(object3), bitsOf(x_03));
                x_03 = pointer<Object_7>(bitsOf(x_03))->field_0;
                local4.items_0[1] = at<s32>(&self->icon, 808);
                checked::checkIterator(addressOf(object3) == addressOf(advance(&self->icon, 804)));
                if (bitsOf(x_03) == u32(local4.items_0[1])) {
                    x_03 = floatOf(at<s32>(pointer<u8>(at<s32>(&self->icon, 808)), 0));
                    object3 = as<Object_13>(advance(&self->icon, 804));
                }
                self->field_68.address = addressOf(object8);
                checked::checkIteratorNode(addressOf(object3), bitsOf(x_03));
                const s32 value_C3 = pointer<Object_7>(bitsOf(x_03))->field_8.field_C;
                auto* entityPose_105 = pointer<Object_7>(bitsOf(x_03))->field_8.entityPose_10.get();
                const s32 unitIconFrame3 = exe::Hud_UnitIconFrame(self, pointer<Object_7>(bitsOf(x_03))->field_8.field_0, pointer<Object_7>(bitsOf(x_03))->field_8.field_4, pointer<Object_7>(bitsOf(x_03))->field_8.field_8, value_C3, entityPose_105);
                local2.items_0[s32(addressOf(object8))] = unitIconFrame3;
                checked::checkIterator(bitsOf(x_03) != bitsOf(object3->field_4));
                if (part<u8>(pointer<Object_7>(bitsOf(x_03))->field_8.field_C, 0) == 0) {
                    object9->field_0 = -1;
                }
                else {
                    checked::checkIterator(bitsOf(x_03) != bitsOf(object3->field_4));
                    object9->field_0 = pointer<Object_7>(bitsOf(x_03))->field_8.entityPose_10->field_174;
                }
                ++value4;
                object9 = advance(object9, 4);
                object8 = advance(object8, 1);
                if (s32(addressOf(object8)) > 3) break;
            }
        }
        if (value4 <= 0) return;
        auto* object10 = &self->icon;
        s32 value6 = 0;
        for (;;) {
            const s32 value_04 = object10->field_0;
            const s32 value7 = at<u16>(&local2, value6 * 4);
            local.field_8 = value_04;
            local.field_8 = bitsOf(1.0f);
            callVirtual(pointer<void>(value_04), 34, {value7, 0, local.field_8});
            const s32 value_37C = object10->field_37C;
            const s32 value_05 = object10->field_0;
            local.field_8 = value_05;
            const float x2 = value_37C > 0 ? 1.0f : 0.6f;
            local.field_8 = bitsOf(x2);
            callVirtual(pointer<void>(value_05), 19, {local.field_8});
            if (self->items_6C[value6] != 0) {
                const s32 value_06 = object10->field_0;
                const float x_124 = self->icon.field_124;
                local.field_8 = value_06;
                local.field_8 = bitsOf(x_124);
                callVirtual(pointer<void>(value_06), 19, {local.field_8});
            }
            ++value6;
            object10 = advance(object10, 4);
            if (value6 >= value4) return;
        }
    }
    if (self->icon.field_138 == 0) return;
    auto* object11 = as<Object_15>(advance(&self->icon, 580));
    checked::checkIteratorNode(at<u32>(self, 768), at<u32>(self, 772));
    if (!callVirtual<bool>(object11->field_4->field_8.get(), 23, {69})) {
        auto* result = exe::function_658A60(object11);
        if (!callVirtual<bool>((*result).get(), 23, {9})) {
            self->icon.field_1DC = 0u;
            auto* object12 = &self->icon;
            auto* object13 = object12;
            auto* object14 = pointer<Object_10>(0x4);
            Object_10* child_10{};
            for (;;) {
                callVirtual(pointer<void>(object13->field_0), 13, {1});
                object13 = advance(object13, 4);
                child_10 = advance(object14, -1);
                if (object14 == pointer<Object_10>(0x1)) break;
                object14 = child_10;
            }
            struct { UnitSlotEntry part; u8 rest[32]; } unitSlotEntry_{};
            UnitSlotEntry& unitSlotEntry = unitSlotEntry_.part;
            for (;;) {
                local2.field_10.address = addressOf(child_10);
                checked::checkIteratorNode(at<u32>(self, 768), at<u32>(self, 772));
                Object_18* object15 = pointer<Object_18>(at<s32>(pointer<u8>(at<s32>(&self->icon, 584)), 8));
                const s32 value_4 = object15->field_790.field_4;
                auto* object16 = &object15->field_790;
                s32 value8{};
                if (value_4 == 0) {
                    value8 = 0;
                }
                else {
                    const s32 value9 = (object16->field_8 - value_4) / 76;
                    value8 = value9;
                }
                if (s32(addressOf(child_10)) >= value8) return;
                checked::checkIteratorNode(at<u32>(self, 768), at<u32>(self, 772));
                exe::function_846FD0(at<s32>(pointer<u8>(at<s32>(&self->icon, 584)), 8), &unitSlotEntry, child_10);
                if (self->field_5C == 0 && addressOf(child_10) == u32(at<s32>(&self->icon, 616))) {
                    auto* guiWidget_6C3 = self->icon.guiWidget_6C.get();
                    auto* entityPose_30 = unitSlotEntry.entityPose_30.get();
                    if (!entityPose_30) {
                        callVirtual(guiWidget_6C3, 13 /* SetVisible */, {0});
                    }
                    else {
                        callVirtual(guiWidget_6C3, 13 /* SetVisible */, {1});
                        if (entityPose_30->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_30);
                        local.field_0 = entityPose_30->field_FC;
                        const float x_1002 = entityPose_30->field_100;
                        local3.items_0[0] = addressOf(&local);
                        local.field_4 = x_1002;
                        local.field_8 = bitsOf(entityPose_30->field_104);
                        exe::HudSupportManagerScreen_WorldToMap(self, &local2, local.field_0, local.field_4, local.field_8);
                        auto* guiWidget_6C4 = self->icon.guiWidget_6C.get();
                        local.field_8 = local2.items_0[1];
                        local.field_4 = floatOf(local2.items_0[0]);
                        exe::GuiWidget_SetLocalXYAndBounds(guiWidget_6C4, local.field_4, local.field_8);
                    }
                }
                if (unitSlotEntry.field_4 == 0) {
                    callVirtual(pointer<void>(object12->field_0), 13, {0});
                }
                else {
                    const s32 value_07 = object12->field_0;
                    local.field_8 = bitsOf(1.0f);
                    const s32 unitIconFrame4 = exe::Hud_UnitIconFrame_652BA0(&unitSlotEntry);
                    callVirtual(pointer<void>(value_07), 34, {unitIconFrame4, 0, local.field_8});
                    const s32 value_42 = unitSlotEntry.field_4;
                    const float x3 = value_42 != 1 && value_42 != 2 ? 1.0f : 0.5f;
                    const s32 value_08 = object12->field_0;
                    local.field_8 = value_08;
                    local.field_8 = bitsOf(x3);
                    callVirtual(pointer<void>(value_08), 19, {local.field_8});
                    ++self->icon.field_1DC;
                    child_10 = local2.field_10.get();
                }
                exe::UnitSlotEntry_Destroy(&unitSlotEntry);
                child_10 = advance(child_10, 1);
                object12 = advance(object12, 4);
            }
        }
    }
    s32 value_09{};
    do {
        self->icon.field_1DC = 0u;
        checked::checkIteratorNode(at<u32>(self, 768), at<u32>(self, 772));
        if (!callVirtual<bool>(object11->field_4->field_8.get(), 23, {69})) {
            auto* result2 = exe::function_658A60(object11);
            auto* result22 = (*result2).get();
            if (result22) {
                value_09 = addressOf(&result22->field_1188);
                break;
            }
        }
        else {
            auto* result3 = exe::function_658A60(object11);
            auto* result32 = (*result3).get();
            if (result32) {
                value_09 = addressOf(&result32->field_72C);
                break;
            }
        }
        value_09 = 0;
    } while (false);
    local2.items_0[0] = value_09;
    local2.field_10.address = 0;
    auto* object17 = &self->icon;
    Object_10* object18 = nullptr;
    float x_1242{};
    EntityPose* entityPose_28{};
    s32 value_2C{};
    AirOpsSlotRecord* airOpsSlotRecord{};
    s32 recordIconFrame{};
    s32 value_2C2{};
    GuiWidget* guiWidget_6C5{};
    s32 value10{};
    GuiWidget* guiWidget_6C6{};
    s32 value_011{};
    bool leave{};
    s32 value_010{};
    s32 value_2C3{};
    bool leave2{};
    for (;;) {
        auto* child_C = pointer<Object_3>(value_09)->field_C.get();
        if (child_C) {
            call(imported(kImport_EnterCriticalSection), 0, {child_C});
            ++child_C->field_18;
        }
        local3.items_0[0] = pointer<Object_3>(value_09)->field_50;
        if (child_C) {
            --child_C->field_18;
            call(imported(kImport_LeaveCriticalSection), 0, {child_C});
        }
        if (s32(addressOf(object18)) >= local3.items_0[0]) return;
        do {
            airOpsSlotRecord = as<AirOpsSlotRecord>(advance(local2.field_10.get(), pointer<Object_3>(value_09)->field_4C));
            if (self->field_5C == 0 && addressOf(object18) == u32(at<s32>(&self->icon, 616))) {
                do {
                    entityPose_28 = airOpsSlotRecord->entityPose_28.get();
                    leave2 = false;
                    leave = false;
                    if (entityPose_28) {
                        value_2C2 = airOpsSlotRecord->field_2C;
                        if (value_2C2 == 3 || value_2C2 == 4) break;
                    }
                    value_2C3 = airOpsSlotRecord->field_2C;
                    if (value_2C3 != 2 && value_2C3 != 5) {
                        value_010 = object17->field_0;
                        if (airOpsSlotRecord->field_2C == 1) {
                            value10 = at<s32>(pointer<u8>(pointer<Object_9>(value_010)->table), 52);
                            local.field_8 = 0;
                            leave2 = true;
                        }
                        else {
                            leave = true;
                        }
                    }
                } while (false);
                if (!leave) {
                    if (leave2) break;
                    guiWidget_6C5 = self->icon.guiWidget_6C.get();
                    if (!entityPose_28) {
                        callVirtual(guiWidget_6C5, 13 /* SetVisible */, {0});
                        value_010 = object17->field_0;
                        if (airOpsSlotRecord->field_2C == 1) {
                            value10 = at<s32>(pointer<u8>(pointer<Object_9>(value_010)->table), 52);
                            local.field_8 = 0;
                            break;
                        }
                    }
                    else {
                        callVirtual(guiWidget_6C5, 13 /* SetVisible */, {1});
                        if (entityPose_28->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_28);
                        local.field_0 = entityPose_28->field_FC;
                        local3.items_0[0] = addressOf(&local);
                        local.field_4 = entityPose_28->field_100;
                        local.field_8 = bitsOf(entityPose_28->field_104);
                        exe::HudSupportManagerScreen_WorldToMap(self, &local4, local.field_0, local.field_4, local.field_8);
                        guiWidget_6C6 = self->icon.guiWidget_6C.get();
                        local.field_8 = local4.items_0[1];
                        local.field_4 = floatOf(local4.items_0[0]);
                        exe::GuiWidget_SetLocalXYAndBounds(guiWidget_6C6, local.field_4, local.field_8);
                        value_010 = object17->field_0;
                        if (airOpsSlotRecord->field_2C == 1) {
                            value10 = at<s32>(pointer<u8>(pointer<Object_9>(value_010)->table), 52);
                            local.field_8 = 0;
                            break;
                        }
                    }
                }
            }
            else {
                value_010 = object17->field_0;
                if (airOpsSlotRecord->field_2C == 1) {
                    value10 = at<s32>(pointer<u8>(pointer<Object_9>(value_010)->table), 52);
                    local.field_8 = 0;
                    break;
                }
            }
            callVirtual(pointer<void>(value_010), 13, {1});
            value_011 = object17->field_0;
            local.field_8 = bitsOf(1.0f);
            recordIconFrame = exe::HudSupportManagerScreen_RecordIconFrame(self, airOpsSlotRecord);
            callVirtual(pointer<void>(value_011), 34, {recordIconFrame, 0, local.field_8});
            value_2C = airOpsSlotRecord->field_2C;
            if (value_2C == 2) {
                value_010 = object17->field_0;
                value10 = at<s32>(pointer<u8>(pointer<Object_9>(value_010)->table), 76);
                local.field_8 = value_010;
                local.field_8 = bitsOf(0.35f);
            }
            else if (value_2C != 1 && value_2C != 5 && (!exe::AirOpsSlotRecord_IsOut(airOpsSlotRecord) || callVirtual<s32>(airOpsSlotRecord->entityPose_28.get(), 93) != game::exe::var::ship::moveCommand)) {
                value_010 = object17->field_0;
                value10 = at<s32>(pointer<u8>(pointer<Object_9>(value_010)->table), 76);
                local.field_8 = value_010;
                local.field_8 = bitsOf(1.0f);
            }
            else {
                x_1242 = self->icon.field_124;
                value_010 = object17->field_0;
                value10 = at<s32>(pointer<u8>(pointer<Object_9>(value_010)->table), 76);
                local.field_8 = value_010;
                local.field_8 = bitsOf(x_1242);
            }
        } while (false);
        call(u32(value10), value_010, {local.field_8});
        object18 = advance(object18, 1);
        value_09 = local2.items_0[0];
        object17 = advance(object17, 4);
        local2.field_10.address = addressOf(advance(local2.field_10.get(), 88));
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_HudSupportManagerScreen_UpdateMapIcons), "auto_menu", "HudSupportManagerScreen_UpdateMapIcons", GAME_MEMBER(HudSupportManagerScreen_UpdateMapIcons)},
};
const bool installed = install(rows);
}  // namespace
}
