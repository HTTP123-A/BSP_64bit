// xsceneb92440e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsceneb92440e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsceneb92440e {
namespace {
// B92440
void ReserveNativeAnimationValues(ReserveNativeAnimationValues_2* self, s32 capacity) {
    if (capacity < 1) capacity = 1;
    if (self->field_8 >= capacity) return;
    const s32 new_ = exe::operator_new(capacity * 48);
    const s32 value = new_;
    const s32 value2 = 0;
    for (s32 i = 0; i < self->field_4; ++i) {
        if (value + i * 48 != 0) std::memcpy(pointer<void>(value + i * 48), pointer<void>(self->field_0 + i * 48), 48u);
    }
    exe::free(self->field_0);
    self->field_0 = new_;
    self->field_8 = capacity;
}

// B926E0
AssignNativeAnimationValues_2* AssignNativeAnimationValues(AssignNativeAnimationValues_2* self, Object_3* source) {
    if (self->field_8 < 0) exe::ReserveNativeAnimationValues(self, 0);
    while (self->field_4 > 0) --self->field_4;
    self->field_4 = 0;
    exe::ReserveNativeAnimationValues(self, source->field_4);
    const s32 value = 0;
    for (s32 i = 0; i < source->field_4; ++i) {
        const s32 value_8 = self->field_8;
        const s32 value2 = source->field_0 + i * 48;
        if (self->field_4 == value_8) {
            s32 value3 = value_8 * 2;
            if (value3 <= 1) value3 = 1;
            exe::ReserveNativeAnimationValues(self, value3);
        }
        const s32 value4 = self->field_4 * 48 + self->field_0;
        if (value4 != 0) std::memcpy(pointer<void>(value4), pointer<void>(value2), 48u);
        ++self->field_4;
    }
    return self;
}

// B928B0
void DestroyNativeAnimationRecord(DestroyNativeAnimationRecord_2* self) {
    auto* reserveNativeAnimationValues_2 = &self->field_C;
    if (self->field_C.field_8 < 0) exe::ReserveNativeAnimationValues(reserveNativeAnimationValues_2, 0);
    while (reserveNativeAnimationValues_2->field_4 > 0) --reserveNativeAnimationValues_2->field_4;
    reserveNativeAnimationValues_2->field_4 = 0;
    exe::free(reserveNativeAnimationValues_2->field_0);
    self->field_4.destroy();
}

// B92970
ConstructNativeAnimationRecord_2* ConstructNativeAnimationRecord(ConstructNativeAnimationRecord_2* self, float x1, s32 arg2, char* to) {
    String& string = argumentObject<String>(2);
    const s32 length2 = string.length;
    auto* string2 = &self->field_4;
    self->field_0 = x1;
    string2->length = 0;
    string2->characters.address = 0;
    if (string2 != &string) {
        exe::NativeString_Resize(string2, length2, 1);
        if (length2 != 0) std::memcpy(string2->characters.get(), string.characters.get(), u32(string2->length));
    }
    auto* characters = string.characters.get();
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
    }
    return self;
}

// B92A50
CopyNativeAnimationRecord_2* CopyNativeAnimationRecord(CopyNativeAnimationRecord_2* self, Object_9* object) {
    auto* string = &self->field_4;
    self->field_0 = object->field_0;
    auto* string2 = &object->field_4;
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    auto* assignNativeAnimationValues_2 = &self->field_C;
    assignNativeAnimationValues_2->field_0 = 0;
    assignNativeAnimationValues_2->field_4 = 0;
    assignNativeAnimationValues_2->field_8 = 0;
    exe::AssignNativeAnimationValues(assignNativeAnimationValues_2, &object->field_C);
    return self;
}

// B92AE0
void ReserveNativeAnimationRecords(ReserveNativeAnimationRecords_2* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    const s32 new_ = exe::operator_new(arg1 * 24);
    for (s32 i = 0; i < self->field_4; ++i) {
        const s32 value = i * 24;
        CopyNativeAnimationRecord_2* copyNativeAnimationRecord_2 = pointer<CopyNativeAnimationRecord_2>(value + new_);
        if (copyNativeAnimationRecord_2) exe::CopyNativeAnimationRecord(copyNativeAnimationRecord_2, self->field_0 + value);
    }
    const s32 value2 = 0;
    for (s32 j = 0; j < self->field_4; ++j) exe::DestroyNativeAnimationRecord(self->field_0 + j * 24);
    exe::free(self->field_0);
    self->field_0 = new_;
    self->field_8 = arg1;
}

// B92BC0
void ResizeNativeAnimationRecords(ResizeNativeAnimationRecords_2* self, s32 arg1) {
    if (arg1 > self->field_8) exe::ReserveNativeAnimationRecords(self, arg1);
    const s32 value_4 = self->field_4;
    if (value_4 < arg1) {
        s32 value = value_4 * 24;
        s32 value2 = arg1 - value_4;
        for (;;) {
            Object_12* object = pointer<Object_12>(self->field_0 + value);
            if (object) {
                object->field_4 = 0;
                object->field_8 = 0;
                object->field_C = 0;
                object->field_10 = 0;
                object->field_14 = 0;
            }
            value += 24;
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
    while (arg1 < self->field_4) {
        --self->field_4;
        exe::DestroyNativeAnimationRecord(self->field_0 + self->field_4 * 24);
    }
    self->field_4 = arg1;
}

// B92C40
void AppendNativeAnimationRecord(AppendNativeAnimationRecord_2* self, Object_9* object) {
    const s32 value_8 = self->field_8;
    if (self->field_4 == value_8) {
        s32 value = value_8 * 2;
        if (value <= 1) value = 1;
        exe::ReserveNativeAnimationRecords(self, value);
    }
    CopyNativeAnimationRecord_2* copyNativeAnimationRecord_2 = pointer<CopyNativeAnimationRecord_2>(self->field_0 + self->field_4 * 24);
    if (copyNativeAnimationRecord_2) exe::CopyNativeAnimationRecord(copyNativeAnimationRecord_2, object);
    ++self->field_4;
}

// B976A0
Vector14* Vector14_Assign(Vector14* self, Object_15* src) {
    exe::Vector14_Resize(self, 0);
    exe::Vector14_Reserve(self, src->field_4);
    const s32 value = 0;
    for (s32 i = 0; i < src->field_4; ++i) {
        const s32 value_8 = self->field_8;
        Object_16* object = pointer<Object_16>(src->field_0 + i * 20);
        if (self->field_4 == value_8) {
            s32 value2 = value_8 * 2;
            if (value2 <= 1) value2 = 1;
            exe::Vector14_Reserve(self, value2);
        }
        Object_17* object2 = pointer<Object_17>(self->field_0 + self->field_4 * 20);
        if (object2) {
            object2->field_0 = object->field_0;
            object2->field_4 = object->field_4;
            object2->field_8 = object->field_8;
            object2->field_C = object->field_C;
            object2->field_10 = object->field_10;
        }
        ++self->field_4;
    }
    return self;
}

// B97890
void Vector14_DestroyAt14(Vector14* self) {
    auto* vector14 = advance(self, 20);
    exe::Vector14_Resize(vector14, 0);
    exe::free(vector14->field_0);
}

// B985D0
void Vector20_Reserve(Vector20* self, s32 n) {
    if (n < 1) n = 1;
    if (self->field_8 >= n) return;
    const s32 new_ = exe::operator_new(n * 32);
    if (self->field_4 > 0) {
        s32 value = 0;
        do {
            const s32 value2 = value * 32;
            Object_19* object = pointer<Object_19>(value2 + new_);
            if (object) {
                Object_20* object2 = pointer<Object_20>(self->field_0 + value2);
                object->field_0 = object2->field_0;
                object->field_4 = object2->field_4;
                object->field_8 = object2->field_8;
                object->field_C = object2->field_C;
                object->field_10 = object2->field_10;
                auto* vector14 = &object->field_14;
                vector14->field_0 = 0;
                vector14->field_4 = 0;
                vector14->field_8 = 0;
                exe::Vector14_Assign(vector14, &object2->field_14);
            }
            ++value;
        } while (value < self->field_4);
        const s32 value3 = 0;
        for (s32 i = 0; i < self->field_4; ++i) {
            Vector14* vector142 = pointer<Vector14>(self->field_0 + i * 32 + 20);
            exe::Vector14_Resize(vector142, 0);
            exe::free(vector142->field_0);
        }
    }
    exe::free(self->field_0);
    self->field_0 = new_;
    self->field_8 = n;
}

// B986F0
void Vector20_Resize(Vector20* self, s32 n) {
    if (n > self->field_8) exe::Vector20_Reserve(self, n);
    const s32 value_4 = self->field_4;
    if (value_4 < n) {
        s32 value = value_4 * 32;
        s32 value2 = n - value_4;
        for (;;) {
            Object_21* object = pointer<Object_21>(self->field_0 + value);
            if (object) {
                object->field_14 = 0;
                object->field_18 = 0;
                object->field_1C = 0;
            }
            value += 32;
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
    while (n < self->field_4) {
        --self->field_4;
        Vector14* vector14 = pointer<Vector14>(self->field_4 * 32 + self->field_0 + 20);
        exe::Vector14_Resize(vector14, 0);
        exe::free(vector14->field_0);
    }
    self->field_4 = n;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::models::BSP_ReserveNativeAnimationValues_00b92440), "auto_scene", "ReserveNativeAnimationValues", GAME_MEMBER(ReserveNativeAnimationValues)},
    {EXE_ROW(fn::models::BSP_AssignNativeAnimationValues_00b926e0), "auto_scene", "AssignNativeAnimationValues", GAME_MEMBER(AssignNativeAnimationValues)},
    {EXE_ROW(fn::models::BSP_DestroyNativeAnimationRecord_00b928b0), "auto_scene", "DestroyNativeAnimationRecord", GAME_MEMBER(DestroyNativeAnimationRecord)},
    {EXE_ROW(fn::scene::ConstructNativeAnimationRecord), "auto_scene", "ConstructNativeAnimationRecord", GAME_MEMBER(ConstructNativeAnimationRecord)},
    {EXE_ROW(fn::models::BSP_CopyNativeAnimationRecord_00b92a50), "auto_scene", "CopyNativeAnimationRecord", GAME_MEMBER(CopyNativeAnimationRecord)},
    {EXE_ROW(fn::models::BSP_ReserveNativeAnimationRecords_00b92ae0), "auto_scene", "ReserveNativeAnimationRecords", GAME_MEMBER(ReserveNativeAnimationRecords)},
    {EXE_ROW(fn::scene::ResizeNativeAnimationRecords), "auto_scene", "ResizeNativeAnimationRecords", GAME_MEMBER(ResizeNativeAnimationRecords)},
    {EXE_ROW(fn::scene::AppendNativeAnimationRecord), "auto_scene", "AppendNativeAnimationRecord", GAME_MEMBER(AppendNativeAnimationRecord)},
    {EXE_ROW(fn::other::BSP_Vector14_Assign), "auto_scene", "Vector14_Assign", GAME_MEMBER(Vector14_Assign)},
    {EXE_ROW(fn::scene::Vector14_DestroyAt14), "auto_scene", "Vector14_DestroyAt14", GAME_MEMBER(Vector14_DestroyAt14)},
    {EXE_ROW(fn::other::BSP_Vector20_Reserve), "auto_scene", "Vector20_Reserve", GAME_MEMBER(Vector20_Reserve)},
    {EXE_ROW(fn::other::BSP_Vector20_Resize), "auto_scene", "Vector20_Resize", GAME_MEMBER(Vector20_Resize)},
};
extern "C" const x32::Fn k3a_00B92440 = GAME_MEMBER(ReserveNativeAnimationValues); extern "C" void k3_00B92440(x32::Cpu& c) { k3a_00B92440(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B926E0 = GAME_MEMBER(AssignNativeAnimationValues); extern "C" void k3_00B926E0(x32::Cpu& c) { k3a_00B926E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B928B0 = GAME_MEMBER(DestroyNativeAnimationRecord); extern "C" void k3_00B928B0(x32::Cpu& c) { k3a_00B928B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B92A50 = GAME_MEMBER(CopyNativeAnimationRecord); extern "C" void k3_00B92A50(x32::Cpu& c) { k3a_00B92A50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B92AE0 = GAME_MEMBER(ReserveNativeAnimationRecords); extern "C" void k3_00B92AE0(x32::Cpu& c) { k3a_00B92AE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B976A0 = GAME_MEMBER(Vector14_Assign); extern "C" void k3_00B976A0(x32::Cpu& c) { k3a_00B976A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B985D0 = GAME_MEMBER(Vector20_Reserve); extern "C" void k3_00B985D0(x32::Cpu& c) { k3a_00B985D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B986F0 = GAME_MEMBER(Vector20_Resize); extern "C" void k3_00B986F0(x32::Cpu& c) { k3a_00B986F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
