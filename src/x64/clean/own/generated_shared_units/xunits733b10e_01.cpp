// xunits733b10e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include <string>
#include "xunits733b10e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "own/scene/property_or_zero.h"

namespace game::xlayout733b10e {
namespace {
// 743450
// to polish: 25 places without a name, block left with break, long
void LandConvoy_AttachAndBuildRoster(LandConvoy* self) {
    self->field_3A8 = 0;
    exe::MissionEntity_AttachLuaSelfWithResourceUsage(self);
    auto* child_C0 = self->field_C0.get();
    if (!child_C0 || child_C0->field_4 != 1) return;
    auto* find = ::scene::orZero(exe::ScenePropertyBag_Find(child_C0->field_8, kText_Reverse), "Reverse");   // memreview
    self->field_3A9 = part<u8>(find->field_C, 0);
    auto* find2 = ::scene::orZero(exe::ScenePropertyBag_Find(self->field_C0->field_8, kText_Speed), "Speed");
    const float x = find2->field_4 != 1 ? float(find2->field_C) : floatOf(find2->field_C);
    self->field_368 = x;
    auto* find3 = ::scene::orZero(exe::ScenePropertyBag_Find(self->field_C0->field_8, kText_Columns), "Columns");
    self->field_358 = find3->field_C;
    auto* find4 = ::scene::orZero(exe::ScenePropertyBag_Find(self->field_C0->field_8, kText_Rows), "Rows");
    self->field_354 = find4->field_C;
    auto* find5 = ::scene::orZero(exe::ScenePropertyBag_Find(self->field_C0->field_8, kText_ColumnGap), "ColumnGap");
    const float x2 = find5->field_4 != 1 ? float(find5->field_C) : floatOf(find5->field_C);
    self->field_360 = x2;
    auto* find6 = ::scene::orZero(exe::ScenePropertyBag_Find(self->field_C0->field_8, kText_HP), "HP");
    const float x3 = find6->field_4 != 1 ? float(find6->field_C) : floatOf(find6->field_C);
    self->field_364 = x3;
    auto* find7 = ::scene::orZero(exe::ScenePropertyBag_Find(self->field_C0->field_8, kText_RowGap), "RowGap");
    const float x4 = find7->field_4 != 1 ? float(find7->field_C) : floatOf(find7->field_C);
    self->field_35C = x4;
    auto* find8 = ::scene::orZero(exe::ScenePropertyBag_Find(self->field_C0->field_8, kText_Offset), "Offset");
    const float x5 = find8->field_4 != 1 ? float(find8->field_C) : floatOf(find8->field_C);
    const s32 value = self->field_354 * self->field_358;
    self->field_3AC = x5;
    auto* new_ = as<Object_15>(exe::operator_new((highProductUnsigned(u32(value), 4u) != 0u ? -1 : 0) | value * 4));
    const s32 value2 = self->field_354 * self->field_358;
    struct { Object_11 part; u8 rest[124]; } local_{};
    Object_11& local = local_.part;
    local.field_C.address = addressOf(new_);
    if (value2 > 0) {
        s32 value3 = 0;
        do {
            new_->items_0[value3] = -1;
            ++value3;
        } while (value3 < self->field_354 * self->field_358);
    }
    local.field_4.characters.address = addressOf(pointer<char>(0x1));
    Object_16* concatInt{};
    SizedStoragePool* singleton{};
    char* p{};
    s32 value_4{};
    char* p2{};
    Object_14* find9{};
    s32 value_C{};
    Object_15* child_C{};
    s32 length2{};
    SizedStoragePool* characters{};
    s32 value4{};
    s32 length3{};
    do {
        local.field_18.length = 0;
        local.field_18.characters.address = 0;
        exe::NativeString_Resize(&local.field_18, 4, 1);
        auto* characters2 = as<SizedStoragePool>(local.field_18.characters.get());
        const s32 length4 = local.field_18.length;
        if (characters2) std::memcpy(characters2, pointer<void>(kText_Type), u32(length4 + 1));
        auto* concatInt2 = exe::NativeString_ConcatInt(&local.field_18, &local.field_28, local.field_4.characters);
        s32 value_42 = concatInt2->field_4;
        if (value_42 == 0) value_42 = game::exe::var::data::data_E1AEC0;
        auto* find10 = exe::ScenePropertyBag_Find(self->field_C0->field_8, value_42);
        const s32 value5 = find10 && find10->field_4 == 6 ? find10->field_C : 0;
        auto* characters3 = as<SizedStoragePool>(local.field_28.characters.get());
        local.field_0 = value5;
        if (characters3) {
            SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(local.field_28.length + 1);
            auto* singleton2 = exe::SizedStoragePool_GetSingleton(characters3);
            exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters3, sizedStoragePool, 1);
        }
        if (characters2) {
            auto* singleton3 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters2, length4 + 1, 1);
        }
        auto* find11 = exe::ScenePropertyBag_Find(value5, kText_Type);
        local.field_4.length = find11->field_C;
        local.field_20.length = 1;
        do {
            local.field_10.length = 0;
            local.field_10.characters.address = 0;
            exe::NativeString_Resize(&local.field_10, 8, 1);
            characters = as<SizedStoragePool>(local.field_10.characters.get());
            length3 = local.field_10.length;
            if (characters) std::memcpy(characters, pointer<void>(kText_Position), u32(length3 + 1));
            concatInt = exe::NativeString_ConcatInt(&local.field_10, &local.field_30, local.field_20.length);
            value_4 = concatInt->field_4;
            if (value_4 == 0) value_4 = game::exe::var::data::data_E1AEC0;
            find9 = exe::ScenePropertyBag_Find(local.field_0, value_4);
            value_C = find9->field_C;
            local.field_30.destroy();
            if (characters) {
                singleton = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length3 + 1, 1);
            }
            if (value_C == 0) {
                if (self->field_354 * self->field_358 > 0) {
                    child_C = local.field_C.get();
                    length2 = local.field_4.length;
                    value4 = 0;
                    do {
                        child_C->items_0[value4] = length2;
                        ++value4;
                    } while (value4 < self->field_354 * self->field_358);
                }
            }
            else if (value_C > 0 && value_C <= self->field_354 * self->field_358) at<s32>(local.field_C, value_C * 4 + -4) = local.field_4.length;
            else if (value_C > 0) x32::glog("scene: a land convoy of %d x %d vehicles names a position %d, it is left out", self->field_354, self->field_358, value_C);   // memreview
            p = pointer<char>(local.field_20.length + 1);
            local.field_20.length = addressOf(p);
        } while (s32(addressOf(p)) <= 4);
        p2 = local.field_4.characters.get() + 1;
        local.field_4.characters.address = addressOf(p2);
    } while (s32(addressOf(p2)) <= 4);
    const s32 value6 = self->field_354 * self->field_358;
    self->field_3B8 = 0;
    local.field_4.length = 0;
    local.field_0 = 0;
    if (value6 > 0) {
        auto* object = &self->field_394;
        s32 value_0 = 0;
        Object_18* child_8{};
        u32 value7{};
        SizedStoragePool* child_0{};
        Object_18* child_82{};
        s32 value8{};
        do {
            const s32 value_03 = local.field_C->items_0[value_0];
            auto* memberClass = value_03 > 0 ? exe::VehicleClass_GetOrCreate(value_03, 1, value_0) : nullptr;   // memreview: a Type that is no class leaves its place empty
            if (value_03 > 0 && !memberClass) x32::glog("scene: a land convoy has a vehicle of class %d, which does not exist, its place stays empty", value_03);
            if (!memberClass) {
                const s32 value_43 = object->field_4;
                local.field_0 = 0;
                const u32 value9 = value_43 != 0 ? u32(s32(object->field_8.address) - value_43 >> 2) : 0u;
                if (value_43 != 0 && value9 < u32(object->field_C - value_43 >> 2)) {
                    auto* child_83 = object->field_8.get();
                    child_83->entity_0.address = 0;
                    object->field_8.address = addressOf(&child_83->field_4);
                }
                else {
                    auto* child_84 = object->field_8.get();
                    exe::function_743350(object, &local.field_20, object, child_84, &local);
                }
            }
            else {
                auto* result2 = callVirtual<char*>(memberClass, 10, {0});
                const s32 value_30 = self->field_30;
                const s32 value_3C = self->field_3C;
                local.field_4.characters.address = addressOf(result2);
                callVirtual(result2, 38, {value_3C, value_30, &self->field_74});
                auto* result = callVirtual<Object_19*>(self, 4 /* NamePointerOrFallback */);
                std::string name(as<char>(result));
                name += '-';
                const s32 value10 = local.field_4.length + 1;
                local.field_4.length = value10;
                exe::LandConvoy_BuildMemberName(&local.field_10, value10);
                name += local.field_10.text();
                child_0 = nullptr;
                auto* sizedStoragePool2 = pointer<SizedStoragePool>(u32(name.size()));
                SizedStoragePool* sizedStoragePool3 = pointer<SizedStoragePool>(at<s32>(result2, 340));
                if (sizedStoragePool2 != sizedStoragePool3) {
                    if (!sizedStoragePool2) {
                        SizedStoragePool* sizedStoragePool4 = pointer<SizedStoragePool>(at<s32>(result2, 344));
                        if (sizedStoragePool4 != sizedStoragePool2) {
                            auto* singleton4 = exe::SizedStoragePool_GetSingleton(sizedStoragePool4);
                            exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, sizedStoragePool4, advance(sizedStoragePool3, 1), 1);
                        }
                        at<s32>(result2, 344) = addressOf(sizedStoragePool2);
                        at<s32>(result2, 340) = addressOf(sizedStoragePool2);
                    }
                    else {
                        auto* allocateBlock = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(child_0), advance(sizedStoragePool2, 1), 1);
                        SizedStoragePool* sizedStoragePool5 = pointer<SizedStoragePool>(at<s32>(result2, 340));
                        SizedStoragePool* sizedStoragePool6 = pointer<SizedStoragePool>(at<s32>(result2, 344));
                        if (sizedStoragePool6) {
                            auto* sizedStoragePool7 = advance(sizedStoragePool5, 1);
                            auto* singleton5 = exe::SizedStoragePool_GetSingleton(sizedStoragePool7);
                            exe::SizedStoragePool_ReturnBlock(singleton5, singleton5, sizedStoragePool6, sizedStoragePool7, 1);
                        }
                        at<s32>(result2, 344) = addressOf(allocateBlock);
                        at<s32>(result2, 340) = addressOf(sizedStoragePool2);
                        allocateBlock->config[s32(addressOf(sizedStoragePool2))] = 0;
                        value_0 = local.field_0;
                    }
                }
                SizedStoragePool* sizedStoragePool8 = pointer<SizedStoragePool>(at<s32>(result2, 344));
                if (sizedStoragePool8) std::memcpy(sizedStoragePool8, name.data(), u32(at<s32>(result2, 340)));
                at<s32>(result2, 88) = self->field_58;
                at<s32>(result2, 84) = self->field_54;
                const s32 allocate2 = addressOf(allocate(12u));
                local.field_0 = allocate2;
                s32 spawnDescriptorCopy{};
                if (allocate2 == 0) {
                    spawnDescriptorCopy = 0;
                }
                else {
                    spawnDescriptorCopy = exe::SpawnDescriptorCopy(allocate2, self->field_C0);
                }
                at<s32>(result2, 192) = spawnDescriptorCopy;
                object = &self->field_394;
                at<s32>(result2, 1848) = addressOf(self);
                at<s32>(result2, 1852) = value_0;
                const s32 value_44 = object->field_4;
                const u32 value11 = value_44 != 0 ? u32(s32(object->field_8.address) - value_44 >> 2) : 0u;
                do {
                    if (value_44 != 0) {
                        value7 = object->field_C - value_44 >> 2;
                        if (value11 < value7) {
                            child_8 = object->field_8.get();
                            child_8->entity_0.address = addressOf(result2);
                            object->field_8.address = addressOf(&child_8->field_4);
                            break;
                        }
                    }
                    child_82 = object->field_8.get();
                    exe::function_743350(object, &local.field_18, object, child_82, &local.field_4.characters);
                } while (false);
                auto* characters5 = as<SizedStoragePool>(local.field_10.characters.get());
                ++self->field_3B8;
                if (characters5) {
                    SizedStoragePool* sizedStoragePool9 = pointer<SizedStoragePool>(local.field_10.length + 1);
                    auto* singleton6 = exe::SizedStoragePool_GetSingleton(0);
                    exe::SizedStoragePool_ReturnBlock(singleton6, singleton6, characters5, sizedStoragePool9, 1);
                }
            }
            value8 = self->field_354 * self->field_358;
            ++value_0;
            local.field_0 = value_0;
        } while (value_0 < value8);
    }
    exe::free_BF6989(local.field_C);
    self->field_3BC = self->field_3B8;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::LandConvoy_AttachAndBuildRoster), "auto_shared_units", "LandConvoy_AttachAndBuildRoster", GAME_MEMBER(LandConvoy_AttachAndBuildRoster)},
};
const bool installed = install(rows);
}  // namespace
}
