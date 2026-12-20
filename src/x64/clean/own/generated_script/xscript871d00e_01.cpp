// xscript871d00e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscript871d00e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript871d00e {
namespace {
// 871D00
Ref<ParticleResource>* ParticleComponent_ReadLua(EffectParticle* self, LuaObject* luaObject) {
    exe::EffectComponent_ReadLuaBase(self, luaObject);
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaObject_GetByName(luaObject, &luaObject2, kText_Particle);
    struct { LuaObject part; u8 rest[16]; } luaObject4_{};
    LuaObject& luaObject4 = luaObject4_.part;
    const bool isBoolean = exe::LuaObject_IsBoolean(exe::LuaObject_GetByName(luaObject, &luaObject4, kText_UnderWater));
    const s32 value = (addressOf(luaObject) & 0xFFFFFF00u) | isBoolean;
    exe::LuaObject_Destruct(&luaObject4, isBoolean);
    String string{};
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    Ref<ParticleResource>* destruct{};
    if (!exe::LuaObject_IsTable(&luaObject2)) {
        exe::NativeString_Assign(&string, exe::LuaObject_GetString(&luaObject2));
        auto* acquire = exe::ParticleResourceCache_Acquire(exe::ParticleResourceCache_GetSingleton(0) + 4, &string, 0, 0, 1);
        string.destroy();
        exe::ParticleResource_SetUnderWater(acquire, value);
        const s32 value_8 = self->field_28.field_8;
        auto* particleComponentResourcePointers = &self->field_28;
        if (self->field_28.field_4 == value_8) {
            s32 value2 = value_8 * 2;
            if (value2 <= 1) value2 = 1;
            exe::ParticleComponentResourcePointers_Reserve(particleComponentResourcePointers, value2);
        }
        destruct = pointer<Ref<ParticleResource>>(particleComponentResourcePointers->field_0 + particleComponentResourcePointers->field_4 * 4);
        if (destruct) (*destruct).address = addressOf(acquire);
        ++particleComponentResourcePointers->field_4;
    }
    else {
        exe::LuaObject_Construct(&luaObject3);
        exe::LuaObject_Construct(&luaObject4);
        exe::LuaObject_IterateFirst(&luaObject2, &luaObject3, &luaObject4);
        Ref<ParticleResource>* isUnbound = pointer<Ref<ParticleResource>>(exe::LuaObject_IsUnbound(&luaObject3));
        auto* particleComponentResourcePointers2 = &self->field_28;
        while (u8(addressOf(isUnbound)) == 0) {
            const s32 string2 = exe::LuaObject_GetString(&luaObject4);
            string.length = 0;
            string.characters.address = 0;
            exe::NativeString_Resize(&string, s32(std::strlen(as<char>(pointer<void>(string2)))), 1);
            auto* characters = string.characters.get();
            const s32 length2 = string.length;
            if (characters) std::memcpy(characters, pointer<void>(string2), u32(length2 + 1));
            auto* acquire2 = exe::ParticleResourceCache_Acquire(exe::ParticleResourceCache_GetSingleton(0) + 4, &string, 0, 0, 1);
            if (characters) {
                auto* singleton = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
            }
            exe::ParticleResource_SetUnderWater(acquire2, value);
            const s32 value_82 = particleComponentResourcePointers2->field_8;
            if (particleComponentResourcePointers2->field_4 == value_82) {
                s32 value3 = value_82 * 2;
                if (value3 <= 1) value3 = 1;
                exe::ParticleComponentResourcePointers_Reserve(particleComponentResourcePointers2, value3);
            }
            Ref<ParticleResource>* p = pointer<Ref<ParticleResource>>(particleComponentResourcePointers2->field_0 + particleComponentResourcePointers2->field_4 * 4);
            if (p) (*p).address = addressOf(acquire2);
            ++particleComponentResourcePointers2->field_4;
            exe::LuaObject_IterateNext(&luaObject2, &luaObject3, &luaObject4);
            isUnbound = pointer<Ref<ParticleResource>>(exe::LuaObject_IsUnbound(&luaObject3));
        }
        destruct = exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_Destruct(&luaObject4, isUnbound));
    }
    return exe::LuaObject_Destruct(&luaObject2, destruct);
}

// 87C380
// to polish: 5 places without a name
void insert_native_damageable_fake_effect_vector(Object_7* self, u32, DamageableClass* damageableClass, u32 arg3, Object_9* object) {
    const float x_0 = object->field_0;
    const s32 value_8 = object->field_8;
    const s32 value_4 = object->field_4;
    auto* child_C = object->field_C.get();
    Object_10 local{};
    local.field_14.address = addressOf(self);
    local.field_0 = x_0;
    local.field_4 = value_4;
    local.field_8 = value_8;
    local.field_C.address = 0;
    if (child_C) {
        local.field_C.address = addressOf(child_C);
        hold(child_C);
    }
    auto* damageableClass_4 = self->damageableClass_4.get();
    const u32 value = !damageableClass_4 ? 0u : u32(self->field_C - s32(addressOf(damageableClass_4)) >> 4);
    if (arg3 != 0u) {
        const s32 value2 = damageableClass_4 ? s32(self->damageableClass_8.address - addressOf(damageableClass_4)) >> 4 : 0;
        if (u32(s32(maxItems(16)) - value2) < arg3) exe::STL_xlen_throw();
        const s32 value3 = damageableClass_4 ? s32(self->damageableClass_8.address - addressOf(damageableClass_4)) >> 4 : 0;
        if (value >= u32(value3 + s32(arg3))) {
            auto* damageableClass_8 = self->damageableClass_8.get();
            local.damageableClass_10.address = addressOf(damageableClass_8);
            if (u32(s32(addressOf(damageableClass_8) - addressOf(damageableClass)) >> 4) >= arg3) {
                const s32 value4 = arg3 * 16;
                DamageableClass* damageableClass2 = pointer<DamageableClass>(s32(addressOf(damageableClass_8)) - value4);
                self->damageableClass_8.address = addressOf(exe::uninitialized_copy_native_damageable_fake_effect_rows(self, damageableClass2, damageableClass_8, damageableClass_8));
                exe::copy_backward_native_damageable_fake_effect_rows(damageableClass, damageableClass2, local.damageableClass_10);
                exe::fill_native_damageable_fake_effect_rows(damageableClass, advance(damageableClass, value4), &local);
            }
            else {
                const s32 value5 = arg3 * 16;
                exe::uninitialized_copy_native_damageable_fake_effect_rows(self, damageableClass, damageableClass_8, advance(damageableClass, value5));
                auto* damageableClass_82 = self->damageableClass_8.get();
                exe::uninitialized_fill_native_damageable_fake_effect_rows(self, damageableClass_82, s32(arg3) - (s32(addressOf(damageableClass_82) - addressOf(damageableClass)) >> 4), &local);
                self->damageableClass_8.address = addressOf(advance(self->damageableClass_8.get(), value5));
                exe::fill_native_damageable_fake_effect_rows(damageableClass, s32(self->damageableClass_8.address) - value5, &local);
            }
        }
        else {
            const s32 value6 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(16)) - value6) >= value ? pointer<Bad_alloc_std>(s32(value) + value6) : nullptr;
            const s32 value7 = damageableClass_4 ? s32(self->damageableClass_8.address - addressOf(damageableClass_4)) >> 4 : 0;
            if (addressOf(bad_alloc_std) < u32(value7 + s32(arg3))) {
                const s32 value8 = damageableClass_4 ? s32(self->damageableClass_8.address - addressOf(damageableClass_4)) >> 4 : 0;
                bad_alloc_std = pointer<Bad_alloc_std>(value8 + s32(arg3));
            }
            auto* rows2 = exe::allocate_native_damageable_fake_effect_rows(bad_alloc_std);
            auto* damageableClass_42 = self->damageableClass_4.get();
            part<u8>(local.damageableClass_10, 0) = 0;
            auto* rows3 = exe::uninitialized_fill_native_damageable_fake_effect_rows(self, exe::uninitialized_copy_native_damageable_fake_effect_rows_8799F0(damageableClass_42, damageableClass, rows2, self, rows2, local.damageableClass_10), arg3, &local);
            auto* damageableClass_83 = self->damageableClass_8.get();
            part<u8>(local.damageableClass_10, 0) = 0;
            exe::uninitialized_copy_native_damageable_fake_effect_rows_8799F0(damageableClass, damageableClass_83, rows3, self, rows3, local.damageableClass_10);
            auto* damageableClass_43 = self->damageableClass_4.get();
            const s32 value9 = damageableClass_43 ? s32(self->damageableClass_8.address - addressOf(damageableClass_43)) >> 4 : 0;
            const s32 value10 = s32(arg3) + value9;
            if (damageableClass_43) {
                exe::DamageableClass_ReleaseOwnerRows(damageableClass_43, self->damageableClass_8, self, rows3);
                exe::free(self->damageableClass_4);
            }
            self->field_C = addressOf(advance(rows2, s32(addressOf(bad_alloc_std)) * 16));
            self->damageableClass_8.address = addressOf(advance(rows2, value10 * 16));
            self->damageableClass_4.address = addressOf(rows2);
        }
    }
    auto* child_C2 = local.field_C.get();
    if (child_C2 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_C2->field_4}) == 0) {
        callVirtual(local.field_C.get(), 0);
    }
}

// 87C920
void resize_native_damageable_fake_effect_vector(Object_7* self, u32 arg1, float x2, s32 arg3, s32 arg4, Object_11* object) {
    Object_9& local2 = argumentObject<Object_9>(2);
    auto* damageableClass_4 = self->damageableClass_4.get();
    const u32 value = damageableClass_4 ? u32(s32(self->damageableClass_8.address - addressOf(damageableClass_4)) >> 4) : 0u;
    if (value >= arg1) {
        if (damageableClass_4) {
            auto* damageableClass_8 = self->damageableClass_8.get();
            if (arg1 < u32(s32(addressOf(damageableClass_8) - addressOf(damageableClass_4)) >> 4)) {
                checked::checkIteratorRange(addressOf(damageableClass_4), addressOf(damageableClass_8));
                auto* damageableClass_42 = self->damageableClass_4.get();
                checked::checkIteratorRange(addressOf(damageableClass_42), at<u32>(self, 8));
                const s32 value2 = addressOf(advance(damageableClass_42, s32(arg1 * 16u)));
                Object_13 local{};
                local.damageableClass_4.address = addressOf(damageableClass_42);
                checked::checkIteratorPoint(self, u32(value2));
                exe::STL_DamageableFakeEffectVector_Erase(self, &local, self, value2, self, damageableClass_8);
            }
        }
    }
    else {
        const s32 value3 = !damageableClass_4 ? 0 : s32(self->damageableClass_8.address - addressOf(damageableClass_4)) >> 4;
        auto* damageableClass_82 = self->damageableClass_8.get();
        checked::checkIteratorRange(addressOf(damageableClass_4), addressOf(damageableClass_82));
        exe::insert_native_damageable_fake_effect_vector(self, self, damageableClass_82, s32(arg1) - value3, &local2);
    }
    auto* child_C = local2.field_C.get();
    if (child_C && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_C->field_4}) == 0) callVirtual(child_C, 0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::ParticleComponent_ReadLua), "auto_script", "ParticleComponent_ReadLua", GAME_MEMBER(ParticleComponent_ReadLua)},
    {EXE_ROW(fn::other::insert_native_damageable_fake_effect_vector_0087), "auto_script", "insert_native_damageable_fake_effect_vector", GAME_MEMBER(insert_native_damageable_fake_effect_vector)},
    {EXE_ROW(fn::other::resize_native_damageable_fake_effect_vector_0087), "auto_script", "resize_native_damageable_fake_effect_vector", GAME_MEMBER(resize_native_damageable_fake_effect_vector)},
};
extern "C" const x32::Fn k3a_0087C380 = GAME_MEMBER(insert_native_damageable_fake_effect_vector); extern "C" void k3_0087C380(x32::Cpu& c) { k3a_0087C380(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0087C920 = GAME_MEMBER(resize_native_damageable_fake_effect_vector); extern "C" void k3_0087C920(x32::Cpu& c) { k3a_0087C920(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
