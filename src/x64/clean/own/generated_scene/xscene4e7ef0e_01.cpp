// xscene4e7ef0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene4e7ef0e_calls.h"
#include "own/scene/property_or_zero.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene4e7ef0e {
namespace {
// 4E7EF0
Entity5B* Entity5B_Construct(Entity5B* self, s32 arg1) {
    exe::GameEntity_Construct(self, 0, arg1);
    self->field_0 = kTable_Entity5B;
    self->field_10 = kTable_Entity5B_;
    self->field_24 = kTable_Entity5B__;
    self->field_170 = kTable_Entity5B___;
    self->field_1E4 = 0;
    self->field_1E8 = 0;
    self->field_C4 = 91;
    return self;
}

// 4E8060
// to polish: 2 places without a name
void Entity5C_Destruct(Entity5C* self, s32 extra) {
    auto* child_224 = self->field_224.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_224) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_224, 4)}) == 0) callVirtual(child_224, 0);
        self->field_224.address = 0;
    }
    auto* child_220 = self->field_220.get();
    if (child_220) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_220, 4)}) == 0) callVirtual(child_220, 0);
        self->field_220.address = 0;
    }
    auto* unitTickElement = !self ? nullptr : &self->field_1E4;
    exe::UnitTickElement_Destruct(unitTickElement);
    exe::GameEntity_Destruct(self, extra);
}

// 4E82F0
// to polish: 3 places without a name
void SceneRecord_ReadPlayerSlot(SceneRecord* self, ScenePropertyBag* scenePropertyBag, s32 arg1) {
    auto* find = exe::ScenePropertyBag_Find(scenePropertyBag, table_E082EC[s32(addressOf(self))]);
    if (find && find->type == 6) {
        auto* scenePropertyBag_C = find->scenePropertyBag_C.get();
        Object_11* object = pointer<Object_11>(s32(addressOf(self)) * 288 + arg1 + 4);
        auto* find2 = ::scene::orZero(exe::ScenePropertyBag_Find(scenePropertyBag_C, kText_Party), "Party");
        auto* scenePropertyBag_C2 = find2->scenePropertyBag_C.get();
        auto* find3 = ::scene::orZero(exe::ScenePropertyBag_Find(scenePropertyBag_C, kText_Race), "Race");
        auto* scenePropertyBag_C3 = find3->scenePropertyBag_C.get();
        object->scenePropertyBag_0.address = u32(::scene::numberWithin(s32(addressOf(scenePropertyBag_C2)), 0, 2, "Party"));   // memreview: a side of the game
        object->scenePropertyBag_4.address = addressOf(scenePropertyBag_C3);
        auto* object2 = &object->field_C;
        struct { Object_9 part; u8 rest[8]; } local_{};
        Object_9& local = local_.part;
        local.field_0 = 0x74696e55;
        local.field_4 = 78;
        s32 value = 0;
        struct { Object_9 part; u8 rest[8]; } local2_{};
        Object_9& local2 = local2_.part;
        SceneProperty* find4{};
        ScenePropertyBag* scenePropertyBag_C4{};
        SceneProperty* find5{};
        SceneProperty* find6{};
        do {
            part<u8>(local.field_4, 0) = u8(u8(value) + 48);
            object2->scenePropertyBag_4.address = addressOf(pointer<ScenePropertyBag>(0xFFFFFFFF));
            if (exe::ScenePropertyBag_Find(scenePropertyBag_C, &local)) {
                auto* find7 = exe::ScenePropertyBag_Find(scenePropertyBag_C, &local);
                auto* scenePropertyBag_C5 = find7->scenePropertyBag_C.get();
                const s32 stringValue = exe::SceneProperty_GetStringValue(::scene::orZero(exe::ScenePropertyBag_Find(scenePropertyBag_C5, kText_Name), "Name"));
                s32 value2{};
                if (stringValue == 0) {
                    value2 = 0;
                }
                else {
                    value2 = s32(std::strlen(as<char>(pointer<void>(stringValue))));
                }
                auto* string = as<String>(advance(object2, -4));
                exe::NativeString_Resize(string, value2, 0);
                char* p = pointer<char>(at<s32>(object2, 0));
                if (p) std::memcpy(p, pointer<void>(stringValue), u32(string->length));
                auto* find8 = ::scene::orZero(exe::ScenePropertyBag_Find(scenePropertyBag_C5, kText_Icon), "Icon");
                object2->scenePropertyBag_4.address = find8->scenePropertyBag_C.address;
                auto* find9 = ::scene::orZero(exe::ScenePropertyBag_Find(scenePropertyBag_C5, kText_ClassId), "ClassId");
                object2->scenePropertyBag_8.address = find9->scenePropertyBag_C.address;
                const s32 stringValue2 = exe::SceneProperty_GetStringValue(::scene::orZero(exe::ScenePropertyBag_Find(scenePropertyBag_C5, kText_ClassName), "ClassName"));
                s32 value3{};
                if (stringValue2 == 0) {
                    value3 = 0;
                }
                else {
                    value3 = s32(std::strlen(as<char>(pointer<void>(stringValue2))));
                }
                auto* string2 = &object2->field_C;
                exe::NativeString_Resize(string2, value3, 0);
                auto* characters = object2->field_C.characters.get();
                if (characters) std::memcpy(characters, pointer<void>(stringValue2), u32(string2->length));
                local2.field_0 = 0x6c6f6f50;
                local2.field_4 = 78;
                auto* object3 = &object2->field_14;
                s32 value4 = 0;
                do {
                    part<u8>(local2.field_4, 0) = u8(u8(value4) + 48);
                    if (!exe::ScenePropertyBag_Find(scenePropertyBag_C5, &local2)) {
                        object3->scenePropertyBag_0.address = addressOf(pointer<ScenePropertyBag>(0xFFFFFFFF));
                    }
                    else {
                        find4 = exe::ScenePropertyBag_Find(scenePropertyBag_C5, &local2);
                        scenePropertyBag_C4 = find4->scenePropertyBag_C.get();
                        find5 = ::scene::orZero(exe::ScenePropertyBag_Find(scenePropertyBag_C4, kText_Icon), "Icon");
                        object3->scenePropertyBag_0.address = find5->scenePropertyBag_C.address;
                        find6 = ::scene::orZero(exe::ScenePropertyBag_Find(scenePropertyBag_C4, kText_Num), "Num");
                        object3->scenePropertyBag_4.address = find6->scenePropertyBag_C.address;
                    }
                    ++value4;
                    object3 = advance(object3, 8);
                } while (value4 < 4);
            }
            ++value;
            object2 = advance(object2, 56);
        } while (value < 5);
    }
}

// 4E96D0
// to polish: 4 places without a name, block left with break
void SceneUnit_RegisterLaunchStock(SceneUnit* self) {
    struct { Object_16 part; u8 rest[16]; } local_{};
    Object_16& local = local_.part;
    ScenePropertyBag* scenePropertyBag_C{};
    ScenePropertyBag* scenePropertyBag_C2{};
    do {
        auto* find3 = ::scene::orZero(exe::ScenePropertyBag_Find(self, kText_Type), "Type");
        auto* scenePropertyBag_C3 = find3->scenePropertyBag_C.get();
        auto* find2 = ::scene::orZero(exe::ScenePropertyBag_Find(self, kText_Party), "Party");
        scenePropertyBag_C2 = find2->scenePropertyBag_C.get();
        exe::VehicleClass_MarkPartyRequired(scenePropertyBag_C3, scenePropertyBag_C2);
        auto* find = exe::ScenePropertyBag_Find(self, kText_LaunchClassID);
        if (find && find->type == 0) {
            scenePropertyBag_C = find->scenePropertyBag_C.get();
            if (s32(addressOf(scenePropertyBag_C)) >= 0) break;
        }
        exe::NativeString_Assign(advance(&local.field_3, 1), kText_Catapult_LaunchedClass);
        auto* fromInt = exe::NativeString_FromInt(&local.field_24, scenePropertyBag_C3);
        auto* concat = exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Assign(&local.field_1C, kText_VehicleClass), &local.field_14, fromInt), &local.field_C, advance(&local.field_3, 1));
        scenePropertyBag_C = exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_ResolveDotPath(exe::LuaStateOwner_GetGlobals(&g_E188A8->lua, as<LuaObject>(local.items_40)), as<LuaObject>(local.items_2C), concat, &local.field_3), -1);
        exe::LuaObject_Destruct(as<LuaObject>(local.items_40), exe::LuaObject_Destruct(as<LuaObject>(local.items_2C), scenePropertyBag_C));
        local.field_C.destroy();
        local.field_14.destroy();
        local.field_1C.destroy();
        local.field_24.destroy();
        as<String>(advance(&local.field_3, 1))->destroy();
    } while (false);
    if (s32(addressOf(scenePropertyBag_C)) > -1) {
        exe::VehicleClass_MarkPartyRequired(scenePropertyBag_C, scenePropertyBag_C2);
        exe::SceneEntity_RegisterHiddenStockUnit(g_E18680, scenePropertyBag_C);
    }
}

// 4E98E0
void SceneUnit_RegisterStockThunk(SceneUnit* self, s32 extra) {
    exe::SceneUnit_RegisterLaunchStock(self, extra);
}

// 4EA080
// to polish: 22 places without a name
void SceneClass_ReadStockLists(SceneClass* self) {
    struct { String part; u8 rest[4]; } string2_{};
    String& string2 = string2_.part;
    string2.length = addressOf(self);
    if (exe::Game_GetEffectiveGameMode(g_E188A8) != 4) {
        auto* find = exe::ScenePropertyBag_Find(self, kText_JapanList);
        struct { String part; u8 rest[4]; } string_{};
        String& string = string_.part;
        if (find && find->type == 6) {
            at<s32>(&string, 8) = find->scenePropertyBag_C.address;
        }
        else {
            at<s32>(&string, 8) = 0;
        }
        auto* scenePropertyBag = pointer<ScenePropertyBag>(0x1);
        String string3{};
        struct { Object_22 part; u8 rest[4]; } local_{};
        Object_22& local = local_.part;
        String string5{};
        String string6{};
        struct { Object_9 part; u8 rest[24]; } local2_{};
        Object_9& local2 = local2_.part;
        struct { LuaObject part; u8 rest[36]; } luaObject_{};   // two LuaObjects: here and at +20 (GetGlobals fills it): 40 bytes, memguard ASan 24.12
        LuaObject& luaObject = luaObject_.part;
        struct { LuaObject part; u8 rest[36]; } luaObject2_{};   // as luaObject_: a second one at +20
        LuaObject& luaObject2 = luaObject2_.part;
        for (;;) {
            at<s32>(&string2, 8) = addressOf(scenePropertyBag);
            exe::FormatToBuffer32(&local2, kText_Stock_d, scenePropertyBag);
            auto* find2 = at<s32>(&string, 8) != 0 ? exe::ScenePropertyBag_Find(at<s32>(&string, 8), &local2) : nullptr;
            if (!find2 || find2->type != 6) break;
            auto* scenePropertyBag_C = find2->scenePropertyBag_C.get();
            if (!scenePropertyBag_C) break;
            auto* find3 = ::scene::orZero(exe::ScenePropertyBag_Find(scenePropertyBag_C, kText_Count), "Count");
            if (find3->scenePropertyBag_C) {
                auto* find4 = ::scene::orZero(exe::ScenePropertyBag_Find(scenePropertyBag_C, kText_Type), "Type");
                auto* scenePropertyBag_C2 = find4->scenePropertyBag_C.get();
                exe::VehicleClass_MarkPartyRequired(scenePropertyBag_C2, 1);
                exe::SceneEntity_RegisterHiddenStockUnit(g_E18680, scenePropertyBag_C2);
                string.construct(pointer<char>(kText_Catapult_LaunchedClass));
                auto* characters = string.characters.get();
                auto* fromInt = exe::NativeString_FromInt(&string5, scenePropertyBag_C2);
                string3.construct(pointer<char>(kText_VehicleClass));
                auto* characters2 = string3.characters.get();
                auto* concat = exe::NativeString_Concat(exe::NativeString_Concat(&string3, advance(&local.field_2, 2), fromInt), &string6, &string);
                auto* integerOrDefault = exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_ResolveDotPath(exe::LuaStateOwner_GetGlobals(&g_E188A8->lua, advance(&luaObject2, 20)), &luaObject, concat, &local.field_2), -1);
                exe::LuaObject_Destruct(advance(&luaObject2, 20), exe::LuaObject_Destruct(&luaObject, integerOrDefault));
                string6.destroy();
                as<String>(advance(&local.field_2, 2))->destroy();
                if (characters2) {
                    void* p = pointer<void>(string3.length + 1);
                    auto* singleton = exe::SizedStoragePool_GetSingleton(0);
                    exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters2, p, 1);
                }
                string5.destroy();
                if (characters) {
                    void* p2 = pointer<void>(string.length + 1);
                    auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
                    exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters, p2, 1);
                }
                if (s32(addressOf(integerOrDefault)) > -1) {
                    exe::VehicleClass_MarkPartyRequired(integerOrDefault, 1);
                    exe::SceneEntity_RegisterHiddenStockUnit(g_E18680, integerOrDefault);
                }
            }
            scenePropertyBag = pointer<ScenePropertyBag>(at<s32>(&string2, 8) + 1);
        }
        auto* find5 = exe::ScenePropertyBag_Find(string2.length, kText_AlliedList);
        if (find5 && find5->type == 6) {
            at<s32>(&string, 8) = find5->scenePropertyBag_C.address;
        }
        else {
            at<s32>(&string, 8) = 0;
        }
        String string4{};
        String string7{};
        for (;;) {
            exe::FormatToBuffer32(&local2, kText_Stock_d, scenePropertyBag);
            auto* find6 = at<s32>(&string, 8) != 0 ? exe::ScenePropertyBag_Find(at<s32>(&string, 8), &local2) : nullptr;
            if (!find6 || find6->type != 6) break;
            auto* scenePropertyBag_C3 = find6->scenePropertyBag_C.get();
            if (!scenePropertyBag_C3) break;
            auto* find7 = ::scene::orZero(exe::ScenePropertyBag_Find(scenePropertyBag_C3, kText_Count), "Count");
            if (find7->scenePropertyBag_C) {
                auto* find8 = ::scene::orZero(exe::ScenePropertyBag_Find(scenePropertyBag_C3, kText_Type), "Type");
                auto* scenePropertyBag_C4 = find8->scenePropertyBag_C.get();
                exe::VehicleClass_MarkPartyRequired(scenePropertyBag_C4, 0);
                exe::SceneEntity_RegisterHiddenStockUnit(g_E18680, scenePropertyBag_C4);
                string2.construct(pointer<char>(kText_Catapult_LaunchedClass));
                auto* fromInt2 = exe::NativeString_FromInt(&string7, scenePropertyBag_C4);
                string.length = 0;
                string.characters.address = 0;
                exe::NativeString_Resize(&string, 13, 1);
                auto* characters3 = string.characters.get();
                SceneClass* length2 = pointer<SceneClass>(string.length);
                if (characters3) std::memcpy(characters3, pointer<void>(kText_VehicleClass), addressOf(&length2->field_1));
                auto* concat2 = exe::NativeString_Concat(exe::NativeString_Concat(&string, &string4, fromInt2), &string3, &string2);
                auto* integerOrDefault2 = exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_ResolveDotPath(exe::LuaStateOwner_GetGlobals(&g_E188A8->lua, advance(&luaObject, 20)), &luaObject2, concat2, advance(&local.field_2, 1)), -1);
                exe::LuaObject_Destruct(advance(&luaObject, 20), exe::LuaObject_Destruct(&luaObject2, integerOrDefault2));
                string3.destroy();
                string4.destroy();
                if (characters3) {
                    auto* singleton3 = exe::SizedStoragePool_GetSingleton(0);
                    exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters3, &length2->field_1, 1);
                }
                string7.destroy();
                string2.destroy();
                if (s32(addressOf(integerOrDefault2)) > -1) {
                    exe::VehicleClass_MarkPartyRequired(integerOrDefault2, 0);
                    exe::SceneEntity_RegisterHiddenStockUnit(g_E18680, integerOrDefault2);
                }
            }
            scenePropertyBag = pointer<ScenePropertyBag>(at<s32>(&string2, 8) + 1);
            at<s32>(&string2, 8) = addressOf(scenePropertyBag);
        }
    }
}

// 4EA650
Object_25* SceneDatabase_CreatePath(s32 extra, s32 arg1, s32 arg2, u32, u32) {
    auto* new_ = exe::operator_new(528);
    std::memset(new_, 0, 528u);
    String string{};
    Object_25* construct{};
    if (!new_) {
        construct = nullptr;
    }
    else {
        exe::NativeString_Assign(&string, extra);
        construct = exe::Path_Construct(new_, u16(exe::EntityNetworkId_FromNameStub(string.length, string.characters)));
    }
    u32 local[16]{};
    std::memcpy(local, pointer<void>(arg2), 64u);
    callVirtual(construct, 38, {arg1, g_E188A8->world, local});
    auto* string2 = &construct->field_154;
    s32 value{};
    if (extra == 0) {
        value = 0;
    }
    else {
        value = s32(std::strlen(as<char>(pointer<void>(extra))));
    }
    exe::NativeString_Resize(string2, value, 0);
    auto* characters = string2->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(extra), u32(string2->length));
    return construct;
}

// 4EE1A0
// to polish: 2 places without a name
void SceneClassMap_Insert(SceneClassMap* self, String* string, ScenePropertyBag* scenePropertyBag) {
    Object_27& local = argumentObject<Object_27>(1);
    auto* child_0 = local.field_0.get();
    auto* node = exe::SceneClassMap_FindNode(self, child_0, &local);
    if (node) {
        auto* scenePropertyBag_8 = node->scenePropertyBag_8.get();
        if (scenePropertyBag_8) {
            exe::free(scenePropertyBag_8);
            node->scenePropertyBag_8.address = 0;
        }
        node->scenePropertyBag_8.address = local.scenePropertyBag_4.address;
        return;
    }
    auto* allocate14h = exe::EnumNodePool_Allocate14h(game::exe::var::data::data_E18514);
    if (!allocate14h) {
        allocate14h = nullptr;
    }
    else {
        allocate14h->length = 0;
        allocate14h->characters.address = 0;
    }
    allocate14h->assign(*child_0);
    at<s32>(allocate14h, 8) = local.scenePropertyBag_4.address;
    auto* child_02 = local.field_0.get();
    at<s32>(allocate14h, 12) = self->value[s32(addressOf(child_02))].address;
    self->value[s32(addressOf(child_02))].address = addressOf(allocate14h);
    ++self->field_4;
}

// 4EE250
void SceneClassMap_RegisterClass(SceneClassMap* self, s32 arg1, s32 arg2, s32 arg3, String* string) {
    auto* allocate2 = as<ScenePropertyBag>(allocate(12u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        allocate2->table = arg2;
        allocate2->field_4 = arg3;
        allocate2->field_8.field_0.address = addressOf(string);
    }
    String string2{};
    exe::NativeString_Assign(&string2, arg1);
    exe::SceneClassMap_Insert(advance(self, 52), &string2, allocate2);
    string2.destroy();
}

// 4F01F0
// to polish: 10 places without a name
bool ScenePropertyBag_RemoveRecord(ScenePropertyBag* self, ScenePropertyBag* record) {
    auto* object = &self->field_8;
    u32 value = 0u;
    String* child_0{};
    String* string{};
    String* string2{};
    for (;;) {
        child_0 = object->field_0.get();
        bool leave = false;
        if (child_0) {
            string2 = nullptr;
            for (;;) {
                if (at<s32>(child_0, 8) == s32(addressOf(record))) {
                    leave = true;
                    break;
                }
                string = pointer<String>(at<s32>(child_0, 12));
                if (!string) break;
                string2 = child_0;
                child_0 = string;
            }
        }
        if (leave) break;
        ++value;
        object = advance(object, 4);
        if (value >= 64u) return false;
    }
    if (!string2) {
        at<s32>(&self->field_8, s32(value) * 4) = at<s32>(child_0, 12);
    }
    else {
        at<s32>(string2, 12) = at<s32>(child_0, 12);
    }
    ScenePropertyBag* scenePropertyBag = pointer<ScenePropertyBag>(at<s32>(child_0, 8));
    if (scenePropertyBag) {
        callVirtual(scenePropertyBag, 0, {1});
        at<s32>(child_0, 8) = 0;
    }
    child_0->destroy();
    exe::EnumNodePool_Return14h(game::exe::var::data::data_E175B0, child_0);
    --self->field_4;
    return true;
}

// 4F03C0
void SceneUnit_DeferHierarchyToProperties(SceneUnit* self, s32 parent, s32 arg) {
    auto* find = exe::ScenePropertyBag_Find(self, kText_SetHierarchy);
    if (find) exe::ScenePropertyBag_RemoveRecord(&self->field_4, find);
    auto* find2 = exe::ScenePropertyBag_Find(self, kText_HierarchyParent);
    if (find2) exe::ScenePropertyBag_RemoveRecord(&self->field_4, find2);
    auto* find3 = exe::ScenePropertyBag_Find(self, kText_HierarchyMatrix);
    if (find3) exe::ScenePropertyBag_RemoveRecord(&self->field_4, find3);
    exe::ScenePropertyBag_AddBoolProperty(self, kText_SetHierarchy, 1);
    if (parent != 0) {
        struct { BSP part; u8 rest[4]; } bsp_{};
        BSP& bsp = bsp_.part;
        auto* entityFullPathName = exe::EntityFullPathName(&bsp, parent);
        s32 value_4 = entityFullPathName->field_4;
        if (value_4 == 0) value_4 = game::exe::var::data::data_E18B5D;
        exe::ScenePropertyBag_AddReferenceProperty(self, kText_HierarchyParent, value_4, parent, 0);
        as<String>(&bsp)->destroy();
    }
    Object_29 local{};
    std::memcpy(&local, pointer<void>(arg), 64u);
    const s32 value_0 = local.field_0;
    const s32 value_42 = local.field_4;
    const s32 value_8 = local.field_8;
    const s32 value_C = local.field_C;
    const s32 value_10 = local.field_10;
    const s32 value_14 = local.field_14;
    const s32 value_18 = local.field_18;
    const s32 value_1C = local.field_1C;
    const s32 value_20 = local.field_20;
    const s32 value_24 = local.field_24;
    const s32 value_28 = local.field_28;
    const s32 value_2C = local.field_2C;
    const s32 value_30 = local.field_30;
    const s32 value_34 = local.field_34;
    const s32 value_38 = local.field_38;
    const s32 value_3C = local.field_3C;
    exe::ScenePropertyBag_AddMatrixAsFloatArray(self, kText_HierarchyMatrix, value_0, value_42, value_8, value_C, value_10, value_14, value_18, value_1C, value_20, value_24, value_28, value_2C, value_30, value_34, value_38, value_3C);
}

// 4F04C0
void SceneUnit_PlaceOrDefer(SceneUnit* self, SceneUnit* sceneUnit, s32 arg1, s32 arg2) {
    if (callVirtual<bool>(pointer<void>(exe::FrameJobPool_GetSingleton(self) + 4), 4)) {
        exe::SceneUnit_DeferHierarchyToProperties(sceneUnit, arg1, arg2);
        return;
    }
    callVirtual(self, 38, {arg1, g_E188A8->world, arg2});
}

// ---- functions whose arguments come in registers
void enter_4E8060(Cpu& c) { enterPrivate(c, 0, [&] { return Entity5C_Destruct(incoming<Entity5C*>(c.ecx), incoming<s32>(c.ebx)); }); }
void enter_4E98E0(Cpu& c) { enterPrivate(c, 0, [&] { return SceneUnit_RegisterStockThunk(incoming<SceneUnit*>(c.ecx), incoming<s32>(c.ebx)); }); }
void enter_4EA650(Cpu& c) { enterPrivate(c, 4, [&] { return SceneDatabase_CreatePath(incoming<s32>(c.edx), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1), incomingArgument<u32>(c, 2), incomingArgument<u32>(c, 3)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::Entity5B_Construct), "auto_scene", "Entity5B_Construct", GAME_MEMBER(Entity5B_Construct)},
    {s32(game::exe::fn::other::BSP_Entity5C_Destruct), "auto_scene", "Entity5C_Destruct", enter_4E8060},
    {EXE_ROW(fn::other::BSP_SceneRecord_ReadPlayerSlot), "auto_scene", "SceneRecord_ReadPlayerSlot", GAME_REGISTERS(SceneRecord_ReadPlayerSlot)},
    {EXE_ROW(fn::other::BSP_SceneUnit_RegisterLaunchStock), "auto_scene", "SceneUnit_RegisterLaunchStock", GAME_MEMBER(SceneUnit_RegisterLaunchStock)},
    {s32(game::exe::fn::other::BSP_SceneUnit_RegisterStockThunk), "auto_scene", "SceneUnit_RegisterStockThunk", enter_4E98E0},
    {EXE_ROW(fn::other::BSP_SceneClass_ReadStockLists), "auto_scene", "SceneClass_ReadStockLists", GAME_MEMBER(SceneClass_ReadStockLists)},
    {s32(game::exe::fn::other::BSP_SceneDatabase_CreatePath), "auto_scene", "SceneDatabase_CreatePath", enter_4EA650},
    {EXE_ROW(fn::other::BSP_SceneClassMap_Insert), "auto_scene", "SceneClassMap_Insert", GAME_MEMBER(SceneClassMap_Insert)},
    {EXE_ROW(fn::other::BSP_SceneClassMap_RegisterClass), "auto_scene", "SceneClassMap_RegisterClass", GAME_MEMBER(SceneClassMap_RegisterClass)},
    {EXE_ROW(fn::other::BSP_ScenePropertyBag_RemoveRecord), "auto_scene", "ScenePropertyBag_RemoveRecord", GAME_MEMBER(ScenePropertyBag_RemoveRecord)},
    {EXE_ROW(fn::models::BSP_SceneUnit_DeferHierarchyToProperties), "auto_scene", "SceneUnit_DeferHierarchyToProperties", GAME_REGISTERS(SceneUnit_DeferHierarchyToProperties)},
    {EXE_ROW(fn::other::BSP_SceneUnit_PlaceOrDefer), "auto_scene", "SceneUnit_PlaceOrDefer", GAME_REGISTERS(SceneUnit_PlaceOrDefer)},
};
extern "C" const x32::Fn k3a_004F03C0 = GAME_REGISTERS(SceneUnit_DeferHierarchyToProperties); extern "C" void k3_004F03C0(x32::Cpu& c) { k3a_004F03C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004E82F0 = GAME_REGISTERS(SceneRecord_ReadPlayerSlot); extern "C" void k3_004E82F0(x32::Cpu& c) { k3a_004E82F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004EE1A0 = GAME_MEMBER(SceneClassMap_Insert); extern "C" void k3_004EE1A0(x32::Cpu& c) { k3a_004EE1A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F01F0 = GAME_MEMBER(ScenePropertyBag_RemoveRecord); extern "C" void k3_004F01F0(x32::Cpu& c) { k3a_004F01F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F04C0 = GAME_REGISTERS(SceneUnit_PlaceOrDefer); extern "C" void k3_004F04C0(x32::Cpu& c) { k3a_004F04C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
