// xscene7b1800e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/scene/map_edge.h"
#include "own/auto/checked_iterators.h"
#include "xscene7b1800e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene7b1800e {
namespace {
// 7B1800
s32 path_cursor_save(BSP* self, Object_2* object) {
    auto* order = self->order.get();
    if (order) {
        callVirtual(object, 1, {0, kText_pathIntf});
        callVirtual(order, 8, {object});
        callVirtual(object, 2);
    }
    callVirtual(object, 3, {0, kText_index, 1, self->field_8});
    callVirtual(object, 3, {0, kText_mode, 1, self->particles});
    return callVirtual<s32>(object, 3, {0, kText_forward, 3, self->capacity});
}

// 7B1A80
Object_6* Point3PtrArray_Destruct(Point3PtrArray* self) {
    self->field_0 = kTable_Point3PtrArray;
    u32 value = 0u;
    Object_6* child_4{};
    for (;;) {
        child_4 = self->field_4.field_4.get();
        if (!child_4 || value >= u32(self->field_4.field_8 - s32(addressOf(child_4)) >> 2)) break;
        ::game::checked::checkIndex<4>(&self->field_4, value);
        auto* p = as<s32>(advance(self->field_4.field_4.get(), s32(value * 4)));
        const s32 p2 = *p;
        if (p2 != 0) {
            exe::free(p2);
            *p = 0;
        }
        ++value;
    }
    if (child_4) child_4 = pointer<Object_6>(exe::free(child_4));
    self->field_4.field_4.address = 0;
    self->field_4.field_8 = 0;
    self->field_10 = 0;
    return child_4;
}

// 7B1B10
Vec3* Point3PtrArray_AllocPoint() {
    auto* allocate2 = as<Vec3>(allocate(12u));
    if (!allocate2) return nullptr;
    allocate2->x = 0.0f;
    allocate2->y = 0.0f;
    allocate2->z = 0.0f;
    return allocate2;
}

// 7B1B40
void Point3PtrArray_EraseAt(Point3PtrArray* self, s32 arg1) {
    ::game::checked::checkIndex<4>(&self->field_4, arg1);
    const s32 value = s32(u32(arg1) * 4);
    auto* child_4 = self->field_4.field_4.get();
    const s32 value2 = at<s32>(child_4, value);
    auto* object = as<Object_7>(advance(child_4, value));
    if (value2 != 0) {
        exe::free(value2);
        object->field_0 = 0;
    }
    auto* child_42 = self->field_4.field_4.get();
    ::game::checked::checkIteratorRange(addressOf(child_42), self->field_4.field_8);
    auto* object2 = as<Object_7>(advance(child_42, value));
    ::game::checked::checkIteratorPoint(&self->field_4, addressOf(object2));
    void* p = advance(object2, 4);
    const s32 value3 = self->field_4.field_8 - s32(addressOf(p)) >> 2;
    if (value3 > 0) {
        const s32 value4 = value3 * 4;
        exe::memmove_s(object2, value4, p, value4);
    }
    self->field_4.field_8 -= 4;
}

// 7B1BF0
void PathSourceRef_CopyFrom(PathSourceRef* self, Object_9* srcRef) {
    auto* child_4 = srcRef->field_4.get();
    auto* child_42 = self->field_4.get();
    if (child_42 != child_4) {
        self->field_4.address = addressOf(child_4);
        hold(child_4);
        if (child_42 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_42->field_4}) == 0) callVirtual(child_42, 0);
    }
    self->field_8 = srcRef->field_8;
    self->field_C = srcRef->field_C;
    self->field_10 = srcRef->field_10;
}

// 7B1C50
void EntityCommand_PathCursorStart(EntityCommand* self, Ref<Object_12>* to, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    auto* to2 = (*to).get();
    auto* child_4 = self->field_4.get();
    if (child_4 != to2) {
        self->field_4.address = addressOf(to2);
        hold(to2);
        if (child_4 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_4->field_4}) == 0) callVirtual(child_4, 0);
    }
    self->field_C = arg4;
    self->field_10 = 1;
    if (arg5 == 6) {
        self->field_8 = 0;
        return;
    }
    if (arg5 != 5 && arg5 != 7) {
        if (arg5 != 8) return;
    }
    else if (arg5 != 8 && (arg5 != 7 || exe::Random_UniformFloatRange(arg5 - 6, 0, 1.0f) > 0.5f)) {
        self->field_10 = 1;
        self->field_8 = callVirtual<s32>(self->field_4.get(), 4, {arg2, arg3, self->field_10});
        return;
    }
    self->field_10 = 0;
    self->field_8 = callVirtual<s32>(self->field_4.get(), 4, {arg2, arg3, self->field_10});
}

// 7B1D30
void EntityCommand_PathCursorStartThunk(EntityCommand* self, Ref<Object_12>* to, s32 arg2, float x3, Object_13* object) {
    exe::EntityCommand_PathCursorStart(self, to, arg2, x3, object->field_0, object->field_4);
}

// 7B1EC0
// to polish: 3 places without a name, block left with break
void Point3Vector_ClipToWorldBounds(Point3Vector* self) {
    auto* object_15 = g_E188A8.get();
    if (object_15) {
        auto* child_4 = self->field_4.get();
        s32 size{};
        if (!child_4) {
            size = 0;
        }
        else {
            const s32 value = s32(self->field_8.address - addressOf(child_4)) / 12;
            size = value;
        }
        s32 value2 = 0;
        s32 value3{};
        float x{};
        Object_16* child_42{};
        Object_19* object{};
        float x_8{};
        while (value2 < size) {
            ::game::checked::checkIndex<12>(self, value2);
            do {
                child_42 = self->field_4.get();
                value3 = s32(u32(value2) * 3);
                object = as<Object_19>(advance(child_42, s32(u32(value3) * 4)));
                x = at<float>(child_42, s32(u32(value3) * 4));
                if (!(::map::edgeOf(object_15).west > x) && !(x > ::map::edgeOf(object_15).east)) {
                    x_8 = object->field_8;
                    if (!(x_8 > ::map::edgeOf(object_15).north) && !(::map::edgeOf(object_15).south > x_8)) break;
                }
                exe::function_71F3E0(self, value2);
                size = exe::STL_CheckedVector12_Size(self);
                object_15 = g_E188A8.get();
                value2 = -1;
            } while (false);
            ++value2;
        }
    }
}

// 7B1FB0
// to polish: 19 places without a name
void Point3Vector_PruneFromIndex(Point3Vector* self, s32 arg1) {
    if (arg1 < 0) arg1 = 0;
    auto* child_4 = self->field_4.get();
    if (child_4) {
        Object_16* object = pointer<Object_16>(s32(self->field_8.address - addressOf(child_4)) / 12);
        child_4 = object;
    }
    auto* object2 = as<Object_20>(advance(child_4, -1));
    auto* object3 = as<Object_21>(advance(object2, -1));
    s32 value = s32(addressOf(object2) * 12 - 12);
    Object_18* object4{};
    for (; s32(addressOf(object2)) > arg1; object2 = advance(object2, -1)) {
        ::game::checked::checkIndex<12>(self, addressOf(object2));
        auto* child_43 = self->field_4.get();
        const float x = at<float>(child_43, value + 12);
        const float x2 = at<float>(child_43, value + 16);
        const float x3 = at<float>(child_43, value + 20);
        ::game::checked::checkIndex<12>(self, addressOf(object3));
        auto* child_44 = self->field_4.get();
        const float x4 = at<float>(child_44, value + 4) - x2;
        const float x5 = at<float>(child_44, value) - x;
        const float x6 = at<float>(child_44, value + 8) - x3;
        const float x7 = x4 * x4 + x5 * x5 + x6 * x6;
        const float x8 = !(x7 > 1e-10) ? 0.0f : std::sqrt(x7);
        if (32.0f > x8) {
            ::game::checked::checkIteratorRange(addressOf(child_44), self->field_8.address);
            auto* object5 = as<Object_17>(advance(child_44, value));
            ::game::checked::checkIteratorPoint(self, addressOf(object5));
            auto* child_8 = self->field_8.get();
            auto* object6 = as<Object_18>(advance(object5, 12));
            if (object6 != child_8) {
                auto* object7 = as<Object_22>(advance(object6, -4));
                for (;;) {
                    object4 = advance(object6, 12);
                    at<float>(object7, -8) = at<float>(object6, 0);
                    object7 = advance(object7, 12);
                    at<float>(object7, -16) = at<float>(object7, -4);
                    at<float>(object7, -12) = object7->field_0;
                    if (object4 == child_8) break;
                    object6 = object4;
                }
            }
            self->field_8.address = addressOf(advance(self->field_8.get(), -12));
        }
        object3 = advance(object3, -1);
        value -= 12;
    }
}

// 7B21A0
Object_6* Point3PtrArray_Clear(Point3PtrArray* self) {
    auto* object = &self->field_4;
    for (;;) {
        auto* child_4 = object->field_4.get();
        if (!child_4 || object->field_8 - s32(addressOf(child_4)) >> 2 == 0) return child_4;
        const s32 value_8 = object->field_8;
        ::game::checked::checkIteratorRange(addressOf(child_4), value_8);
        s32* p = pointer<s32>(u32(value_8) - 4);
        ::game::checked::checkIteratorPoint(object, addressOf(p));
        ::game::checked::checkIterator(addressOf(p) < u32(object->field_8));
        const s32 p2 = *p;
        if (p2 != 0) exe::free(p2);
        auto* child_42 = object->field_4.get();
        if (child_42) {
            const s32 value_82 = object->field_8;
            if (value_82 - s32(addressOf(child_42)) >> 2 != 0) object->field_8 = value_82 - 4;
        }
    }
}

// 7B2250
EntityPathSource* EntityPathSource_CreateForSlot(EntityPathSource* self, s32 extra) {
    auto* allocate2 = as<Object_24>(allocate(12u));
    if (!allocate2) {
        self->field_0.address = 0;
        return self;
    }
    allocate2->field_0 = kTable_LogicalTextureBase;
    allocate2->field_8 = extra;
    self->field_0.address = addressOf(allocate2);
    allocate2->field_4 = 1;
    allocate2->field_0 = kTable_EntityPathSource;
    return self;
}

// 7B2350
void function_7B2350() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::path_cursor_save), "auto_scene", "path_cursor_save", GAME_MEMBER(path_cursor_save)},
    {EXE_ROW(fn::point3PtrArray::destruct), "auto_scene", "Point3PtrArray_Destruct", GAME_MEMBER(Point3PtrArray_Destruct)},
    {EXE_ROW(fn::scene::Point3PtrArray_AllocPoint), "auto_scene", "Point3PtrArray_AllocPoint", GAME_STDCALL(Point3PtrArray_AllocPoint)},
    {EXE_ROW(fn::other::BSP_Point3PtrArray_EraseAt), "auto_scene", "Point3PtrArray_EraseAt", GAME_MEMBER(Point3PtrArray_EraseAt)},
    {EXE_ROW(fn::other::BSP_PathSourceRef_CopyFrom), "auto_scene", "PathSourceRef_CopyFrom", GAME_MEMBER(PathSourceRef_CopyFrom)},
    {EXE_ROW(fn::other::BSP_EntityCommand_PathCursorStart), "auto_scene", "EntityCommand_PathCursorStart", GAME_MEMBER(EntityCommand_PathCursorStart)},
    {EXE_ROW(fn::path::start), "auto_scene", "EntityCommand_PathCursorStartThunk", GAME_MEMBER(EntityCommand_PathCursorStartThunk)},
    {EXE_ROW(fn::other::BSP_Point3Vector_ClipToWorldBounds), "auto_scene", "Point3Vector_ClipToWorldBounds", GAME_MEMBER(Point3Vector_ClipToWorldBounds)},
    {EXE_ROW(fn::other::BSP_Point3Vector_PruneFromIndex), "auto_scene", "Point3Vector_PruneFromIndex", GAME_MEMBER(Point3Vector_PruneFromIndex)},
    {EXE_ROW(fn::scene::Point3PtrArray_Clear), "auto_scene", "Point3PtrArray_Clear", GAME_MEMBER(Point3PtrArray_Clear)},
    {EXE_ROW(fn::path::sourceFromPoints), "auto_scene", "EntityPathSource_CreateForSlot", GAME_REGISTERS(EntityPathSource_CreateForSlot)},
    {EXE_ROW(fn::scene::function_7B2350), "auto_scene", "function_7B2350", GAME_STDCALL(function_7B2350)},
};
extern "C" const x32::Fn k3a_007B1A80 = GAME_MEMBER(Point3PtrArray_Destruct); extern "C" void k3_007B1A80(x32::Cpu& c) { k3a_007B1A80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B1B40 = GAME_MEMBER(Point3PtrArray_EraseAt); extern "C" void k3_007B1B40(x32::Cpu& c) { k3a_007B1B40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B1BF0 = GAME_MEMBER(PathSourceRef_CopyFrom); extern "C" void k3_007B1BF0(x32::Cpu& c) { k3a_007B1BF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B1C50 = GAME_MEMBER(EntityCommand_PathCursorStart); extern "C" void k3_007B1C50(x32::Cpu& c) { k3a_007B1C50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B1D30 = GAME_MEMBER(EntityCommand_PathCursorStartThunk); extern "C" void k3_007B1D30(x32::Cpu& c) { k3a_007B1D30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B1EC0 = GAME_MEMBER(Point3Vector_ClipToWorldBounds); extern "C" void k3_007B1EC0(x32::Cpu& c) { k3a_007B1EC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B1FB0 = GAME_MEMBER(Point3Vector_PruneFromIndex); extern "C" void k3_007B1FB0(x32::Cpu& c) { k3a_007B1FB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B2250 = GAME_REGISTERS(EntityPathSource_CreateForSlot); extern "C" void k3_007B2250(x32::Cpu& c) { k3a_007B2250(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
