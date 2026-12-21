// xcamera_and_input41c0f0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "../auto/checked_iterators.h"
#include "xcamera_and_input41c0f0_calls.h"
#include "own/input/device_owner/state.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xcamera_and_input41c0f0 {
namespace {
// 41C0F0
Object_10* STL_List_BuyNode_HullHandle(s32 arg1, s32 arg2, s32 arg3) {
    auto* allocate2 = as<Object_10>(allocate(16u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* dyn = &allocate2->field_8;
    if (dyn) exe::DYN_ConvexHull_CopyHandle(dyn, arg3);
    return allocate2;
}

// 442170
void DeviceClassRegistry_Clear(DeviceClassRegistry* self) {
    exe::DeviceClassRegistry_ResizeSlots(exe::DeviceClassRegistry_GetSingleton(self) + 4, 0);
}

// 4423A0
void DeviceClassRegistry_ClearLuaClassTables() {
    struct { Object_28 part; u8 rest[16]; } local_{};
    Object_28& local = local_.part;
    local.field_4.address = 0;
    local.field_8 = 0;
    local.field_C = 0;
    exe::LuaObject_Destruct(&local.field_50, exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(advance(g_E188A8.get(), 6668), &local.field_50), &local.field_28, kText_DeviceClass));
    exe::LuaObject_Construct(&local.field_14);
    exe::LuaObject_Construct(&local.field_3C);
    exe::LuaObject_IterateFirst(&local.field_28, &local.field_14, &local.field_3C);
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    while (!exe::LuaObject_IsUnbound(&local.field_14)) {
        const bool isBoolean = exe::LuaObject_IsBoolean(exe::LuaObject_GetByName(&local.field_3C, &luaObject, kText_Got));
        exe::LuaObject_Destruct(&luaObject, isBoolean);
        if (!isBoolean) {
            local.field_10 = exe::LuaObject_GetInteger(&local.field_14);
            exe::function_442190(&local, &local.field_10);
        }
        exe::LuaObject_IterateNext(&local.field_28, &local.field_14, &local.field_3C);
    }
    auto* result = exe::function_415450(&local);
    u32 value = 0u;
    u32 local2[11]{};
    while (value < addressOf(result)) {
        checked::checkIndex<4>(&local, value);
        exe::String_FormatBuffer2A(local2, kText_DeviceClass_d_nil, *advance(local.field_4, s32(value * 4)));
        exe::LuaMachine_RunString(g_E188A8->field_1A08->luaMachine_4, local2, 0, 0, 2);
        ++value;
        result = exe::function_415450(&local);
    }
    exe::LuaObject_Destruct(&local.field_28, exe::LuaObject_Destruct(&local.field_14, exe::LuaObject_Destruct(&local.field_3C, result)));
    auto* child_42 = local.field_4.get();
    if (child_42) exe::free(child_42);
}

// 491330
void STL_Tree_EraseSubtree_VectorValue(s32 value, Object_14* object) {
    if (object->field_21 == 0) {
        for (;;) {
            exe::STL_Tree_EraseSubtree_VectorValue(value, object->field_8);
            const s32 value_14 = object->field_14;
            auto* child_0 = object->field_0.get();
            if (value_14 != 0) exe::free(value_14);
            object->field_14 = 0;
            object->field_18 = 0;
            object->field_1C = 0;
            exe::free(object);
            if (child_0->field_21 != 0) break;
            object = child_0;
        }
    }
}

// 4FB230
s32 function_4FB230(Object_6* self, s32 arg1) {
    checked::checkIndex<4>(self, arg1);
    return s32(u32(self->field_4) + u32(arg1) * 4);
}

// 5234F0
void TMPL_NodeList_Clear(Object_38* self) {
    while (self->field_0 != 0) {
        auto* child_4 = self->field_4.get();
        auto* child_0 = child_4->field_0.get();
        if (!child_0) {
            self->field_4.address = child_4->field_4.address;
        }
        else {
            child_0->field_4.address = child_4->field_4.address;
        }
        if (!child_4->field_4) {
            self->field_8.address = child_4->field_0.address;
        }
        else {
            child_4->field_4->field_0.address = child_4->field_0.address;
        }
        --self->field_0;
        exe::free(child_4);
    }
}

// 535880
Object_5* function_535880(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_5>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// 60F9E0
void STL_HudScoreRowVector_Tidy(Object_15* self) {
    auto* hudScoreRow_4 = self->hudScoreRow_4.get();
    if (hudScoreRow_4) {
        auto* hudScoreRow_8 = self->hudScoreRow_8.get();
        for (; hudScoreRow_4 != hudScoreRow_8; hudScoreRow_4 += 9) exe::HudScoreRow_Destroy(hudScoreRow_4);
        exe::free(self->hudScoreRow_4);
    }
    self->hudScoreRow_4.address = 0;
    self->hudScoreRow_8.address = 0;
    self->field_C = 0;
}

// 683A90
void FrontEndManager_InitDefault() {

}

// 705980
void STL_Tree_DestroySubtree_MessageRecord(s32 value, Object_17* object) {
    if (object->field_55 == 0) {
        for (;;) {
            exe::STL_Tree_DestroySubtree_MessageRecord(value, object->field_8);
            auto* child_0 = object->field_0.get();
            auto* string = &object->field_C;
            exe::MessageRecord_Destroy(advance(string, 8));
            string->destroy();
            exe::free(object);
            if (child_0->field_55 != 0) break;
            object = child_0;
        }
    }
}

// 7B8F20
Vec3* Aabb_Center(Aabb* self, Vec3* to) {
    const float x = self->field_10 + self->field_4;
    const float x2 = self->field_14 + self->field_8;
    to->x = (self->hi + self->lo) * 0.5f;
    to->y = x * 0.5f;
    to->z = 0.5f * x2;
    return to;
}

// 8058C0
Object_8* TMPL_IntArray_Assign(Object_8* self, Object_9* source) {
    exe::TMPL_IntArray_Resize(self, 0);
    exe::TMPL_IntArray_Reserve(self, source->field_4);
    for (s32 i = 0; i < source->field_4; ++i) {
        const s32 value_8 = self->field_8;
        s32* p = pointer<s32>(source->field_0 + i * 4);
        if (self->field_4 == value_8) {
            s32 value = value_8 * 2;
            if (value <= 1) value = 1;
            exe::TMPL_IntArray_Reserve(self, value);
        }
        s32* p2 = pointer<s32>(self->field_0 + self->field_4 * 4);
        if (p2) *p2 = *p;
        ++self->field_4;
    }
    return self;
}

// 836F80
void WeaponHitAccuracy_LoadFromLuaTable(WeaponHitAccuracy* self, LuaObject* host) {
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    self->field_0 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(host, &luaObject2, kText_TargetReferenceSizes), &luaObject, 1));
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, 0));
    self->field_4 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(host, &luaObject, kText_TargetReferenceSizes), &luaObject2, 2));
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, 0));
    self->field_8 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(host, &luaObject, kText_Accuracy_10percent_Range), &luaObject2, 1));
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, 0));
    self->field_30 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(host, &luaObject, kText_Accuracy_10percent_Range), &luaObject2, 2));
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, 0));
    self->field_C = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(host, &luaObject, kText_Accuracy_20percent_Range), &luaObject2, 1));
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, 0));
    self->field_34 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(host, &luaObject, kText_Accuracy_20percent_Range), &luaObject2, 2));
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, 0));
    self->field_10 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(host, &luaObject, kText_Accuracy_30percent_Range), &luaObject2, 1));
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, 0));
    self->field_38 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(host, &luaObject, kText_Accuracy_30percent_Range), &luaObject2, 2));
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, 0));
    self->field_14 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(host, &luaObject, kText_Accuracy_40percent_Range), &luaObject2, 1));
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, 0));
    self->field_3C = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(host, &luaObject, kText_Accuracy_40percent_Range), &luaObject2, 2));
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, 0));
    self->field_18 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(host, &luaObject, kText_Accuracy_50percent_Range), &luaObject2, 1));
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, 0));
    self->field_40 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(host, &luaObject, kText_Accuracy_50percent_Range), &luaObject2, 2));
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, 0));
    self->field_1C = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(host, &luaObject, kText_Accuracy_60percent_Range), &luaObject2, 1));
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, 0));
    self->field_44 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(host, &luaObject, kText_Accuracy_60percent_Range), &luaObject2, 2));
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, 0));
    self->field_20 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(host, &luaObject, kText_Accuracy_70percent_Range), &luaObject2, 1));
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, 0));
    self->field_48 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(host, &luaObject, kText_Accuracy_70percent_Range), &luaObject2, 2));
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, 0));
    self->field_24 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(host, &luaObject, kText_Accuracy_80percent_Range), &luaObject2, 1));
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, 0));
    self->field_4C = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(host, &luaObject, kText_Accuracy_80percent_Range), &luaObject2, 2));
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, 0));
    self->field_28 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(host, &luaObject, kText_Accuracy_90percent_Range), &luaObject2, 1));
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, 0));
    self->field_50 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(host, &luaObject, kText_Accuracy_90percent_Range), &luaObject2, 2));
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, 0));
    self->field_2C = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(host, &luaObject, kText_Accuracy_100percent_Range), &luaObject2, 1));
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, 0));
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    struct { LuaObject part; u8 rest[16]; } luaObject4_{};
    LuaObject& luaObject4 = luaObject4_.part;
    self->field_54 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(host, &luaObject4, kText_Accuracy_100percent_Range), &luaObject3, 2));
    exe::LuaObject_Destruct(&luaObject4, exe::LuaObject_Destruct(&luaObject3, 0));
}

// 839590
// to polish: 6 places without a name
Object_22* STL_CopySettingsKeyedStrings(Object_21* object, Object_21* object2, Object_22* object3) {
    auto* string = as<String>(advance(object3, 4));
    auto* string2 = as<String>(advance(object, 4));
    while (object != object2) {
        object3->field_0 = object->field_0;
        string->assign(*string2);
        object = advance(object, 20);
        at<float>(string, 8) = at<float>(string2, 8);
        at<u8>(string, 12) = at<u8>(string2, 12);
        object3 = advance(object3, 20);
        string = advance(string, 20);
        string2 = advance(string2, 20);
    }
    return object3;
}

// 839700
// to polish: 2 places without a name
Object_24* function_839700(Object_23* self, Object_24* object, s32 arg2, Object_25* object2, s32 arg4, Object_25* object3) {
    checked::checkIteratorOwner(arg2, arg4);
    if (object2 != object3) {
        auto* child_8 = self->field_8.get();
        auto* object4 = advance(object2, s32((addressOf(child_8) - addressOf(object3)) & ~7u));
        Object_26* object5 = pointer<Object_26>(s32(addressOf(object2) - addressOf(object3)));
        for (; object3 != child_8; object3 = advance(object3, 8)) {
            at<s32>(object5, s32(addressOf(object3))) = object3->field_0;
            at<s32>(object5, s32(addressOf(object3) + 4)) = object3->field_4;
        }
        self->field_8.address = addressOf(object4);
    }
    object->field_4.address = addressOf(object2);
    object->field_0 = arg2;
    return object;
}

// 8E93F0
void STL_PowerupClassMap_EraseSubtree(s32 value, Object_27* object) {
    if (object->field_F9 == 0) {
        for (;;) {
            exe::STL_PowerupClassMap_EraseSubtree(value, object->field_8);
            auto* child_0 = object->field_0.get();
            auto* string = &object->field_C;
            exe::PowerupClass_Destroy(advance(string, 8));
            string->destroy();
            exe::free(object);
            if (child_0->field_F9 != 0) break;
            object = child_0;
        }
    }
}

// 992C90
s32 function_992C90(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 80u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 80)));
}

// 9D2DA0
BotTaskTorpedo* BotTaskTorpedo_ConstructStates(BotTaskTorpedo* self, Object_36* object, s32 arg2) {
    exe::BotApproachTorpedo_Reset(self, object->field_50, arg2);
    auto* botStateRegistry = &self->field_138;
    exe::BotStateRegistry_Construct(botStateRegistry);
    const float x_134 = self->field_134;
    self->field_0 = kTable_BotTaskTorpedo;
    botStateRegistry->profileWord00 = kTable_BotTaskTorpedo_;
    const float x = !(15.0f > x_134) ? self->field_7C : self->field_80;
    const float x2 = self->field_78 + self->field_74;
    exe::BotStateMoveTo_Construct(&self->field_14C, self, arg2, x2, x2, x);
    exe::BotStateFollow_Construct(&self->field_188, self, 1e+02f);
    auto* botStateFollow = as<BotStateFollow>(&self->field_188.field_98);
    exe::BotStateFollow_Construct(botStateFollow, self, 1e+02f);
    botStateFollow->field_0 = kTable_BotStateTorpedoDone;
    botStateFollow->field_98 = -1.0f;
    exe::BotStateTorpedoAttackRun_Construct(&self->field_2BC, self);
    auto* botStateMoveTo = &self->field_2E0;
    botStateMoveTo->botTaskTorpedo_4.address = addressOf(self);
    botStateMoveTo->field_C = 0;
    botStateMoveTo->field_10 = 0;
    botStateMoveTo->field_14 = 0;
    botStateMoveTo->field_28 = 1e+02f;
    botStateMoveTo->field_8 = 0;
    botStateMoveTo->widgets = kTable_BotTaskTorpedo__;
    botStateMoveTo->field_34 = 0.0f;
    botStateMoveTo->field_30 = 0.0f;
    botStateMoveTo->field_20 = 1.2e+02f;
    botStateMoveTo->field_1C = 1.2e+02f;
    botStateMoveTo->field_18 = 0.0f;
    auto* botStateMoveTo2 = &self->field_318;
    botStateMoveTo2->botTaskTorpedo_4.address = addressOf(self);
    botStateMoveTo2->field_C = 0;
    botStateMoveTo2->field_10 = 0;
    botStateMoveTo2->field_14 = 0;
    botStateMoveTo2->field_8 = 0;
    botStateMoveTo2->widgets = kTable_BotTaskTorpedo___;
    const s32 value_4 = botStateMoveTo2->botTaskTorpedo_4->field_4;
    botStateMoveTo2->field_1C = 0.5f;
    botStateMoveTo2->field_18 = floatOf(value_4);
    botStateMoveTo2->field_20 = 1.0f;
    botStateMoveTo2->field_24 = 0;
    botStateMoveTo2->field_25 = 0;
    botStateMoveTo2->field_28 = 0.0f;
    exe::BotStateFollow_Construct(&self->field_318.field_30, self, 1e+02f);
    self->field_318.field_30 = 1.9292315e-38f;
    at<float>(self, 992) = -1.0f;
    exe::BotStateRegistry_Add(botStateRegistry, kText_moveto_torpedo, &self->field_14C);
    exe::BotStateRegistry_Add(botStateRegistry, kText_follow_torpedo, &self->field_188);
    exe::BotStateRegistry_Add(botStateRegistry, kText_torpedo_done, &self->field_188.field_98);
    exe::BotStateRegistry_Add(botStateRegistry, kText_torpedo_goaway, botStateMoveTo);
    exe::BotStateRegistry_Add(botStateRegistry, kText_torpedo_aim, botStateMoveTo2);
    exe::BotStateRegistry_Add(botStateRegistry, kText_torpedo_attackrun, &self->field_2BC);
    exe::BotStateRegistry_Add(botStateRegistry, kText_torpedo_prepare, &self->field_318.field_30);
    return self;
}

// A4D3F8
s32 function_A4D3F8(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    return call<s32>(imported(kImport_xlive_5256), 0, {arg1, arg2, arg3, arg4, arg5});
}

// A4D4A6
s32 function_A4D4A6(s32 arg1) {
    return call<s32>(imported(kImport_xlive_5251), 0, {arg1});
}

// A4D4AC
s32 function_A4D4AC(s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    return call<s32>(imported(kImport_xlive_5360), 0, {arg1, arg2, arg3, arg4});
}

// A95E60
void CG_adjustor_thunk(CG* self) {
    self->vtable = kTable_CG;
    ::input::endKeyboard(self);
    ::input::endHistory(self);
    exe::RefCounted_DestroyBase(self);
}

// AA51D0
void GuiStringList_Clear_Provisional(GuiStringList* self) {
    auto* head = self->head.get();
    auto* child_0 = head->field_0.get();
    head->field_0.address = addressOf(head);
    auto* head2 = self->head.get();
    head2->field_4.address = addressOf(head2);
    self->size = 0;
    if (child_0 != self->head.get()) {
        for (;;) {
            auto* sizedStoragePool_C = child_0->sizedStoragePool_C.get();
            auto* child_02 = child_0->field_0.get();
            if (sizedStoragePool_C) {
                const s32 value = child_0->field_8 + 1;
                auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool_C);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool_C, value, 1);
            }
            exe::free(child_0);
            if (child_02 == self->head.get()) break;
            child_0 = child_02;
        }
    }
}

// BE8350
void DebugFeatureOwner_ShutdownHookRet() {

}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::STL_List_BuyNode_HullHandle_0041C0F0), "lanec_camera_and_input", "STL_List_BuyNode_HullHandle", GAME_STDCALL(STL_List_BuyNode_HullHandle)},
    {EXE_ROW(fn::weapons::BSP_DeviceClassRegistry_Clear), "lanec_camera_and_input", "DeviceClassRegistry_Clear", GAME_MEMBER(DeviceClassRegistry_Clear)},
    {EXE_ROW(fn::weapons::BSP_DeviceClassRegistry_ClearLuaClassTables), "lanec_camera_and_input", "DeviceClassRegistry_ClearLuaClassTables", GAME_STDCALL(DeviceClassRegistry_ClearLuaClassTables)},
    {EXE_ROW(fn::other::STL_Tree_EraseSubtree_VectorValue_00491330), "lanec_camera_and_input", "STL_Tree_EraseSubtree_VectorValue", GAME_MEMBER(STL_Tree_EraseSubtree_VectorValue)},
    {EXE_ROW(fn::planes::fn_4FB230), "lanec_camera_and_input", "function_4FB230", GAME_MEMBER(function_4FB230)},
    {EXE_ROW(fn::other::TMPL_NodeList_Clear_005234f0), "lanec_camera_and_input", "TMPL_NodeList_Clear", GAME_MEMBER(TMPL_NodeList_Clear)},
    {EXE_ROW(fn::AI::fn_535880), "lanec_camera_and_input", "function_535880", GAME_STDCALL(function_535880)},
    {EXE_ROW(fn::camera_and_input::STL_HudScoreRowVector_Tidy), "lanec_camera_and_input", "STL_HudScoreRowVector_Tidy", GAME_MEMBER(STL_HudScoreRowVector_Tidy)},
    {EXE_ROW(fn::app::BSP_FrontEndManager_InitDefault), "lanec_camera_and_input", "FrontEndManager_InitDefault", GAME_STDCALL(FrontEndManager_InitDefault)},
    {EXE_ROW(fn::other::STL_Tree_DestroySubtree_MessageRecord_00705980), "lanec_camera_and_input", "STL_Tree_DestroySubtree_MessageRecord", GAME_MEMBER(STL_Tree_DestroySubtree_MessageRecord)},
    {EXE_ROW(fn::other::BSP_Aabb_Center), "lanec_camera_and_input", "Aabb_Center", GAME_MEMBER(Aabb_Center)},
    {EXE_ROW(fn::camera_and_input::TMPL_IntArray_Assign), "lanec_camera_and_input", "TMPL_IntArray_Assign", GAME_MEMBER(TMPL_IntArray_Assign)},
    {EXE_ROW(fn::weapons::BSP_WeaponHitAccuracy_LoadFromLuaTable), "lanec_camera_and_input", "WeaponHitAccuracy_LoadFromLuaTable", GAME_MEMBER(WeaponHitAccuracy_LoadFromLuaTable)},
    {EXE_ROW(fn::other::STL_CopySettingsKeyedStrings_00839590), "lanec_camera_and_input", "STL_CopySettingsKeyedStrings", GAME_CDECL(STL_CopySettingsKeyedStrings)},
    {EXE_ROW(fn::script::fn_839700), "lanec_camera_and_input", "function_839700", GAME_MEMBER(function_839700)},
    {EXE_ROW(fn::other::STL_PowerupClassMap_EraseSubtree_008E93F0), "lanec_camera_and_input", "STL_PowerupClassMap_EraseSubtree", GAME_MEMBER(STL_PowerupClassMap_EraseSubtree)},
    {EXE_ROW(fn::network::fn_992C90), "lanec_camera_and_input", "function_992C90", GAME_MEMBER(function_992C90)},
    {EXE_ROW(fn::weapons::BSP_BotTaskTorpedo_ConstructStates), "lanec_camera_and_input", "BotTaskTorpedo_ConstructStates", GAME_MEMBER(BotTaskTorpedo_ConstructStates)},
    {EXE_ROW(fn::mission::fn_A4D3F8), "lanec_camera_and_input", "function_A4D3F8", GAME_STDCALL(function_A4D3F8)},
    {EXE_ROW(fn::network::fn_A4D4A6), "lanec_camera_and_input", "function_A4D4A6", GAME_STDCALL(function_A4D4A6)},
    {EXE_ROW(fn::save::fn_A4D4AC), "lanec_camera_and_input", "function_A4D4AC", GAME_STDCALL(function_A4D4AC)},
    {EXE_ROW(fn::other::CG_adjustor_thunk_00a95e60), "lanec_camera_and_input", "CG_adjustor_thunk", GAME_MEMBER(CG_adjustor_thunk)},
    {EXE_ROW(fn::hud::BSP_GuiStringList_Clear_Provisional), "lanec_camera_and_input", "GuiStringList_Clear_Provisional", GAME_MEMBER(GuiStringList_Clear_Provisional)},
    {EXE_ROW(fn::app::BSP_DebugFeatureOwner_ShutdownHookRet), "lanec_camera_and_input", "DebugFeatureOwner_ShutdownHookRet", GAME_STDCALL(DebugFeatureOwner_ShutdownHookRet)},
};
extern "C" const x32::Fn k3a_0041C0F0 = GAME_STDCALL(STL_List_BuyNode_HullHandle); extern "C" void k3_0041C0F0(x32::Cpu& c) { k3a_0041C0F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00491330 = GAME_MEMBER(STL_Tree_EraseSubtree_VectorValue); extern "C" void k3_00491330(x32::Cpu& c) { k3a_00491330(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004FB230 = GAME_MEMBER(function_4FB230); extern "C" void k3_004FB230(x32::Cpu& c) { k3a_004FB230(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005234F0 = GAME_MEMBER(TMPL_NodeList_Clear); extern "C" void k3_005234F0(x32::Cpu& c) { k3a_005234F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00535880 = GAME_STDCALL(function_535880); extern "C" void k3_00535880(x32::Cpu& c) { k3a_00535880(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00683A90 = GAME_STDCALL(FrontEndManager_InitDefault); extern "C" void k3_00683A90(x32::Cpu& c) { k3a_00683A90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00705980 = GAME_MEMBER(STL_Tree_DestroySubtree_MessageRecord); extern "C" void k3_00705980(x32::Cpu& c) { k3a_00705980(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00839590 = GAME_CDECL(STL_CopySettingsKeyedStrings); extern "C" void k3_00839590(x32::Cpu& c) { k3a_00839590(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E93F0 = GAME_MEMBER(STL_PowerupClassMap_EraseSubtree); extern "C" void k3_008E93F0(x32::Cpu& c) { k3a_008E93F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00992C90 = GAME_MEMBER(function_992C90); extern "C" void k3_00992C90(x32::Cpu& c) { k3a_00992C90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A95E60 = GAME_MEMBER(CG_adjustor_thunk); extern "C" void k3_00A95E60(x32::Cpu& c) { k3a_00A95E60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AA51D0 = GAME_MEMBER(GuiStringList_Clear_Provisional); extern "C" void k3_00AA51D0(x32::Cpu& c) { k3a_00AA51D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE8350 = GAME_STDCALL(DebugFeatureOwner_ShutdownHookRet); extern "C" void k3_00BE8350(x32::Cpu& c) { k3a_00BE8350(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
