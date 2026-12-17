// xeffects865e50e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffects865e50e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xeffects865e50e {
namespace {
// 865E50
bool LIBINST_iterator_compare_low_byte(LIBINST* self, s32* to) {
    return self->field_0 == *to;
}

// 865F50
s32 effect_copy_matrix(BSP* self, s32 arg1) {
    return exe::Matrix_Copy4x4X87(&self->field_90, arg1);
}

// 866030
s32 LIBINST_word_array_at(LIBINST* self, s32 arg1) {
    return self->field_0 + arg1 * 4;
}

// 8671A0
void EffectManager_FlushPendingDeletes(EffectManager* self) {
    while (self->field_C != 0) {
        auto* child_8 = self->field_8.get();
        auto* child_0 = child_8->field_0.get();
        auto* child_82 = child_0->field_8.get();
        if (child_82) {
            callVirtual(child_82, 1, {1});
            child_0->field_8.address = 0;
        }
        auto* child_83 = self->field_8.get();
        auto* child_02 = child_83->field_0.get();
        if (child_02 != self->field_8.get()) {
            (*child_02->field_4.get()).address = child_02->field_0.address;
            child_02->field_0->field_4.address = child_02->field_4.address;
            exe::free(child_02);
            --self->field_C;
        }
    }
}

// 86CE10
// to polish: 5 places without a name
void EffectNamedRecord14Array_Reserve(EffectNamedRecord14Array* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    auto* new_ = exe::operator_new(arg1 * 20);
    for (s32 i = 0; i < self->field_4; ++i) {
        const s32 value = i * 20;
        auto* effectNamedRecord14 = as<EffectNamedRecord14>(advance(new_, value));
        if (effectNamedRecord14) exe::EffectNamedRecord14_CopyConstruct(effectNamedRecord14, advance(self->field_0.get(), value));
    }
    const s32 value2 = 0;
    for (s32 j = 0; j < self->field_4; ++j) {
        auto* child_0 = self->field_0.get();
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(at<s32>(child_0, j * 20 + 12));
        auto* p = as<s32>(advance(child_0, j * 20 + 8));
        if (sizedStoragePool) {
            const s32 value3 = *p + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool, value3, 1);
        }
    }
    exe::free_BF6989(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8 = arg1;
}

// 86EDD0
void EffectComponentReferenceArray_Resize(EffectComponentReferenceArray* self, s32 arg1) {
    if (arg1 > self->field_8) exe::EffectComponentReferenceArray_Reserve(self, arg1);
    for (s32 i = self->field_4; i < arg1; ++i) {
        auto* p = as<s32>(self->field_0.get() + i);
        if (p) *p = 0;
    }
    while (arg1 < self->field_4) {
        --self->field_4;
        const s32 value_4 = self->field_4;
        auto* child_0 = self->field_0.get();
        auto* child_02 = child_0[value_4].get();
        auto* p2 = as<s32>(child_0 + value_4);
        if (child_02) {
            letGo(child_02);
            *p2 = 0;
        }
    }
    self->field_4 = arg1;
}

// 871BD0
Object_13* ParticleResourceCache_GetSingleton() {
    auto* object_13 = g_F87668.get();
    if (object_13) return object_13;
    auto* manager = exe::SingletonLifetime_GetManager();
    auto* child_10 = manager->field_10.get();
    if (child_10) {
        call(imported(kImport_EnterCriticalSection), 0, {child_10});
        ++child_10->field_18;
    }
    if (!g_F87668) {
        auto* allocate2 = as<Object_13>(allocate(24u));
        if (!allocate2) {
            allocate2 = nullptr;
        }
        else {
            allocate2->field_0 = kTable_ParticleResourceCache;
            allocate2->field_8 = 0;
            allocate2->field_C = 0;
            allocate2->field_10 = 0;
            allocate2->field_14 = 0;
            allocate2->field_4 = kTable_ParticleResourceCache_;
        }
        g_F87668.address = addressOf(allocate2);
        auto* manager2 = exe::SingletonLifetime_GetManager();
        exe::SingletonLifetime_Register(manager2, g_F87668);
    }
    if (child_10) {
        --child_10->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_10});
    }
    auto* object_132 = g_F87668.get();
    return object_132;
}

// 873C80
void EffectThunderStormInstance_Update(EffectThunderStormInstance* self, float x1, s32 arg2) {
    PointEffect& pointEffect = argumentObject<PointEffect>(1);
    Object_17 local{};
    if (self->light != 0) {
        const s32 light = self->light;
        const s32 value_19FC = g_E188A8->field_19FC;
        local.field_C = light;
        local.field_C = bitsOf(pointEffect.field_0);
        callVirtual(pointer<void>(light), 23, {value_19FC, local.field_C});
    }
    const s32 lightning = self->lightning;
    if (lightning != 0) {
        const s32 value_19FC2 = g_E188A8->field_19FC;
        local.field_8 = lightning;
        local.field_8 = bitsOf(pointEffect.field_0);
        Vec3 place{};
        if (exe::LightningStorm_Update(lightning, value_19FC2, local.field_8, &place)) {
            Object_18 local2{};
            local2.field_4 = 0.0f;
            local2.field_8 = 0.0f;
            local2.field_C = 0.0f;
            local2.field_10 = 0.0f;
            local2.field_18 = 0.0f;
            local2.field_1C = 0.0f;
            local2.field_20 = 0.0f;
            local2.field_24 = 0.0f;
            local2.field_2C = 0.0f;
            local.field_C = 0;
            local2.field_30 = place.x;
            local.field_8 = 0;
            local.field_4.address = addressOf(&local2);
            auto* object_20 = g_E188A8.get();
            local2.field_34 = place.y;
            local2.field_0 = 1.0f;
            local2.field_14 = 1.0f;
            local2.field_28 = 1.0f;
            local2.field_3C = 1.0f;
            local2.field_38 = place.z;
            const s32 value_19EC = object_20->field_19EC;
            pointEffect.field_0 = floatOf(addressOf(&local));
            local.table = 0u;
            auto* child_19E0 = object_20->field_19E0.get();
            if (child_19E0) {
                local.table = addressOf(child_19E0);
                hold(child_19E0);
            }
            exe::PointEffect_CreateFromMatrix(&pointEffect, value_19EC, local.table, local.field_4, local.field_8, local.field_C);
            float x_0 = pointEffect.field_0;
            if (bitsOf(x_0) != 0u) {
                part<u8>(pointer<Object_17>(bitsOf(x_0))->field_8, 1) = 1;
                x_0 = pointEffect.field_0;
            }
            if (bitsOf(x_0) != 0u && call<s32>(imported(kImport_InterlockedDecrement), 0, {s32(bitsOf(x_0)) + 4}) == 0) {
                callVirtual(pointer<void>(bitsOf(x_0)), 0);
            }
        }
    }
}

// 876DA0
Object_23* DamageableClass_FindFirstEffectRow(DamageableClass* self, s32 arg1, s32 arg2) {
    u32 value = 0u;
    s32 value2 = 0;
    for (;;) {
        const s32 pointsCapacitySign = self->pointsCapacitySign;
        if (pointsCapacitySign == 0) break;
        const u32 value3 = (self->pointsBuf - pointsCapacitySign) / 48;
        if (value >= value3) break;
        const s32 pointsCapacitySign2 = self->pointsCapacitySign;
        Object_23* object = pointer<Object_23>(self->pointsCapacitySign + value2);
        if (object->field_4 == arg1 && object->field_8 == arg2) return object;
        ++value;
        value2 += 48;
    }
    return nullptr;
}

// 878820
Object_25* copy_native_damageable_fake_effect_rows(Object_24* first, Object_24* end, Object_25* destination) {
    for (; first != end; ++first) {
        destination->field_0 = first->field_0;
        destination->field_4 = first->field_4;
        destination->field_8 = first->field_8;
        auto* child_C = first->field_C.get();
        auto* child_C2 = destination->field_C.get();
        if (child_C2 != child_C) {
            destination->field_C.address = addressOf(child_C);
            hold(child_C);
            if (child_C2 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_C2->field_4}) == 0) callVirtual(child_C2, 0);
        }
        destination = advance(destination, 16);
    }
    return destination;
}

// 8788D0
// to polish: 3 places without a name
Object_28* copy_backward_native_damageable_fake_effect_rows(Object_27* first, Object_27* end, Object_28* destinationEnd) {
    if (first != end) {
        const s32 global_CE221C = g_CE221C;
        for (;;) {
            auto* object = advance(end, -16);
            --destinationEnd;
            destinationEnd->field_0 = at<float>(end, -16);
            destinationEnd->field_4 = object->field_4;
            destinationEnd->field_8 = object->field_8;
            auto* child_C = object->field_C.get();
            auto* child_C2 = destinationEnd->field_C.get();
            if (child_C2 != child_C) {
                destinationEnd->field_C.address = addressOf(child_C);
                if (child_C) call(u32(global_CE221C), 0, {advance(child_C, 4)});
                if (child_C2 && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(child_C2, 4)}) == 0) callVirtual(child_C2, 0);
            }
            if (object == first) break;
            end = object;
        }
    }
    return destinationEnd;
}

// 878C40
void fill_native_damageable_fake_effect_rows(Object_30* first, Object_30* end, Object_31* row) {
    for (; first != end; ++first) {
        first->field_0 = row->field_0;
        first->field_4 = row->field_4;
        first->field_8 = row->field_8;
        auto* child_C = row->field_C.get();
        auto* child_C2 = first->field_C.get();
        if (child_C2 != child_C) {
            first->field_C.address = addressOf(child_C);
            hold(child_C);
            if (child_C2 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_C2->field_4}) == 0) callVirtual(child_C2, 0);
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::LIBINST_iterator_compare_low_byte), "auto_effects", "LIBINST_iterator_compare_low_byte", GAME_MEMBER(LIBINST_iterator_compare_low_byte)},
    {EXE_ROW(fn::effects::effect_copy_matrix), "auto_effects", "effect_copy_matrix", GAME_MEMBER(effect_copy_matrix)},
    {EXE_ROW(fn::effects::LIBINST_word_array_at), "auto_effects", "LIBINST_word_array_at", GAME_MEMBER(LIBINST_word_array_at)},
    {EXE_ROW(fn::effects::EffectManager_FlushPendingDeletes), "auto_effects", "EffectManager_FlushPendingDeletes", GAME_MEMBER(EffectManager_FlushPendingDeletes)},
    {EXE_ROW(fn::effects::EffectNamedRecord14Array_Reserve), "auto_effects", "EffectNamedRecord14Array_Reserve", GAME_MEMBER(EffectNamedRecord14Array_Reserve)},
    {EXE_ROW(fn::effects::EffectComponentReferenceArray_Resize), "auto_effects", "EffectComponentReferenceArray_Resize", GAME_MEMBER(EffectComponentReferenceArray_Resize)},
    {EXE_ROW(fn::effects::particleFiles), "auto_effects", "ParticleResourceCache_GetSingleton", GAME_STDCALL(ParticleResourceCache_GetSingleton)},
    {EXE_ROW(fn::effects::EffectThunderStormInstance_Update), "auto_effects", "EffectThunderStormInstance_Update", GAME_MEMBER(EffectThunderStormInstance_Update)},
    {EXE_ROW(fn::other::BSP_DamageableClass_FindFirstEffectRow), "auto_effects", "DamageableClass_FindFirstEffectRow", GAME_MEMBER(DamageableClass_FindFirstEffectRow)},
    {EXE_ROW(fn::other::copy_native_damageable_fake_effect_rows_00878820), "auto_effects", "copy_native_damageable_fake_effect_rows", GAME_CDECL(copy_native_damageable_fake_effect_rows)},
    {EXE_ROW(fn::other::copy_backward_native_damageable_fake_effect_rows), "auto_effects", "copy_backward_native_damageable_fake_effect_rows", GAME_CDECL(copy_backward_native_damageable_fake_effect_rows)},
    {EXE_ROW(fn::other::fill_native_damageable_fake_effect_rows_00878c40), "auto_effects", "fill_native_damageable_fake_effect_rows", GAME_CDECL(fill_native_damageable_fake_effect_rows)},
};
extern "C" const x32::Fn k3a_00876DA0 = GAME_MEMBER(DamageableClass_FindFirstEffectRow); extern "C" void k3_00876DA0(x32::Cpu& c) { k3a_00876DA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00871BD0 = GAME_STDCALL(ParticleResourceCache_GetSingleton); extern "C" void k3_00871BD0(x32::Cpu& c) { k3a_00871BD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00878820 = GAME_CDECL(copy_native_damageable_fake_effect_rows); extern "C" void k3_00878820(x32::Cpu& c) { k3a_00878820(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008788D0 = GAME_CDECL(copy_backward_native_damageable_fake_effect_rows); extern "C" void k3_008788D0(x32::Cpu& c) { k3a_008788D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00878C40 = GAME_CDECL(fill_native_damageable_fake_effect_rows); extern "C" void k3_00878C40(x32::Cpu& c) { k3a_00878C40(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
