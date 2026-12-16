// xshared737890_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared737890_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshared737890 {
namespace {
// 737890
void FrameHook_Slot14NoOp() {

}

// 73FF50
s32 DecalBatch_EnsureVertexCapacity(Object_1* object, s32 arg2) {
    auto* drawSection_1C = object->drawSection_1C.get();
    if (drawSection_1C->vertexStreamCount == 0) {
        const s32 value = object->field_8 + arg2;
        auto* result = callVirtual<Object_3*>(g_F8D394.get(), 23, {value, 1, object->field_18->field_14->field_8});
        exe::DrawSection_AppendVertexStream(object->drawSection_1C, result);
        object->field_C = callVirtual<u32>(result, 8);
        letGo(result);
        return 0;
    }
    const s32 value_8 = object->field_8;
    const u32 value2 = arg2 + value_8;
    if (object->field_C < value2) {
        auto* firstStream = drawSection_1C->firstStream.get();
        auto* result2 = callVirtual<Object_3*>(g_F8D394.get(), 23, {value2, 1, object->field_18->field_14->field_8});
        const s32 result3 = callVirtual<s32>(result2, 4, {0, 0, 0});
        const s32 result4 = callVirtual<s32>(firstStream, 4, {0, 0, 0});
        auto* result5 = callVirtual<Object_7*>(firstStream, 9);
        std::memcpy(pointer<void>(result3), pointer<void>(result4), u32(result5->field_CC * object->field_8));
        callVirtual(firstStream, 5);
        callVirtual(result2, 5);
        exe::DrawSection_ClearVertexStreams(object->drawSection_1C);
        exe::DrawSection_AppendVertexStream(object->drawSection_1C, result2);
        object->field_C = callVirtual<u32>(result2, 8);
        letGo(result2);
    }
    return value_8;
}

// 740350
RefCountedCFF21C* RefCountedCFF21C_Construct(RefCountedCFF21C* self) {
    self->field_0 = kTable_LogicalTextureBase;
    self->field_4 = 1;
    auto* list = &self->field_24;
    self->field_0 = kTable_RefCountedCFF21C;
    self->field_10.address = 0;
    self->field_18.address = 0;
    self->drawSection_1C.address = 0;
    self->field_20 = 0;
    list->end = exe::STL_List_BuyHeadNode();
    list->count = 0;
    return self;
}

// 740660
RefCountedCFF21C* DecalList_CreateRecord(DecalList* self, Object_12* object, s32 arg2, Object_13* object2) {
    auto* allocate2 = as<RefCountedCFF21C>(allocate(48u));
    RefCountedCFF21C* construct{};
    if (!allocate2) {
        construct = nullptr;
    }
    else {
        construct = exe::RefCountedCFF21C_Construct(allocate2);
    }
    auto* child_10 = construct->field_10.get();
    if (child_10 != object) {
        construct->field_10.address = addressOf(object);
        hold(object);
        if (child_10 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_10->field_4}) == 0) callVirtual(child_10, 0);
    }
    construct->field_14 = arg2;
    construct->field_18.address = addressOf(object2);
    auto* create = exe::DrawSection_Create();
    construct->drawSection_1C.address = addressOf(create);
    create->primitiveType = 4;
    exe::DrawSection_SetIndexed(construct->drawSection_1C, 0);
    auto* allocateRawSlot = exe::Material_AllocateRawSlot();
    Material* constructWithEffect{};
    if (!allocateRawSlot) {
        constructWithEffect = nullptr;
    }
    else {
        constructWithEffect = exe::Material_ConstructWithEffect(allocateRawSlot, object2->field_1C);
    }
    exe::Material_SetTextureSlot(constructWithEffect, 0, object2->field_18);
    exe::DrawSection_SetMaterial(construct->drawSection_1C, constructWithEffect);
    if (constructWithEffect && call<s32>(imported(kImport_InterlockedDecrement), 0, {&constructWithEffect->references}) == 0) {
        callVirtual(constructWithEffect, 0 /* InvokeDeletingDestructor */);
    }
    auto* object3 = &self->field_8;
    construct->field_8 = 0;
    construct->field_C = 0;
    const s32 value_8 = object3->field_8;
    if (object3->field_4 == value_8) {
        s32 value = value_8 * 2;
        if (value <= 1) value = 1;
        exe::NativeDwordVector_Reserve(object3, value);
    }
    Ref<RefCountedCFF21C>* p = pointer<Ref<RefCountedCFF21C>>(object3->field_0 + object3->field_4 * 4);
    if (p) (*p).address = addressOf(construct);
    ++object3->field_4;
    return construct;
}

// 740EE0
RefCountedCFF21C* function_740EE0(RefCountedCFF21C* self, u32 arg1) {
    exe::List_Clear(&self->field_24);
    exe::RefCounted_DestroyBase(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 741110
bool land_convoy_slot164_false(u32) {
    return false;
}

// 743E50
void* SessionMessage_LANDFORT_CREATE_Field110(SessionMessage* self) {
    return &self->field_110;
}

// 744A00
SessionMessage* CG_LandFortEffect_ScalarDeletingDestructor(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 745030
s32 STL_CopyBackward48(s32 arg1, s32 arg2, s32 arg3) {
    const s32 value = (arg2 - arg1) / 72;
    const s32 value2 = arg3 - value * 72;
    if (arg1 != arg2) {
        const s32 value3 = arg3 - arg2;
        do {
            arg2 -= 72;
            std::memcpy(pointer<void>(arg2 + value3), pointer<void>(arg2), 72u);
        } while (arg2 != arg1);
    }
    return value2;
}

// 745A40
s32 function_745A40() {
    return 15;
}

// 745A50
bool function_745A50() {
    return false;
}

// 748B10
s32 function_748B10(StationaryProp* self) {
    return self->field_19C;
}

// 748FF0
s32 function_748FF0() {
    return 15;
}

// 749140
s32 function_749140() {
    return 5;
}

// 749150
s32 VehicleClassDummyTarget_CreateInstanceNull(u32) {
    return 0;
}

// 74A000
// to polish: 38 places without a name
void STL_Copy4C(Object_17* object, Object_17* object2, Object_18* object3) {
    if (object != object2) {
        auto* object4 = as<Object_19>(advance(object3, 12));
        auto* object5 = as<Object_20>(advance(object, 12));
        for (;;) {
            object3->field_0 = object->field_0;
            at<float>(object4, -8) = at<float>(object5, -8);
            object = advance(object, 76);
            object3 = advance(object3, 76);
            at<float>(object4, -4) = at<float>(object5, -4);
            object4 = advance(object4, 76);
            auto* object6 = advance(object5, 76);
            at<float>(object4, -76) = object5->field_0;
            at<float>(object4, -72) = at<float>(object6, -72);
            at<float>(object4, -68) = at<float>(object6, -68);
            at<float>(object4, -64) = at<float>(object6, -64);
            at<float>(object4, -60) = at<float>(object6, -60);
            at<float>(object4, -56) = at<float>(object6, -56);
            at<float>(object4, -52) = at<float>(object6, -52);
            at<float>(object4, -48) = at<float>(object6, -48);
            at<float>(object4, -44) = at<float>(object6, -44);
            at<float>(object4, -40) = at<float>(object6, -40);
            at<float>(object4, -36) = at<float>(object6, -36);
            at<float>(object4, -32) = at<float>(object6, -32);
            at<float>(object4, -28) = at<float>(object6, -28);
            at<float>(object4, -24) = at<float>(object6, -24);
            at<float>(object4, -20) = at<float>(object6, -20);
            at<float>(object4, -16) = at<float>(object6, -16);
            if (object == object2) break;
            object5 = object6;
        }
    }
}

// 74A0B0
// to polish: 8 places without a name
void STL_CopyBackward4C(Object_21* object, Object_21* object2, Object_22* object3) {
    if (object != object2) {
        auto* object4 = as<Object_23>(advance(object3, 12));
        auto* object5 = as<Object_24>(advance(object2, 12));
        do {
            at<s32>(object3, -76) = at<s32>(object2, -76);
            at<float>(object4, -84) = at<float>(object5, -84);
            object5 = advance(object5, -76);
            object4 = advance(object4, -76);
            at<float>(object4, -4) = at<float>(object5, -4);
            object2 += -19;
            object3 += -19;
            object4->field_0 = object5->field_0;
            object4->field_4 = object5->field_4;
            object4->field_8 = object5->field_8;
            object4->field_C = object5->field_C;
            object4->field_10 = object5->field_10;
            object4->field_14 = object5->field_14;
            object4->field_18 = object5->field_18;
            object4->field_1C = object5->field_1C;
            object4->field_20 = object5->field_20;
            object4->field_24 = object5->field_24;
            object4->field_28 = object5->field_28;
            object4->field_2C = object5->field_2C;
            object4->field_30 = object5->field_30;
            object4->field_34 = object5->field_34;
            object4->field_38 = object5->field_38;
            object4->field_3C = object5->field_3C;
        } while (object2 != object);
    }
}

// 74A1B0
SessionMessage* function_74A1B0(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 74A1D0
SessionMessage* function_74A1D0(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 74A830
s32 STL_CopyBackward4C_Wrapper(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_CopyBackward4C(arg1, arg2, arg3);
    const s32 value = (arg2 - arg1) / 76;
    return arg3 - value * 76;
}

// 74AB30
s32 STL_UninitCopy4C(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_Copy4C(arg1, arg2, arg3);
    const s32 value = (arg2 - arg1) / 76;
    return value * 76 + arg3;
}

// 74BBC0
s32 function_74BBC0() {
    return 6;
}

// 74CF10
SessionMessage* function_74CF10(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 74D000
void land_vehicle_message_write(LandVehicle* self, s32 arg1) {
    exe::SessionMessage_WriteExtendedHeader(self, arg1);
}

// 74D010
void land_vehicle_message_read(LandVehicle* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::FrameHook_Slot14NoOp), "lanec_shared", "FrameHook_Slot14NoOp", GAME_STDCALL(FrameHook_Slot14NoOp)},
    {EXE_ROW(fn::shared::DecalBatch_EnsureVertexCapacity), "lanec_shared", "DecalBatch_EnsureVertexCapacity", GAME_STDCALL(DecalBatch_EnsureVertexCapacity)},
    {EXE_ROW(fn::other::BSP_RefCountedCFF21C_Construct), "lanec_shared", "RefCountedCFF21C_Construct", GAME_MEMBER(RefCountedCFF21C_Construct)},
    {EXE_ROW(fn::shared::DecalList_CreateRecord), "lanec_shared", "DecalList_CreateRecord", GAME_MEMBER(DecalList_CreateRecord)},
    {EXE_ROW(fn::shared::function_740EE0), "lanec_shared", "function_740EE0", GAME_MEMBER(function_740EE0)},
    {EXE_ROW(fn::shared::land_convoy_slot164_false), "lanec_shared", "land_convoy_slot164_false", GAME_STDCALL(land_convoy_slot164_false)},
    {EXE_ROW(fn::shared::SessionMessage_LANDFORT_CREATE_Field110), "lanec_shared", "SessionMessage_LANDFORT_CREATE_Field110", GAME_MEMBER(SessionMessage_LANDFORT_CREATE_Field110)},
    {EXE_ROW(fn::shared::CG_LandFortEffect_ScalarDeletingDestructor), "lanec_shared", "CG_LandFortEffect_ScalarDeletingDestructor", GAME_MEMBER(CG_LandFortEffect_ScalarDeletingDestructor)},
    {EXE_ROW(fn::shared::STL_CopyBackward48), "lanec_shared", "STL_CopyBackward48", GAME_CDECL(STL_CopyBackward48)},
    {EXE_ROW(fn::shared::function_745A40), "lanec_shared", "function_745A40", GAME_STDCALL(function_745A40)},
    {EXE_ROW(fn::shared::function_745A50), "lanec_shared", "function_745A50", GAME_STDCALL(function_745A50)},
    {EXE_ROW(fn::shared::function_748B10), "lanec_shared", "function_748B10", GAME_MEMBER(function_748B10)},
    {EXE_ROW(fn::shared::function_748FF0), "lanec_shared", "function_748FF0", GAME_STDCALL(function_748FF0)},
    {EXE_ROW(fn::shared::function_749140), "lanec_shared", "function_749140", GAME_STDCALL(function_749140)},
    {EXE_ROW(fn::shared::VehicleClassDummyTarget_CreateInstanceNull), "lanec_shared", "VehicleClassDummyTarget_CreateInstanceNull", GAME_STDCALL(VehicleClassDummyTarget_CreateInstanceNull)},
    {EXE_ROW(fn::other::STL_Copy4C_0074a000), "lanec_shared", "STL_Copy4C", GAME_CDECL(STL_Copy4C)},
    {EXE_ROW(fn::other::STL_CopyBackward4C_0074a0b0), "lanec_shared", "STL_CopyBackward4C", GAME_CDECL(STL_CopyBackward4C)},
    {EXE_ROW(fn::shared::function_74A1B0), "lanec_shared", "function_74A1B0", GAME_MEMBER(function_74A1B0)},
    {EXE_ROW(fn::shared::function_74A1D0), "lanec_shared", "function_74A1D0", GAME_MEMBER(function_74A1D0)},
    {EXE_ROW(fn::shared::STL_CopyBackward4C_Wrapper), "lanec_shared", "STL_CopyBackward4C_Wrapper", GAME_CDECL(STL_CopyBackward4C_Wrapper)},
    {EXE_ROW(fn::app::STL_UninitCopy4C_0074ab30), "lanec_shared", "STL_UninitCopy4C", GAME_CDECL(STL_UninitCopy4C)},
    {EXE_ROW(fn::shared::function_74BBC0), "lanec_shared", "function_74BBC0", GAME_STDCALL(function_74BBC0)},
    {EXE_ROW(fn::shared::function_74CF10), "lanec_shared", "function_74CF10", GAME_MEMBER(function_74CF10)},
    {EXE_ROW(fn::shared::land_vehicle_message_write), "lanec_shared", "land_vehicle_message_write", GAME_MEMBER(land_vehicle_message_write)},
    {EXE_ROW(fn::shared::land_vehicle_message_read), "lanec_shared", "land_vehicle_message_read", GAME_MEMBER(land_vehicle_message_read)},
};
extern "C" const x32::Fn k3a_00740350 = GAME_MEMBER(RefCountedCFF21C_Construct); extern "C" void k3_00740350(x32::Cpu& c) { k3a_00740350(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0074A000 = GAME_CDECL(STL_Copy4C); extern "C" void k3_0074A000(x32::Cpu& c) { k3a_0074A000(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0074A0B0 = GAME_CDECL(STL_CopyBackward4C); extern "C" void k3_0074A0B0(x32::Cpu& c) { k3a_0074A0B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0074AB30 = GAME_CDECL(STL_UninitCopy4C); extern "C" void k3_0074AB30(x32::Cpu& c) { k3a_0074AB30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
