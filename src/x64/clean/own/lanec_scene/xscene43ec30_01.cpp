// xscene43ec30_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene43ec30_calls.h"

namespace game::xscene43ec30 {
namespace {
// 43EC30
s32 STL_Vector_Size(Object_4* self) {
    const s32 value_4 = self->field_4;
    if (value_4 != 0) return self->field_8 - value_4 >> 2;
    return 0;
}

// 43FE70
void STL_LuaObjectRange_Fill(LuaObject* luaObject, LuaObject* luaObject2, s32 arg3) {
    for (; luaObject != luaObject2; luaObject += 5) exe::LuaObject_Assign(luaObject, arg3);
}

// 440D30
void STL_LuaObjectRange_Destroy(s32 destruct, LuaObject* luaObject, LuaObject* luaObject2) {
    for (; luaObject != luaObject2; luaObject += 5) destruct = exe::LuaObject_Destruct(luaObject, destruct);
}

// 444150
// to polish: 3 places without a name
Object_26* STL_StringFloatMap_ConstructNode(Object_26* self, s32 arg1, s32 arg2, s32 arg3, String* string, s32 arg5) {
    auto* string2 = as<String>(advance(self, 12));
    self->field_0 = arg1;
    self->field_4 = arg2;
    self->field_8 = arg3;
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string);
    at<float>(string2, 8) = at<float>(string, 8);
    self->field_18 = u8(arg5);
    self->field_19 = 0;
    return self;
}

// 4441E0
s32 STL_StringFloatMap_AllocateCopyNode(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    const s32 allocate2 = addressOf(allocate(28u));
    if (allocate2 != 0) exe::STL_StringFloatMap_ConstructNode(allocate2, arg1, arg2, arg3, arg4, arg5);
    return allocate2;
}

// 455830
void STL_FloatRange_Fill(Object_24* object, Object_24* object2, float* to) {
    while (object != object2) {
        ++object;
        at<float>(object, -4) = *to;
    }
}

// 459CE0
void STL_CheckedFloatVector_InsertCount(Object_25* self, u32, s32 arg2, u32 arg3, s32 arg4) {
    float local{};
    local = floatOf(arg4);
    const s32 value_4 = self->field_4;
    local = at<float>(pointer<u8>(bitsOf(local)), 0);
    const u32 value = value_4 != 0 ? u32(self->field_C - value_4 >> 2) : 0u;
    if (arg3 == 0u) return;
    const s32 value2 = value_4 != 0 ? self->field_8 - value_4 >> 2 : 0;
    if (u32(0x3fffffff - value2) < arg3) exe::function_41FCF0();
    const s32 value3 = value_4 != 0 ? self->field_8 - value_4 >> 2 : 0;
    if (value >= u32(value3 + s32(arg3))) {
        const s32 value_8 = self->field_8;
        const s32 value4 = arg3 * 4;
        if (u32(value_8 - arg2 >> 2) >= arg3) {
            const s32 value5 = value_8 - value4;
            self->field_8 = exe::STL_FloatRange_Copy(value5, value_8, value_8);
            exe::STL_FloatRange_CopyBackward(arg2, value5, value_8);
            exe::STL_FloatRange_Fill(arg2, value4 + arg2, &local);
            return;
        }
        exe::STL_FloatRange_Copy(arg2, value_8, value4 + arg2);
        const s32 value_82 = self->field_8;
        exe::STL_FloatRange_UninitializedFill(value_82, s32(arg3) - (value_82 - arg2 >> 2), &local);
        self->field_8 += value4;
        exe::STL_FloatRange_Fill(arg2, self->field_8 - value4, &local);
        return;
    }
    const s32 value6 = value >> 1;
    u32 value7 = u32(0x3fffffff - value6) >= value ? u32(s32(value) + value6) : 0u;
    const s32 value8 = value_4 != 0 ? self->field_8 - value_4 >> 2 : 0;
    if (value7 < u32(value8 + s32(arg3))) {
        const s32 value9 = value_4 != 0 ? self->field_8 - value_4 >> 2 : 0;
        value7 = value9 + s32(arg3);
    }
    const s32 allocate2 = exe::STL_FloatVector_Allocate(value7);
    const s32 uninitializedFill = exe::STL_FloatRange_UninitializedFill(exe::STL_FloatRange_Copy(self->field_4, arg2, allocate2), arg3, &local);
    exe::STL_FloatRange_Copy(arg2, self->field_8, uninitializedFill);
    const s32 value_42 = self->field_4;
    const s32 value10 = value_42 != 0 ? self->field_8 - value_42 >> 2 : 0;
    const s32 value11 = s32(arg3) + value10;
    if (value_42 != 0) exe::free_BF65AC(value_42);
    self->field_4 = allocate2;
    self->field_C = allocate2 + s32(value7 * 4);
    self->field_8 = allocate2 + value11 * 4;
}

// 48D4E0
Object_7* EnumTable_FindNode(EnumTable* self, String* string, s32* to) {
    const s32 bucket = exe::EnumTable_Bucket(string);
    *to = bucket;
    auto* child_8 = self->items_8[bucket].get();
    if (child_8) {
        const s32 length2 = string->length;
        do {
            if (child_8->field_0 == length2) {
                s32 value_4 = child_8->field_4;
                if (value_4 == 0) value_4 = 0xe186ed;
                if (exe::CString_CompareInsensitive(exe::NativeString_DataOrEmpty(string), value_4) == 0) break;
            }
            child_8 = child_8->field_C.get();
        } while (child_8);
    }
    return child_8;
}

// 54A430
Object_21* function_54A430(s32* self, s32* to, Object_21* object, u32, u32, u32) {
    for (; self != to; ++self) {
        if (object) object->field_0 = *self;
        object = advance(object, 4);
    }
    return object;
}

// 54A810
// to polish: 3 places without a name
void function_54A810(Object_22* object, Object_22* object2, s32 arg3) {
    if (object != object2) {
        Object_23* object3 = pointer<Object_23>(arg3 - s32(addressOf(object2)));
        for (;;) {
            auto* object4 = advance(object2, -4);
            at<s32>(object3, s32(addressOf(object4))) = at<s32>(object2, -4);
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// 716B80
void STL_UninitFillN8(Object_35* self, s32 i, Object_36* object, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) {
            self->field_0 = object->field_0;
            self->field_4 = object->field_4;
        }
        self = advance(self, 8);
    }
}

// 72BBD0
GunBot* GunBot_ConstructBase(GunBot* self, s32 robots) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_18 = 2;
    self->field_11 = 1;
    self->field_1C = kTable_EntityWarning;
    self->field_20 = 0;
    self->field_24 = 0;
    self->field_28 = 0;
    self->field_2C = 0;
    self->field_0 = kTable_GunBot;
    self->field_1C = kTable_GunBot_;
    self->field_34 = 1;
    self->field_30 = robots;
    self->field_40 = g_F87574;
    self->field_44 = g_F87578;
    self->field_48 = g_F8757C;
    self->field_38 = 0;
    self->field_4C = 0.0f;
    self->field_3C = 0;
    part<u8>(self->field_38, 0) = 0;
    self->field_3A = 0;
    self->field_50 = 0;
    self->field_54 = 999.0f;
    return self;
}

// 7400C0
// to polish: 3 places without a name
bool PointerArray_EraseValue(PointerArray* self, s32* value) {
    auto* block = self->block.get();
    const s32 count = self->count;
    const u32 value2 = addressOf(advance(block, count * 4));
    s32 value3{};
    if (addressOf(block) >= value2) {
        value3 = -1;
    }
    else {
        const s32 value4 = *value;
        auto* object = block;
        while (object->items_0[0] != value4) {
            object = advance(object, 4);
            if (addressOf(object) >= value2) return false;
        }
        value3 = s32(addressOf(object) - addressOf(block)) >> 2;
        if (value3 != -1) {
            if (value3 != count - 1) at<s32>(block, value3 * 4) = at<s32>(block, count * 4 + -4);
            --self->count;
        }
    }
    return value3 != -1;
}

// 77EDF0
void* STL_UnsignedByteMap_Subscript(Object_31* self, u32* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_15 == 0) {
        const u32 to2 = *to;
        do {
            if (child_42->field_C >= to2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_15 == 0);
    }
    struct { Object_32 part; u8 rest[4]; } local_{};
    Object_32& local = local_.part;
    if (child_4 == self->field_4.get() || *to < child_4->field_C) {
        local.field_0 = *to;
        local.field_4 = 0;
        auto* result = exe::function_77E950(self, &local.field_8, self, child_4, &local);
        self = result->field_0.get();
        child_4 = result->field_4.get();
    }
    return &child_4->field_10;
}

// 923040
void function_923040() {

}

// A3E500
s32 TRIV_body(TRIV* self) {
    return self->field_28;
}

// A67100
void function_A67100(s32 extra) {
    exe::function_A67570(extra, -10002);
    exe::function_A67E40(extra, -10002, kText_G);
    exe::function_A6AA00(extra, kText_G, 0xd57c78);
    exe::function_A67A10(extra, kText_Lua_5_1, 7);
    exe::function_A67E40(extra, -10002, kText_VERSION);
    exe::function_A67B20(extra, kFunction_ipairsaux, 0);
    exe::function_A67B20(extra, kFunction_luaB_ipairs, 1);
    exe::function_A67E40(extra, -2, kText_ipairs);
    exe::function_A67B20(extra, kFunction_A666A0, 0);
    exe::function_A67B20(extra, kFunction_luaB_pairs, 1);
    exe::function_A67E40(extra, -2, kText_pairs);
    exe::function_A67D10(extra, 0, 1);
    exe::function_A67570(extra, -1);
    exe::function_A67F70(extra, -2);
    exe::function_A67A10(extra, kText_kv, 2);
    exe::function_A67E40(extra, -2, kText_mode);
    exe::function_A67B20(extra, kFunction_luaB_newproxy, 1);
    exe::function_A67E40(extra, -10002, kText_newproxy);
}

// A6A260
s32 function_A6A260() {
    const s32 result = exe::function_A68950(kFunction_l_alloc, 0);
    if (result != 0) exe::function_A67390(result, kFunction_panic);
    return result;
}

// A9BE00
s32 STL_inst(Object_28* self, s32 index) {
    auto* child_0 = self->field_FC.field_4->field_0.get();
    auto* object = &self->field_FC;
    s32 value = 0;
    for (;;) {
        auto* child_4 = object->field_4.get();
        if (child_0 == child_4) return 0;
        if (value == index) return child_0->field_8;
        child_0 = child_0->field_0.get();
        ++value;
    }
}

// B25630
// to polish: 3 places without a name
bool SurfacePointerArray_RemoveFirst(SurfacePointerArray* self, s32* to) {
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

// B40C80
// to polish: 4 places without a name
void MaterialPassPairs_Reserve(MaterialPassPairs* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    auto* new_ = exe::operator_new(arg1 * 8);
    auto* object = new_;
    for (s32 i = 0; i < self->field_4; ++i) {
        if (object) {
            auto* child_0 = self->field_0.get();
            at<s32>(object, i * 8) = at<s32>(child_0, i * 8);
            at<s32>(object, i * 8 + 4) = at<s32>(child_0, i * 8 + 4);
        }
    }
    exe::free(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8 = arg1;
}

// B47900
s32 VertexDeclaration_GetElementCount(VertexDeclaration* self) {
    return self->field_10;
}

// B7E7B0
Object_2* ResourceNameTree_FindEquivalent(ResourceNameTree* self, Object_2* object, s32 arg2) {
    const s32 lowerBound = exe::ResourceNameTree_LowerBound(self, arg2);
    Object_3 local{};
    local.field_4 = lowerBound;
    const s32 value_4 = self->field_4;
    local.resourceNameTree_0.address = addressOf(self);
    Object_3 local2{};
    Object_3* object2{};
    if (lowerBound != value_4 && !exe::NativeString_LessCaseInsensitive(arg2, lowerBound + 12)) {
        object2 = &local;
    }
    else {
        local2.field_4 = self->field_4;
        local2.resourceNameTree_0.address = addressOf(self);
        object2 = &local2;
    }
    const s32 value_42 = object2->field_4;
    object->resourceNameTree_0.address = object2->resourceNameTree_0.address;
    object->field_4 = value_42;
    return object;
}

// BC11A0
void Waterdrops_SetCount(Waterdrops* self, s32 n) {
    self->field_190 = n;
}

// BE9A00
s32 StructuredNode_ReadU32(StructuredNode* self) {
    auto* streams = self->streams.get();
    return exe::StreamReader_ReadDwordSlot34AndDebit(streams->streamReader_8, &streams->field_20);
}

// ---- functions whose arguments come in registers
void enter_440D30(Cpu& c) { enterPrivate(c, 2, [&] { return STL_LuaObjectRange_Destroy(incoming<s32>(c.eax), incomingArgument<LuaObject*>(c, 0), incomingArgument<LuaObject*>(c, 1)); }); }
void enter_A67100(Cpu& c) { enterPrivate(c, 0, [&] { return function_A67100(incoming<s32>(c.esi)); }); }

x32::Rep rows[] = {
    {0x43EC30, "lanec_scene", "STL_Vector_Size", GAME_MEMBER(STL_Vector_Size)},
    {0x43FE70, "lanec_scene", "STL_LuaObjectRange_Fill", GAME_CDECL(STL_LuaObjectRange_Fill)},
    {0x440D30, "lanec_scene", "STL_LuaObjectRange_Destroy", enter_440D30},
    {0x444150, "lanec_scene", "STL_StringFloatMap_ConstructNode", GAME_MEMBER(STL_StringFloatMap_ConstructNode)},
    {0x4441E0, "lanec_scene", "STL_StringFloatMap_AllocateCopyNode", GAME_STDCALL(STL_StringFloatMap_AllocateCopyNode)},
    {0x455830, "lanec_scene", "STL_FloatRange_Fill", GAME_CDECL(STL_FloatRange_Fill)},
    {0x459CE0, "lanec_scene", "STL_CheckedFloatVector_InsertCount", GAME_MEMBER(STL_CheckedFloatVector_InsertCount)},
    {0x48D4E0, "lanec_scene", "EnumTable_FindNode", GAME_MEMBER(EnumTable_FindNode)},
    {0x54A430, "lanec_scene", "function_54A430", GAME_REGISTERS(function_54A430)},
    {0x54A810, "lanec_scene", "function_54A810", GAME_CDECL(function_54A810)},
    {0x716B80, "lanec_scene", "STL_UninitFillN8", GAME_REGISTERS(STL_UninitFillN8)},
    {0x72BBD0, "lanec_scene", "GunBot_ConstructBase", GAME_MEMBER(GunBot_ConstructBase)},
    {0x7400C0, "lanec_scene", "PointerArray_EraseValue", GAME_MEMBER(PointerArray_EraseValue)},
    {0x77EDF0, "lanec_scene", "STL_UnsignedByteMap_Subscript", GAME_MEMBER(STL_UnsignedByteMap_Subscript)},
    {0x923040, "lanec_scene", "function_923040", GAME_STDCALL(function_923040)},
    {0xA3E500, "lanec_scene", "TRIV_body", GAME_MEMBER(TRIV_body)},
    {0xA67100, "lanec_scene", "function_A67100", enter_A67100},
    {0xA6A260, "lanec_scene", "function_A6A260", GAME_STDCALL(function_A6A260)},
    {0xA9BE00, "lanec_scene", "STL_inst", GAME_MEMBER(STL_inst)},
    {0xB25630, "lanec_scene", "SurfacePointerArray_RemoveFirst", GAME_MEMBER(SurfacePointerArray_RemoveFirst)},
    {0xB40C80, "lanec_scene", "MaterialPassPairs_Reserve", GAME_MEMBER(MaterialPassPairs_Reserve)},
    {0xB47900, "lanec_scene", "VertexDeclaration_GetElementCount", GAME_MEMBER(VertexDeclaration_GetElementCount)},
    {0xB7E7B0, "lanec_scene", "ResourceNameTree_FindEquivalent", GAME_MEMBER(ResourceNameTree_FindEquivalent)},
    {0xBC11A0, "lanec_scene", "Waterdrops_SetCount", GAME_MEMBER(Waterdrops_SetCount)},
    {0xBE9A00, "lanec_scene", "StructuredNode_ReadU32", GAME_MEMBER(StructuredNode_ReadU32)},
};
const bool installed = install(rows);
}  // namespace
}
