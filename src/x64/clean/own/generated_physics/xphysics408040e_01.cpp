// xphysics408040e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysics408040e_calls.h"

namespace game::xphysics408040e {
namespace {
// 408040
void Mit_PoolAllocator_532_128_Free(Object_1* object) {
    call(imported(kImport_EnterCriticalSection), 0, {game::exe::var::data::data_109ECFC});
    ++g_109ED14;
    const u32 value_214 = object->field_214;
    auto* object2 = g_109ED18.get()[s32(value_214)].get();
    const s32 value = s32(addressOf(object) - addressOf(object2)) / 536;
    at<u16>(object2, object2->field_10D00 * 2 + 68608) = u16(value);
    object2->field_10D00 = u16(object2->field_10D00 + 1);
    if (value_214 < g_109ED24) g_109ED24 = value_214;
    --g_109ED14;
    call(imported(kImport_LeaveCriticalSection), 0, {game::exe::var::data::data_109ECFC});
}

// 4085F0
Object_3* Mit_PoolAllocator_532_128_PageConstruct(Object_3* page, s32 pageIndex) {
    page->field_10D00 = 128;
    auto* object = &page->field_214;
    auto* object2 = as<Object_5>(page->items_10C00);
    s32 value = 0;
    for (;;) {
        object2->field_0 = u16(127 - value);
        object->field_0 = pageIndex;
        ++value;
        object2 = advance(object2, 2);
        object = advance(object, 536);
        if (value >= 128) return page;
    }
}

// 408C00
void DYN_Vector_FreeBuffer_408C00(s32* to) {
    const s32 to2 = *to;
    if (to2 != 0) exe::free(to2);
}

// 409170
Object_6* DYN_BodyPool_Construct(Object_6* object) {
    object->field_0.address = 0;
    object->field_4 = 0u;
    object->field_8 = 0u;
    object->field_118.address = addressOf(&object->field_10);
    object->field_11C = 0;
    object->field_90 = 0;
    object->field_94.address = addressOf(&object->field_98);
    object->field_C.address = 0;
    object->field_120 = 0;
    auto* malloc = exe::malloc(0x21340);
    auto* object2 = as<Object_8>(advance(malloc, 132));
    s32 value = 999;
    for (;;) {
        object2->field_0.address = addressOf(&object2->field_4);
        object2 = advance(object2, 136);
        const s32 value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    malloc->field_2133C = 0;
    const u32 value_8 = object->field_8;
    object->field_C.address = addressOf(malloc);
    if (object->field_4 == value_8) {
        const u32 value3 = value_8 * 2 + 2;
        object->field_8 = value3;
        auto* new_ = exe::operator_new(value3 * 4);
        auto* p = new_;
        for (u32 i = 0u; i < object->field_4; ++i) {
            if (p) p[i] = object->field_0.get()[i];
        }
        auto* child_0 = object->field_0.get();
        if (child_0) exe::free(child_0);
        object->field_0.address = addressOf(new_);
    }
    auto* p2 = as<Ref<Object_7>>(object->field_0.get() + s32(object->field_4));
    if (p2) (*p2).address = addressOf(malloc);
    ++object->field_4;
    return object;
}

// 409270
// result not known: no caller was found that shows whether it is used. Written as void; the test does not compare it
void DYN_BodyPool_FreePages(Object_9* object) {
    for (u32 i = 0u; i < object->field_4; ++i) release(pointer<void>(object->field_0.get()[i]));
    auto* child_0 = object->field_0.get();
    if (child_0) exe::free(child_0);
}

// 409450
Object_10* DYN_MotionPool_Construct(Object_10* object) {
    object->field_0.address = 0;
    object->field_4 = 0u;
    object->field_8 = 0u;
    object->field_198.address = addressOf(&object->field_10);
    object->field_19C = 0;
    object->field_D0 = 0;
    object->field_D4.address = addressOf(&object->field_D8);
    object->field_C.address = 0;
    object->field_1A0 = 0;
    auto* malloc = as<Object_11>(exe::malloc(0x30d40));
    auto* object2 = as<Object_12>(advance(malloc, 196));
    s32 value = 999;
    for (;;) {
        object2->field_0.address = addressOf(&object2->field_4);
        object2 = advance(object2, 200);
        const s32 value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    malloc->field_30D3C = 0;
    const u32 value_8 = object->field_8;
    object->field_C.address = addressOf(malloc);
    if (object->field_4 == value_8) {
        const u32 value3 = value_8 * 2 + 2;
        object->field_8 = value3;
        auto* new_ = exe::operator_new(value3 * 4);
        auto* p = new_;
        for (u32 i = 0u; i < object->field_4; ++i) {
            if (p) p[i] = object->field_0.get()[i];
        }
        auto* child_0 = object->field_0.get();
        if (child_0) exe::free(child_0);
        object->field_0.address = addressOf(new_);
    }
    auto* p2 = as<Ref<Object_11>>(object->field_0.get() + s32(object->field_4));
    if (p2) (*p2).address = addressOf(malloc);
    ++object->field_4;
    return object;
}

// 409DF0
void DYN_Vector_FreeBuffer_409DF0(DYN* self) {
    auto* child_0 = self->field_0.get();
    if (child_0) exe::free(child_0);
}

// 40A1E0
Object_14* DYN_ManifoldPool_Construct(Object_14* object) {
    object->field_0.address = 0;
    object->field_4 = 0u;
    object->field_8 = 0u;
    object->field_1C8.address = addressOf(&object->field_10);
    object->field_1CC = 0;
    object->field_E8 = 0;
    object->field_EC.address = addressOf(&object->field_F0);
    object->field_C.address = 0;
    object->field_1D0 = 0;
    auto* malloc = as<Object_15>(exe::malloc(0x36b00));
    auto* object2 = as<Object_16>(advance(malloc, 220));
    s32 value = 999;
    for (;;) {
        object2->field_0.address = addressOf(&object2->field_4);
        object2 = advance(object2, 224);
        const s32 value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    malloc->field_36AFC = 0;
    const u32 value_8 = object->field_8;
    object->field_C.address = addressOf(malloc);
    if (object->field_4 == value_8) {
        const u32 value3 = value_8 * 2 + 2;
        object->field_8 = value3;
        auto* new_ = exe::operator_new(value3 * 4);
        auto* p = new_;
        for (u32 i = 0u; i < object->field_4; ++i) {
            if (p) p[i] = object->field_0.get()[i];
        }
        auto* child_0 = object->field_0.get();
        if (child_0) exe::free(child_0);
        object->field_0.address = addressOf(new_);
    }
    auto* p2 = as<Ref<Object_15>>(object->field_0.get() + s32(object->field_4));
    if (p2) (*p2).address = addressOf(malloc);
    ++object->field_4;
    return object;
}

// 40B4A0
DYN* DYN_SAPEndpointPool_Construct(DYN* self) {
    self->field_0.address = 0;
    self->field_4 = 0u;
    self->field_8 = 0u;
    self->field_28.address = addressOf(&self->field_10);
    self->field_2C = 0;
    self->field_18 = 0;
    self->field_1C.address = addressOf(&self->field_20);
    self->field_C.address = 0;
    self->field_30 = 0;
    auto* malloc = as<Object_17>(exe::malloc(16000));
    auto* object = as<Object_18>(advance(malloc, 12));
    s32 value = 999;
    for (;;) {
        object->field_0.address = addressOf(&object->field_4);
        object = advance(object, 16);
        const s32 value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    malloc->field_3E7C = 0;
    const u32 value_8 = self->field_8;
    self->field_C.address = addressOf(malloc);
    if (self->field_4 == value_8) {
        const u32 value3 = value_8 * 2 + 2;
        self->field_8 = value3;
        auto* new_ = exe::operator_new(value3 * 4);
        auto* p = new_;
        for (u32 i = 0u; i < self->field_4; ++i) {
            if (p) p[i] = self->field_0.get()[i];
        }
        auto* child_0 = self->field_0.get();
        if (child_0) exe::free(child_0);
        self->field_0.address = addressOf(new_);
    }
    auto* p2 = as<Ref<Object_17>>(self->field_0.get() + s32(self->field_4));
    if (p2) (*p2).address = addressOf(malloc);
    ++self->field_4;
    return self;
}

// 40B590
void DYN_SAPEndpointPool_Destroy(DYN* self) {
    for (u32 i = 0u; i < self->field_4; ++i) release(pointer<void>(self->field_0.get()[i]));
    auto* child_0 = self->field_0.get();
    if (child_0) exe::free(child_0);
}

// 40B750
Object_19* DYN_SAPProxyPool_Construct(Object_19* object) {
    object->field_0.address = 0;
    object->field_4 = 0u;
    object->field_8 = 0u;
    object->field_A8.address = addressOf(&object->field_10);
    object->field_AC = 0;
    object->field_58 = 0;
    object->field_5C.address = addressOf(&object->field_60);
    object->field_C.address = 0;
    object->field_B0 = 0;
    auto* malloc = as<Object_20>(exe::malloc(80000));
    auto* object2 = as<Object_21>(advance(malloc, 76));
    s32 value = 999;
    for (;;) {
        object2->field_0.address = addressOf(&object2->field_4);
        object2 = advance(object2, 80);
        const s32 value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    malloc->field_1387C = 0;
    const u32 value_8 = object->field_8;
    object->field_C.address = addressOf(malloc);
    if (object->field_4 == value_8) {
        const u32 value3 = value_8 * 2 + 2;
        object->field_8 = value3;
        auto* new_ = exe::operator_new(value3 * 4);
        auto* p = new_;
        for (u32 i = 0u; i < object->field_4; ++i) {
            if (p) p[i] = object->field_0.get()[i];
        }
        auto* child_0 = object->field_0.get();
        if (child_0) exe::free(child_0);
        object->field_0.address = addressOf(new_);
    }
    auto* p2 = as<Ref<Object_20>>(object->field_0.get() + s32(object->field_4));
    if (p2) (*p2).address = addressOf(malloc);
    ++object->field_4;
    return object;
}

// 40D360
// to polish: 2 places without a name
void DYN_VectorOfVectors_Destroy(Object_22* object) {
    if (object->field_0) {
        const s32 value = 0;
        for (u32 i = 0u; i < object->field_4; ++i) {
            const s32 value2 = at<s32>(object->field_0, s32(i) * 12);
            if (value2 != 0) exe::free(value2);
        }
        exe::free(object->field_0);
    }
}

// ---- functions whose arguments come in registers
void enter_408040(Cpu& c) { enterPrivate(c, 0, [&] { return Mit_PoolAllocator_532_128_Free(incoming<Object_1*>(c.eax)); }); }
void enter_4085F0(Cpu& c) { enterPrivate(c, 0, [&] { return Mit_PoolAllocator_532_128_PageConstruct(incoming<Object_3*>(c.eax), incoming<s32>(c.edi)); }); }
void enter_408C00(Cpu& c) { enterPrivate(c, 0, [&] { return DYN_Vector_FreeBuffer_408C00(incoming<s32*>(c.eax)); }); }
void enter_409270(Cpu& c) { enterPrivate(c, 0, [&] { return DYN_BodyPool_FreePages(incoming<Object_9*>(c.eax)); }); }
void enter_40D360(Cpu& c) { enterPrivate(c, 0, [&] { return DYN_VectorOfVectors_Destroy(incoming<Object_22*>(c.esi)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::physics::giveBackHull), "auto_physics", "Mit_PoolAllocator_532_128_Free", enter_408040},
    {s32(game::exe::fn::other::Mit_PoolAllocator_532_128_PageConstruct_004085F0), "auto_physics", "Mit_PoolAllocator_532_128_PageConstruct", enter_4085F0},
    {s32(game::exe::fn::other::DYN_Vector_FreeBuffer_00408C00), "auto_physics", "DYN_Vector_FreeBuffer_408C00", enter_408C00},
    {EXE_ROW(fn::physics::DYN_BodyPool_Construct), "auto_physics", "DYN_BodyPool_Construct", GAME_STDCALL(DYN_BodyPool_Construct)},
    {s32(game::exe::fn::other::DYN_BodyPool_FreePages_00409270), "auto_physics", "DYN_BodyPool_FreePages", enter_409270},
    {EXE_ROW(fn::physics::DYN_MotionPool_Construct), "auto_physics", "DYN_MotionPool_Construct", GAME_STDCALL(DYN_MotionPool_Construct)},
    {EXE_ROW(fn::physics::DYN_Vector_FreeBuffer_409DF0), "auto_physics", "DYN_Vector_FreeBuffer_409DF0", GAME_MEMBER(DYN_Vector_FreeBuffer_409DF0)},
    {EXE_ROW(fn::physics::DYN_ManifoldPool_Construct), "auto_physics", "DYN_ManifoldPool_Construct", GAME_STDCALL(DYN_ManifoldPool_Construct)},
    {EXE_ROW(fn::physics::DYN_SAPEndpointPool_Construct), "auto_physics", "DYN_SAPEndpointPool_Construct", GAME_MEMBER(DYN_SAPEndpointPool_Construct)},
    {EXE_ROW(fn::physics::DYN_SAPEndpointPool_Destroy), "auto_physics", "DYN_SAPEndpointPool_Destroy", GAME_MEMBER(DYN_SAPEndpointPool_Destroy)},
    {EXE_ROW(fn::physics::DYN_SAPProxyPool_Construct), "auto_physics", "DYN_SAPProxyPool_Construct", GAME_STDCALL(DYN_SAPProxyPool_Construct)},
    {s32(game::exe::fn::other::DYN_VectorOfVectors_Destroy_0040D360), "auto_physics", "DYN_VectorOfVectors_Destroy", enter_40D360},
};
const bool installed = install(rows);
}  // namespace
}
