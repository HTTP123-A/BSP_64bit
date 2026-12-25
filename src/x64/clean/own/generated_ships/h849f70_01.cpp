// by hand: fix_rest, 15.12.2026; the judge: weak
// h849f70_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/generated.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "h849f70_calls.h"
#include "own/ships/yard_parts.h"

namespace game::h849f70 {
namespace {
// 849F70
// to polish: block left with break, long
s32 Shipyard_LoadFromProperties(Shipyard* self) {
    VehicleClass vehicleClass2{};
    vehicleClass2.shipyard_4.address = addressOf(self);
    exe::Unit_ReadCommonLuaProperties(self);
    auto* child_C0 = self->field_C0.get();
    Ref<VehicleClass> local{};
    Object_4 local2{};
    VehicleClass vehicleClass3{};
    VehicleClass vehicleClass4{};
    char text[32]{};
    if (child_C0 && child_C0->field_4 == 1) {
        local.address = addressOf(pointer<VehicleClass>(0x1));
        Object_9* object{};
        VehicleClass* vehicleClass6{};
        Object_9* object2{};
        do {
            exe::FormatToBuffer32(text, kText_Hangar_d, local);
            auto* find = exe::ScenePropertyBag_Find(vehicleClass2.shipyard_4->field_C0->scenePropertyBag_8, text);
            if (find && find->type == 6) {
                auto* scenePropertyBag_C = find->scenePropertyBag_C.get();
                if (scenePropertyBag_C) {
                    auto* find2 = exe::ScenePropertyBag_Find(scenePropertyBag_C, kText_Object);
                    auto* find3 = exe::ScenePropertyBag_Find(scenePropertyBag_C, kText_Path);
                    if (!find2 || !find3) {                                  // memreview
                        x32::glog("shipyard: Hangar %d has no Object or no Path, it is left out", local.address);
                        vehicleClass6 = advance(local.get(), 1);
                        local.address = addressOf(vehicleClass6);
                        continue;
                    }
                    auto* stringValue = exe::SceneProperty_GetStringValue(find2);
                    auto* object3 = advance(stringValue, 1);
                    for (;;) {
                        object2 = advance(stringValue, 1);
                        if (stringValue->field_0 == 0) break;
                        stringValue = object2;
                    }
                    if (object2 == object3) {
                        auto* stringValue2 = exe::SceneProperty_GetStringValue(find3);
                        auto* object4 = advance(stringValue2, 1);
                        for (;;) {
                            object = advance(stringValue2, 1);
                            if (stringValue2->field_0 == 0) break;
                            stringValue2 = object;
                        }
                        if (object == object4) break;
                    }
                    auto* stringValue3 = exe::SceneProperty_GetStringValue(find2);
                    auto* entityByName = exe::EntityRegistry_FindEntityByName(g_E188A8->entityRegistry_19CC, stringValue3);
                    auto* stringValue4 = exe::SceneProperty_GetStringValue(find3);
                    const s32 pathInterfaceForKind = exe::Entity_PathInterfaceForKind(exe::EntityRegistry_FindEntityByName(g_E188A8->entityRegistry_19CC, stringValue4));
                    if (const char* fault = ::ships::faultOfHangar(entityByName, u32(pathInterfaceForKind))) {   // memreview: the launch of a ship reads both
                        x32::glog("shipyard: Hangar %d is left out: %s", local.address, fault);
                        vehicleClass6 = advance(local.get(), 1);
                        local.address = addressOf(vehicleClass6);
                        continue;
                    }
                    exe::LandFort_SetMaster(entityByName, vehicleClass2.shipyard_4, 0);
                    auto* shipyard = pointer<Shipyard>(pathInterfaceForKind - 484);
                    vehicleClass4.vtable.address = addressOf(pointer<VehicleClass>(kTable_Shipyard));
                    vehicleClass4.shipyard_4.address = addressOf(entityByName);
                    vehicleClass4.shipyard_8.address = addressOf(shipyard);
                    vehicleClass4.field_C = 0;
                    exe::function_848150(&vehicleClass2.shipyard_4->field_780, &vehicleClass4);
                    vehicleClass4.vtable.address = addressOf(pointer<VehicleClass>(kTable_Shipyard));
                }
            }
            vehicleClass6 = advance(local.get(), 1);
            local.address = addressOf(vehicleClass6);
        } while (s32(addressOf(vehicleClass6)) <= 12);
        auto* shipyard_4 = vehicleClass2.shipyard_4.get();
        const s32 observer_14 = shipyard_4->field_780.observer_14.address;
        VehicleClass* vehicleClass7{};
        if (observer_14 == 0) {
            vehicleClass7 = nullptr;
        }
        else {
            VehicleClass* vehicleClass8 = pointer<VehicleClass>((at<s32>(&shipyard_4->field_780, 24) - observer_14) / 76);
            vehicleClass7 = vehicleClass8;
        }
        vehicleClass3.vtable.address = addressOf(vehicleClass7);
        local2.vehicleClass_0.address = addressOf(pointer<VehicleClass>(0x1));
        if (s32(addressOf(vehicleClass7)) >= 1) {
            local.address = 0;
            Object_9* valueText{};
            SceneProperty* find4{};
            VehicleClass* vehicleClass_8{};
            Shipyard* shipyard_42{};
            Object_2* object5{};
            Shipyard* shipyard_43{};
            LandFort* entityByName2{};
            ScenePropertyBag* scenePropertyBag_C2{};
            SceneProperty* find5{};
            Object_14* object6{};
            VehicleClass* vehicleClass_82{};
            SceneProperty* find6{};
            Object_9* object7{};
            Object_9* valueText2{};
            Shipyard* shipyard_44{};
            VehicleClass* vehicleClass_4{};
            SceneProperty* find7{};
            Shipyard* shipyard_45{};
            VehicleClass* vehicleClass9{};
            Object_9* object8{};
            Object_15* object9{};
            Shipyard* shipyard_538{};
            do {
                do {
                    exe::FormatToBuffer32(text, kText_Slot_d, local2.vehicleClass_0);
                    find4 = exe::ScenePropertyBag_Find(vehicleClass2.shipyard_4->field_C0->scenePropertyBag_8, text);
                    if (find4 && find4->type == 6) {
                        scenePropertyBag_C2 = find4->scenePropertyBag_C.get();
                        if (scenePropertyBag_C2) {
                            find5 = exe::ScenePropertyBag_Find(scenePropertyBag_C2, kText_Unit);
                            if (find5 && find5->type == 5) {                  // memreview: a Slot without Unit
                                valueText2 = exe::SceneProperty_GetValueText(find5);
                                object7 = advance(valueText2, 1);
                                for (;;) {
                                    object8 = advance(valueText2, 1);
                                    if (valueText2->field_0 == 0) break;
                                    valueText2 = object8;
                                }
                                if (object8 != object7) {
                                    valueText = exe::SceneProperty_GetValueText(find5);
                                    entityByName2 = exe::EntityRegistry_FindEntityByName(g_E188A8->entityRegistry_19CC, valueText);
                                    if (entityByName2) {
                                        shipyard_42 = vehicleClass2.shipyard_4.get();
                                        checked::checkIndex<76>(advance(shipyard_42, 0x790), local2.vehicleClass_0.address - 1);
                                        shipyard_45 = vehicleClass2.shipyard_4.get();
                                        object9 = as<Object_15>(advance(local.get(), s32(shipyard_45->field_780.observer_14.address)));
                                        object9->field_4 = 4;
                                        shipyard_538 = entityByName2->shipyard_538.get();
                                        object9->landFort_30.address = addressOf(entityByName2);
                                        exe::Observer_RegisterPair(entityByName2, &shipyard_45->field_10);   // memreview: as for a slot of a save below: 8455A0 empties the slot when the ship is gone
                                        object5 = &shipyard_45->field_770;
                                        object9->shipyard_8.address = addressOf(shipyard_538);
                                        object9->field_C = 0;
                                        object9->field_2C = 0;
                                        checked::checkIteratorRange(object5->vehicleClass_4.address, object5->vehicleClass_8.address);
                                        vehicleClass_4 = object5->vehicleClass_4.get();
                                        for (;;) {
                                            vehicleClass_82 = object5->vehicleClass_8.get();
                                            vehicleClass2.vtable.address = addressOf(vehicleClass_82);
                                            checked::checkIteratorRange(object5->vehicleClass_4.address, vehicleClass2.vtable.address);
                                            checked::checkIteratorOwner(addressOf(object5), addressOf(object5));
                                            if (vehicleClass_4 == vehicleClass2.vtable.get()) break;
                                            checked::checkIterator(object5 != nullptr);
                                            checked::checkIterator(addressOf(vehicleClass_4) < object5->vehicleClass_8.address);
                                            if (vehicleClass_4->shipyard_4.get() == object9->shipyard_8.get()) break;
                                            checked::checkIterator(addressOf(vehicleClass_4) < object5->vehicleClass_8.address);
                                            vehicleClass_4 = advance(vehicleClass_4, 32);
                                        }
                                        checked::checkIterator(object5 != nullptr);
                                        checked::checkIterator(addressOf(vehicleClass_4) < object5->vehicleClass_8.address);
                                        if (vehicleClass_4 != vehicleClass2.vtable.get()) vehicleClass_4->shipyard_8.address = addressOf(advance(vehicleClass_4->shipyard_8.get(), -1));
                                        else x32::glog("shipyard: the ship of a Slot is not in the Stock of the yard");   // memreview: the game counted down behind the list
                                        break;
                                    }
                                }
                            }
                            if (exe::ScenePropertyBag_Find(scenePropertyBag_C2, kText_UnitClass)) {
                                find6 = exe::ScenePropertyBag_Find(scenePropertyBag_C2, kText_UnitClass);
                                if (s32(find6->scenePropertyBag_C.address) > 0) {
                                    shipyard_44 = vehicleClass2.shipyard_4.get();
                                    checked::checkIndex<76>(advance(shipyard_44, 0x790), local2.vehicleClass_0.address - 1);
                                    shipyard_43 = vehicleClass2.shipyard_4.get();
                                    object6 = as<Object_14>(advance(local.get(), s32(shipyard_43->field_780.observer_14.address)));
                                    object6->field_4 = 1;
                                    object6->shipyard_8.address = addressOf(exe::VehicleClass_GetOrCreate(find6->scenePropertyBag_C, (addressOf(shipyard_43) & 0xFFFFFF00u) | 1, 0));
                                    find7 = exe::ScenePropertyBag_Find(scenePropertyBag_C2, kText_UnitEquipment);
                                    object5 = &vehicleClass2.shipyard_4->field_770;
                                    object6->scenePropertyBag_C.address = find7 ? find7->scenePropertyBag_C.address : 0;   // memreview: a Slot without UnitEquipment
                                    checked::checkIteratorRange(object5->vehicleClass_4.address, object5->vehicleClass_8.address);
                                    vehicleClass_4 = object5->vehicleClass_4.get();
                                    for (;;) {
                                        vehicleClass_8 = object5->vehicleClass_8.get();
                                        vehicleClass2.vtable.address = addressOf(vehicleClass_8);
                                        checked::checkIteratorRange(object5->vehicleClass_4.address, vehicleClass2.vtable.address);
                                        checked::checkIteratorOwner(addressOf(object5), addressOf(object5));
                                        if (vehicleClass_4 == vehicleClass2.vtable.get()) break;
                                        checked::checkIterator(object5 != nullptr);
                                        checked::checkIterator(addressOf(vehicleClass_4) < object5->vehicleClass_8.address);
                                        if (vehicleClass_4->shipyard_4.get() == object6->shipyard_8.get()) break;
                                        checked::checkIterator(addressOf(vehicleClass_4) < object5->vehicleClass_8.address);
                                        vehicleClass_4 = advance(vehicleClass_4, 32);
                                    }
                                    checked::checkIterator(object5 != nullptr);
                                    checked::checkIterator(addressOf(vehicleClass_4) < object5->vehicleClass_8.address);
                                    if (vehicleClass_4 != vehicleClass2.vtable.get()) vehicleClass_4->shipyard_8.address = addressOf(advance(vehicleClass_4->shipyard_8.get(), -1));
                                    else x32::glog("shipyard: the ship of a Slot is not in the Stock of the yard");   // memreview: the game counted down behind the list
                                }
                            }
                        }
                    }
                } while (false);
                local.address = addressOf(advance(local.get(), 76));
                vehicleClass9 = advance(local2.vehicleClass_0.get(), 1);
                local2.vehicleClass_0.address = addressOf(vehicleClass9);
            } while (s32(addressOf(vehicleClass9)) <= s32(vehicleClass3.vtable.address));
        }
    }
    auto* shipyard_46 = vehicleClass2.shipyard_4.get();
    auto* child_C02 = shipyard_46->field_C0.get();
    OnGameStack<VehicleClass, 20> vehicleClass_;
    VehicleClass& vehicleClass = *vehicleClass_.get();
    LuaReader luaReader{};
    VehicleClass vehicleClass5{};
    Object_7 local3{};
    if (child_C02 && child_C02->field_4 == 3) {
        vehicleClass2.vtable.address = addressOf(&vehicleClass);
        exe::SEntity_GetSavedEntityLuaData(shipyard_46, &vehicleClass);
        exe::LuaReader_Construct_placed(&luaReader, &vehicleClass);
        vehicleClass2.vtable.address = addressOf(&vehicleClass.field_C);
        exe::LuaReader_EnterKey(&luaReader, 0, kText_shipyard);
        vehicleClass2.vtable.address = addressOf(&vehicleClass.field_C);
        exe::LuaReader_EnterKey(&luaReader, 0, kText_stockVec);
        local.address = 0;
        Shipyard* shipyard_47{};
        VehicleClass* vehicleClass10{};
        for (;;) {
            vehicleClass.vehicleClass_10.address = local.address;
            local2.vehicleClass_0.address = addressOf(&vehicleClass.field_C);
            if (!exe::LuaReader_HasKey(&luaReader, 1, vehicleClass.vehicleClass_10)) break;
            ShipyardStockRecord stockRecord{};
            stockRecord.field_0 = kTable_ShipyardStockRecord;
            stockRecord.field_4 = 0;
            stockRecord.field_8 = 0;
            stockRecord.field_10 = 0;
            stockRecord.field_14 = 0;
            stockRecord.field_18 = 0u;
            auto* object10 = &vehicleClass2.shipyard_4->field_770;
            exe::function_8499A0(object10, &stockRecord);
            const s32 value_10 = stockRecord.field_10;
            stockRecord.field_0 = kTable_ShipyardStockRecord;
            if (value_10 != 0) {
                exe::STL_StringRange_Destroy_1C(value_10, stockRecord.field_14, &stockRecord.field_C, vehicleClass2.vtable);
                exe::free(stockRecord.field_10);
            }
            auto* vehicleClass_83 = object10->vehicleClass_8.get();
            checked::checkIteratorRange(at<u32>(object10, 4), addressOf(vehicleClass_83));
            local2.vehicleClass_4.address = addressOf(vehicleClass_83);
            checked::checkIteratorPoint(object10, addressOf(vehicleClass_83) - 32);
            checked::checkIterator(addressOf(vehicleClass_83) - 32 < at<u32>(object10, 8));
            auto* object11 = as<Object_16>(advance(vehicleClass_83, -32));
            vehicleClass.vehicleClass_10.address = local.address;
            local2.vehicleClass_0.address = addressOf(&vehicleClass.field_C);
            exe::LuaReader_EnterKey(&luaReader, 1, vehicleClass.vehicleClass_10);
            local2.vehicleClass_0.address = addressOf(&vehicleClass.field_C);
            vehicleClass.field_C = 1;
            vehicleClass.vehicleClass_10.address = addressOf(&vehicleClass2);
            local2.vehicleClass_0.address = addressOf(&vehicleClass.shipyard_4);
            exe::LuaReader_ReadField(&luaReader, 0, kText_classID, vehicleClass.field_C, vehicleClass.vehicleClass_10);
            auto* vtable = vehicleClass2.vtable.get();
            Shipyard* orCreate{};
            if (vtable == pointer<VehicleClass>(0xFFFFFFFF)) {
                orCreate = nullptr;
            }
            else {
                orCreate = exe::VehicleClass_GetOrCreate(vtable, 1, 0);
            }
            object11->shipyard_4.address = addressOf(orCreate);
            local2.vehicleClass_0.address = addressOf(&vehicleClass.field_C);
            vehicleClass.field_C = 1;
            vehicleClass.vehicleClass_10.address = addressOf(advance(object11, 8));
            local2.vehicleClass_0.address = addressOf(&vehicleClass.shipyard_4);
            exe::LuaReader_ReadField(&luaReader, 0, kText_num, vehicleClass.field_C, vehicleClass.vehicleClass_10);
            local2.vehicleClass_0.address = addressOf(&vehicleClass.field_C);
            vehicleClass.field_C = 1;
            vehicleClass.vehicleClass_10.address = addressOf(&vehicleClass3);
            local2.vehicleClass_0.address = addressOf(&vehicleClass.shipyard_4);
            exe::LuaReader_ReadField(&luaReader, 0, kText_nameVecSize, vehicleClass.field_C, vehicleClass.vehicleClass_10);
            for (vehicleClass10 = nullptr; s32(addressOf(vehicleClass10)) < s32(vehicleClass3.vtable.address); vehicleClass10 = advance(vehicleClass10, 1)) {
                vehicleClass4.vtable.address = 0;
                vehicleClass4.shipyard_4.address = 0;
                vehicleClass.vehicleClass_10.address = addressOf(vehicleClass10);
                vehicleClass.field_C = kText_nameVec_d;
                exe::FormatToBuffer16(&vehicleClass5, kText_nameVec_d, addressOf(vehicleClass10));
                local2.vehicleClass_0.address = addressOf(&vehicleClass.field_C);
                vehicleClass.field_C = 0;
                vehicleClass.vehicleClass_10.address = addressOf(&vehicleClass4);
                local2.vehicleClass_0.address = addressOf(&vehicleClass.shipyard_4);
                exe::LuaReader_ReadField(&luaReader, 0, &vehicleClass5, vehicleClass.field_C, vehicleClass.vehicleClass_10);
                shipyard_47 = vehicleClass4.shipyard_4.get();
                if (!shipyard_47) shipyard_47 = pointer<Shipyard>(game::exe::var::data::data_F87541);
                CharacterString characterString{};
                characterString.field_18 = 15u;
                characterString.field_14 = 0;
                part<u8>(characterString.field_4, 0) = 0;
                exe::CharacterString_AssignCounted(&characterString, shipyard_47, s32(std::strlen(as<char>(shipyard_47))));
                exe::function_849170(&object11->field_C, &characterString);
                if (characterString.field_18 >= 16u) exe::free(characterString.field_4);
                as<String>(&vehicleClass4)->destroy();
            }
            local2.vehicleClass_0.address = addressOf(&vehicleClass.field_C);
            vehicleClass.field_C = 1;
            vehicleClass.vehicleClass_10.address = addressOf(advance(object11, 28));
            local2.vehicleClass_0.address = addressOf(&vehicleClass.shipyard_4);
            exe::LuaReader_ReadField(&luaReader, 0, kText_nameIdx, vehicleClass.field_C, vehicleClass.vehicleClass_10);
            exe::LuaReader_LeaveKeyThunk(&luaReader);
            local.address = addressOf(advance(local.get(), 1));
        }
        exe::LuaReader_LeaveKeyThunk(&luaReader);
        vehicleClass2.vtable.address = addressOf(&vehicleClass.field_C);
        exe::LuaReader_EnterKey(&luaReader, 0, kText_hangarVec);
        VehicleClass* vehicleClass11 = nullptr;
        for (;;) {
            local2.vehicleClass_0.address = addressOf(&vehicleClass.field_C);
            if (!exe::LuaReader_HasKey(&luaReader, 1, vehicleClass11)) break;
            vehicleClass5.vtable.address = addressOf(pointer<VehicleClass>(kTable_Shipyard));
            vehicleClass5.shipyard_4.address = 0;
            vehicleClass5.shipyard_8.address = 0;
            vehicleClass5.field_C = 0;
            auto* vehicleClass12 = &vehicleClass2.shipyard_4->field_780;
            exe::function_848150(vehicleClass12, &vehicleClass5);
            vehicleClass5.vtable.address = addressOf(pointer<VehicleClass>(kTable_Shipyard));
            auto* shipyard_8 = vehicleClass12->shipyard_8.get();
            checked::checkIteratorRange(at<u32>(vehicleClass12, 4), addressOf(shipyard_8));
            vehicleClass4.vtable.address = addressOf(vehicleClass12);
            vehicleClass4.shipyard_4.address = addressOf(shipyard_8);
            checked::checkIteratorPoint(vehicleClass12, addressOf(shipyard_8) - 16);
            checked::checkIterator(addressOf(shipyard_8) - 16 < at<u32>(vehicleClass12, 8));
            auto* object12 = as<Object_17>(advance(shipyard_8, -16));
            local2.vehicleClass_0.address = addressOf(&vehicleClass.field_C);
            exe::LuaReader_EnterKey(&luaReader, 1, vehicleClass11);
            local2.vehicleClass_0.address = addressOf(&vehicleClass.field_C);
            callVirtual(&luaReader, 4, {0, kText_object, 4, &vehicleClass2});
            object12->vehicleClass_4.address = vehicleClass2.vtable.address;
            local2.vehicleClass_0.address = addressOf(&vehicleClass.field_C);
            callVirtual(&luaReader, 4, {0, kText_path, 4, &vehicleClass3});
            object12->vehicleClass_8.address = vehicleClass3.vtable.address;
            local2.vehicleClass_0.address = addressOf(&vehicleClass.field_C);
            callVirtual(&luaReader, 4, {0, kText_entity, 4, &local});
            object12->vehicleClass_C.address = local.address;
            exe::LuaReader_LeaveKeyThunk(&luaReader);
            vehicleClass11 = advance(vehicleClass11, 1);
        }
        exe::LuaReader_LeaveKeyThunk(&luaReader);
        vehicleClass2.vtable.address = addressOf(&vehicleClass.field_C);
        exe::LuaReader_EnterKey(&luaReader, 0, kText_slotVec);
        local.address = 0;
        while (exe::LuaReader_HasKey(&luaReader, 1, local)) {
            local3.field_0 = kTable_HudSupportManagerScreen;
            local3.field_4 = 0;
            local3.field_8 = 0;
            local3.field_C = -1;
            local3.field_28 = 15u;
            local3.field_24 = 0;
            local3.field_14 = 0;
            local3.field_2C = 0;
            local3.field_30 = 0;
            local3.field_34.shipyard_4.address = 0;
            local3.field_34.shipyard_8.address = 0;
            local3.field_34.field_C = 0;
            local3.field_34.observer_14.address = 0;
            part<u8>(local3.field_34.vehicleClass_10, 0) = 1;
            local3.field_34.vtable.address = addressOf(pointer<VehicleClass>(kTable_FrontEndManager));
            auto* object13 = as<Object_18>(&vehicleClass2.shipyard_4->field_780.vehicleClass_10);
            exe::function_849280(object13, &local3);
            local3.field_0 = kTable_HudSupportManagerScreen;
            vehicleClass4.vtable.address = addressOf(&local3.field_34);
            local3.field_34.vtable.address = addressOf(pointer<VehicleClass>(kTable_TargetObserver));
            auto* observer_144 = local3.field_34.observer_14.get();
            if (observer_144) exe::Observer_UnregisterPair(observer_144, &local3.field_34);
            exe::CallbackOwner_Destroy(&local3.field_34);
            if (local3.field_28 >= 16u) exe::free(at<s32>(&local3, 20));
            auto* shipyard_82 = object13->shipyard_8.get();
            checked::checkIteratorRange(at<u32>(object13, 4), addressOf(shipyard_82));
            vehicleClass4.shipyard_4.address = addressOf(shipyard_82);
            checked::checkIteratorPoint(object13, addressOf(shipyard_82) - 76);
            checked::checkIterator(addressOf(shipyard_82) - 76 < at<u32>(object13, 8));
            auto* object14 = as<Object_20>(advance(shipyard_82, -76));
            exe::LuaReader_EnterKey(&luaReader, 1, local);
            exe::LuaReader_ReadField(&luaReader, 0, kText_state, 1, &object14->field_4);
            exe::LuaReader_ReadField(&luaReader, 0, kText_classID, 1, &vehicleClass2);
            auto* vtable2 = vehicleClass2.vtable.get();
            Shipyard* orCreate2{};
            if (vtable2 == pointer<VehicleClass>(0xFFFFFFFF)) {
                orCreate2 = nullptr;
            }
            else {
                orCreate2 = exe::VehicleClass_GetOrCreate(vtable2, 1, 0);
            }
            object14->field_4.shipyard_4.address = addressOf(orCreate2);
            exe::LuaReader_ReadField(&luaReader, 0, kText_equIdx, 1, &object14->field_4.shipyard_8);
            exe::LuaReader_ReadFieldOrDefault(&luaReader, 0, kText_hangarIndex, 1, &vehicleClass3, 1, -1);
            auto* vtable3 = vehicleClass3.vtable.get();
            auto* shipyard_48 = vehicleClass2.shipyard_4.get();
            if (vtable3 != pointer<VehicleClass>(0xFFFFFFFF)) {
                checked::checkIndexShift<4>(&shipyard_48->field_780, addressOf(vtable3));
                at<s32>(object14, 44) = addressOf(advance(shipyard_48->field_780.shipyard_4.get(), s32(addressOf(vtable3) << 4)));
            }
            callVirtual(&luaReader, 4, {0, kText_entity, 4, &local2});
            auto* vehicleClass_0 = local2.vehicleClass_0.get();
            object14->vehicleClass_30.address = addressOf(vehicleClass_0);
            if (vehicleClass_0) exe::Observer_RegisterPair(vehicleClass_0, &shipyard_48->field_10);
            exe::LuaReader_LeaveKeyThunk(&luaReader);
            local.address = addressOf(advance(local.get(), 1));
        }
        exe::LuaReader_LeaveKeyThunk(&luaReader);
        WeaponDirector* child_20 = pointer<WeaponDirector>(vehicleClass2.shipyard_4->field_780.field_20);
        callVirtual(&luaReader, 1, {0, kText_gameUnit});
        exe::WeaponDirector_VisitEnables(child_20, &luaReader);
        callVirtual(&luaReader, 2);
        s32 leaveKeyThunk = exe::LuaReader_LeaveKeyThunk(&luaReader);
        luaReader.table = kTable_LuaReader;
        auto* luaObject_8 = luaReader.luaObject_8.get();
        if (luaObject_8) {
            auto* luaObject_C = luaReader.luaObject_C.get();
            if (luaObject_8 != luaObject_C) {
                do {
                    leaveKeyThunk = exe::LuaObject_Destruct(luaObject_8, leaveKeyThunk);
                    luaObject_8 = advance(luaObject_8, 20);
                } while (luaObject_8 != luaObject_C);
                luaObject_8 = luaReader.luaObject_8.get();
            }
            exe::free(luaObject_8);
        }
        shipyard_46 = vehicleClass2.shipyard_4.get();
        luaReader.luaObject_8.address = 0;
        luaReader.luaObject_C.address = 0;
        luaReader.field_10 = 0;
        luaReader.table = kTable_LuaReader_;
    }
    return callVirtual<s32>(shipyard_46, 54);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::Shipyard_LoadFromProperties), "auto_ships", "Shipyard_LoadFromProperties", GAME_MEMBER(Shipyard_LoadFromProperties)},
};
const bool installed = install(rows);
}  // namespace
}
