// xscene4180a0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene4180a0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscene4180a0 {
namespace {
// 4180A0
Object_2* TerrainGridLayer_CellToWorld(TerrainGridLayer* self, Object_2* object, Object_3* object2) {
    const float halfExtent = self->halfExtent;
    const float cellSize = self->cellSize;
    const float x = cellSize * object2->field_4;
    object->field_0 = object2->field_0 * cellSize - halfExtent;
    object->field_4 = x - halfExtent;
    return object;
}

// 419710
// to polish: 5 places without a name
void STL_Vector12_CopyBackward(Object_4* object, Object_4* object2, s32 arg3) {
    if (object != object2) {
        Object_5* object3 = pointer<Object_5>(arg3 + 8);
        const s32 value = s32(addressOf(object2)) - arg3;
        for (;;) {
            auto* object4 = advance(object2, -12);
            object3 += -3;
            at<float>(object3, -8) = at<float>(object2, -12);
            at<float>(object3, -4) = object4->field_4;
            object3->field_0 = at<float>(object3, value);
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// 4197F0
// to polish: 5 places without a name
s32 STL_Pod12Range_CopyBackward(Object_6* object, Object_6* object2, s32 arg3) {
    const s32 value = s32(addressOf(object2) - addressOf(object)) / 12;
    const s32 value2 = arg3 - value * 12;
    if (object != object2) {
        Object_7* object3 = pointer<Object_7>(arg3 - s32(addressOf(object2)));
        for (;;) {
            auto* object4 = advance(object2, -12);
            at<s32>(object3, s32(addressOf(object4))) = at<s32>(object2, -12);
            at<s32>(object3, s32(addressOf(object4)) + 4) = object4->field_4;
            at<s32>(object3, s32(addressOf(object4)) + 8) = object4->field_8;
            if (object4 == object) break;
            object2 = object4;
        }
    }
    return value2;
}

// 41EF90
void TerrainGridLayer_Serialize(TerrainGridLayer* self, Ref<Object_8>* stream) {
    String string{};
    string.construct(pointer<char>(kText_TerrainGridLayer));
    callVirtual((*stream).get(), 25, {&string, 0});
    string.destroy();
    callVirtual((*stream).get(), 22, {self->halfExtent, 0});
    callVirtual((*stream).get(), 21, {self->dimension, 0});
    callVirtual((*stream).get(), 22, {self->cellSize, 0});
    callVirtual((*stream).get(), 22, {self->fileScalar, 0});
    callVirtual((*stream).get(), 22, {self->slopeLimit, 0});
    auto* stream2 = (*stream).get();
    if (!at<u32>(self, 28) || at<u32>(self, 32) == at<u32>(self, 28)) call(::game::exe::fn::crt::invalidParameter, 0);
    const s32 dimension = self->dimension;
    callVirtual(stream2, 10, {self->gridFirst, dimension * dimension, 0});
}

// 41F130
void TerrainGrid_SaveLayers(TerrainGrid* self, Ref<Object_8>* stream) {
    String string{};
    string.construct(pointer<char>(kText_TerrainGrid));
    callVirtual((*stream).get(), 25, {&string, 0});
    string.destroy();
    callVirtual((*stream).get(), 21, {self->size, 0});
    auto* heightScale = self->heightScale.get();
    auto* child_0 = heightScale->field_0.get();
    for (;;) {
        if (addressOf(self) + 4u != addressOf(self) + 4u) call(::game::exe::fn::crt::invalidParameter, 0);
        if (child_0 == heightScale) return;
        if (child_0 == self->heightScale.get()) call(::game::exe::fn::crt::invalidParameter, 0);
        exe::TerrainGridLayer_Serialize(child_0->terrainGridLayer_8, stream);
        if (child_0 == self->heightScale.get()) call(::game::exe::fn::crt::invalidParameter, 0);
        child_0 = child_0->field_0.get();
    }
}

// 4255C0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_4255C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax;
    u32& esp = c.esp;
    push(c, 0);
    enter(c, esp, memory<u32>(game::exe::var::import::kernel32_SetUnhandledExceptionFilter), game::exe::fn::shared::fn_4255C0 + 0x8);
    push(c, 1);
    enter(c, esp, memory<u32>(game::exe::var::import::kernel32_GetCurrentProcess), game::exe::fn::shared::fn_4255C0 + 0x10);
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::import::kernel32_TerminateProcess), game::exe::fn::shared::fn_4255C0 + 0x17);
    eax = 1;
    c.esp = esp + 8; return;
}

// 428260
s32 function_428260(Object_12* self) {
    if (at<u32>(self, 0) == 0) call(::game::exe::fn::crt::invalidParameter, 0);
    if (at<u32>(self, 4) == at<u32>(at<u32>(self, 0), 4)) call(::game::exe::fn::crt::invalidParameter, 0);
    return self->field_4 + 8;
}

// 429010
void BitCursor_WriteSignedByteBits(BitCursor* self, s32 arg1, s32 arg2) {
    Object_14& local = argumentObject<Object_14>(1);
    exe::BitCursor_WriteBits(self, &local, local.field_4);
}

// 429030
void BitCursor_WriteSignedWordBits(BitCursor* self, s32 value, s32 bits) {
    Object_14& local = argumentObject<Object_14>(1);
    exe::BitCursor_WriteBits(self, &local, local.field_4);
}

// 4298F0
// to polish: 3 places without a name
s32 STL_Pod10Range_Copy(Object_15* object, Object_15* object2, s32 arg3) {
    const s32 value = s32(addressOf(object2) - addressOf(object)) / 10;
    const s32 value2 = arg3 + value * 10;
    Object_16* object3 = pointer<Object_16>(arg3 - s32(addressOf(object)));
    for (; object != object2; object = advance(object, 10)) {
        at<s32>(object3, s32(addressOf(object))) = object->field_0;
        at<s32>(object3, s32(addressOf(object)) + 4) = object->field_4;
        at<u16>(object3, s32(addressOf(object)) + 8) = object->field_8;
    }
    return value2;
}

// 429970
// to polish: 5 places without a name
s32 STL_Pod10Range_CopyBackward(Object_17* object, Object_17* object2, s32 arg3) {
    const s32 value = s32(addressOf(object2) - addressOf(object)) / 10;
    const s32 value2 = arg3 - value * 10;
    if (object != object2) {
        Object_18* object3 = pointer<Object_18>(arg3 - s32(addressOf(object2)));
        for (;;) {
            auto* object4 = advance(object2, -10);
            at<s32>(object3, s32(addressOf(object4))) = at<s32>(object2, -10);
            at<s32>(object3, s32(addressOf(object4)) + 4) = object4->field_4;
            at<u16>(object3, s32(addressOf(object4)) + 8) = object4->field_8;
            if (object4 == object) break;
            object2 = object4;
        }
    }
    return value2;
}

// 4299D0
Object_20* STL_Pod10Range_UninitializedCopy(Object_19* self, Object_19* object, Object_20* object2, u32, u32, u32) {
    for (; self != object; self = advance(self, 10)) {
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
            object2->field_8 = self->field_8;
        }
        object2 = advance(object2, 10);
    }
    return object2;
}

// 429C80
void STL_Pod10Range_Fill(Object_21* object, Object_21* object2, Object_22* object3) {
    for (; object != object2; object = advance(object, 10)) {
        object->field_0 = object3->field_0;
        object->field_4 = object3->field_4;
        object->field_8 = object3->field_8;
    }
}

// 429CD0
void STL_Pod10Range_UninitializedFillN(Object_23* self, s32 i, Object_24* object, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) {
            self->field_0 = object->field_0;
            self->field_4 = object->field_4;
            self->field_8 = object->field_8;
        }
        self = advance(self, 10);
    }
}

// 42A0E0
s32 STL_Pod10Vector_InsertN(Object_25* self, u32, s32 arg2, u32 arg3, Object_26* object) {
    const s32 value_4 = object->field_4;
    s32 value = (addressOf(object) & 0xFFFF0000u) | object->field_8;
    Object_27 local{};
    local.field_0 = object->field_0;
    const s32 value_42 = self->field_4;
    local.field_4 = value_4;
    local.field_8 = u16(value);
    u32 value2{};
    if (value_42 == 0) {
        value2 = 0u;
    }
    else {
        const s32 value3 = self->field_C - value_42;
        value = value3 * 0x66666667;
        const u32 value4 = value3 / 10;
        value2 = value4;
    }
    if (arg3 == 0u) return value;
    s32 value5{};
    if (value_42 == 0) {
        value5 = 0;
    }
    else {
        const s32 value6 = (self->field_8 - value_42) / 10;
        value5 = value6;
    }
    if (u32(s32(maxItems(10)) - value5) < arg3) exe::function_42A000();
    s32 value7{};
    if (value_42 == 0) {
        value7 = 0;
    }
    else {
        const s32 value8 = (self->field_8 - value_42) / 10;
        value7 = value8;
    }
    if (value2 >= u32(value7 + s32(arg3))) {
        const s32 value_8 = self->field_8;
        const u32 value9 = (value_8 - arg2) / 10;
        if (value9 >= arg3) {
            const s32 value10 = arg3 * 10;
            const s32 value11 = value_8 - value10;
            self->field_8 = exe::function_429FA0(self, value11, value_8, value_8);
            exe::function_429DB0(arg2, value11, value_8);
            const s32 fill = exe::STL_Pod10Range_Fill(arg2, value10 + arg2, &local);
            return fill;
        }
        const s32 value12 = arg3 * 10;
        exe::function_429FA0(self, arg2, value_8, value12 + arg2);
        const s32 value_82 = self->field_8;
        const s32 value13 = (value_82 - arg2) / 10;
        exe::function_429EB0(self, value_82, s32(arg3) - value13, &local);
        self->field_8 += value12;
        return exe::STL_Pod10Range_Fill(arg2, self->field_8 - value12, &local);
    }
    const s32 value14 = value2 >> 1;
    auto* bad_alloc_std = u32(s32(maxItems(10)) - value14) >= value2 ? pointer<Bad_alloc_std>(s32(value2) + value14) : nullptr;
    s32 value15{};
    if (value_42 == 0) {
        value15 = 0;
    }
    else {
        const s32 value16 = (self->field_8 - value_42) / 10;
        value15 = value16;
    }
    if (addressOf(bad_alloc_std) < u32(value15 + s32(arg3))) {
        bad_alloc_std = pointer<Bad_alloc_std>(exe::function_429340(self) + s32(arg3));
    }
    const s32 result = exe::function_429390(bad_alloc_std);
    const u32 value17 = arg3 & 0xFFFFFF00u;
    const s32 result2 = exe::function_429EB0(self, exe::STL_Pod10Range_UninitializedCopy(self->field_4, arg2, result, self, result, value17), arg3, &local);
    exe::STL_Pod10Range_UninitializedCopy(arg2, self->field_8, result2, self, result, value17 & 0xFFFFFF00u);
    const s32 value_43 = self->field_4;
    s32 value18{};
    if (value_43 == 0) {
        value18 = 0;
    }
    else {
        const s32 value19 = (self->field_8 - value_43) / 10;
        value18 = value19;
    }
    const s32 value20 = s32(arg3) + value18;
    if (value_43 != 0) exe::free(value_43);
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 10;
    self->field_8 = result + value20 * 10;
    self->field_4 = result;
    return result;
}

// 42A8A0
void* CameraMover_GetTickElement(CameraMover* self) {
    if (!self) return nullptr;
    return &self->field_170;
}

// 42A8B0
void CameraMover_FocusEntityNoop(u32, u32, u32, u32, u32) {

}

// 42A8C0
void CameraMover_FocusPointNoop(u32, u32, u32, u32, u32, u32, u32) {

}

// 42A8D0
void CameraMover_AdoptFromNoop(u32) {

}

// 42A8E0
s32 CameraMover_GetViewKind() {
    return 2;
}

// 42A8F0
s32 CameraMover_GetModeName() {
    return kText_Default;
}

// 42A900
s32 CameraMover_GetTarget() {
    return 0;
}

// 42A9F0
void function_42A9F0(u32) {

}

// 42AAC0
void function_42AAC0(u32) {

}

// 42ABE0
void function_42ABE0(u32) {

}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::TerrainGridLayer_CellToWorld), "lanec_scene", "TerrainGridLayer_CellToWorld", GAME_MEMBER(TerrainGridLayer_CellToWorld)},
    {EXE_ROW(fn::scene::STL_Vector12_CopyBackward), "lanec_scene", "STL_Vector12_CopyBackward", GAME_CDECL(STL_Vector12_CopyBackward)},
    {EXE_ROW(fn::scene::STL_Pod12Range_CopyBackward), "lanec_scene", "STL_Pod12Range_CopyBackward", GAME_CDECL(STL_Pod12Range_CopyBackward)},
    {EXE_ROW(fn::ocean::BSP_TerrainGridLayer_Serialize), "lanec_scene", "TerrainGridLayer_Serialize", GAME_MEMBER(TerrainGridLayer_Serialize)},
    {EXE_ROW(fn::scene::TerrainGrid_SaveLayers), "lanec_scene", "TerrainGrid_SaveLayers", GAME_MEMBER(TerrainGrid_SaveLayers)},
    {s32(game::exe::fn::shared::fn_4255C0), "lanec_scene", "sub_4255C0", enter_4255C0},
    {EXE_ROW(fn::ships::fn_428260), "lanec_scene", "function_428260", GAME_MEMBER(function_428260)},
    {EXE_ROW(fn::other::BSP_BitCursor_WriteSignedByteBits), "lanec_scene", "BitCursor_WriteSignedByteBits", GAME_MEMBER(BitCursor_WriteSignedByteBits)},
    {EXE_ROW(fn::other::BSP_BitCursor_WriteSignedWordBits), "lanec_scene", "BitCursor_WriteSignedWordBits", GAME_MEMBER(BitCursor_WriteSignedWordBits)},
    {EXE_ROW(fn::other::STL_Pod10Range_Copy_004298F0), "lanec_scene", "STL_Pod10Range_Copy", GAME_CDECL(STL_Pod10Range_Copy)},
    {EXE_ROW(fn::scene::STL_Pod10Range_CopyBackward), "lanec_scene", "STL_Pod10Range_CopyBackward", GAME_CDECL(STL_Pod10Range_CopyBackward)},
    {EXE_ROW(fn::app::STL_Pod10Range_UninitializedCopy_004299D0), "lanec_scene", "STL_Pod10Range_UninitializedCopy", GAME_REGISTERS(STL_Pod10Range_UninitializedCopy)},
    {EXE_ROW(fn::other::STL_Pod10Range_Fill_00429C80), "lanec_scene", "STL_Pod10Range_Fill", GAME_CDECL(STL_Pod10Range_Fill)},
    {EXE_ROW(fn::app::STL_Pod10Range_UninitializedFillN_00429CD0), "lanec_scene", "STL_Pod10Range_UninitializedFillN", GAME_REGISTERS(STL_Pod10Range_UninitializedFillN)},
    {EXE_ROW(fn::other::STL_Pod10Vector_InsertN_0042A0E0), "lanec_scene", "STL_Pod10Vector_InsertN", GAME_MEMBER(STL_Pod10Vector_InsertN)},
    {EXE_ROW(fn::scene::CameraMover_GetTickElement), "lanec_scene", "CameraMover_GetTickElement", GAME_MEMBER(CameraMover_GetTickElement)},
    {EXE_ROW(fn::scene::CameraMover_FocusEntityNoop), "lanec_scene", "CameraMover_FocusEntityNoop", GAME_STDCALL(CameraMover_FocusEntityNoop)},
    {EXE_ROW(fn::scene::CameraMover_FocusPointNoop), "lanec_scene", "CameraMover_FocusPointNoop", GAME_STDCALL(CameraMover_FocusPointNoop)},
    {EXE_ROW(fn::scene::CameraMover_AdoptFromNoop), "lanec_scene", "CameraMover_AdoptFromNoop", GAME_STDCALL(CameraMover_AdoptFromNoop)},
    {EXE_ROW(fn::scene::CameraMover_GetViewKind), "lanec_scene", "CameraMover_GetViewKind", GAME_STDCALL(CameraMover_GetViewKind)},
    {EXE_ROW(fn::scene::CameraMover_GetModeName), "lanec_scene", "CameraMover_GetModeName", GAME_STDCALL(CameraMover_GetModeName)},
    {EXE_ROW(fn::scene::CameraMover_GetTarget), "lanec_scene", "CameraMover_GetTarget", GAME_STDCALL(CameraMover_GetTarget)},
    {EXE_ROW(fn::scene::function_42A9F0), "lanec_scene", "function_42A9F0", GAME_STDCALL(function_42A9F0)},
    {EXE_ROW(fn::scene::function_42AAC0), "lanec_scene", "function_42AAC0", GAME_STDCALL(function_42AAC0)},
    {EXE_ROW(fn::scene::function_42ABE0), "lanec_scene", "function_42ABE0", GAME_STDCALL(function_42ABE0)},
};
extern "C" const x32::Fn k3a_0041EF90 = GAME_MEMBER(TerrainGridLayer_Serialize); extern "C" void k3_0041EF90(x32::Cpu& c) { k3a_0041EF90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00428260 = GAME_MEMBER(function_428260); extern "C" void k3_00428260(x32::Cpu& c) { k3a_00428260(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00429010 = GAME_MEMBER(BitCursor_WriteSignedByteBits); extern "C" void k3_00429010(x32::Cpu& c) { k3a_00429010(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00429030 = GAME_MEMBER(BitCursor_WriteSignedWordBits); extern "C" void k3_00429030(x32::Cpu& c) { k3a_00429030(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004298F0 = GAME_CDECL(STL_Pod10Range_Copy); extern "C" void k3_004298F0(x32::Cpu& c) { k3a_004298F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004299D0 = GAME_REGISTERS(STL_Pod10Range_UninitializedCopy); extern "C" void k3_004299D0(x32::Cpu& c) { k3a_004299D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00429C80 = GAME_CDECL(STL_Pod10Range_Fill); extern "C" void k3_00429C80(x32::Cpu& c) { k3a_00429C80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00429CD0 = GAME_REGISTERS(STL_Pod10Range_UninitializedFillN); extern "C" void k3_00429CD0(x32::Cpu& c) { k3a_00429CD0(c); }   // K3 direct target
// k3_0042A0E0 moved to auto_lanef/lanec_fix.cpp (17/12 lane F: the plain form is the row that runs; this typed text is pinned off)
const bool installed = install(rows);
}  // namespace
}
