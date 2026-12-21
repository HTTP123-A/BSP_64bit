#include "own/scene/world_state.h"
// xscene407a50_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene407a50_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene407a50 {
namespace {
// 407A50
void DYN_EdgeHashMap_Find(DYN* self, Ref<Object_77>* key, Ref<Object_77>* map) {
    const s32 value = self->field_0 * 65536 + self->field_2;
    const u32 value2 = (value - 0x1f6d3977) ^ 0x4E67C6A7u;
    const u32 value3 = value2 ^ (s32(value2 >> 2) + s32(value2 * 32) + value);
    const u32 value4 = value3 ^ (s32(value3 >> 2) + s32(value3 * 32) + value);
    const u32 value5 = value4 ^ (s32(value4 >> 2) + s32(value4 * 32) + value);
    const s32 value6 = (u8(s32(value5 * 32) + s32(value5 >> 2) + value) ^ value5) & 0x7Fu;
    auto* map2 = map[value6].get();
    while (map2) {
        if (map2->field_0 * 65536 + map2->field_2 == value) {
            (*key).address = addressOf(map2);
            return;
        }
        map2 = map2->field_10.get();
    }
    (*key).address = 0;
}

// 407AF0
// to polish: 6 places without a name
void DYN_EdgeHashMap_FindOrInsert(DYN* dyn, Object_78* object) {
    const s32 value = dyn->field_2 + dyn->field_0 * 65536;
    const u32 value2 = (value - 0x1f6d3977) ^ 0x4E67C6A7u;
    const u32 value3 = value2 ^ (s32(value2 >> 2) + s32(value2 * 32) + value);
    const u32 value4 = value3 ^ (s32(value3 >> 2) + s32(value3 * 32) + value);
    const u32 value5 = value4 ^ (s32(value4 >> 2) + s32(value4 * 32) + value);
    const s32 value6 = (u8(s32(value5 >> 2) + s32(value5 * 32) + value) ^ value5) & 0x7Fu;
    Object_79* child_10 = pointer<Object_79>(at<s32>(object, value6 * 4));
    while (child_10) {
        if (child_10->field_0 * 65536 + child_10->field_2 == value) {
            exe::DYN_EdgeHashMap_CopyKeyValue(dyn, child_10);
            return;
        }
        child_10 = child_10->field_10.get();
    }
    ++object->field_200;
    auto* allocate2 = exe::Mit_PoolAllocator_20_128_Allocate();
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        exe::DYN_EdgeHashMap_CopyValue(dyn, allocate2);
    }
    allocate2->field_10.address = at<s32>(object, value6 * 4);
    allocate2->field_C.address = 0;
    Object_79* object2 = pointer<Object_79>(at<s32>(object, value6 * 4));
    if (object2) object2->field_C.address = addressOf(allocate2);
    at<s32>(object, value6 * 4) = addressOf(allocate2);
}

// 43F8E0
s32 function_43F8E0(Object_53* self, s32 arg1) {
    checked::checkIndex<4>(self, arg1);
    return s32(u32(self->field_4) + u32(arg1) * 4u);
}

// 553300
s32 STL_allocator_allocate(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 16u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 16)));
}

// 556C20
void STL_xlen_throw_556C20() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 556C90
void STL_xlen_throw_556C90() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 557590
Object_38* STL_CheckedWordVector_CopyConstruct(Object_38* self, Object_39* object) {
    const u32 value_4 = object->field_4;
    const u32 value = value_4 != 0u ? u32(object->field_8 - s32(value_4) >> 2) : 0u;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (value == 0u) return self;
    if (value > 0x3FFFFFFFu) exe::STL_xlen_throw();
    const s32 allocate2 = exe::STL_allocator_allocate(value);
    self->field_4 = allocate2;
    self->field_8 = allocate2;
    self->field_C = allocate2 + s32(value * 4);
    const s32 value_8 = object->field_8;
    checked::checkIteratorRange(at<u32>(object, 4), value_8);
    const u32 value_42 = object->field_4;
    checked::checkIteratorRange(value_42, at<u32>(object, 8));
    const s32 value2 = value_42 & 0xFFFFFF00u;
    self->field_8 = exe::STL_UninitCopy(value_42, value_8, self->field_4, self, value2, value2);
    return self;
}

// 55A290
Object_75* STL_IntScalarTreeMap_AllocateCopyNode_N20(s32 arg1, s32 arg2, s32 arg3, Object_74* object, s32 arg5) {
    auto* allocate2 = as<Object_75>(allocate(32u));
    if (!allocate2) return allocate2;
    allocate2->field_0 = arg1;
    allocate2->field_4 = arg2;
    allocate2->field_8 = arg3;
    allocate2->field_C = object->field_0;
    exe::STL_IntScalarTree_CopyConstruct_N18(&allocate2->field_10, &object->field_4);
    allocate2->field_1C = u8(arg5);
    allocate2->field_1D = 0;
    return allocate2;
}

// 55B150
Object_70* STL_CheckedStringVectorVector_CopyConstruct(Object_70* self, Object_71* object) {
    const u32 value_4 = object->field_4;
    const u32 value = value_4 != 0u ? u32(object->field_8 - s32(value_4) >> 4) : 0u;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (value == 0u) return self;
    if (value > 0xFFFFFFFu) exe::STL_xlen_throw_556C90();
    const s32 allocate2 = exe::STL_allocator_allocate_553300(value);
    self->field_4 = allocate2;
    self->field_8 = allocate2;
    self->field_C = s32(value * 16) + allocate2;
    const s32 value_8 = object->field_8;
    checked::checkIteratorRange(at<u32>(object, 4), value_8);
    const u32 value_42 = object->field_4;
    checked::checkIteratorRange(value_42, at<u32>(object, 8));
    const s32 value2 = value_42 & 0xFFFFFF00u;
    self->field_8 = exe::TMPL_NativeStringVector_UninitCopy(value_42, value_8, self->field_4, self, value2, value2);
    return self;
}

// 703920
bool STL_Vector_Buy_MessageTimedKeys(Object_1* self, Bad_alloc_std* bad_alloc_std) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (!bad_alloc_std) return false;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0x9249249)) exe::function_703710();
    const s32 result = exe::function_701CA0(bad_alloc_std);
    self->field_4 = result;
    self->field_8 = result;
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 28;
    return true;
}

// 703C20
Object_3* STL_MessageTimedKeys_CopyConstruct(Object_3* self, Object_4* object) {
    u32 value_4 = object->field_4;
    if (value_4 != 0u) {
        const s32 value = object->field_8 - s32(value_4);
        const u32 value2 = value / 28;
        value_4 = value2;
    }
    if (exe::STL_Vector_Buy_MessageTimedKeys(self, value_4)) {
        const s32 value_8 = object->field_8;
        checked::checkIteratorRange(at<u32>(object, 4), value_8);
        const u32 value_42 = object->field_4;
        checked::checkIteratorRange(value_42, at<u32>(object, 8));
        const s32 value3 = value_42 & 0xFFFFFF00u;
        self->field_8 = exe::STL_UninitCopy_MessageTimedKeys(value_42, value_8, self->field_4, self, value3, value3);
    }
    return self;
}

// 72D950
void Gun_Destruct(Gun* self) {
    self->table = kTable_Gun;
    self->icon = kTable_Gun_;
    self->runtimeSensitivities = kTable_Gun__;
    self->stepYaw = kTable_Gun___;
    self->field_1E4 = kTable_Gun____;
    self->field_310 = kTable_Gun_____;
    auto* continuousEffect = self->continuousEffect.get();
    if (continuousEffect) {
        exe::PointEffect_StopChildren(continuousEffect);
        continuousEffect->field_9 = 1;
    }
    auto* object = &self->barrelEffects;
    for (;;) {
        auto* child_4 = object->field_4.get();
        if (!child_4 || object->field_8 - s32(addressOf(child_4)) >> 2 == 0) break;
        const s32 value_8 = object->field_8;
        checked::checkIteratorRange(at<u32>(object, 4), value_8);
        checked::checkIteratorPoint(object, u32(value_8) - 4u);
        checked::checkIterator(u32(value_8) - 4u < at<u32>(object, 8));
        s32* p = pointer<s32>(u32(value_8) - 4u);
        if (*p != 0) {
            const s32 value_82 = object->field_8;
            checked::checkIteratorRange(at<u32>(object, 4), value_82);
            checked::checkIteratorPoint(object, u32(value_82) - 4u);
            checked::checkIterator(u32(value_82) - 4u < at<u32>(object, 8));
            Ref<Object_50>* p2 = pointer<Ref<Object_50>>(u32(value_82) - 4u);
            const s32 value_83 = object->field_8;
            auto* child_C = (*p2)->field_C.get();
            checked::checkIteratorRange(at<u32>(object, 4), value_83);
            checked::checkIteratorPoint(object, u32(value_83) - 4u);
            checked::checkIterator(u32(value_83) - 4u < at<u32>(object, 8));
            Ref<Object_52>* p3 = pointer<Ref<Object_52>>(u32(value_83) - 4u);
            auto* p32 = (*p3).get();
            if (p32) {
                callVirtual(p32, 1, {1});
                (*p3).address = 0;
            }
            letGo(child_C);
        }
        auto* child_42 = object->field_4.get();
        if (child_42) {
            const s32 value_84 = object->field_8;
            if (value_84 - s32(addressOf(child_42)) >> 2 != 0) object->field_8 = value_84 - 4;
        }
    }
    auto* shotOrder = self->shotOrder.get();
    if (shotOrder) {
        callVirtual(shotOrder, 0, {1});
        self->shotOrder.address = 0;
    }
    auto* reloadTimers = self->reloadTimers.get();
    if (reloadTimers) {
        exe::free_BF6989(reloadTimers);
        self->reloadTimers.address = 0;
    }
    const s32 secondaryTimers = self->secondaryTimers;
    if (secondaryTimers != 0) {
        exe::free_BF6989(secondaryTimers);
        self->secondaryTimers = 0;
    }
    auto* continuousEffect2 = self->continuousEffect.get();
    if (continuousEffect2) {
        letGo(continuousEffect2);
        self->continuousEffect.address = 0;
    }
    exe::ObserverLink_DestroyBase(&self->field_458);
    exe::GunShotDecision_Destruct(&self->allGuns);
    auto* child_43 = object->field_4.get();
    if (child_43) exe::free(child_43);
    object->field_4.address = 0;
    object->field_8 = 0;
    object->field_C = 0;
    const s32 value_4 = self->carrier.field_4;
    if (value_4 != 0) exe::free(value_4);
    auto* gunBarrelTable = &self->field_3A8;
    self->carrier.field_4 = 0;
    self->barrelsEnd = 0;
    self->field_3DC = 0;
    exe::NativeVector14_Resize(gunBarrelTable, 0);
    exe::free_BF6989(gunBarrelTable->field_0);
    exe::UnitTickableEntity_Destruct(self);
}

// 72E6D0
// to polish: 65 places without a name, block left with break, long
void Gun_SetupFromDescriptor(Gun* self) {
    struct { String part; u8 rest[176]; } string2_{};
    String& string2 = string2_.part;
    at<s32>(&string2, 12) = 0;
    exe::DeviceEntity_InitHealthAndParts(self);
    exe::GunShotDecision_InstallLineOfFirePredicate(&self->allGuns);
    const s32 muzzleCount = exe::GunClass_MuzzleCount(self->gunClass);
    self->barrelCount = floatOf(muzzleCount);
    self->torpedoRange = 0.0f;
    self->reloadTimers.address = addressOf(exe::operator_new((highProductUnsigned(u32(muzzleCount), 4u) != 0u ? -1 : 0) | muzzleCount * 4));
    const s32 barrelCount = bitsOf(self->barrelCount);
    self->secondaryTimers = addressOf(exe::operator_new((highProductUnsigned(u32(barrelCount), 4u) != 0u ? -1 : 0) | barrelCount * 4));
    Object_12 local{};
    String string{};
    if (self->field_3AC > 0) {
        at<s32>(&string2, 8) = 0;
        s32 value = 0;
        s32 value2 = 0;
        s32 value3{};
        Object_15* child_0{};
        do {
            const s32 groupSize = bitsOf(self->groupSize);
            const s32 value4 = at<s32>(self->gunClass->bulletRecords, at<s32>(&string2, 8) + 36) / groupSize;
            string.length = value4;
            string.length = bitsOf(float(double(string.length) + 0.49000000953674316));
            at<double>(&local, 0) = floatOf(string.length);
            auto* child_02 = self->field_3A8.field_0.get();
            string.length = bitsOf(float(std::floor(at<double>(&local, 0))));
            string.length = string.length;
            at<s32>(child_02, value + 8) = s32(floatOf(string.length));
            auto* child_03 = self->field_3A8.field_0.get();
            auto* p = as<s32>(&child_03->items_8[value]);
            if (at<s32>(child_03, value + 8) == 0) *p = 1;
            const s32 barrelCount2 = bitsOf(self->barrelCount);
            auto* new_ = as<Object_20>(exe::operator_new((highProductUnsigned(u32(barrelCount2), 4u) != 0u ? -1 : 0) | barrelCount2 * 4));
            at<s32>(self->field_3A8.field_0, value + 12) = addressOf(new_);
            s32 value5 = 0;
            while (value5 < s32(bitsOf(self->barrelCount))) {
                child_0 = self->field_3A8.field_0.get();
                value3 = at<s32>(child_0, value + 8) * value5 / s32(bitsOf(self->barrelCount));
                ++value5;
                at<s32>(pointer<u8>(at<s32>(child_0, value + 12)), value5 * 4 + -4) = value3;
            }
            at<s32>(&string2, 8) += 72;
            ++value2;
            value += 20;
        } while (value2 < self->field_3AC);
    }
    const s32 value_1FE4 = g_E188A8->field_1FE4;
    if (value_1FE4 == 0 || value_1FE4 == 1) exe::Gun_CreateAiBots(self);
    auto* scene = self->scene.get();
    if (scene && scene->field_4 == 2) {
        auto* child_8 = scene->field_8.get();
        auto* p2 = as<u16>(advance(child_8, 274));
        const s32 value6 = 0;
        for (s32 i = 0; i < self->field_3AC; ++i) at<u16>(self->field_3A8.field_0, i * 20 + 4) = p2[i];
        exe::Gun_SelectFireMode(self, child_8->field_110, 1);
    }
    self->field_450 = float(0.0);
    if (self->gunClass->reloadEffectFactory != 0) {
        auto* object = &self->barrelEffects;
        exe::function_72E370(object, self->barrelCount, 0);
        for (s32 j = 0; j < s32(bitsOf(self->barrelCount)); ++j) {
            checked::checkIndex<4>(object, j);
            object->field_4.get()[j] = 0;
        }
    }
    auto* descriptor = self->descriptor.get();
    if (::world::stateOf(descriptor).chainMode != 0) {
        self->yawNode.address = 0;
        self->pitchNode.address = 0;
        self->node_3C4.address = 0;
        if (self->gunClass->field_38 == 0) {
            const s32 allocateRawSlot = exe::NativeNode_AllocateRawSlot();
            string2.length = allocateRawSlot;
            Node* construct{};
            if (allocateRawSlot == 0) {
                construct = nullptr;
            }
            else {
                const s32 value_54 = self->gunClass->field_54;
                string.construct(pointer<char>(value_54));
                at<s32>(&string2, 12) = 1;
                construct = exe::Node_Construct(allocateRawSlot, &string);
            }
            const s32 value7 = at<u8>(&string2, 12) & 1;
            self->yawNode.address = addressOf(construct);
            if (value7 != 0) string.destroy();
            s32* p3 = pointer<s32>(self->yawNode->vtable + 56);
            auto* platformMountFrame = exe::Gun_PlatformMountFrame(self, advance(&string2, 56));
            call(u32(*p3), self->yawNode, {platformMountFrame});
            const s32 result = callVirtual<s32>(self->parent.get(), 6);
            exe::Node_SetParent(self->yawNode, result);
        }
        else {
            auto* model = self->model.get();
            auto* model2 = !model ? nullptr : model->model_160.get();
            auto* node_C = model2->node_C.get();
            self->yawNode.address = addressOf(node_C);
            s32* p4 = pointer<s32>(node_C->vtable + 56);
            auto* platformMountFrame2 = exe::Gun_PlatformMountFrame(self, advance(&string2, 56));
            call(u32(*p4), self->yawNode, {platformMountFrame2});
            const s32 result2 = callVirtual<s32>(self->parent.get(), 6);
            exe::Node_SetParent(self->yawNode, result2);
            auto* model3 = self->model.get();
            self->node_3C4.address = 0;
            self->pitchNode.address = 0;
            auto* model4 = !model3 ? nullptr : model3->model_160.get();
            auto* noteNode = exe::Model_FindNoteNode(model4, kText_base);
            self->node_3C4.address = addressOf(noteNode);
            if (noteNode) {
                auto* model5 = self->model.get();
                auto* model6 = !model5 ? nullptr : model5->model_160.get();
                auto* noteNode2 = exe::Model_FindNoteNode(model6, kText_barrel);
                self->pitchNode.address = addressOf(noteNode2);
                if (noteNode2 && self->gunClass->recoilLimit != 0.0) {
                    at<s32>(&string2, 56) = 0x72726162;
                    at<s32>(&string2, 64) = 0x5f746e6f;
                    at<s32>(&string2, 60) = 0x72666c65;
                    at<u8>(&string2, 68) = 0;
                    const s32 value8 = addressOf(advance(&string2, s32(std::strlen(as<char>(advance(&string2, 56)))) + 56));
                    string.length = value8;
                    exe::function_BF9010(1, value8, 10);
                    auto* noteNode3 = exe::Model_FindNoteNode(exe::Entity_GetVisualClassField160(self), advance(&string2, 56));
                    Node node{};
                    if (noteNode3) {
                        at<s32>(&string2, 12) = 0;
                        at<s32>(&string2, 8) = 0;
                        s32 value9 = 1;
                        do {
                            auto* gunClass = self->gunClass.get();
                            string2.length = addressOf(&node);
                            exe::STL_CheckedVector12_Resize(&gunClass->barrelPlaces, value9, node.vtable, local.field_0, local.field_4);
                            auto* gunClass2 = self->gunClass.get();
                            checked::checkIndex<12>(&gunClass2->barrelPlaces, value9 - 1);
                            auto* object2 = &gunClass2->barrelPlaces;
                            Vec3* p5 = pointer<Vec3>(object2->field_4 + at<s32>(&string2, 8));
                            auto* copyLocalPosition = exe::Node_CopyLocalPosition(noteNode3, advance(&string2, 120));
                            p5->x = copyLocalPosition->x;
                            p5->y = copyLocalPosition->y;
                            p5->z = copyLocalPosition->z;
                            auto* object3 = &self->carrier;
                            exe::function_72E430(object3, value9, 0, 0, 0, 0, 0);
                            checked::checkIndex<20>(object3, value9 - 1);
                            const s32 value_43 = self->carrier.field_4;
                            const s32 value10 = at<s32>(&string2, 12);
                            const s32 length2 = string.length;
                            at<s32>(&string2, 8) += 12;
                            Object_28* object4 = pointer<Object_28>(value_43 + value10);
                            ++value9;
                            object4->node_0.address = addressOf(noteNode3);
                            object4->field_4 = float(0.0);
                            object4->field_8 = float(0.0);
                            object4->field_C = float(0.0);
                            at<s32>(&string2, 12) = value10 + 20;
                            exe::function_BF9010(value9, length2, 10);
                            noteNode3 = exe::Model_FindNoteNode(exe::Entity_GetVisualClassField160(self), advance(&string2, 56));
                        } while (noteNode3);
                    }
                }
            }
        }
        auto* platformMountFrame3 = exe::Gun_PlatformMountFrame(self, advance(&string2, 56));
        self->localPose = platformMountFrame3->field_0;
        self->field_78 = platformMountFrame3->field_4;
        self->field_7C = platformMountFrame3->field_8;
        self->field_80 = platformMountFrame3->field_C;
        self->field_84 = platformMountFrame3->field_10;
        self->field_88 = platformMountFrame3->field_14;
        self->field_8C = platformMountFrame3->field_18;
        self->field_90 = platformMountFrame3->field_1C;
        self->field_94 = platformMountFrame3->field_20;
        self->field_98 = platformMountFrame3->field_24;
        self->field_9C = platformMountFrame3->field_28;
        self->field_A0 = platformMountFrame3->field_2C;
        self->field_A4 = platformMountFrame3->field_30;
        self->wantedHeight = platformMountFrame3->field_34;
        self->field_AC = platformMountFrame3->field_38;
        self->field_B0 = platformMountFrame3->field_3C;
        auto* firstChild = self->firstChild.get();
        self->worldIsFresh = 0;
        self->inverseIsFresh = 0;
        while (firstChild) {
            exe::SceneNode_InvalidateSubtreePose(firstChild);
            firstChild = firstChild->sceneNode_44.get();
        }
        const s32 value11 = 0;
        const s32 value12 = 0;
        for (s32 k = 0; k < self->gunClass->ammunitionCount; ++k) {
            const s32 value13 = at<u16>(self->gunClass->bulletRecords, k * 72 + 32);
            at<u16>(self->field_3A8.field_0, k * 20 + 4) = u16(value13);
        }
        if (self->field_358 != 0) {
            string2.construct(pointer<char>(kText_destroyed));
            callVirtual(self, 101, {&string2, 0});
            string2.destroy();
        }
    }
    do {
        auto* pitchNode = self->pitchNode.get();
        self->effectParent.address = 0;
        if (!pitchNode) {
            pitchNode = self->node_3C4.get();
            if (!pitchNode) {
                pitchNode = self->yawNode.get();
                if (!pitchNode) break;
            }
        }
        self->effectParent.address = addressOf(pitchNode);
    } while (false);
    for (s32 m = 0; m < s32(bitsOf(self->barrelCount)); ++m) {
        local.field_0 = bitsOf(float(0.0));
        exe::Gun_SetBarrelReloadTimer(self, m, local.field_0, 0);
    }
    at<s32>(&string2, 28) = 0;
    at<s32>(&string2, 32) = 0;
    at<s32>(&string2, 36) = 0;
    string2.construct(pointer<char>(kText_underwater));
    exe::Node_CollectDescendantsMatching(self->yawNode, advance(&string2, 24), &string2);
    string2.destroy();
    s32* p6 = pointer<s32>(at<s32>(&string2, 28));
    if (p6 && at<s32>(&string2, 32) - s32(addressOf(p6)) >> 2 != 0) {
        checked::checkIndex<4>(advance(&string2, 24), 0);
        const s32 p62 = *p6;
        local.field_0 = p62;
        local.field_0 = bitsOf(float(0.0));
        self->meshRoot = p62;
        exe::SceneNode_SetVisibilityFactor(p62, local.field_0, 0);
    }
    exe::Gun_ApplyDescriptorNodeFlag(self);
    advance(&string2, 16)->construct(pointer<char>(kText_gun));
    auto* yawNode = self->yawNode.get();
    at<float>(&string2, 40) = float(0.2939999997615814);
    at<float>(&string2, 44) = float(0.22550000250339508);
    at<float>(&string2, 48) = float(0.12150000035762787);
    at<float>(&string2, 52) = float(1.0);
    exe::Model_GetDiffuseColorByEffect_Provisional(yawNode, advance(&string2, 16), advance(&string2, 40));
    advance(&string2, 16)->destroy();
    s32* p7 = pointer<s32>(at<s32>(&string2, 28));
    if (p7) exe::free(p7);
}

// 72F060
void Gun_LoadSavedState(Gun* self) {
    exe::DeviceEntity_SetLuaClass(self);
    auto* scene = self->scene.get();
    if (scene && scene->field_4 == 3) {
        OnGameStack<Object_30, 20> local_;
        Object_30& local = *local_.get();
        exe::SEntity_GetSavedEntityLuaData(self, &local);
        struct { Object_31 part; u8 rest[4]; } local2_{};
        Object_31& local2 = local2_.part;
        exe::LuaReader_Construct_placed(&local2.field_4, &local);
        exe::LuaReader_EnterKey(&local2.field_4, 0, kText_gun_);
        local2.field_0.address = addressOf(&local.field_C);
        exe::LuaReader_EnterKey(&local2.field_4, 0, kText_fireModeAmmo);
        s32 value = 0;
        s32 value2 = 0;
        while (value < self->field_3AC) {
            auto* object = as<Object_16>(advance(self->field_3A8.field_0.get(), value2));
            callVirtual(&local2.field_4, 4, {1, value, 1, &local2});
            ++value;
            object->field_4 = part<u16>(local2.field_0, 0);
            value2 += 20;
        }
        exe::LuaReader_LeaveKeyThunk(&local2.field_4);
        callVirtual(&local2.field_4, 4, {0, kText_fireMode, 1, &local2});
        exe::Gun_SelectFireMode(self, local2.field_0, 1);
        exe::LuaReader_ReadField(&local2.field_4, 0, kText_destroyed, 3, &self->destroyed);
        exe::LuaReader_EnterKey(&local2.field_4, 0, kText_barrelRecoilVec);
        u32 value3 = 0u;
        s32 value4 = 0;
        for (;;) {
            const s32 value_4 = self->carrier.field_4;
            if (value_4 == 0) break;
            const u32 value5 = (self->barrelsEnd - value_4) / 20;
            if (value3 >= value5) break;
            exe::LuaReader_EnterKey(&local2.field_4, 1, value3);
            checked::checkIndex<20>(&self->carrier, value3);
            exe::LuaReader_ReadField(&local2.field_4, 0, kText_dist, 2, self->carrier.field_4 + value4 + 4);
            checked::checkIndex<20>(&self->carrier, value3);
            exe::LuaReader_ReadField(&local2.field_4, 0, kText_speed, 2, self->carrier.field_4 + value4 + 8);
            checked::checkIndex<20>(&self->carrier, value3);
            exe::LuaReader_ReadField(&local2.field_4, 0, kText_DT, 2, self->carrier.field_4 + value4 + 12);
            exe::LuaReader_LeaveKeyThunk(&local2.field_4);
            ++value3;
            value4 += 20;
        }
        exe::LuaReader_LeaveKeyThunk(&local2.field_4);
        exe::LuaReader_ReadField(&local2.field_4, 0, kText_throwA, 2, &self->throwA);
        exe::LuaReader_ReadField(&local2.field_4, 0, kText_throwB, 2, &self->throwB);
        exe::LuaReader_EnterKey(&local2.field_4, 0, kText_loadTime);
        auto* p = &self->barrelCount;
        if (s32(bitsOf(self->barrelCount)) > 0) {
            s32 value6 = 0;
            do {
                const s32 value7 = value6 * 4;
                exe::LuaReader_ReadField(&local2.field_4, 1, value6, 2, advance(self->reloadTimers.get(), value7));
                ++value6;
                at<float>(self->reloadTimers, value7) = 0.0f;
            } while (value6 < s32(bitsOf(*p)));
        }
        exe::LuaReader_LeaveKeyThunk(&local2.field_4);
        exe::LuaReader_ReadField(&local2.field_4, 0, kText_barrelDelayTime, 2, &self->field_450);
        if (exe::LuaReader_HasKey(&local2.field_4, 0, kText_genParam)) {
            exe::LuaReader_EnterKey(&local2.field_4, 0, kText_genParam);
            auto* andCreate = exe::GunShotCommand_ReadAndCreate(&local2.field_4);
            exe::LuaReader_LeaveKeyThunk(&local2.field_4);
            if (andCreate) {
                auto* shotOrder = self->shotOrder.get();
                if (shotOrder) {
                    callVirtual(shotOrder, 0, {1});
                    self->shotOrder.address = 0;
                }
                self->shotOrder.address = addressOf(andCreate);
            }
        }
        exe::LuaReader_ReadField(&local2.field_4, 0, kText_delayGroupSize, 1, &self->groupSize);
        exe::LuaReader_ReadField(&local2.field_4, 0, kText_delayGroupIndex, 1, &self->groupPlace);
        exe::LuaReader_ReadField(&local2.field_4, 0, kText_delayGroupCnt, 1, &self->field_444);
        exe::LuaReader_ReadField(&local2.field_4, 0, kText_contFiring, 3, &self->triggerHeld);
        exe::LuaReader_ReadField(&local2.field_4, 0, kText_nextFireBarrel, 1, &self->torpedoRange);
        exe::LuaReader_ReadField(&local2.field_4, 0, kText_barrelNum, 1, p);
        exe::LuaReader_LeaveKeyThunk(&local2.field_4);
        local2.field_4.table = kTable_LuaReader;
        auto* luaObject_C = local2.luaObject_C.get();
        if (luaObject_C) {
            auto* luaObject_10 = local2.luaObject_10.get();
            if (luaObject_C != luaObject_10) {
                auto* destruct = luaObject_C;
                do {
                    destruct = exe::LuaObject_Destruct(luaObject_C, destruct);
                    luaObject_C = advance(luaObject_C, 20);
                } while (luaObject_C != luaObject_10);
                luaObject_C = local2.luaObject_C.get();
            }
            exe::free(luaObject_C);
        }
    }
    self->side = self->owner->field_54;
}

// 92E170
Object_73* function_92E170(Object_72* self, Object_72* object, Object_73* object2, u32, u32, u32) {
    for (; self != object; ++self) {
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
            object2->field_8 = self->field_8;
            object2->field_C = self->field_C;
            object2->field_10 = self->field_10;
        }
        object2 = advance(object2, 20);
    }
    return object2;
}

// 954F90
Object_41* function_954F90(Object_40* self, Object_41* object) {
    auto* child_0 = object->field_0.get();
    if (!child_0) {
        self->field_4.address = object->field_4.address;
    }
    else {
        child_0->field_4.address = object->field_4.address;
    }
    auto* child_02 = object->field_0.get();
    if (!object->field_4) {
        --self->field_0;
        self->field_8.address = addressOf(child_02);
        exe::free(object);
        return nullptr;
    }
    auto* child_4 = object->field_4.get();
    child_4->field_0.address = addressOf(child_02);
    --self->field_0;
    exe::free(object);
    return child_4;
}

// 956BA0
// to polish: 3 places without a name
Object_45* unit_remove_gun(Object_43* self, Object_45* object, Object_46* object2) {
    if (!object2) return object;
    auto* child_4 = self->field_424.field_4.get();
    auto* object3 = &self->field_424;
    if (child_4) {
        bool leave{};
        for (;;) {
            leave = false;
            if (child_4->field_8.get() == object2) break;
            child_4 = child_4->field_4.get();
            if (!child_4) {
                leave = true;
                break;
            }
        }
        if (!leave) exe::function_954F90(object3, child_4);
    }
    const s32 value = object2->field_3F4->field_80 * 3;
    Object_45* child_42 = pointer<Object_45>(at<s32>(self, value * 4 + 920));
    auto* object4 = as<Object_44>(advance(self, value * 4 + 916));
    if (!child_42) return child_42;
    while (child_42->field_8.get() != object2) {
        child_42 = child_42->field_4.get();
        if (!child_42) return child_42;
    }
    auto* child_0 = child_42->field_0.get();
    if (!child_0) {
        object4->field_4.address = child_42->field_4.address;
    }
    else {
        child_0->field_4.address = child_42->field_4.address;
    }
    auto* child_02 = child_42->field_0.get();
    if (!child_42->field_4) {
        --object4->field_0;
        object4->field_8.address = addressOf(child_02);
        exe::free(child_42);
        return nullptr;
    }
    auto* child_43 = child_42->field_4.get();
    child_43->field_0.address = addressOf(child_02);
    --object4->field_0;
    exe::free(child_42);
    return child_43;
}

// 9B7A80
bool BotStateLevelBombPrepare_IsWaiting(BotStateLevelBombPrepare* self) {
    if (self->field_A0 == 0 && self->field_98 > -0.5f) return true;
    return false;
}

// 9B84A0
void BotTaskLevelBomb_SetState(BotTaskLevelBomb* self, Object_68* object) {
    auto* child_310 = self->field_310.get();
    if (object != child_310) {
        if (child_310) callVirtual(child_310, 2);
        self->field_310.address = addressOf(object);
        callVirtual(object, 1);
    }
}

// A837C0
s32 STL_SoundSampleTree_AllocateNode(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    const s32 allocate2 = addressOf(allocate(28u));
    if (allocate2 != 0) exe::STL_SoundSampleTree_ConstructNode(allocate2, arg1, arg2, arg3, arg4, arg5);
    return allocate2;
}

// AF0A60
// to polish: 3 places without a name
bool ParticleManagerPointers_RemoveSwapLast(ParticleManagerPointers* self, s32* to) {
    auto* child_0 = self->field_0.get();
    const s32 value_4 = self->field_4;
    const u32 value = addressOf(advance(child_0, value_4 * 4));
    s32 value2{};
    if (addressOf(child_0) >= value) {
        value2 = -1;
    }
    else {
        const s32 to2 = *to;
        auto* object = child_0;
        while (object->items_0[0] != to2) {
            object = advance(object, 4);
            if (addressOf(object) >= value) return false;
        }
        value2 = s32(addressOf(object) - addressOf(child_0)) >> 2;
        if (value2 != -1) {
            if (value2 != value_4 - 1) at<s32>(child_0, value2 * 4) = at<s32>(child_0, value_4 * 4 + -4);
            --self->field_4;
        }
    }
    return value2 != -1;
}

// ---- functions whose arguments come in registers
void enter_407A50(Cpu& c) { enterPrivate(c, 1, [&] { return DYN_EdgeHashMap_Find(incoming<DYN*>(c.ecx), incoming<Ref<Object_77>*>(c.eax), incomingArgument<Ref<Object_77>*>(c, 0)); }); }
void enter_407AF0(Cpu& c) { enterPrivate(c, 0, [&] { return DYN_EdgeHashMap_FindOrInsert(incoming<DYN*>(c.ebx), incoming<Object_78*>(c.edi)); }); }
void enter_956BA0(Cpu& c) { enterPrivate(c, 1, [&] { return unit_remove_gun(incoming<Object_43*>(c.ecx), incoming<Object_45*>(c.eax), incomingArgument<Object_46*>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::DYN_EdgeHashMap_Find_00407A50), "lanec_scene", "DYN_EdgeHashMap_Find", enter_407A50},
    {s32(game::exe::fn::other::DYN_EdgeHashMap_FindOrInsert_00407AF0), "lanec_scene", "DYN_EdgeHashMap_FindOrInsert", enter_407AF0},
    {EXE_ROW(fn::script::fn_43F8E0), "lanec_scene", "function_43F8E0", GAME_MEMBER(function_43F8E0)},
    {EXE_ROW(fn::other::STL_allocator_allocate_00553300), "lanec_scene", "STL_allocator_allocate", GAME_MEMBER(STL_allocator_allocate)},
    {EXE_ROW(fn::other::STL_xlen_throw_00556c20), "lanec_scene", "STL_xlen_throw_556C20", GAME_STDCALL(STL_xlen_throw_556C20)},
    {EXE_ROW(fn::other::STL_xlen_throw_00556c90), "lanec_scene", "STL_xlen_throw_556C90", GAME_STDCALL(STL_xlen_throw_556C90)},
    {EXE_ROW(fn::other::STL_CheckedWordVector_CopyConstruct_00557590), "lanec_scene", "STL_CheckedWordVector_CopyConstruct", GAME_MEMBER(STL_CheckedWordVector_CopyConstruct)},
    {EXE_ROW(fn::scene::STL_IntScalarTreeMap_AllocateCopyNode_N20), "lanec_scene", "STL_IntScalarTreeMap_AllocateCopyNode_N20", GAME_STDCALL(STL_IntScalarTreeMap_AllocateCopyNode_N20)},
    {EXE_ROW(fn::other::STL_CheckedStringVectorVector_CopyConstruct_0055), "lanec_scene", "STL_CheckedStringVectorVector_CopyConstruct", GAME_MEMBER(STL_CheckedStringVectorVector_CopyConstruct)},
    {EXE_ROW(fn::other::STL_Vector_Buy_MessageTimedKeys_00703920), "lanec_scene", "STL_Vector_Buy_MessageTimedKeys", GAME_MEMBER(STL_Vector_Buy_MessageTimedKeys)},
    {EXE_ROW(fn::other::STL_MessageTimedKeys_CopyConstruct_00703c20), "lanec_scene", "STL_MessageTimedKeys_CopyConstruct", GAME_MEMBER(STL_MessageTimedKeys_CopyConstruct)},
    {EXE_ROW(fn::weapons::BSP_Gun_Destruct), "lanec_scene", "Gun_Destruct", GAME_MEMBER(Gun_Destruct)},
    {EXE_ROW(fn::gun::setUp), "lanec_scene", "Gun_SetupFromDescriptor", GAME_MEMBER(Gun_SetupFromDescriptor)},
    {EXE_ROW(fn::gun::load), "lanec_scene", "Gun_LoadSavedState", GAME_MEMBER(Gun_LoadSavedState)},
    {EXE_ROW(fn::ships::fn_92E170), "lanec_scene", "function_92E170", GAME_REGISTERS(function_92E170)},
    {EXE_ROW(fn::weapons::fn_954F90), "lanec_scene", "function_954F90", GAME_MEMBER(function_954F90)},
    {s32(game::exe::fn::unit::removeGun), "lanec_scene", "unit_remove_gun", enter_956BA0},
    {EXE_ROW(fn::weapons::BSP_BotStateLevelBombPrepare_IsWaiting), "lanec_scene", "BotStateLevelBombPrepare_IsWaiting", GAME_MEMBER(BotStateLevelBombPrepare_IsWaiting)},
    {EXE_ROW(fn::weapons::BSP_BotTaskLevelBomb_SetState), "lanec_scene", "BotTaskLevelBomb_SetState", GAME_MEMBER(BotTaskLevelBomb_SetState)},
    {EXE_ROW(fn::scene::STL_SoundSampleTree_AllocateNode), "lanec_scene", "STL_SoundSampleTree_AllocateNode", GAME_STDCALL(STL_SoundSampleTree_AllocateNode)},
    {EXE_ROW(fn::effects::BSP_ParticleManagerPointers_RemoveSwapLast), "lanec_scene", "ParticleManagerPointers_RemoveSwapLast", GAME_MEMBER(ParticleManagerPointers_RemoveSwapLast)},
};
extern "C" const x32::Fn k3a_0072E6D0 = GAME_MEMBER(Gun_SetupFromDescriptor); extern "C" void k3_0072E6D0(x32::Cpu& c) { k3a_0072E6D0(c); }   // K3 direct target (W1 fix: on at 72E6D0, the world's chainMode is in its owner)
extern "C" const x32::Fn k3a_0043F8E0 = GAME_MEMBER(function_43F8E0); extern "C" void k3_0043F8E0(x32::Cpu& c) { k3a_0043F8E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00553300 = GAME_MEMBER(STL_allocator_allocate); extern "C" void k3_00553300(x32::Cpu& c) { k3a_00553300(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00556C20 = GAME_STDCALL(STL_xlen_throw_556C20); extern "C" void k3_00556C20(x32::Cpu& c) { k3a_00556C20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00556C90 = GAME_STDCALL(STL_xlen_throw_556C90); extern "C" void k3_00556C90(x32::Cpu& c) { k3a_00556C90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00557590 = GAME_MEMBER(STL_CheckedWordVector_CopyConstruct); extern "C" void k3_00557590(x32::Cpu& c) { k3a_00557590(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0055B150 = GAME_MEMBER(STL_CheckedStringVectorVector_CopyConstruct); extern "C" void k3_0055B150(x32::Cpu& c) { k3a_0055B150(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00703920 = GAME_MEMBER(STL_Vector_Buy_MessageTimedKeys); extern "C" void k3_00703920(x32::Cpu& c) { k3a_00703920(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00703C20 = GAME_MEMBER(STL_MessageTimedKeys_CopyConstruct); extern "C" void k3_00703C20(x32::Cpu& c) { k3a_00703C20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0092E170 = GAME_REGISTERS(function_92E170); extern "C" void k3_0092E170(x32::Cpu& c) { k3a_0092E170(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00954F90 = GAME_MEMBER(function_954F90); extern "C" void k3_00954F90(x32::Cpu& c) { k3a_00954F90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009B7A80 = GAME_MEMBER(BotStateLevelBombPrepare_IsWaiting); extern "C" void k3_009B7A80(x32::Cpu& c) { k3a_009B7A80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009B84A0 = GAME_MEMBER(BotTaskLevelBomb_SetState); extern "C" void k3_009B84A0(x32::Cpu& c) { k3a_009B84A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AF0A60 = GAME_MEMBER(ParticleManagerPointers_RemoveSwapLast); extern "C" void k3_00AF0A60(x32::Cpu& c) { k3a_00AF0A60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
