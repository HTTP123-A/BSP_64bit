// xrenderb229d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb229d0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrenderb229d0e {
namespace {
// B229D0
// to polish: 8 places without a name
void RendererRecords24_Reserve(RendererRecords24* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    const s32 new_ = exe::operator_new(arg1 * 24);
    Object_2* object = pointer<Object_2>(new_ + 8);
    const s32 value = -8 - new_;
    for (s32 i = 0; i < self->field_4; ++i) {
        if (advance(object, i * 24) != pointer<Object_2>(0x8)) {
            auto* object2 = as<Object_3>(advance(object, i * 24 + value + self->field_0));
            at<float>(object, i * 24 + -8) = object2->field_0;
            at<float>(object, i * 24 + -4) = object2->field_4;
            at<float>(object, i * 24) = object2->field_8;
            at<float>(object, i * 24 + 4) = object2->field_C;
            at<s32>(object, i * 24 + 8) = object2->field_10;
            at<s32>(object, i * 24 + 12) = object2->field_14;
        }
    }
    exe::free(self->field_0);
    self->field_0 = new_;
    self->field_8 = arg1;
}

// B22A70
// to polish: 12 places without a name
void RendererRecords40_Reserve(RendererRecords40* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    const s32 new_ = exe::operator_new(arg1 * 40);
    Object_5* object = pointer<Object_5>(new_ + 28);
    const s32 value = -28 - new_;
    for (s32 i = 0; i < self->field_4; ++i) {
        if (advance(object, i * 40) != pointer<Object_5>(0x1C)) {
            auto* object2 = as<Object_6>(advance(object, i * 40 + value + self->field_0));
            at<s32>(object, i * 40 + -28) = object2->field_0;
            at<float>(object, i * 40 + -24) = object2->field_4;
            at<float>(object, i * 40 + -20) = object2->field_8;
            at<float>(object, i * 40 + -16) = object2->field_C;
            at<float>(object, i * 40 + -12) = object2->field_10;
            at<s32>(object, i * 40 + -8) = object2->field_14;
            at<float>(object, i * 40 + -4) = object2->field_18;
            at<float>(object, i * 40) = object2->field_1C;
            at<float>(object, i * 40 + 4) = object2->field_20;
            at<float>(object, i * 40 + 8) = object2->field_24;
        }
    }
    exe::free(self->field_0);
    self->field_0 = new_;
    self->field_8 = arg1;
}

// B23120
void RendererCapabilityRecords_Resize(RendererCapabilityRecords* self, s32 arg1) {
    if (arg1 > self->field_8) exe::RendererCapabilityRecords_Reserve(self, arg1);
    const s32 value_4 = self->field_4;
    if (value_4 < arg1) {
        s32 value = value_4 * 12;
        s32 value2 = arg1 - value_4;
        for (;;) {
            Object_8* object = pointer<Object_8>(self->field_0 + value);
            if (object) {
                object->field_0 = 0;
                object->field_4 = 0;
                object->field_5 = 0;
                object->field_6 = 0;
                object->field_7 = 0;
            }
            value += 12;
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
    while (arg1 < self->field_4) --self->field_4;
    self->field_4 = arg1;
}

// B231C0
void PhysicalIndexBuffer_Rewind(PhysicalIndexBuffer* self) {
    Renderer* renderer{};
    s32 value{};
    if (g_108D6DC != 0) {
        renderer = g_F8D394.get();
        value = exe::Renderer_EnterOptionalGuard(renderer);
    }
    for (s32 i = 0; i < self->field_C; ++i) callVirtual(self->field_8.get()[i].get(), 2);
    self->field_1C = 0;
    self->field_24 = 0;
    if (g_108D6DC != 0) exe::Renderer_LeaveOptionalGuard(renderer, value);
}

// B23360
Matrix4f* Matrix4f_CopyTransposeMixedFloat(Matrix4f* self, s32 extra) {
    std::memcpy(self, pointer<void>(extra), 64u);
    const float x_4 = self->field_4;
    self->field_4 = self->field_10;
    self->field_10 = x_4;
    const float x_8 = self->field_8;
    self->field_8 = self->field_20;
    self->field_20 = x_8;
    const float x_C = self->field_C;
    self->field_C = self->field_30;
    self->field_30 = x_C;
    const float x_18 = self->field_18;
    self->field_18 = self->field_24;
    self->field_24 = x_18;
    const float x_1C = self->field_1C;
    self->field_1C = self->field_34;
    self->field_34 = x_1C;
    const float x_2C = self->field_2C;
    self->field_2C = self->field_38;
    self->field_38 = x_2C;
    return self;
}

// B23750
RendererRecordGuard* RendererRecordGuard_Construct(RendererRecordGuard* self) {
    self->field_0 = kTable_RendererRecordGuard;
    self->field_4 = exe::CriticalSection_Create();
    return self;
}

// B256F0
void RendererRecords20_PushBack(RendererRecords20* self, Object_14* object) {
    const s32 value_8 = self->field_8;
    if (self->field_4 == value_8) {
        s32 value = value_8 * 2;
        if (value <= 1) value = 1;
        exe::RendererRecords20_Reserve(self, value);
    }
    Object_15* object2 = pointer<Object_15>(self->field_0 + self->field_4 * 20);
    if (object2) {
        object2->field_0 = object->field_0;
        object2->field_4 = object->field_4;
        object2->field_8 = object->field_8;
        object2->field_C = object->field_C;
        object2->field_10 = object->field_10;
    }
    ++self->field_4;
}

// B25750
void RendererRecords24_Append(RendererRecords24* self, Object_16* object) {
    const s32 value_8 = self->field_8;
    if (self->field_4 == value_8) {
        s32 value = value_8 * 2;
        if (value <= 1) value = 1;
        exe::RendererRecords24_Reserve(self, value);
    }
    Object_17* object2 = pointer<Object_17>(self->field_0 + self->field_4 * 24);
    if (object2) {
        object2->field_0 = object->field_0;
        object2->field_4 = object->field_4;
        object2->field_8 = object->field_8;
        object2->field_C = object->field_C;
        object2->field_10 = object->field_10;
        object2->field_14 = object->field_14;
    }
    ++self->field_4;
}

// B257B0
void RendererRecords40_Append(RendererRecords40* self, Object_18* object) {
    const s32 value_8 = self->field_8;
    if (self->field_4 == value_8) {
        s32 value = value_8 * 2;
        if (value <= 1) value = 1;
        exe::RendererRecords40_Reserve(self, value);
    }
    Object_19* object2 = pointer<Object_19>(self->field_0 + self->field_4 * 40);
    if (object2) {
        object2->field_0 = object->field_0;
        object2->field_4 = object->field_4;
        object2->field_8 = object->field_8;
        object2->field_C = object->field_C;
        object2->field_10 = object->field_10;
        object2->field_14 = object->field_14;
        object2->field_18 = object->field_18;
        object2->field_1C = object->field_1C;
        object2->field_20 = object->field_20;
        object2->field_24 = object->field_24;
    }
    ++self->field_4;
}

// B25E60
RendererCapabilityRecords* RendererCapabilityRecords_CopyAssign(RendererCapabilityRecords* self, Object_20* object) {
    exe::RendererCapabilityRecords_Resize(self, 0);
    exe::RendererCapabilityRecords_Reserve(self, object->field_4);
    const s32 value = 0;
    for (s32 i = 0; i < object->field_4; ++i) {
        const s32 value_8 = self->field_8;
        Object_21* object2 = pointer<Object_21>(object->field_0 + i * 12);
        if (self->field_4 == value_8) {
            s32 value2 = value_8 * 2;
            if (value2 <= 1) value2 = 1;
            exe::RendererCapabilityRecords_Reserve(self, value2);
        }
        Object_22* object3 = pointer<Object_22>(self->field_0 + self->field_4 * 12);
        if (object3) {
            object3->field_0 = object2->field_0;
            object3->field_4 = object2->field_4;
            object3->field_8 = object2->field_8;
        }
        ++self->field_4;
    }
    return self;
}

// B25EF0
// to polish: 2 places without a name
HardwareLayoutPair* HardwareLayoutPair_Copy(HardwareLayoutPair* self, Object_24* sourcePair) {
    const s32 value = s32(addressOf(sourcePair) - addressOf(self));
    auto* hardwareLayoutPair = self;
    for (s32 i = 0; i < sourcePair->field_10; ++i) at<s32>(hardwareLayoutPair, i * 4) = at<s32>(hardwareLayoutPair, i * 4 + value);
    self->field_10 = sourcePair->field_10;
    self->field_14 = sourcePair->field_14;
    return self;
}

// B25F40
// to polish: 2 places without a name
RendererSingletonSubobject* RendererSingletonSubobject_Construct(RendererSingletonSubobject* self) {
    at<s32>(self, 0) = kTable_RendererSingletonSubobject;
    auto* manager = exe::SingletonLifetime_GetManager();
    auto* child_10 = manager->field_10.get();
    if (child_10) {
        call(imported(kImport_EnterCriticalSection), 0, {child_10});
        ++child_10->field_18;
    }
    auto* renderer = as<Renderer>(advance(self, -12));
    g_F8D394.address = addressOf(renderer);
    auto* p = !renderer ? nullptr : &renderer->batches;
    exe::SingletonLifetime_Register(exe::SingletonLifetime_GetManager(), p);
    if (child_10) {
        --child_10->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_10});
    }
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_RendererRecords24_Reserve), "auto_render", "RendererRecords24_Reserve", GAME_MEMBER(RendererRecords24_Reserve)},
    {EXE_ROW(fn::render::BSP_RendererRecords40_Reserve), "auto_render", "RendererRecords40_Reserve", GAME_MEMBER(RendererRecords40_Reserve)},
    {EXE_ROW(fn::render::BSP_RendererCapabilityRecords_Resize), "auto_render", "RendererCapabilityRecords_Resize", GAME_MEMBER(RendererCapabilityRecords_Resize)},
    {EXE_ROW(fn::render::PhysicalIndexBuffer_Rewind), "auto_render", "PhysicalIndexBuffer_Rewind", GAME_MEMBER(PhysicalIndexBuffer_Rewind)},
    {EXE_ROW(fn::render::Matrix4f_CopyTransposeMixedFloat), "auto_render", "Matrix4f_CopyTransposeMixedFloat", GAME_REGISTERS(Matrix4f_CopyTransposeMixedFloat)},
    {EXE_ROW(fn::render::RendererRecordGuard_Construct), "auto_render", "RendererRecordGuard_Construct", GAME_MEMBER(RendererRecordGuard_Construct)},
    {EXE_ROW(fn::render::BSP_RendererRecords20_PushBack_00b256f0), "auto_render", "RendererRecords20_PushBack", GAME_MEMBER(RendererRecords20_PushBack)},
    {EXE_ROW(fn::render::BSP_RendererRecords24_Append), "auto_render", "RendererRecords24_Append", GAME_MEMBER(RendererRecords24_Append)},
    {EXE_ROW(fn::render::BSP_RendererRecords40_Append), "auto_render", "RendererRecords40_Append", GAME_MEMBER(RendererRecords40_Append)},
    {EXE_ROW(fn::render::BSP_RendererCapabilityRecords_CopyAssign), "auto_render", "RendererCapabilityRecords_CopyAssign", GAME_MEMBER(RendererCapabilityRecords_CopyAssign)},
    {EXE_ROW(fn::other::BSP_HardwareLayoutPair_Copy), "auto_render", "HardwareLayoutPair_Copy", GAME_MEMBER(HardwareLayoutPair_Copy)},
    {EXE_ROW(fn::render::BSP_RendererSingletonSubobject_Construct), "auto_render", "RendererSingletonSubobject_Construct", GAME_MEMBER(RendererSingletonSubobject_Construct)},
};
extern "C" const x32::Fn k3a_00B229D0 = GAME_MEMBER(RendererRecords24_Reserve); extern "C" void k3_00B229D0(x32::Cpu& c) { k3a_00B229D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B23120 = GAME_MEMBER(RendererCapabilityRecords_Resize); extern "C" void k3_00B23120(x32::Cpu& c) { k3a_00B23120(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B22A70 = GAME_MEMBER(RendererRecords40_Reserve); extern "C" void k3_00B22A70(x32::Cpu& c) { k3a_00B22A70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B256F0 = GAME_MEMBER(RendererRecords20_PushBack); extern "C" void k3_00B256F0(x32::Cpu& c) { k3a_00B256F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B25750 = GAME_MEMBER(RendererRecords24_Append); extern "C" void k3_00B25750(x32::Cpu& c) { k3a_00B25750(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B257B0 = GAME_MEMBER(RendererRecords40_Append); extern "C" void k3_00B257B0(x32::Cpu& c) { k3a_00B257B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B25E60 = GAME_MEMBER(RendererCapabilityRecords_CopyAssign); extern "C" void k3_00B25E60(x32::Cpu& c) { k3a_00B25E60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B25F40 = GAME_MEMBER(RendererSingletonSubobject_Construct); extern "C" void k3_00B25F40(x32::Cpu& c) { k3a_00B25F40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B25EF0 = GAME_MEMBER(HardwareLayoutPair_Copy); extern "C" void k3_00B25EF0(x32::Cpu& c) { k3a_00B25EF0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
