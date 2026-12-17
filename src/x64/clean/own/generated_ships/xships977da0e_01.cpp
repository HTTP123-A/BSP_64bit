// xships977da0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships977da0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships977da0e {
namespace {
// 977DA0
// to polish: 12 places without a name, block left with break
void WarningManager_ReportCaptureShip(WarningManager* self, EntityPose* subject, Object_3* rangeShip) {
    auto* child_24 = self->field_24.get();
    struct { String part; u8 rest[20]; } string3_{};
    String& string3 = string3_.part;
    at<s32>(&string3, 8) = kTable_WarningManager;
    at<s32>(&string3, 12) = addressOf(child_24);
    if (child_24) {
        call(imported(kImport_EnterCriticalSection), 0, {child_24});
        ++child_24->field_18;
    }
    String string{};
    String string2{};
    do {
        auto* object_6 = g_E188A8.get();
        if (object_6->field_1FE4 != 0 && self->field_D0 == 0) {
            s32 value_18EC = object_6->field_18EC;
            string2.length = value_18EC;
            if (value_18EC >= 0 && value_18EC <= 7 && g_F876A4 > 4.0f) {
                u32 value{};
                if (!subject && rangeShip->field_180 == value_18EC) {
                    auto* allocate2 = as<MessageWarning>(allocate(108u));
                    s32 constructWithId{};
                    if (!allocate2) {
                        constructWithId = 0;
                        value = 0u;
                    }
                    else {
                        exe::NativeString_Assign(&string3, kText_captureshiprange);
                        constructWithId = exe::MessageWarning_ConstructWithId(allocate2, &string3);
                        value = 1u;
                    }
                    value_18EC = exe::WarningManager_Report(self, constructWithId);
                    if (value & 1) {
                        value &= 0xFEu;
                        value_18EC = exe::NativeString_DestroyStorage(&string3);
                    }
                }
                else {
                    value = 0u;
                }
                if (!rangeShip && subject) {
                    if (subject->worldValid == 0) exe::EntityPose_RefreshWorld(subject, value_18EC);
                    at<float>(&string3, 16) = subject->field_FC;
                    at<float>(&string3, 20) = subject->field_100;
                    at<float>(&string3, 24) = subject->field_104;
                    exe::NativeString_Assign(&string3, kText_captureship);
                    const s32 value2 = subject->field_78C == 0 ? kText_supply : kText_base;
                    exe::NativeString_Assign(&string, value2);
                    exe::NativeString_Append(&string3, &string);
                    string.destroy();
                    string.length = bitsOf(callVirtualFloat(subject, 134));
                    auto* child_64 = g_E188A8->field_19CC->field_64.get();
                    char* characters{};
                    if (!child_64) {
                        characters = string3.characters.get();
                        if (!characters) break;
                    }
                    else {
                        bool leave = false;
                        s32 refreshWorld{};
                        for (;;) {
                            auto* entityPose_8 = child_64->entityPose_8.get();
                            if (entityPose_8->worldValid == 0) refreshWorld = exe::EntityPose_RefreshWorld(entityPose_8, refreshWorld);
                            const float x = entityPose_8->field_100 - at<float>(&string3, 20);
                            const float x2 = entityPose_8->field_FC - at<float>(&string3, 16);
                            const float x3 = entityPose_8->field_104 - at<float>(&string3, 24);
                            if (floatOf(string.length) > x * x + x2 * x2 + x3 * x3) {
                                refreshWorld = callVirtual<s32>(entityPose_8, 23, {12});
                                if (u8(refreshWorld) == 0) {
                                    refreshWorld = string2.length;
                                    if (entityPose_8->field_180 == refreshWorld) break;
                                }
                            }
                            child_64 = child_64->field_4.get();
                            if (!child_64) {
                                leave = true;
                                break;
                            }
                        }
                        if (!leave) {
                            auto* object_62 = g_E188A8.get();
                            const s32 value3 = at<s32>(pointer<u8>(at<s32>(object_62, object_62->field_18EC * 4 + 6348)), 40);
                            bool yes{};
                            if (subject->field_7B0 == value3) {
                                auto* allocate3 = as<MessageWarning>(allocate(108u));
                                s32 constructWithId2{};
                                if (!allocate3) {
                                    constructWithId2 = 0;
                                }
                                else {
                                    exe::NativeString_Assign(&string2, kText_own);
                                    auto* concat = exe::NativeString_Concat(&string3, &string, &string2);
                                    value = u8(value | 8) | 0x10u;
                                    constructWithId2 = exe::MessageWarning_ConstructWithId(allocate3, concat);
                                }
                                exe::WarningManager_Report(self, constructWithId2);
                                if (value & 0x10u) {
                                    value &= 0xEFu;
                                    exe::NativeString_DestroyStorage(&string);
                                }
                                yes = !(value & 8);
                            }
                            else {
                                auto* allocate4 = as<MessageWarning>(allocate(108u));
                                s32 constructWithId3{};
                                if (!allocate4) {
                                    constructWithId3 = 0;
                                }
                                else {
                                    exe::NativeString_Assign(&string2, kText_nmy);
                                    auto* concat2 = exe::NativeString_Concat(&string3, &string, &string2);
                                    value = u8(value | 2) | 4;
                                    constructWithId3 = exe::MessageWarning_ConstructWithId(allocate4, concat2);
                                }
                                exe::WarningManager_Report(self, constructWithId3);
                                if (value & 4) {
                                    value &= 0xFBu;
                                    exe::NativeString_DestroyStorage(&string);
                                }
                                yes = !(value & 2);
                            }
                            if (yes) {
                                characters = string3.characters.get();
                                if (!characters) break;
                            }
                            else {
                                exe::NativeString_DestroyStorage(&string2);
                                characters = string3.characters.get();
                                if (!characters) break;
                            }
                        }
                        else {
                            characters = string3.characters.get();
                            if (!characters) break;
                        }
                    }
                    SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string3.length + 1);
                    auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
                    exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
                }
            }
        }
    } while (false);
    const bool yes2 = !child_24;
    if (!yes2) {
        --child_24->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_24});
    }
}

// 97A220
ReconSubscription* ReconSubscription_Construct(ReconSubscription* self) {
    self->values = 0;
    self->field_8 = 0;
    auto* object = &self->field_10;
    self->vtable = kTable_ReconSubscription;
    self->entity = kTable_KillSubscription;
    auto* result = exe::function_96BA00();
    object->field_4.address = addressOf(result);
    result->field_F = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    auto* object2 = &self->field_20;
    self->oldLevel = kTable_KillSubscription_;
    auto* result2 = exe::function_96BA50();
    object2->field_4.address = addressOf(result2);
    result2->field_11 = 1;
    auto* child_44 = object2->field_4.get();
    child_44->field_4.address = addressOf(child_44);
    auto* child_45 = object2->field_4.get();
    child_45->field_0.address = addressOf(child_45);
    auto* child_46 = object2->field_4.get();
    child_46->field_8.address = addressOf(child_46);
    object2->field_8 = 0;
    auto* object3 = &self->field_30;
    self->newLevel = kTable_KillSubscription_;
    auto* result3 = as<Object_18>(exe::function_96BA50());
    object3->field_4.address = addressOf(result3);
    result3->field_11 = 1;
    auto* child_47 = object3->field_4.get();
    child_47->field_4.address = addressOf(child_47);
    auto* child_48 = object3->field_4.get();
    child_48->field_0.address = addressOf(child_48);
    auto* child_49 = object3->field_4.get();
    child_49->field_8.address = addressOf(child_49);
    object3->field_8 = 0;
    auto* object4 = &self->field_40;
    self->party = kTable_KillSubscription_;
    auto* result4 = as<Object_19>(exe::function_96BA50());
    object4->field_4.address = addressOf(result4);
    result4->field_11 = 1;
    auto* child_410 = object4->field_4.get();
    child_410->field_4.address = addressOf(child_410);
    auto* child_411 = object4->field_4.get();
    child_411->field_0.address = addressOf(child_411);
    auto* child_412 = object4->field_4.get();
    child_412->field_8.address = addressOf(child_412);
    object4->field_8 = 0;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::warningManager::reportCaptureShip), "auto_ships", "WarningManager_ReportCaptureShip", GAME_MEMBER(WarningManager_ReportCaptureShip)},
    {EXE_ROW(fn::ships::ReconSubscription_Construct), "auto_ships", "ReconSubscription_Construct", GAME_MEMBER(ReconSubscription_Construct)},
};
extern "C" const x32::Fn k3a_00977DA0 = GAME_MEMBER(WarningManager_ReportCaptureShip); extern "C" void k3_00977DA0(x32::Cpu& c) { k3a_00977DA0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
