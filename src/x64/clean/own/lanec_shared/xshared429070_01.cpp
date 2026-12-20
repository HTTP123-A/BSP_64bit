// xshared429070_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "../auto/checked_iterators.h"
#include "xshared429070_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshared429070 {
namespace {
// 429070
void BitCursor_WriteUnsignedDwordBits(BitCursor* self, s32 value, s32 bitCount) {
    Object_12& local = argumentObject<Object_12>(1);
    exe::BitCursor_WriteBits(self, &local, local.field_4);
}

// 432090
bool STL_NativeStringVector_Buy(Object_1* self, u32 arg1) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (arg1 == 0u) return false;
    if (arg1 > 0x1FFFFFFFu) exe::STL_xlen_throw();
    const s32 allocate2 = exe::STL_allocator_allocate(arg1);
    self->field_4 = allocate2;
    self->field_8 = allocate2;
    self->field_C = allocate2 + s32(arg1 * 8);
    return true;
}

// 432360
void STL_NativeStringRange_DestroyDispatch(s32 value, s32 arg1, s32 arg2) {
    exe::STL_NativeStringRange_Destroy(arg1, arg2, value, arg2);
}

// 48F400
s32 STL_NativeStringRange_AssignDispatch(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_NativeStringRange_Assign(arg1, arg2, arg3);
    return arg3 + (arg2 - arg1 >> 3) * 8;
}

// 498FF0
void STL_CheckedNativeStringVector_Clear(Object_2* self) {
    const s32 value_8 = self->field_8;
    checked::checkIteratorRange(self->field_4, value_8);
    const s32 value_4 = self->field_4;
    checked::checkIteratorRange(value_4, self->field_8);
    u32 local[2]{};
    exe::STL_CheckedNativeStringVector_EraseRange(self, local, self, value_4, self, value_8);
}

// 4F7B50
void function_4F7B50(Object_27* self, s32 i, s32* to, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) self->field_0 = *to;
        self = advance(self, 4);
    }
}

// 51B9E0
// to polish: 3 places without a name
Object_23* TMPL_Rec1C_Construct(Object_23* self, s32 arg1, s32 arg2, s32 arg3, String* string, s32 arg5) {
    auto* string2 = as<String>(advance(self, 12));
    self->field_0 = arg1;
    self->field_4 = arg2;
    self->field_8 = arg3;
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string);
    at<s32>(string2, 8) = at<s32>(string, 8);
    self->field_18 = u8(arg5);
    self->field_19 = 0;
    return self;
}

// 51BB50
Object_23* STL_Tree_Buynode_N1C(s32 arg1, s32 arg2, s32 arg3, String* string, s32 arg5) {
    auto* allocate2 = as<Object_23>(allocate(28u));
    if (allocate2) exe::TMPL_Rec1C_Construct(allocate2, arg1, arg2, arg3, string, arg5);
    return allocate2;
}

// 81C940
void RefPtrRange_Release(RefPtrRange* self, RefPtrRange* refPtrRange, u32, u32) {
    if (self != refPtrRange) {
        const s32 global_CE2220 = g_CE2220;
        do {
            auto* child_0 = self->field_0.get();
            if (child_0) {
                if (call<s32>(u32(global_CE2220), 0, {advance(child_0, 4)}) == 0) callVirtual(child_0, 0);
                self->field_0.address = 0;
            }
            self = advance(self, 4);
        } while (self != refPtrRange);
    }
}

// 828810
s32 function_828810(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 64u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 64)));
}

// 828A70
// to polish: 16 places without a name
void STL_Fill40(Object_18* object, Object_18* object2, Object_19* object3) {
    while (object != object2) {
        object += 16;
        at<float>(object, -64) = object3->field_0;
        at<float>(object, -60) = object3->field_4;
        at<float>(object, -56) = object3->field_8;
        at<float>(object, -52) = object3->field_C;
        at<float>(object, -48) = object3->field_10;
        at<float>(object, -44) = object3->field_14;
        at<float>(object, -40) = object3->field_18;
        at<float>(object, -36) = object3->field_1C;
        at<float>(object, -32) = object3->field_20;
        at<float>(object, -28) = object3->field_24;
        at<float>(object, -24) = object3->field_28;
        at<float>(object, -20) = object3->field_2C;
        at<float>(object, -16) = object3->field_30;
        at<float>(object, -12) = object3->field_34;
        at<float>(object, -8) = object3->field_38;
        at<float>(object, -4) = object3->field_3C;
    }
}

// 82BFF0
void STL_Vector_InsertN(Object_20* self, u32, s32 arg2, u32 arg3, s32 arg4) {
    u32 local[17]{};
    std::memcpy(local, pointer<void>(arg4), 64u);
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_C - value_4 >> 6) : 0u;
    if (arg3 == 0u) return;
    const s32 value2 = value_4 != 0 ? self->field_8 - value_4 >> 6 : 0;
    if (u32(s32(maxItems(64)) - value2) < arg3) exe::function_82B900();
    const s32 value3 = value_4 != 0 ? self->field_8 - value_4 >> 6 : 0;
    if (value >= u32(value3 + s32(arg3))) {
        const s32 value_8 = self->field_8;
        if (u32(value_8 - arg2 >> 6) >= arg3) {
            const s32 value4 = arg3 * 64;
            const s32 value5 = value_8 - value4;
            self->field_8 = exe::function_82B350(self, value5, value_8, value_8);
            exe::function_82AB30(arg2, value5, value_8);
            exe::STL_Fill40(arg2, value4 + arg2, local);
            return;
        }
        const s32 value6 = arg3 * 64;
        exe::function_82B350(self, arg2, value_8, value6 + arg2);
        const s32 value_82 = self->field_8;
        exe::function_82AF10(self, value_82, s32(arg3) - (value_82 - arg2 >> 6), local);
        self->field_8 += value6;
        exe::STL_Fill40(arg2, self->field_8 - value6, local);
        return;
    }
    const s32 value7 = value >> 1;
    auto* bad_alloc_std = u32(s32(maxItems(64)) - value7) >= value ? pointer<Bad_alloc_std>(s32(value) + value7) : nullptr;
    const s32 value8 = value_4 != 0 ? self->field_8 - value_4 >> 6 : 0;
    if (addressOf(bad_alloc_std) < u32(value8 + s32(arg3))) {
        const s32 value9 = value_4 != 0 ? self->field_8 - value_4 >> 6 : 0;
        bad_alloc_std = pointer<Bad_alloc_std>(value9 + s32(arg3));
    }
    const s32 result = exe::function_828810(bad_alloc_std);
    const u32 value10 = arg3 & 0xFFFFFF00u;
    const s32 result2 = exe::function_82AF10(self, exe::function_829C90(self->field_4, arg2, result, self, result, value10), arg3, local);
    exe::function_829C90(arg2, self->field_8, result2, self, result, value10 & 0xFFFFFF00u);
    const s32 value_42 = self->field_4;
    const s32 value11 = value_42 != 0 ? self->field_8 - value_42 >> 6 : 0;
    const s32 value12 = s32(arg3) + value11;
    if (value_42 != 0) exe::free(value_42);
    self->field_C = s32(addressOf(bad_alloc_std)) * 64 + result;
    self->field_8 = value12 * 64 + result;
    self->field_4 = result;
}

// 924610
void EntitySetLocalFrame(AnimEntity* self, float x1, float x2, float x3, float x4, float x5, float x6, float x7, float x8, float x9, u32) {
    self->field_A4 = x1;
    self->field_A8 = x2;
    self->field_AC = x3;
    auto* matrix = &self->field_74;
    matrix->forward = x4;
    matrix->field_24 = x5;
    matrix->field_28 = x6;
    matrix->up = x7;
    matrix->field_14 = x8;
    matrix->field_18 = x9;
    exe::Matrix_OrthonormalizeBasisRows(matrix);
}

// 92C750
s32 function_92C750(Bad_alloc_std* self) {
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

// 92CAD0
Object_3* function_92CAD0(Object_3* object, Object_3* object2, Object_4* object3) {
    for (; object != object2; ++object) {
        object->field_0 = object3->field_0;
        object->field_4 = object3->field_4;
        object->field_8 = object3->field_8;
        object->field_C = object3->field_C;
        object->field_10 = object3->field_10;
    }
    return object;
}

// 92E500
Object_22* function_92E500(Object_21* self, Object_21* object, Object_22* object2, u32, u32, u32) {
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

// 92E540
Object_6* function_92E540(Object_5* self, Object_5* object, Object_6* object2, u32, u32, u32) {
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

// 92F010
s32 function_92F010(s32 arg1, s32 arg2, s32 arg3) {
    exe::function_92CBA0(arg1, arg2, arg3);
    const s32 value = (arg2 - arg1) / 20;
    return arg3 + value * 20;
}

// 92F1C0
void function_92F1C0(Object_7* self, s32 i, Object_8* object, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) {
            part<s32>(self->items_0, 0) = object->field_0;
            part<s32>(self->items_0, 4) = object->field_4;
            part<s32>(self->items_0, 8) = object->field_8;
            part<s32>(self->items_0, 12) = object->field_C;
            part<s32>(self->items_0, 16) = object->field_10;
        }
        self = advance(self, 20);
    }
}

// 92FBB0
s32 function_92FBB0(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::function_92F180(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg1 + arg2 * 20;
}

// 92FBF0
void* function_92FBF0(u32 value, Object_7* object, s32 arg2, Object_8* object2) {
    exe::function_92F1C0(object, arg2, object2, value, object2, value & 0xFFFFFF00u);
    return as<void>(advance(object, arg2 * 20));
}

// 92FE20
Object_10* function_92FE20(Object_9* self, Object_10* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    checked::checkIteratorOwner(arg2, arg4);
    if (arg3 != arg5) self->field_8 = exe::function_92F010(arg5, self->field_8, arg3);
    object->field_4 = arg3;
    object->field_0 = arg2;
    return object;
}

// 955EB0
void GunCategoryList_Clear(GunCategoryList* self) {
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

// AE5FA0
s32 function_AE5FA0(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 48u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 48)));
}

// B663F0
s32 NativeTaggedB6_ReadDword0C(Object_30* self) {
    return self->field_C;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_BitCursor_WriteUnsignedDwordBits), "lanec_shared", "BitCursor_WriteUnsignedDwordBits", GAME_MEMBER(BitCursor_WriteUnsignedDwordBits)},
    {EXE_ROW(fn::other::STL_NativeStringVector_Buy_00432090), "lanec_shared", "STL_NativeStringVector_Buy", GAME_MEMBER(STL_NativeStringVector_Buy)},
    {EXE_ROW(fn::other::STL_NativeStringRange_DestroyDispatch_00432360), "lanec_shared", "STL_NativeStringRange_DestroyDispatch", GAME_MEMBER(STL_NativeStringRange_DestroyDispatch)},
    {EXE_ROW(fn::other::STL_NativeStringRange_AssignDispatch_0048f400), "lanec_shared", "STL_NativeStringRange_AssignDispatch", GAME_CDECL(STL_NativeStringRange_AssignDispatch)},
    {EXE_ROW(fn::other::STL_CheckedNativeStringVector_Clear_00498ff0), "lanec_shared", "STL_CheckedNativeStringVector_Clear", GAME_MEMBER(STL_CheckedNativeStringVector_Clear)},
    {EXE_ROW(fn::shared::function_4F7B50), "lanec_shared", "function_4F7B50", GAME_REGISTERS(function_4F7B50)},
    {EXE_ROW(fn::other::TMPL_Rec1C_Construct_0051b9e0), "lanec_shared", "TMPL_Rec1C_Construct", GAME_MEMBER(TMPL_Rec1C_Construct)},
    {EXE_ROW(fn::shared::STL_Tree_Buynode_N1C), "lanec_shared", "STL_Tree_Buynode_N1C", GAME_STDCALL(STL_Tree_Buynode_N1C)},
    {EXE_ROW(fn::other::BSP_RefPtrRange_Release), "lanec_shared", "RefPtrRange_Release", GAME_REGISTERS(RefPtrRange_Release)},
    {EXE_ROW(fn::ships::fn_828810), "lanec_shared", "function_828810", GAME_MEMBER(function_828810)},
    {EXE_ROW(fn::other::STL_Fill40_00828A70), "lanec_shared", "STL_Fill40", GAME_CDECL(STL_Fill40)},
    {EXE_ROW(fn::other::STL_Vector_InsertN_0082BFF0), "lanec_shared", "STL_Vector_InsertN", GAME_MEMBER(STL_Vector_InsertN)},
    {EXE_ROW(fn::planes::placeInParent), "lanec_shared", "EntitySetLocalFrame", GAME_MEMBER(EntitySetLocalFrame)},
    {EXE_ROW(fn::ships::fn_92C750), "lanec_shared", "function_92C750", GAME_MEMBER(function_92C750)},
    {EXE_ROW(fn::effects::fn_92CAD0), "lanec_shared", "function_92CAD0", GAME_CDECL(function_92CAD0)},
    {EXE_ROW(fn::ships::fn_92E500), "lanec_shared", "function_92E500", GAME_REGISTERS(function_92E500)},
    {EXE_ROW(fn::effects::fn_92E540), "lanec_shared", "function_92E540", GAME_REGISTERS(function_92E540)},
    {EXE_ROW(fn::ships::fn_92F010), "lanec_shared", "function_92F010", GAME_CDECL(function_92F010)},
    {EXE_ROW(fn::effects::fn_92F1C0), "lanec_shared", "function_92F1C0", GAME_REGISTERS(function_92F1C0)},
    {EXE_ROW(fn::ships::fn_92FBB0), "lanec_shared", "function_92FBB0", GAME_MEMBER(function_92FBB0)},
    {EXE_ROW(fn::effects::fn_92FBF0), "lanec_shared", "function_92FBF0", GAME_MEMBER(function_92FBF0)},
    {EXE_ROW(fn::ships::fn_92FE20), "lanec_shared", "function_92FE20", GAME_MEMBER(function_92FE20)},
    {EXE_ROW(fn::weapons::BSP_GunCategoryList_Clear), "lanec_shared", "GunCategoryList_Clear", GAME_MEMBER(GunCategoryList_Clear)},
    {EXE_ROW(fn::scene::fn_AE5FA0), "lanec_shared", "function_AE5FA0", GAME_MEMBER(function_AE5FA0)},
    {EXE_ROW(fn::other::BSP_NativeTaggedB6_ReadDword0C_00b663f0), "lanec_shared", "NativeTaggedB6_ReadDword0C", GAME_MEMBER(NativeTaggedB6_ReadDword0C)},
};
extern "C" const x32::Fn k3a_0051B9E0 = GAME_MEMBER(TMPL_Rec1C_Construct); extern "C" void k3_0051B9E0(x32::Cpu& c) { k3a_0051B9E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00429070 = GAME_MEMBER(BitCursor_WriteUnsignedDwordBits); extern "C" void k3_00429070(x32::Cpu& c) { k3a_00429070(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00432090 = GAME_MEMBER(STL_NativeStringVector_Buy); extern "C" void k3_00432090(x32::Cpu& c) { k3a_00432090(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0048F400 = GAME_CDECL(STL_NativeStringRange_AssignDispatch); extern "C" void k3_0048F400(x32::Cpu& c) { k3a_0048F400(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00498FF0 = GAME_MEMBER(STL_CheckedNativeStringVector_Clear); extern "C" void k3_00498FF0(x32::Cpu& c) { k3a_00498FF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0081C940 = GAME_REGISTERS(RefPtrRange_Release); extern "C" void k3_0081C940(x32::Cpu& c) { k3a_0081C940(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00828810 = GAME_MEMBER(function_828810); extern "C" void k3_00828810(x32::Cpu& c) { k3a_00828810(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00828A70 = GAME_CDECL(STL_Fill40); extern "C" void k3_00828A70(x32::Cpu& c) { k3a_00828A70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082BFF0 = GAME_MEMBER(STL_Vector_InsertN); extern "C" void k3_0082BFF0(x32::Cpu& c) { k3a_0082BFF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0092C750 = GAME_MEMBER(function_92C750); extern "C" void k3_0092C750(x32::Cpu& c) { k3a_0092C750(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0092CAD0 = GAME_CDECL(function_92CAD0); extern "C" void k3_0092CAD0(x32::Cpu& c) { k3a_0092CAD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0092E500 = GAME_REGISTERS(function_92E500); extern "C" void k3_0092E500(x32::Cpu& c) { k3a_0092E500(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0092E540 = GAME_REGISTERS(function_92E540); extern "C" void k3_0092E540(x32::Cpu& c) { k3a_0092E540(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0092F010 = GAME_CDECL(function_92F010); extern "C" void k3_0092F010(x32::Cpu& c) { k3a_0092F010(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0092F1C0 = GAME_REGISTERS(function_92F1C0); extern "C" void k3_0092F1C0(x32::Cpu& c) { k3a_0092F1C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0092FBB0 = GAME_MEMBER(function_92FBB0); extern "C" void k3_0092FBB0(x32::Cpu& c) { k3a_0092FBB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0092FBF0 = GAME_MEMBER(function_92FBF0); extern "C" void k3_0092FBF0(x32::Cpu& c) { k3a_0092FBF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0092FE20 = GAME_MEMBER(function_92FE20); extern "C" void k3_0092FE20(x32::Cpu& c) { k3a_0092FE20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE5FA0 = GAME_MEMBER(function_AE5FA0); extern "C" void k3_00AE5FA0(x32::Cpu& c) { k3a_00AE5FA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B663F0 = GAME_MEMBER(NativeTaggedB6_ReadDword0C); extern "C" void k3_00B663F0(x32::Cpu& c) { k3a_00B663F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
