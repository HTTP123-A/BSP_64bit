// xnetwork6e8320_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork6e8320_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork6e8320 {
namespace {
// 6E8320
BulletClass* BulletClass_Construct(BulletClass* self) {
    self->field_0 = kTable_LogicalTextureBase;
    self->field_0 = kTable_BulletClass;
    self->field_4 = 1;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_24 = 0;
    self->field_28 = 0;
    self->field_2C = 0;
    self->field_30 = 0;
    self->field_34 = 0;
    self->field_38 = 0;
    self->field_3C = 0;
    self->field_80 = 0.0f;
    self->field_84 = 0.0f;
    self->field_88 = 1.0f;
    self->field_8C = 1.0f;
    self->field_40 = 0;
    self->field_44 = 0;
    self->field_48 = 0;
    self->field_90 = 0.0f;
    self->field_94 = 0.0f;
    self->field_98 = 1.0f;
    self->field_9C = 1.0f;
    self->field_A0 = 0;
    self->field_A4 = 0;
    self->field_A8 = 0;
    self->field_C8 = 0;
    self->field_64 = 0;
    self->field_8 = 1;
    self->field_54 = 3.4028235e+38f;
    self->field_68 = 0.0f;
    self->field_58 = 0.0f;
    self->field_60 = 0.0f;
    self->field_5C = 1.0f;
    self->field_78 = 0;
    self->field_7C = 0;
    return self;
}

// 6E86F0
void BulletClassCache_Resize(BulletClassCache* self, s32 arg1) {
    if (arg1 > self->field_8) exe::PointerVector_Reserve(self, arg1);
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

// 7227E0
s32 function_7227E0(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 44u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 44)));
}

// 722C20
void Vector3f_AccumulateAbsScaled(Vector3f* self, float x1, float x2, float x3, float x4) {
    self->field_0 = std::fabs(x1) * x4 + self->field_0;
    self->field_4 = std::fabs(x2) * x4 + self->field_4;
    self->field_8 = x4 * std::fabs(x3) + self->field_8;
}

// 7237C0
Object_26* STL_UninitCopy6(Object_25* self, Object_25* object, Object_26* object2, u32, u32, u32) {
    for (; self != object; self = advance(self, 6)) {
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
        }
        object2 = advance(object2, 6);
    }
    return object2;
}

// 7247E0
s32 STL_MoveWords(s32 arg1, s32 arg2, s32 arg3) {
    const s32 value = arg2 - arg1 >> 1;
    const s32 value2 = value * 2;
    const s32 value3 = value2 + arg3;
    if (value > 0) exe::memmove_s(arg3, value2, arg1, value2);
    return value3;
}

// 725670
void STL_DestroyRange_GeomMeshElement(Object_27* object, Object_27* object2) {
    for (; object != object2; object += 11) callVirtual(object, 0, {0});
}

// 7256A0
void STL_Vector_Tidy_GeomMeshElement(Object_40* self) {
    auto* child_4 = self->field_4.get();
    if (child_4) {
        auto* child_8 = self->field_8.get();
        for (; child_4 != child_8; child_4 += 11) callVirtual(child_4, 0, {0});
        exe::free(self->field_4);
    }
    self->field_4.address = 0;
    self->field_8.address = 0;
    self->field_C = 0;
}

// 726A80
s32 STL_UninitCopy_GeomMeshElements(s32 value, s32 extra, s32 arg1, u32, u32, u32) {
    for (;;) {
        if (value == extra) return arg1;
        exe::STL_ConstructGeomMeshElement(arg1, value);
        arg1 += 44;
        value += 44;
    }
}

// 728740
void STL_Fill20(Object_28* object, Object_28* object2, Object_29* object3) {
    for (; object != object2; ++object) {
        object->field_0 = object3->field_0;
        object->field_4 = object3->field_4;
        object->field_8 = object3->field_8;
        object->field_C = object3->field_C;
        object->field_10 = object3->field_10;
    }
}

// 7287E0
void STL_Copy20(Object_30* object, Object_30* object2, Object_31* object3) {
    for (; object != object2; ++object) {
        object3->field_0 = object->field_0;
        object3->field_4 = object->field_4;
        object3->field_8 = object->field_8;
        object3->field_C = object->field_C;
        object3->field_10 = object->field_10;
        object3 = advance(object3, 20);
    }
}

// 72A9D0
Object_32* function_72A9D0(Object_32* self, Object_32* object, Object_32* object2, u32, u32, u32) {
    for (; self != object; self = advance(self, 20)) {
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

// 72BA60
s32 function_72BA60(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_Copy20(arg1, arg2, arg3);
    const s32 value = (arg2 - arg1) / 20;
    return arg3 + value * 20;
}

// 72BB00
void STL_UninitFillN_Dwords(Object_33* self, s32 i, Object_34* object, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) {
            self->field_0 = object->field_0;
            self->field_4 = object->field_4;
            self->field_8 = object->field_8;
            self->field_C = object->field_C;
            self->field_10 = object->field_10;
        }
        self = advance(self, 20);
    }
}

// 72D450
Object_32* function_72D450(Object_35* self, Object_32* object, u32 arg2, Object_36* object2) {
    exe::STL_UninitFillN_Dwords(object, arg2, object2, self, object2, addressOf(self) & 0xFFFFFF00u);
    return advance(object, s32(arg2) * 20);
}

// 72D730
Object_38* function_72D730(Object_37* self, Object_38* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    if (arg3 != arg5) self->field_8 = exe::function_72BA60(arg5, self->field_8, arg3);
    object->field_4 = arg3;
    object->field_0 = arg2;
    return object;
}

// 72E0A0
// to polish: 5 places without a name
Object_32* STL_Vector_InsertN(Object_35* self, u32, Object_32* object, u32 arg3, Object_39* object2) {
    const s32 value_4 = object2->field_4;
    Object_36 local{};
    local.field_0 = object2->field_0;
    const s32 value_8 = object2->field_8;
    local.field_4 = value_4;
    const s32 value_C = object2->field_C;
    auto* child_10 = object2->field_10.get();
    local.field_8 = value_8;
    auto* child_4 = self->field_4.get();
    local.field_C = value_C;
    local.field_10.address = addressOf(child_10);
    u32 value{};
    if (!child_4) {
        value = 0u;
    }
    else {
        const s32 value2 = s32(self->field_C.address - addressOf(child_4));
        child_10 = pointer<Object_32>(value2 * 0x66666667);
        const u32 value3 = value2 / 20;
        value = value3;
    }
    if (arg3 == 0u) return child_10;
    s32 value4{};
    if (!child_4) {
        value4 = 0;
    }
    else {
        const s32 value5 = s32(self->field_8.address - addressOf(child_4)) / 20;
        value4 = value5;
    }
    if (u32(s32(maxItems(20)) - value4) < arg3) exe::function_72DC90();
    s32 value6{};
    if (!child_4) {
        value6 = 0;
    }
    else {
        const s32 value7 = s32(self->field_8.address - addressOf(child_4)) / 20;
        value6 = value7;
    }
    if (value >= u32(value6 + s32(arg3))) {
        auto* child_8 = self->field_8.get();
        const u32 value8 = s32(addressOf(child_8) - addressOf(object)) / 20;
        if (value8 >= arg3) {
            const s32 value9 = arg3 * 20;
            Object_32* object3 = pointer<Object_32>(s32(addressOf(child_8)) - value9);
            self->field_8.address = addressOf(exe::function_72D7B0(self, object3, child_8, child_8));
            exe::function_72CCE0(object, object3, child_8);
            auto* fill20 = exe::STL_Fill20(object, advance(object, value9), &local);
            return fill20;
        }
        const s32 value10 = arg3 * 20;
        exe::function_72D7B0(self, object, child_8, advance(object, value10));
        auto* child_82 = self->field_8.get();
        const s32 value11 = s32(addressOf(child_82) - addressOf(object)) / 20;
        exe::function_72D450(self, child_82, s32(arg3) - value11, &local);
        self->field_8.address = addressOf(advance(self->field_8.get(), value10));
        return exe::STL_Fill20(object, s32(self->field_8.address) - value10, &local);
    }
    const s32 value12 = value >> 1;
    auto* bad_alloc_std = u32(s32(maxItems(20)) - value12) >= value ? pointer<Bad_alloc_std>(s32(value) + value12) : nullptr;
    s32 value13{};
    if (!child_4) {
        value13 = 0;
    }
    else {
        const s32 value14 = s32(self->field_8.address - addressOf(child_4)) / 20;
        value13 = value14;
    }
    if (addressOf(bad_alloc_std) < u32(value13 + s32(arg3))) {
        bad_alloc_std = pointer<Bad_alloc_std>(exe::function_728160(self) + s32(arg3));
    }
    auto* result = exe::function_7285A0(bad_alloc_std);
    const u32 value15 = arg3 & 0xFFFFFF00u;
    auto* result2 = exe::function_72D450(self, exe::function_72A9D0(self->field_4, object, result, self, result, value15), arg3, &local);
    exe::function_72A9D0(object, self->field_8, result2, self, result, value15 & 0xFFFFFF00u);
    auto* child_42 = self->field_4.get();
    s32 value16{};
    if (!child_42) {
        value16 = 0;
    }
    else {
        const s32 value17 = s32(self->field_8.address - addressOf(child_42)) / 20;
        value16 = value17;
    }
    const s32 value18 = s32(arg3) + value16;
    if (child_42) exe::free(child_42);
    self->field_C.address = addressOf(advance(result, s32(addressOf(bad_alloc_std)) * 20));
    self->field_8.address = addressOf(advance(result, value18 * 20));
    self->field_4.address = addressOf(result);
    return result;
}

// 82EE30
// to polish: 2 places without a name
Object_6* STL_UninitializedCopyIdleRecords(Object_5* self, Object_5* object, Object_6* object2, u32, u32, u32) {
    for (;;) {
        if (self == object) return object2;
        if (object2) {
            exe::STL_Tree_CopyConstruct(object2, self);
            exe::STL_Tree_CopyConstruct_49DEC0(advance(object2, 12), advance(self, 12));
            object2->field_18 = self->field_18;
        }
        object2 = advance(object2, 28);
        self = advance(self, 28);
    }
}

// 92C7B0
s32 function_92C7B0(Bad_alloc_std* self) {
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

// 931EC0
// to polish: 4 places without a name
void function_931EC0(Object_3* object, Object_3* object2, Object_4* object3) {
    if (object != object2) {
        for (;;) {
            const s32 value = at<s32>(object3, -12);
            auto* object4 = advance(object2, -16);
            --object3;
            object3->field_4 = at<s32>(object2, -12);
            object4->field_4 = value;
            const s32 value_8 = object3->field_8;
            object3->field_8 = object4->field_8;
            object4->field_8 = value_8;
            const s32 value_C = object3->field_C;
            object3->field_C = object4->field_C;
            object4->field_C = value_C;
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// 932230
void function_932230(Object_3* object, Object_3* object2, Object_4* object3) {
    exe::function_931EC0(object, object2, object3);
}

// 9D3E40
void BotTaskTorpedo_SetState(BotTaskTorpedo* self, Object_21* object) {
    auto* child_310 = self->field_310.get();
    if (object != child_310) {
        if (child_310) callVirtual(child_310, 2);
        self->field_310.address = addressOf(object);
        callVirtual(object, 1);
    }
}

// A4D416
s32 function_A4D416(s32 arg1) {
    return call<s32>(imported(kImport_xlive_5254), 0, {arg1});
}

// AD21B0
void STL_Vector_TidyDestroy(Object_22* self) {
    auto* guiTextureRef_4 = self->guiTextureRef_4.get();
    if (guiTextureRef_4) {
        auto* guiTextureRef_8 = self->guiTextureRef_8.get();
        for (; guiTextureRef_4 != guiTextureRef_8; guiTextureRef_4 += 11) exe::GuiTextureRef_Release(guiTextureRef_4);
        exe::free(self->guiTextureRef_4);
    }
    self->guiTextureRef_4.address = 0;
    self->guiTextureRef_8.address = 0;
    self->field_C = 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shotClass::makeBullet), "lanec_network", "BulletClass_Construct", GAME_MEMBER(BulletClass_Construct)},
    {EXE_ROW(fn::shotClass::resizeCache), "lanec_network", "BulletClassCache_Resize", GAME_MEMBER(BulletClassCache_Resize)},
    {EXE_ROW(fn::scene::fn_7227E0), "lanec_network", "function_7227E0", GAME_MEMBER(function_7227E0)},
    {EXE_ROW(fn::network::Vector3f_AccumulateAbsScaled), "lanec_network", "Vector3f_AccumulateAbsScaled", GAME_MEMBER(Vector3f_AccumulateAbsScaled)},
    {EXE_ROW(fn::app::STL_UninitCopy6_007237c0), "lanec_network", "STL_UninitCopy6", GAME_REGISTERS(STL_UninitCopy6)},
    {EXE_ROW(fn::other::STL_MoveWords_007247e0), "lanec_network", "STL_MoveWords", GAME_CDECL(STL_MoveWords)},
    {EXE_ROW(fn::models::STL_DestroyRange_GeomMeshElement_00725670), "lanec_network", "STL_DestroyRange_GeomMeshElement", GAME_STDCALL(STL_DestroyRange_GeomMeshElement)},
    {EXE_ROW(fn::network::STL_Vector_Tidy_GeomMeshElement), "lanec_network", "STL_Vector_Tidy_GeomMeshElement", GAME_MEMBER(STL_Vector_Tidy_GeomMeshElement)},
    {EXE_ROW(fn::models::STL_UninitCopy_GeomMeshElements_00726a80), "lanec_network", "STL_UninitCopy_GeomMeshElements", GAME_REGISTERS(STL_UninitCopy_GeomMeshElements)},
    {EXE_ROW(fn::other::STL_Fill20_00728740), "lanec_network", "STL_Fill20", GAME_CDECL(STL_Fill20)},
    {EXE_ROW(fn::other::STL_Copy20_007287e0), "lanec_network", "STL_Copy20", GAME_CDECL(STL_Copy20)},
    {EXE_ROW(fn::weapons::fn_72A9D0), "lanec_network", "function_72A9D0", GAME_REGISTERS(function_72A9D0)},
    {EXE_ROW(fn::weapons::fn_72BA60), "lanec_network", "function_72BA60", GAME_CDECL(function_72BA60)},
    {EXE_ROW(fn::app::STL_UninitFillN_Dwords_0072bb00), "lanec_network", "STL_UninitFillN_Dwords", GAME_REGISTERS(STL_UninitFillN_Dwords)},
    {EXE_ROW(fn::weapons::fn_72D450), "lanec_network", "function_72D450", GAME_MEMBER(function_72D450)},
    {EXE_ROW(fn::weapons::fn_72D730), "lanec_network", "function_72D730", GAME_MEMBER(function_72D730)},
    {EXE_ROW(fn::other::STL_Vector_InsertN_0072e0a0), "lanec_network", "STL_Vector_InsertN", GAME_MEMBER(STL_Vector_InsertN)},
    {EXE_ROW(fn::app::STL_UninitializedCopyIdleRecords_0082EE30), "lanec_network", "STL_UninitializedCopyIdleRecords", GAME_REGISTERS(STL_UninitializedCopyIdleRecords)},
    {EXE_ROW(fn::effects::fn_92C7B0), "lanec_network", "function_92C7B0", GAME_MEMBER(function_92C7B0)},
    {EXE_ROW(fn::effects::fn_931EC0), "lanec_network", "function_931EC0", GAME_CDECL(function_931EC0)},
    {EXE_ROW(fn::effects::fn_932230), "lanec_network", "function_932230", GAME_CDECL(function_932230)},
    {EXE_ROW(fn::network::BotTaskTorpedo_SetState), "lanec_network", "BotTaskTorpedo_SetState", GAME_MEMBER(BotTaskTorpedo_SetState)},
    {EXE_ROW(fn::network::fn_A4D416), "lanec_network", "function_A4D416", GAME_STDCALL(function_A4D416)},
    {EXE_ROW(fn::stl::vectorTidyDestroy), "lanec_network", "STL_Vector_TidyDestroy", GAME_MEMBER(STL_Vector_TidyDestroy)},
};
extern "C" const x32::Fn k3a_007227E0 = GAME_MEMBER(function_7227E0); extern "C" void k3_007227E0(x32::Cpu& c) { k3a_007227E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007237C0 = GAME_REGISTERS(STL_UninitCopy6); extern "C" void k3_007237C0(x32::Cpu& c) { k3a_007237C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007247E0 = GAME_CDECL(STL_MoveWords); extern "C" void k3_007247E0(x32::Cpu& c) { k3a_007247E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00725670 = GAME_STDCALL(STL_DestroyRange_GeomMeshElement); extern "C" void k3_00725670(x32::Cpu& c) { k3a_00725670(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00728740 = GAME_CDECL(STL_Fill20); extern "C" void k3_00728740(x32::Cpu& c) { k3a_00728740(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007287E0 = GAME_CDECL(STL_Copy20); extern "C" void k3_007287E0(x32::Cpu& c) { k3a_007287E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0072A9D0 = GAME_REGISTERS(function_72A9D0); extern "C" void k3_0072A9D0(x32::Cpu& c) { k3a_0072A9D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0072BA60 = GAME_CDECL(function_72BA60); extern "C" void k3_0072BA60(x32::Cpu& c) { k3a_0072BA60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0072BB00 = GAME_REGISTERS(STL_UninitFillN_Dwords); extern "C" void k3_0072BB00(x32::Cpu& c) { k3a_0072BB00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0072D450 = GAME_MEMBER(function_72D450); extern "C" void k3_0072D450(x32::Cpu& c) { k3a_0072D450(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0072D730 = GAME_MEMBER(function_72D730); extern "C" void k3_0072D730(x32::Cpu& c) { k3a_0072D730(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0072E0A0 = GAME_MEMBER(STL_Vector_InsertN); extern "C" void k3_0072E0A0(x32::Cpu& c) { k3a_0072E0A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0092C7B0 = GAME_MEMBER(function_92C7B0); extern "C" void k3_0092C7B0(x32::Cpu& c) { k3a_0092C7B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00931EC0 = GAME_CDECL(function_931EC0); extern "C" void k3_00931EC0(x32::Cpu& c) { k3a_00931EC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00932230 = GAME_CDECL(function_932230); extern "C" void k3_00932230(x32::Cpu& c) { k3a_00932230(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
