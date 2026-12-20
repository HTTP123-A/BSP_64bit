// xmenu673a10f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu673a10f_calls.h"

namespace game::xmenu673a10f {
namespace {
// 673A10
// to polish: 153 places without a name, block left with break, long
void HudSupportManager_ConfirmOrder(HudSupportManager* self) {
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    Object_2 local{};
    if (at<s32>(&self->field_2A0, 172) != 0) {
        self->field_2A0.field_2C = 0;
        const s32 effectiveGameMode = exe::Game_GetEffectiveGameMode(g_E188A8);
        if (effectiveGameMode != 4 && effectiveGameMode != 5 && effectiveGameMode != 6 && effectiveGameMode != 7) {
            const float points = exe::player_support_points(g_E188A8->localPlayer);
            if (float(at<s32>(pointer<u8>(at<s32>(&self->field_2A0, 260)), 292)) > points) {
                exe::SupportManager_PlayUnavailableSound(self);
                return;
            }
        }
        if (self->field_2A0.field_21 != 0 || self->field_2A0.field_3C != 0) return;
        checked::checkIteratorNode(at<u32>(self, 848), at<u32>(self, 852));
        Object_12* object = pointer<Object_12>(at<s32>(&self->field_2A0, 180));
        auto* object2 = as<Object_13>(&object->field_8);
        local.field_78.vtable = object->field_8;
        exe::function_5AAAF0(&local.field_7C, advance(object2, 4));
        local.field_88 = object2->field_10;
        exe::function_5AAAF0(&local.field_6C, &local.field_7C);
        exe::function_5A0B80(&local.field_7C);
        auto* game2 = g_E188A8.get();
        Object_2* object3 = pointer<Object_2>(at<s32>(pointer<u8>(at<s32>(game2, game2->localPlayer * 4 + 6348)), 40));
        string.length = addressOf(object3);
        auto* child_0 = local.field_70->field_0.get();
        char* p2{};
        char* p4{};
        for (;;) {
            auto* child_70 = local.field_70.get();
            checked::checkIteratorOwner(addressOf(&local.field_6C), addressOf(&local.field_6C));
            if (child_0 == child_70) break;
            checked::checkIteratorNode(addressOf(&local.field_6C), addressOf(child_0));
            auto* supportSite_8 = child_0->supportSite_8.get();
            exe::SupportSite_BuildSupplyClassList(supportSite_8, &local, string.length, 1);
            char* p = pointer<char>(part<s32>(local.items_0, 4));
            for (p2 = pointer<char>(at<s32>(p, 0)); p2 != p; p2 = pointer<char>(at<s32>(p2, 0))) {
                if (at<s32>(p2, 8) == at<s32>(pointer<u8>(at<s32>(&self->field_2A0, 260)), 112)) {
                    at<s32>(&self->field_2A0, 312) = addressOf(supportSite_8);
                }
                checked::checkIterator(p2 != p);
            }
            char* p3 = pointer<char>(at<s32>(p, 0));
            at<s32>(p, 0) = addressOf(p);
            char* p5 = pointer<char>(part<s32>(local.items_0, 4));
            at<s32>(p5, 4) = addressOf(p5);
            char* p6 = pointer<char>(part<s32>(local.items_0, 4));
            part<s32>(local.items_0, 8) = 0;
            if (p3 != p6) {
                for (;;) {
                    p4 = pointer<char>(at<s32>(p3, 0));
                    exe::free(p3);
                    p6 = pointer<char>(part<s32>(local.items_0, 4));
                    if (p4 == p6) break;
                    p3 = p4;
                }
            }
            exe::free(p6);
            part<s32>(local.items_0, 4) = 0;
            checked::checkIterator(addressOf(child_0) != at<u32>(&local.field_6C, 4));
            child_0 = child_0->field_0.get();
        }
        SupportSite* supportSite = pointer<SupportSite>(at<s32>(&self->field_2A0, 312));
        if (supportSite) {
            auto* object4 = as<Object_16>(advance(&self->field_2A0, 260));
            local.field_30.field_0 = supportSite->field_174;
            auto* child_02 = object4->field_0.get();
            at<s32>(&string, 8) = addressOf(object4);
            u32 local2[2]{};
            u32 local3[2]{};
            u32 local4[2]{};
            u32 local5[2]{};
            u32 local6[2]{};
            u32 local7[2]{};
            u32 local8[2]{};
            if (callVirtual<bool>(child_02, 6, {15})) {
                char* p7 = pointer<char>(part<s32>(self->items_40, 4));
                auto* object5 = as<Object_2>(self->items_40);
                string.length = addressOf(object5);
                auto* find = exe::STL_Tree_Find(object5, &local.field_18, &local.field_30);
                checked::checkIteratorOwner(at<u32>(find, 0), string.length);
                if (find->field_4.get() == p7) {
                    exe::STL_Tree_Construct(&local.field_38);
                    object4 = pointer<Object_16>(at<s32>(&string, 8));
                    local.field_38.field_0.address = object4->field_0.address;
                    exe::function_667D30(&local);
                    auto* result = exe::function_667D60(&local, object4);
                    *result = at<s32>(&self->field_2A0, 148);
                    exe::function_667C90(&local.field_3C, &local);
                    exe::IntMapRecord_Assign(exe::STL_Map_U16Map_Subscript(string.length, &local.field_30), &local.field_38);
                    exe::IntMapRecord_Assign(advance(self, 76), &local.field_38);
                    exe::function_665EB0(&local);
                    exe::function_6684C0(&local.field_38);
                }
                else {
                    exe::function_6724E0(&local, string.length);
                    Object_2* length2 = pointer<Object_2>(string.length);
                    char* characters = pointer<char>(at<s32>(pointer<u8>(part<s32>(length2->items_0, 4)), 0));
                    local.field_18.length = addressOf(length2);
                    local.field_18.characters.address = addressOf(characters);
                    Object_16* object6{};
                    s32 value_4{};
                    char* p8{};
                    for (;;) {
                        char* p9 = pointer<char>(part<s32>(self->items_40, 4));
                        checked::checkIteratorOwner(addressOf(length2), addressOf(object5));
                        if (characters == p9) break;
                        checked::checkIteratorNode(addressOf(length2), addressOf(characters));
                        auto* object7 = as<Object_21>(advance(characters, 12));
                        if (at<u16>(characters, 12) == part<u16>(local.field_30.field_0, 0)) {
                            auto* result2 = exe::function_659B40();
                            local.field_28.address = addressOf(result2);
                            result2[21] = 1;
                            auto* child_28 = local.field_28.get();
                            at<s32>(child_28, 4) = addressOf(child_28);
                            auto* child_282 = local.field_28.get();
                            at<s32>(child_282, 0) = addressOf(child_282);
                            auto* child_283 = local.field_28.get();
                            at<s32>(child_283, 8) = addressOf(child_283);
                            local.field_2C = 0;
                            local.field_20.address = at<s32>(pointer<u8>(at<s32>(&string, 8)), 0);
                            checked::checkIterator(addressOf(characters) != at<u32>(length2, 4));
                            local.field_38.field_0.address = object7->field_4.field_0.address;
                            exe::function_665040(&local.field_3C, as<Object_2>(object7->items_8));
                            exe::function_665040(advance(&local, 12), &local.field_3C);
                            char* p10 = pointer<char>(part<s32>(local.items_0, 16));
                            auto* find2 = exe::STL_Tree_Find_65B0F0(advance(&local, 12), local8, at<s32>(&string, 8));
                            checked::checkIteratorOwner(at<u32>(find2, 0), addressOf(advance(&local, 12)));
                            if (find2->field_4.get() == p10) {
                                auto* result3 = exe::function_667D60(advance(&local, 12), at<s32>(&string, 8));
                                *result3 = at<s32>(&self->field_2A0, 148);
                                exe::function_667C90(advance(&local, 36), advance(&local, 12));
                            }
                            else {
                                exe::function_667D30(advance(&local, 88));
                                char* characters2 = pointer<char>(at<s32>(pointer<u8>(part<s32>(local.items_0, 16)), 0));
                                string.length = addressOf(advance(&local, 12));
                                string.characters.address = addressOf(characters2);
                                for (;;) {
                                    p8 = pointer<char>(part<s32>(local.items_0, 16));
                                    checked::checkIteratorOwner(string.length, addressOf(advance(&local, 12)));
                                    if (characters2 == p8) break;
                                    checked::checkIteratorNode(string.length, addressOf(characters2));
                                    object6 = as<Object_16>(advance(characters2, 12));
                                    if (at<s32>(characters2, 12) == at<s32>(pointer<u8>(at<s32>(&string, 8)), 0)) {
                                        checked::checkIterator(addressOf(characters2) != at<u32>(string.length, 4));
                                        value_4 = at<s32>(&self->field_2A0, 148);
                                    }
                                    else {
                                        if (addressOf(characters2) == at<u32>(string.length, 4)) {
                                            checked::checkIterator(false);
                                            checked::checkIterator(addressOf(characters2) != at<u32>(string.length, 4));
                                        }
                                        value_4 = object6->field_4;
                                    }
                                    *exe::function_667D60(advance(&local, 88), object6) = value_4;
                                    exe::function_654D50(&string);
                                    characters2 = string.characters.get();
                                }
                                auto* child_284 = local.field_28.get();
                                exe::function_6641B0(advance(&local, 36), local4, advance(&local, 36), at<s32>(child_284, 0), advance(&local, 36), child_284);
                                exe::function_65CE20(advance(&local, 36), advance(&local, 88));
                                auto* child_5C = local.field_5C.get();
                                exe::function_6641B0(advance(&local, 88), local6, advance(&local, 88), at<s32>(child_5C, 0), advance(&local, 88), child_5C);
                                exe::free(local.field_5C);
                                local.field_5C.address = 0;
                                local.field_60 = 0;
                            }
                            auto* subscript = as<Ref<Object_17>>(exe::STL_Map_U16Map_Subscript(&local, &local.field_30));
                            auto* object8 = as<Object_2>(subscript + 1);
                            (*subscript).address = local.field_20.address;
                            if (object8 != advance(&local, 36)) {
                                char* p11 = pointer<char>(part<s32>(object8->items_0, 4));
                                exe::function_6641B0(object8, local7, object8, at<s32>(p11, 0), object8, p11);
                                exe::function_65CE20(object8, advance(&local, 36));
                            }
                            part<s32>(self->items_40, 12) = local.field_20.address;
                            auto* object9 = as<Object_2>(advance(self, 80));
                            if (object9 != advance(&local, 36)) {
                                char* p12 = pointer<char>(part<s32>(object9->items_0, 4));
                                exe::function_6641B0(object9, local5, object9, at<s32>(p12, 0), object9, p12);
                                exe::function_65CE20(object9, advance(&local, 36));
                            }
                            char* p13 = pointer<char>(part<s32>(local.items_0, 16));
                            exe::function_6641B0(advance(&local, 12), local2, advance(&local, 12), at<s32>(p13, 0), advance(&local, 12), p13);
                            exe::free(part<s32>(local.items_0, 16));
                            auto* child_40 = local.field_40.get();
                            part<s32>(local.items_0, 16) = 0;
                            part<s32>(local.items_0, 20) = 0;
                            exe::function_6641B0(&local.field_3C, local3, &local.field_3C, at<s32>(child_40, 0), &local.field_3C, child_40);
                            exe::free(local.field_40);
                            auto* child_285 = local.field_28.get();
                            local.field_40.address = 0;
                            local.field_44 = 0;
                            exe::function_6641B0(advance(&local, 36), &local.field_64, advance(&local, 36), at<s32>(child_285, 0), advance(&local, 36), child_285);
                            exe::free(local.field_28);
                            local.field_28.address = 0;
                            local.field_2C = 0;
                            exe::function_654F20(&local.field_18);
                            characters = local.field_18.characters.get();
                            length2 = pointer<Object_2>(local.field_18.length);
                        }
                        else {
                            if (addressOf(characters) == at<u32>(length2, 4)) {
                                checked::checkIterator(false);
                                checked::checkIterator(addressOf(characters) != at<u32>(length2, 4));
                            }
                            exe::IntMapRecord_Assign(exe::STL_Map_U16Map_Subscript(&local, object7), &object7->field_4);
                            exe::function_654F20(&local.field_18);
                            characters = local.field_18.characters.get();
                            length2 = pointer<Object_2>(local.field_18.length);
                        }
                    }
                    if (as<Object_2>(self->items_40) != &local) {
                        char* p14 = pointer<char>(part<s32>(self->items_40, 4));
                        auto* object10 = as<Object_2>(self->items_40);
                        exe::function_66FDD0(object10, &local.field_64, object10, at<s32>(p14, 0), object10, p14);
                        exe::function_66FEA0(object10, &local);
                    }
                    char* p15 = pointer<char>(part<s32>(local.items_0, 4));
                    exe::function_66FDD0(&local, &local.field_64, &local, at<s32>(p15, 0), &local, p15);
                    exe::free(part<s32>(local.items_0, 4));
                    object4 = pointer<Object_16>(at<s32>(&string, 8));
                }
            }
            exe::NativeString_Assign(&local.field_18, kText_supportmanager);
            auto* unitInstance_21C = self->unitInstance_21C.get();
            const s32 localPlayer = g_E188A8->localPlayer;
            const s32 squadSizeForClass = exe::SupportSite_SquadSizeForClass(at<s32>(&self->field_2A0, 312), object4->field_0);
            const s32 global_F89B3C = g_F89B3C;
            exe::spawn_manager_send_single(global_F89B3C, localPlayer, object4->field_0, at<s32>(&self->field_2A0, 312), -1, at<s32>(&self->field_2A0, 148), squadSizeForClass, unitInstance_21C, &local.field_18);
            local.field_18.destroy();
            exe::HudSupportManager_PlaySound(self);
            auto* child_03 = object4->field_0.get();
            self->field_A = 0;
            exe::NativeString_Assign(&string, child_03->field_54);
            exe::NativeString_Assign(&local.field_18, kText_spawned);
            Object_2* length3 = pointer<Object_2>(local.field_18.length);
            auto* characters3 = local.field_18.characters.get();
            char* characters4{};
            if (!length3) {
                characters4 = string.characters.get();
            }
            else {
                Object_2* length4 = pointer<Object_2>(string.length);
                exe::NativeString_Resize(&string, &length4->items_0[s32(addressOf(length3))], 1);
                characters4 = string.characters.get();
                std::memcpy(characters4 + s32(addressOf(length4)), characters3, addressOf(length3));
            }
            if (characters3) {
                auto* singleton = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters3, advance(length3, 1), 1);
            }
            if (characters4) {
                Object_2* object11 = pointer<Object_2>(string.length + 1);
                auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters4, object11, 1);
            }
        }
        exe::function_5A0B80(&local.field_6C);
        return;
    }
    if (self->field_1F4 == 0) return;
    auto* object12 = as<Object_25>(advance(&self->field_2A0, 96));
    struct { AirOpsSlotRecord part; u8 rest[48]; } airOpsSlotRecord_{};
    AirOpsSlotRecord& airOpsSlotRecord = airOpsSlotRecord_.part;
    checked::checkIteratorNode(at<u32>(self, 768), at<u32>(self, 772));
    const bool isCarrier = callVirtual<bool>(object12->field_4->shipyard_8.get(), 23, {69});
    if (!isCarrier) checked::checkIteratorNode(at<u32>(self, 768), at<u32>(self, 772));
    if (!isCarrier && !callVirtual<bool>(object12->field_4->shipyard_8.get(), 23, {9})) {
        auto* result4 = exe::function_658A60(object12);
        if (!callVirtual<bool>((*result4).get(), 23, {70})) return;
        auto* result5 = exe::function_658A60(object12);
        auto* result52 = (*result5).get();
        string.length = result52->field_174;
        const s32 value = at<s32>(&self->field_2A0, 144) + at<s32>(&self->field_2A0, 140);
        *exe::STL_Map_U16Int_Subscript(&self->field_2A0.field_174, &string) = value;
        void* p16 = as<void>(advance(&result52->field_72C, 100));
        auto* result6 = exe::function_6534C0(p16);
        string.length = addressOf(result6);
        if (s32(addressOf(result6)) <= 0) return;
        s32 value2 = 0;
        for (;;) {
            auto* result7 = exe::function_6534E0(p16, value2);
            if (result7->field_4 == 0) break;
            ++value2;
            if (value2 >= string.length) return;
        }
        string.length = 0;
        local.field_38.field_0.address = addressOf(pointer<Object_17>(kTable_ShipyardStockRecord));
        local.field_3C.address = 0;
        local.field_40.address = 0;
        local.field_48 = 0;
        local.field_4C = 0;
        local.field_50 = 0;
        Object_17* object13{};
        char* child_702{};
        do {
            exe::SessionMessage_ConstructBase(&local.field_78, 167);
            local.field_90 = 0;
            local.field_92 = 0;
            local.field_7C = 1;
            local.field_94 = 0;
            local.field_78.vtable = kText_pge;
            local.field_98 = value2;
            local.field_9C = 1;
            exe::Session_RouteMessage(result52, &local.field_78, 0, 0);
            checked::checkIteratorNode(at<u32>(self, 768), at<u32>(self, 772));
            auto* copyStockRecord = exe::Shipyard_CopyStockRecord(object12->field_4->shipyard_8, &local.field_78, string.length);
            local.field_3C.address = copyStockRecord->field_4.address;
            local.field_40.address = copyStockRecord->field_8.address;
            exe::STL_Vector_Assign(&local.field_44, &copyStockRecord->field_C);
            const s32 value_88 = local.field_88;
            local.field_54 = copyStockRecord->field_1C;
            local.field_78.vtable = kTable_ShipyardStockRecord;
            if (value_88 != 0) {
                exe::STL_StringRange_Destroy_1C(value_88, local.field_8C, &local.field_84, string.length);
                exe::free(local.field_88);
            }
            object13 = pointer<Object_17>(at<s32>(&self->field_2A0, 260));
            child_702 = local.field_3C->field_70.get();
            ++string.length;
        } while (child_702 != object13->field_70.get());
        if (local.field_40) {
            if (callVirtual<bool>(pointer<void>(at<s32>(&self->field_2A0, 260)), 6, {15}) && at<s32>(&self->field_2A0, 148) > 1) {
                s32 value3 = 1;
                do {
                    exe::Session_RouteMessage(result52, exe::SessionMessageA8_Construct(&local.field_78, value2, 1), 0, 0);
                    ++value3;
                } while (value3 < at<s32>(&self->field_2A0, 148));
            }
            exe::Session_RouteMessage(result52, exe::SessionMessageA9_Construct(&airOpsSlotRecord.field_58, value2, 1), 0, 0);
            exe::HudSupportManager_PlaySound(self);
            if (g_E188A8->sessionMode == 0) {
                const bool result8 = callVirtual<bool>(pointer<void>(at<s32>(&self->field_2A0, 260)), 6, {15});
                auto* game3 = g_E188A8.get();
                s32 value4{};
                s32 localPlayer2{};
                if (!result8) {
                    localPlayer2 = game3->localPlayer;
                    value4 = 6;
                }
                else {
                    localPlayer2 = game3->localPlayer;
                    value4 = 15;
                }
                exe::MissionScoring_SpawnAwards(game3->scoring, result52, localPlayer2, value4);
            }
        }
        exe::StringVectorHolder_Destruct(&local.field_38);
        return;
    }
    AirOps* airOps{};
    do {
        checked::checkIteratorNode(at<u32>(self, 768), at<u32>(self, 772));
        if (!callVirtual<bool>(object12->field_4->shipyard_8.get(), 23, {69})) {
            auto* result9 = exe::function_658A60(object12);
            auto* result92 = (*result9).get();
            if (result92) {
                airOps = &result92->field_1188;
                break;
            }
        }
        else {
            auto* result10 = exe::function_658A60(object12);
            auto* result102 = (*result10).get();
            if (result102) {
                airOps = &result102->field_72C;
                break;
            }
        }
        airOps = nullptr;
    } while (false);
    checked::checkIteratorNode(at<u32>(self, 768), at<u32>(self, 772));
    const s32 value5 = at<s32>(&self->field_2A0, 144) + at<s32>(&self->field_2A0, 140);
    string.length = object12->field_4->shipyard_8->field_174;
    *exe::STL_Map_U16Int_Subscript(&self->field_2A0.field_174, &string) = value5;
    auto* child_C = airOps->field_C.get();
    if (child_C) {
        call(imported(kImport_EnterCriticalSection), 0, {child_C});
        ++child_C->field_18;
    }
    local.field_30.field_0 = airOps->field_50;
    if (child_C) {
        --child_C->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_C});
    }
    if (local.field_30.field_0 <= 0) return;
    s32 value6 = 0;
    Object_16* object14 = nullptr;
    for (;;) {
        exe::AirOpsSlotRecord_CopyConstruct(&airOpsSlotRecord, airOps->field_4C + value6);
        const s32 value_2C = airOpsSlotRecord.field_2C;
        if ((value_2C == 1 || value_2C == 5 || value_2C == 4) && (airOpsSlotRecord.field_28 == 0 || (value_2C != 3 && value_2C != 4)) && value_2C != 6 && value_2C != 4) {
            break;
        }
        exe::AirOpsSlotRecord_Destruct(&airOpsSlotRecord);
        object14 = advance(object14, 1);
        value6 += 88;
        if (s32(addressOf(object14)) >= local.field_30.field_0) return;
    }
    at<s32>(&string, 8) = addressOf(object14);
    const s32 stockCount = exe::AirOps_StockCount(airOps, self->field_2A0.table);
    s32 overlapped = self->field_2A0.overlapped;
    if (stockCount > 0) {
        do {
            if (stockCount >= overlapped) {
                if (stockCount != overlapped) break;
            }
            else {
                overlapped = stockCount;
            }
            if (part<s32>(self->items_40, 28) != 1) {
                self->items_40[36] = 0;
                self->items_40[37] = 0;
            }
        } while (false);
        Object_16* object15 = pointer<Object_16>(at<s32>(&string, 8));
        exe::thunk_BSP_AirOps_FillSlot(airOps, object15, self->field_2A0.table, overlapped);
        const s32 value7 = s32(addressOf(object15)) * 88;
        exe::function_6BA4B0(airOps->field_4C + value7, at<s32>(&self->field_2A0, 148));
        auto* unitInstance_21C2 = self->unitInstance_21C.get();
        if (unitInstance_21C2 && exe::UnitInstance_IsAliveAndVisible(unitInstance_21C2)) {
            exe::AirOpsSlot_SetTarget(airOps->field_4C + value7, unitInstance_21C2);
            auto* result11 = exe::function_658A60(object12);
            auto* result112 = (*result11).get();
            auto* airOps2 = !result112 ? nullptr : &result112->field_72C;
            auto* construct = exe::SessionMessage130_Construct(&airOpsSlotRecord.field_58, airOps2, at<s32>(&string, 8), 3, self->unitInstance_21C, g_E188A8->localPlayer);
            exe::Session_RouteMessage(airOps->session_7C, construct, 0, 0);
        }
        else {
            auto* result12 = exe::function_658A60(object12);
            auto* result122 = (*result12).get();
            auto* airOps3 = !result122 ? nullptr : &result122->field_72C;
            const s32 localPlayer3 = g_E188A8->localPlayer;
            auto* result13 = exe::function_658A60(object12);
            auto* construct2 = exe::SessionMessage130_Construct(&airOpsSlotRecord.field_58, airOps3, at<s32>(&string, 8), 1, *result13, localPlayer3);
            exe::Session_RouteMessage(airOps->session_7C, construct2, 0, 0);
        }
        exe::HudSupportManager_PlaySound(self);
        char* characters5 = pointer<char>(at<s32>(pointer<u8>(at<s32>(&self->field_2A0, 364)), 0));
        auto* object16 = as<Object_2>(advance(&self->field_2A0, 360));
        local.field_18.characters.address = addressOf(characters5);
        local.field_18.length = addressOf(object16);
        bool leave = false;
        for (;;) {
            local.field_34.address = part<s32>(object16->items_0, 4);
            checked::checkIteratorOwner(local.field_18.length, addressOf(object16));
            if (characters5 == local.field_34.get()) {
                leave = true;
                break;
            }
            checked::checkIteratorNode(local.field_18.length, addressOf(characters5));
            if (at<u16>(characters5, 12) == part<u16>(string.length, 0)) break;
            exe::function_6582D0(&local.field_18);
            characters5 = local.field_18.characters.get();
        }
        Session* session{};
        char* p17{};
        if (!leave) {
            checked::checkIterator(addressOf(characters5) != at<u32>(local.field_18.length, 4));
            exe::function_665340(&local, advance(characters5, 16));
            session = &self->field_2A0;
            auto* result14 = exe::function_667FB0(&local, session);
            *result14 = at<s32>(&self->field_2A0, 148);
            auto* subscript2 = exe::STL_Map_U16Map_Subscript_66E610(object16, &string);
            if (subscript2 != &local) {
                char* p18 = pointer<char>(part<s32>(subscript2->items_0, 4));
                exe::function_664450(subscript2, &local.field_64, subscript2, at<s32>(p18, 0), subscript2, p18);
                exe::function_65CFC0(subscript2, &local);
            }
            char* p19 = pointer<char>(part<s32>(local.items_0, 4));
            exe::function_664450(&local, &local.field_64, &local, at<s32>(p19, 0), &local, p19);
            p17 = pointer<char>(part<s32>(local.items_0, 4));
        }
        else {
            auto* result15 = exe::function_659DF0();
            part<s32>(local.items_0, 16) = addressOf(result15);
            result15[21] = 1;
            char* p20 = pointer<char>(part<s32>(local.items_0, 16));
            at<s32>(p20, 4) = addressOf(p20);
            char* p21 = pointer<char>(part<s32>(local.items_0, 16));
            at<s32>(p21, 0) = addressOf(p21);
            char* p22 = pointer<char>(part<s32>(local.items_0, 16));
            at<s32>(p22, 8) = addressOf(p22);
            part<s32>(local.items_0, 20) = 0;
            session = &self->field_2A0;
            auto* result16 = exe::function_667FB0(advance(&local, 12), session);
            *result16 = at<s32>(&self->field_2A0, 148);
            auto* subscript3 = exe::STL_Map_U16Map_Subscript_66E610(object16, &string);
            if (subscript3 != advance(&local, 12)) {
                char* p23 = pointer<char>(part<s32>(subscript3->items_0, 4));
                exe::function_664450(subscript3, &local.field_64, subscript3, at<s32>(p23, 0), subscript3, p23);
                exe::function_65CFC0(subscript3, advance(&local, 12));
            }
            char* p24 = pointer<char>(part<s32>(local.items_0, 16));
            exe::function_664450(advance(&local, 12), &local.field_64, advance(&local, 12), at<s32>(p24, 0), advance(&local, 12), p24);
            p17 = pointer<char>(part<s32>(local.items_0, 16));
        }
        exe::free(p17);
        if (g_E188A8->sessionMode == 0) {
            const bool result17 = callVirtual<bool>(pointer<void>(session->table), 6, {15});
            auto* game4 = g_E188A8.get();
            const s32 localPlayer4 = game4->localPlayer;
            const s32 value8 = !result17 ? 6 : 15;
            exe::MissionScoring_SpawnAwards(game4->scoring, session, localPlayer4, value8);
        }
    }
    exe::AirOpsSlotRecord_Destruct(&airOpsSlotRecord);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_HudSupportManager_ConfirmOrder), "auto_menu", "HudSupportManager_ConfirmOrder", GAME_MEMBER(HudSupportManager_ConfirmOrder)},
};
const bool installed = install(rows);
}  // namespace
}
