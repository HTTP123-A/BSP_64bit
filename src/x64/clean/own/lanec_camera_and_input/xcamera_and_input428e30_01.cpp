// xcamera_and_input428e30_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcamera_and_input428e30_calls.h"
#include "../auto/plain_support.h"

namespace game::xcamera_and_input428e30 {
namespace {
// 428E30
void BitCursor_ReadWordBits(BitCursor* self, u16* outValue, s32 bitCount) {
    *outValue = 0;
    exe::BitCursor_ReadBits(self, outValue, bitCount);
}

// 429120
void BitCursor_WriteWordBits(BitCursor* self, s32 value, s32 bitCount) {
    Object_34& local = argumentObject<Object_34>(1);
    exe::BitCursor_WriteBits(self, &local, local.field_4);
}

// 429FD0
void CharacterString_AssignCString(CharacterString* self, u8* text2) {
    const s32 value = addressOf(text2 + 1);
    auto* p = text2;
    for (;;) {
        auto* p2 = p + 1;
        if (*p == 0) {
            exe::CharacterString_AssignCounted(self, text2, s32(addressOf(p2)) - value);
            return;
        }
        p = p2;
    }
}

// 47C2A0
Matrix* Matrix_BuildFromEulerYXZ(Matrix* self, s32 extra) {
    struct { Matrix part; u8 rest[60]; } matrix3_{};
    Matrix& matrix3 = matrix3_.part;
    const s32 buildRotationY = exe::Matrix_BuildRotationY(&matrix3, extra);
    struct { Matrix part; u8 rest[60]; } matrix_{};
    Matrix& matrix = matrix_.part;
    const s32 buildRotationX = exe::Matrix_BuildRotationX(&matrix, extra + 4);
    struct { Matrix part; u8 rest[60]; } matrix2_{};
    Matrix& matrix2 = matrix2_.part;
    struct { Matrix part; u8 rest[60]; } matrix4_{};
    Matrix& matrix4 = matrix4_.part;
    exe::Matrix_Multiply4x4(exe::Matrix_Multiply4x4(exe::Matrix_BuildRotationZ(&matrix4, extra + 8), &matrix2, buildRotationX), self, buildRotationY);
    return self;
}

// 48DA50
String* STL_NativeStringRange_Assign(String* first, String* last, String* dest) {
    for (; first != last; ++first) {
        dest->assign(*first);
        ++dest;
    }
    return dest;
}

// 4954F0
Object_13* STL_CheckedNativeStringVector_EraseRange(Object_12* self, Object_13* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    if (arg3 != arg5) {
        const s32 value_8 = self->field_8;
        exe::STL_NativeStringRange_Assign(arg5, value_8, arg3);
        const s32 value = arg3 + (value_8 - arg5 >> 3) * 8;
        exe::STL_NativeStringRange_Destroy(value, self->field_8, self, object);
        self->field_8 = value;
    }
    object->field_0 = arg2;
    object->field_4 = arg3;
    return object;
}

// 5BCBD0
s32 function_5BCBD0(Object_35* self, s32 index) {
    return self->field_4 + index * 4;
}

// 694D30
Object_5* STL_remove_observer_edge_ptr(Object_5* self, Object_5* object, s32* to) {
    if (self == object) return self;
    const s32 to2 = *to;
    while (self->field_0 != to2) {
        ++self;
        if (self == object) return self;
    }
    if (self == object) return self;
    auto* object2 = advance(self, 4);
    if (object2 == object) return self;
    for (;;) {
        const s32 value_0 = object2->field_0;
        if (value_0 != *to) {
            self->field_0 = value_0;
            ++self;
        }
        ++object2;
        if (object2 == object) return self;
    }
}

// 6EAFE0
BulletClass* BulletClass_AcquireAndFinalise(BulletClass* self, s32 extra) {
    exe::BulletClass_GetOrCreate(self, extra);
    auto* child_0 = self->field_0.get();
    if (child_0 && child_0->field_C8 == 0) {
        callVirtual(child_0, 5);
        callVirtual(self->field_0.get(), 4);
    }
    return self;
}

// 715BB0
Object_23* STL_UninitCopy8(Object_22* self, Object_22* object, Object_23* object2, u32, u32, u32) {
    for (; self != object; ++self) {
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
        }
        object2 = advance(object2, 8);
    }
    return object2;
}

// 716BE0
void STL_UninitFillN8(Object_6* self, s32 i, Object_7* object, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) {
            self->field_0 = object->field_0;
            self->field_4 = object->field_4;
        }
        self = advance(self, 8);
    }
}

// 717980
// to polish: 4 places without a name
void STL_CopyBackward8(Object_24* object, Object_24* object2, s32 arg3) {
    if (object != object2) {
        Object_25* object3 = pointer<Object_25>(arg3 - s32(addressOf(object2)));
        for (;;) {
            auto* object4 = advance(object2, -8);
            at<s32>(object3, s32(addressOf(object4))) = at<s32>(object2, -8);
            at<s32>(object3, s32(addressOf(object4)) + 4) = object4->field_4;
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// 7C0F40
// to polish: 3 places without a name
float Plane_BombLoadFactor(Plane* self) {
    float interpolateClamped{};
    if (self->field_994 <= 0) {
        interpolateClamped = 1.0f;
    }
    else {
        auto* object = &self->field_974;
        s32 value = 0;
        bool leave = false;
        do {
            if (callVirtual<bool>(object->field_0.get(), 132, {42, 0})) {
                leave = true;
                break;
            }
            ++value;
            object = advance(object, 4);
        } while (value < self->field_994);
        if (!leave) {
            interpolateClamped = 1.0f;
        }
        else {
            auto* child_538 = self->field_538.get();
            const float result = callVirtualFloat(pointer<void>(at<s32>(&self->field_974, value * 4)), 133);
            interpolateClamped = exe::Math_InterpolateClamped(0, 1.0f, 0x3f4ccccd, child_538->field_15C, result);
        }
    }
    if (self->field_BC8 == 0) return interpolateClamped;
    const float x = self->field_538->field_608 * interpolateClamped;
    return x;
}

// 8042B0
void ReconList_Clear(ReconList* self) {
    while (self->count != 0) {
        auto* head = self->head.get();
        auto* child_0 = head->field_0.get();
        if (!child_0) {
            self->head.address = head->field_4.address;
        }
        else {
            child_0->field_4.address = head->field_4.address;
        }
        if (!head->field_4) {
            self->tail.address = head->field_0.address;
        }
        else {
            head->field_4->field_0.address = head->field_0.address;
        }
        --self->count;
        exe::free(head);
    }
}

// 804D20
void ReconList_DestroyPayloads(ReconList* self) {
    while (self->count != 0) {
        auto* head = self->head.get();
        auto* child_8 = head->field_8.get();
        if (child_8) {
            callVirtual(child_8, 0, {1});
            head->field_8.address = 0;
        }
        auto* child_0 = head->field_0.get();
        if (!child_0) {
            self->head.address = head->field_4.address;
        }
        else {
            child_0->field_4.address = head->field_4.address;
        }
        if (!head->field_4) {
            self->tail.address = head->field_0.address;
        }
        else {
            head->field_4->field_0.address = head->field_0.address;
        }
        --self->count;
        exe::free(head);
    }
}

// 815010
Entity* Entity_NarrowToClass6(Entity* self) {
    if (self && callVirtual<bool>(self, 23 /* IsKindOf */, {6})) return self;
    return nullptr;
}

// 861DC0
void UnitGunneryAi_SetDepthChargeGroupAllowed(UnitGunneryAi* self, s32 allowed) {
    const s32 value = u8(allowed);
    auto* p = pointer<s32>(0xE0A528);
    s32 value2 = 0;
    while (table_E0A528[value2] < 12) {
        const s32 p2 = *p;
        if (u8(value) == 0) {
            self->items_80[p2] = 0;
        }
        else {
            self->items_80[p2] = 3;
        }
        ++value2;
        p = pointer<s32>(value2 * 4 + 0xe0a528);
    }
    self->field_78 = u8(value);
}

// 924B10
Object_32* STL_list_BuyNodeEntityPtr(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_32>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// 928380
void EntityList_AppendCopiesOf(EntityList* self, Object_29* pending) {
    auto* child_4 = pending->field_4.get();
    while (child_4) {
        const s32 value_8 = child_4->field_8;
        auto* allocate2 = as<Object_31>(allocate(12u));
        if (!allocate2) {
            allocate2 = nullptr;
        }
        else {
            allocate2->field_0.address = 0;
            allocate2->field_4.address = 0;
            allocate2->field_8 = 0;
        }
        allocate2->field_8 = value_8;
        allocate2->field_0.address = self->field_8.address;
        if (self->field_0 == 0) {
            self->field_4.address = addressOf(allocate2);
        }
        else {
            self->field_8->field_4.address = addressOf(allocate2);
        }
        self->field_8.address = addressOf(allocate2);
        allocate2->field_4.address = 0;
        ++self->field_0;
        child_4 = child_4->field_4.get();
    }
}

// 92BF30
void UnitController_AddHullTorque(UnitController* self, s32 arg1) {
    exe::Dyn_Body_AddTorque(self->dyn_2C, arg1);
}

// ADA490
s32 function_ADA490(Object_38* self) {
    return self->field_28;
}

// B40AC0
// to polish: 5 places without a name
void MaterialRenderStates_Reserve(MaterialRenderStates* self, s32 arg1) {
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
    exe::free_BF6989(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8 = arg1;
}

// B89150
void ResourceInstanceMap_ClearNodes(ResourceInstanceMap* self, Object_3* object) {
    if (object->field_21 == 0) {
        for (;;) {
            exe::ResourceInstanceMap_ClearNodes(self, object->field_8);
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

// B8A2D0
s32 TrackItem_GetTrackCount(TrackItem* self) {
    return self->field_C;
}

x32::Rep rows[] = {
    {0x428E30, "lanec_camera_and_input", "BitCursor_ReadWordBits", GAME_MEMBER(BitCursor_ReadWordBits)},
    {0x429120, "lanec_camera_and_input", "BitCursor_WriteWordBits", GAME_MEMBER(BitCursor_WriteWordBits)},
    {0x429FD0, "lanec_camera_and_input", "CharacterString_AssignCString", GAME_MEMBER(CharacterString_AssignCString)},
    {0x47C2A0, "lanec_camera_and_input", "Matrix_BuildFromEulerYXZ", GAME_REGISTERS(Matrix_BuildFromEulerYXZ)},
    {0x48DA50, "lanec_camera_and_input", "STL_NativeStringRange_Assign", GAME_CDECL(STL_NativeStringRange_Assign)},
    {0x4954F0, "lanec_camera_and_input", "STL_CheckedNativeStringVector_EraseRange", GAME_MEMBER(STL_CheckedNativeStringVector_EraseRange)},
    {0x5BCBD0, "lanec_camera_and_input", "function_5BCBD0", GAME_MEMBER(function_5BCBD0)},
    {0x694D30, "lanec_camera_and_input", "STL_remove_observer_edge_ptr", GAME_REGISTERS(STL_remove_observer_edge_ptr)},
    {0x6EAFE0, "lanec_camera_and_input", "BulletClass_AcquireAndFinalise", GAME_REGISTERS(BulletClass_AcquireAndFinalise)},
    {0x715BB0, "lanec_camera_and_input", "STL_UninitCopy8", GAME_REGISTERS(STL_UninitCopy8)},
    {0x716BE0, "lanec_camera_and_input", "STL_UninitFillN8", GAME_REGISTERS(STL_UninitFillN8)},
    {0x717980, "lanec_camera_and_input", "STL_CopyBackward8", GAME_CDECL(STL_CopyBackward8)},
    {0x7C0F40, "lanec_camera_and_input", "Plane_BombLoadFactor", GAME_MEMBER(Plane_BombLoadFactor)},
    {0x8042B0, "lanec_camera_and_input", "ReconList_Clear", GAME_MEMBER(ReconList_Clear)},
    {0x804D20, "lanec_camera_and_input", "ReconList_DestroyPayloads", GAME_MEMBER(ReconList_DestroyPayloads)},
    {0x815010, "lanec_camera_and_input", "Entity_NarrowToClass6", GAME_MEMBER(Entity_NarrowToClass6)},
    {0x861DC0, "lanec_camera_and_input", "UnitGunneryAi_SetDepthChargeGroupAllowed", GAME_MEMBER(UnitGunneryAi_SetDepthChargeGroupAllowed)},
    {0x924B10, "lanec_camera_and_input", "STL_list_BuyNodeEntityPtr", GAME_STDCALL(STL_list_BuyNodeEntityPtr)},
    {0x928380, "lanec_camera_and_input", "EntityList_AppendCopiesOf", GAME_MEMBER(EntityList_AppendCopiesOf)},
    {0x92BF30, "lanec_camera_and_input", "UnitController_AddHullTorque", GAME_MEMBER(UnitController_AddHullTorque)},
    {0xADA490, "lanec_camera_and_input", "function_ADA490", GAME_MEMBER(function_ADA490)},
    {0xB40AC0, "lanec_camera_and_input", "MaterialRenderStates_Reserve", GAME_MEMBER(MaterialRenderStates_Reserve)},
    {0xB89150, "lanec_camera_and_input", "ResourceInstanceMap_ClearNodes", GAME_MEMBER(ResourceInstanceMap_ClearNodes)},
    {0xB8A2D0, "lanec_camera_and_input", "TrackItem_GetTrackCount", GAME_MEMBER(TrackItem_GetTrackCount)},
};
const bool installed = install(rows);
}  // namespace
}
