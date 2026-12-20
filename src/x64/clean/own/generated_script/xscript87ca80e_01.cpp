// xscript87ca80e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscript87ca80e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript87ca80e {
namespace {
// 87CA80
// to polish: 154 places without a name, long
void DamageableClass_ReadLuaFields(DamageableClass* self, LuaObject* luaObject) {
    struct { String part; u8 rest[220]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 48) = addressOf(self);
    auto* duplicate = exe::NativeString_Duplicate(exe::LuaObject_GetString(exe::LuaObject_GetByName(luaObject, advance(&string, 52), kText_Name)));
    self->field_54.address = addressOf(duplicate);
    exe::LuaObject_Destruct(advance(&string, 52), duplicate);
    exe::LuaObject_GetByName(luaObject, advance(&string, 132), kText_Unique);
    s32 value{};
    if (exe::LuaObject_IsBoolean(advance(&string, 132)) && exe::LuaObject_GetBoolean(advance(&string, 132))) {
        value = 1;
    }
    else {
        value = 0;
    }
    self->str58Len = u8(value);
    auto* result = exe::LuaObject_ConstructStringOrDefault(exe::LuaObject_GetByName(luaObject, advance(&string, 52), kText_Mesh), self, &string, s32(game::exe::var::strings::empty));
    auto* string2 = &self->str5cData;
    String* resize{};
    if (string2 == result) {
        resize = result;
    }
    else {
        resize = exe::NativeString_Resize(string2, result->length, 1);
        if (result->length != 0) {
            resize = as<String>(std::memcpy(string2->characters.get(), result->characters.get(), u32(string2->length)));
        }
    }
    string.destroy();
    exe::LuaObject_Destruct(advance(&string, 52), resize);
    auto* result2 = exe::LuaObject_ConstructStringOrDefault(exe::LuaObject_GetByName(luaObject, advance(&string, 52), kText_Comment), self, &string, s32(game::exe::var::strings::empty));
    auto* string3 = &self->field_58;
    String* resize2{};
    if (string3 == result2) {
        resize2 = result2;
    }
    else {
        resize2 = exe::NativeString_Resize(string3, result2->length, 1);
        if (result2->length != 0) {
            resize2 = as<String>(std::memcpy(string3->characters.get(), result2->characters.get(), u32(string3->length)));
        }
    }
    string.destroy();
    exe::LuaObject_Destruct(advance(&string, 52), resize2);
    const float floatOrDefault = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, advance(&string, 52), kText_HP), 1e+02f);
    DamageableClass* damageableClass = pointer<DamageableClass>(at<s32>(&string, 48));
    damageableClass->field_48 = floatOrDefault;
    exe::LuaObject_Destruct(advance(&string, 52), 0);
    damageableClass->field_4C = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, advance(&string, 52), kText_Armour), 0);
    exe::LuaObject_Destruct(advance(&string, 52), 0);
    const bool isInteger = exe::LuaObject_IsInteger(exe::LuaObject_GetByName(luaObject, advance(&string, 52), kText_ExplosionType));
    exe::LuaObject_Destruct(advance(&string, 52), isInteger);
    if (isInteger) {
        auto* integer = exe::LuaObject_GetInteger(exe::LuaObject_GetByName(luaObject, advance(&string, 52), kText_ExplosionType));
        damageableClass->field_40.address = addressOf(integer);
        exe::LuaObject_Destruct(advance(&string, 52), integer);
    }
    exe::LuaObject_GetByName(luaObject, advance(&string, 52), kText_Damage);
    String* isTable = pointer<String>(exe::LuaObject_IsTable(advance(&string, 52)));
    if (u8(addressOf(isTable)) != 0) {
        exe::LuaObject_GetByName(advance(&string, 52), advance(&string, 112), kText_Sections);
        String* isTable2 = pointer<String>(exe::LuaObject_IsTable(advance(&string, 112)));
        if (u8(addressOf(isTable2)) != 0) {
            exe::LuaObject_Construct(advance(&string, 72));
            exe::LuaObject_Construct(advance(&string, 28));
            exe::LuaObject_IterateFirst(advance(&string, 112), advance(&string, 72), advance(&string, 28));
            String* isUnbound = pointer<String>(exe::LuaObject_IsUnbound(advance(&string, 72)));
            while (u8(addressOf(isUnbound)) == 0) {
                std::memset(advance(&string, 152), 0, 48u);
                at<float>(&string, 192) = 1e+01f;
                at<float>(&string, 196) = 1e+01f;
                DamageableSectionVector* damageableSectionVector = pointer<DamageableSectionVector>(at<s32>(&string, 48) + 24);
                exe::DamageableSectionVector_Append(damageableSectionVector, advance(&string, 152));
                Object_6* object = pointer<Object_6>(at<s32>(&string, 188));
                at<s32>(&string, 152) = kTable_DamageableSection;
                if (object) {
                    letGo(object);
                    at<s32>(&string, 188) = 0;
                }
                const s32 value_8 = damageableSectionVector->field_8;
                checked::checkIteratorRange(at<u32>(damageableSectionVector, 4), u32(value_8));
                at<s32>(&string, 204) = value_8;
                checked::checkIteratorPoint(damageableSectionVector, u32(value_8) - 48u);
                Object_7* object2 = pointer<Object_7>(value_8 - 48);
                checked::checkIterator(u32(value_8) - 48u < at<u32>(damageableSectionVector, 8));
                auto* string4 = exe::LuaObject_GetString(exe::LuaObject_GetByName(advance(&string, 28), advance(&string, 208), kText_MshCategory));
                at<s32>(&string, 8) = 0;
                at<s32>(&string, 12) = 0;
                auto* resize3 = exe::NativeString_Resize(advance(&string, 8), s32(std::strlen(as<char>(string4))), 1);
                MeshCategory* meshCategory = pointer<MeshCategory>(at<s32>(&string, 12));
                LuaObject* luaObject2 = pointer<LuaObject>(at<s32>(&string, 8));
                if (meshCategory) resize3 = as<String>(std::memcpy(meshCategory, string4, addressOf(advance(luaObject2, 1))));
                exe::LuaObject_Destruct(advance(&string, 208), resize3);
                String* string5 = pointer<String>(s32(exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 28), advance(&string, 92), kText_Index))));
                object2->field_8.address = addressOf(string5);
                exe::LuaObject_Destruct(advance(&string, 92), string5);
                auto* meshCategory2 = meshCategory ? meshCategory : pointer<MeshCategory>(game::exe::var::data::data_F878E0);
                object2->field_4 = exe::MeshCategory_FromName(meshCategory2);
                auto* acquire = exe::EffectHandle_Acquire(advance(&string, 24), exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_GetByName(advance(&string, 28), advance(&string, 92), kText_FireEfx), 0), 1);
                auto* acquire2 = (*acquire).get();
                auto* child_24 = object2->field_24.get();
                if (child_24 != acquire2) {
                    object2->field_24.address = addressOf(acquire2);
                    hold(acquire2);
                    if (child_24 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_24->field_4}) == 0) callVirtual(child_24, 0);
                }
                String* string6 = pointer<String>(at<s32>(&string, 24));
                String* result3{};
                if (!string6) {
                    result3 = string6;
                }
                else {
                    result3 = call<String*>(imported(kImport_InterlockedDecrement), 0, {&string6->characters});
                    if (!result3) result3 = callVirtual<String*>(string6, 0);
                    at<s32>(&string, 24) = 0;
                }
                exe::LuaObject_Destruct(advance(&string, 92), result3);
                if (!object2->field_24) {
                    exe::NativeString_Assign(&string, kText_BigFire);
                    auto* acquireByName = exe::EffectHandle_AcquireByName(advance(&string, 16), &string, 1);
                    auto* acquireByName2 = (*acquireByName).get();
                    auto* child_242 = object2->field_24.get();
                    if (child_242 != acquireByName2) {
                        object2->field_24.address = addressOf(acquireByName2);
                        hold(acquireByName2);
                        if (child_242 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_242->field_4}) == 0) callVirtual(child_242, 0);
                    }
                    String* string7 = pointer<String>(at<s32>(&string, 16));
                    if (string7) {
                        letGo(string7);
                        at<s32>(&string, 16) = 0;
                    }
                    string.destroy();
                }
                object2->field_28 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(advance(&string, 28), advance(&string, 92), kText_FailureChance), -1e+02f) / 1e+02f;
                exe::LuaObject_Destruct(advance(&string, 92), 0);
                object2->field_2C = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(advance(&string, 28), advance(&string, 92), kText_FailureDamageThreshold), -1.0f);
                exe::LuaObject_Destruct(advance(&string, 92), 0);
                if (meshCategory) {
                    auto* singleton = exe::SizedStoragePool_GetSingleton(0);
                    exe::SizedStoragePool_ReturnBlock(singleton, singleton, meshCategory, advance(luaObject2, 1), 1);
                }
                exe::LuaObject_IterateNext(advance(&string, 112), advance(&string, 72), advance(&string, 28));
                isUnbound = pointer<String>(exe::LuaObject_IsUnbound(advance(&string, 72)));
            }
            isTable2 = exe::LuaObject_Destruct(advance(&string, 72), exe::LuaObject_Destruct(advance(&string, 28), isUnbound));
        }
        isTable = exe::LuaObject_Destruct(advance(&string, 112), isTable2);
    }
    exe::LuaObject_Destruct(advance(&string, 52), isTable);
    exe::LuaObject_GetByName(luaObject, advance(&string, 72), kText_FakeExplosionEffects);
    String* isTable3 = pointer<String>(exe::LuaObject_IsTable(advance(&string, 72)));
    if (u8(addressOf(isTable3)) != 0) {
        exe::LuaObject_Construct(advance(&string, 28));
        at<s32>(&string, 24) = 0;
        exe::sprintf(&string, kText_d, 0);
        exe::LuaObject_Destruct(advance(&string, 52), exe::LuaObject_Assign(advance(&string, 28), exe::LuaObject_GetByName(advance(&string, 72), advance(&string, 52), &string)));
        String* isTable4 = pointer<String>(exe::LuaObject_IsTable(advance(&string, 28)));
        if (u8(addressOf(isTable4)) != 0) {
            Object_2* object3 = pointer<Object_2>(at<s32>(&string, 48) + 8);
            do {
                const s32 value_4 = object3->field_4;
                const s32 value2 = value_4 != 0 ? object3->field_8 - value_4 >> 4 : 0;
                exe::resize_native_damageable_fake_effect_vector(object3, value2 + 1, -1.0f, -1, 0, 0);
                at<s32>(&string, 8) = addressOf(exe::LuaObject_GetByIndex(advance(&string, 28), advance(&string, 92), 1));
                checked::checkIndexShift<4>(object3, u32(value2));
                const s32 value3 = s32(u32(value2) * 16u);
                float* p = pointer<float>(object3->field_4 + value3);
                *p = exe::LuaObject_GetNumber(at<s32>(&string, 8));
                exe::LuaObject_Destruct(advance(&string, 92), 0);
                at<s32>(&string, 8) = addressOf(exe::LuaObject_GetByIndex(advance(&string, 28), advance(&string, 92), 2));
                checked::checkIndexShift<4>(object3, u32(value2));
                Object_11* object4 = pointer<Object_11>(object3->field_4 + value3);
                auto* integer2 = exe::LuaObject_GetInteger(at<s32>(&string, 8));
                object4->field_8.address = addressOf(integer2);
                exe::LuaObject_Destruct(advance(&string, 92), integer2);
                at<s32>(&string, 8) = addressOf(exe::LuaObject_GetByIndex(advance(&string, 28), advance(&string, 92), 3));
                checked::checkIndexShift<4>(object3, u32(value2));
                Object_12* object5 = pointer<Object_12>(object3->field_4 + value3);
                auto* integer3 = exe::LuaObject_GetInteger(at<s32>(&string, 8));
                object5->field_4.address = addressOf(integer3);
                exe::LuaObject_Destruct(advance(&string, 92), integer3);
                auto* acquire3 = exe::EffectHandle_Acquire(advance(&string, 16), exe::LuaObject_GetInteger(exe::LuaObject_GetByIndex(advance(&string, 28), advance(&string, 92), 4)), 1);
                checked::checkIndexShift<4>(object3, u32(value2));
                Ref<Object_9>* p2 = pointer<Ref<Object_9>>(object3->field_4 + value3 + 12);
                auto* acquire32 = (*acquire3).get();
                auto* p22 = (*p2).get();
                if (p22 != acquire32) {
                    (*p2).address = addressOf(acquire32);
                    hold(acquire32);
                    if (p22 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&p22->field_4}) == 0) callVirtual(p22, 0);
                }
                String* string8 = pointer<String>(at<s32>(&string, 16));
                String* result4{};
                if (!string8) {
                    result4 = string8;
                }
                else {
                    result4 = call<String*>(imported(kImport_InterlockedDecrement), 0, {&string8->characters});
                    if (!result4) result4 = callVirtual<String*>(string8, 0);
                    at<s32>(&string, 16) = 0;
                }
                exe::LuaObject_Destruct(advance(&string, 92), result4);
                String* string9 = pointer<String>(at<s32>(&string, 24) + 1);
                at<s32>(&string, 24) = addressOf(string9);
                exe::sprintf(&string, kText_d, string9);
                exe::LuaObject_Destruct(advance(&string, 52), exe::LuaObject_Assign(advance(&string, 28), exe::LuaObject_GetByName(advance(&string, 72), advance(&string, 52), &string)));
                isTable4 = pointer<String>(exe::LuaObject_IsTable(advance(&string, 28)));
            } while (u8(addressOf(isTable4)) != 0);
        }
        isTable3 = exe::LuaObject_Destruct(advance(&string, 28), isTable4);
    }
    exe::LuaObject_Destruct(advance(&string, 72), isTable3);
    exe::LuaObject_GetByName(luaObject, advance(&string, 28), kText_Emberkek);
    String* isTable5 = pointer<String>(exe::LuaObject_IsTable(advance(&string, 28)));
    if (u8(addressOf(isTable5)) != 0) {
        exe::LuaObject_Construct(advance(&string, 112));
        exe::LuaObject_Construct(advance(&string, 72));
        exe::LuaObject_IterateFirst(advance(&string, 28), advance(&string, 112), advance(&string, 72));
        String* isUnbound2 = pointer<String>(exe::LuaObject_IsUnbound(advance(&string, 112)));
        if (u8(addressOf(isUnbound2)) == 0) {
            void* p3 = pointer<void>(at<s32>(&string, 48) + 96);
            do {
                auto* string10 = exe::LuaObject_GetString(advance(&string, 72));
                advance(&string, 16)->construct(as<char>(string10));
                at<s32>(&string, 8) = addressOf(exe::LuaObject_GetInteger(advance(&string, 112)));
                const s32 orLoad = exe::SoldierClass_GetOrLoad(advance(&string, 16));
                exe::STL_DamageableCrewTree_Subscript(p3, advance(&string, 8))->field_40 = orLoad;
                advance(&string, 16)->destroy();
                exe::LuaObject_IterateNext(advance(&string, 28), advance(&string, 112), advance(&string, 72));
                isUnbound2 = pointer<String>(exe::LuaObject_IsUnbound(advance(&string, 112)));
            } while (u8(addressOf(isUnbound2)) == 0);
        }
        isTable5 = exe::LuaObject_Destruct(advance(&string, 112), exe::LuaObject_Destruct(advance(&string, 72), isUnbound2));
    }
    exe::LuaObject_Destruct(advance(&string, 132), exe::LuaObject_Destruct(advance(&string, 28), isTable5));
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_DamageableClass_ReadLuaFields), "auto_script", "DamageableClass_ReadLuaFields", GAME_MEMBER(DamageableClass_ReadLuaFields)},
};
extern "C" const x32::Fn k3a_0087CA80 = GAME_MEMBER(DamageableClass_ReadLuaFields); extern "C" void k3_0087CA80(x32::Cpu& c) { k3a_0087CA80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
