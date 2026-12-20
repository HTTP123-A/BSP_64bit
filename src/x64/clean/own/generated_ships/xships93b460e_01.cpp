// xships93b460e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships93b460e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships93b460e {
namespace {
// 93B460
void function_93B460(Object_1* object, Object_1* object2, Object_1* object3) {
    exe::named_row_copy_backward(object, object2, object3);
}

// 93B4F0
Object_1* function_93B4F0(Object_2* self, Object_1* object, u32 arg2, Object_3* object2) {
    exe::named_row_uninit_fill_n(object, arg2, object2, self, object2, addressOf(self) & 0xFFFFFF00u);
    return advance(object, s32(arg2) * 16);
}

// 93B5C0
Object_1* function_93B5C0(Object_2* self, Object_1* object, Object_2* object2, Object_1* object3, Object_2* object4, Object_1* object5) {
    checked::checkIteratorOwner(addressOf(object2), addressOf(object4));
    if (object3 != object5) {
        auto* result = exe::function_93B1C0(object5, self->field_8, object3);
        exe::function_93B300(result, self->field_8, self, object);
        self->field_8.address = addressOf(result);
    }
    object->field_0.address = addressOf(object2);
    object->field_4.address = addressOf(object3);
    return object;
}

// 93B690
// to polish: 5 places without a name
void insert_n_named_row(Object_2* self, u32, Object_1* object, u32 arg3, Object_5* object2) {
    struct { Object_3 part; u8 rest[4]; } local_{};
    Object_3& local = local_.part;
    local.field_14.address = addressOf(self);
    exe::named_row_copy_construct(&local, object2);
    auto* child_4 = self->field_4.get();
    const u32 value = child_4 ? u32(s32(self->field_C.address - addressOf(child_4)) >> 4) : 0u;
    if (arg3 != 0u) {
        const s32 value2 = !child_4 ? 0 : s32(self->field_8.address - addressOf(child_4)) >> 4;
        if (u32(s32(maxItems(16)) - value2) < arg3) exe::function_93B150();
        const s32 value3 = child_4 ? s32(self->field_8.address - addressOf(child_4)) >> 4 : 0;
        if (value >= u32(value3 + s32(arg3))) {
            auto* child_8 = self->field_8.get();
            local.field_10.address = addressOf(child_8);
            if (u32(s32(addressOf(child_8) - addressOf(object)) >> 4) >= arg3) {
                const s32 value4 = arg3 * 16;
                Object_1* object3 = pointer<Object_1>(s32(addressOf(child_8)) - value4);
                self->field_8.address = addressOf(exe::function_93B620(self, object3, child_8, child_8));
                exe::function_93B460(object, object3, local.field_10);
                exe::named_row_fill(object, advance(object, value4), &local);
            }
            else {
                const s32 value5 = arg3 * 16;
                exe::function_93B620(self, object, child_8, advance(object, value5));
                auto* child_82 = self->field_8.get();
                exe::function_93B4F0(self, child_82, s32(arg3) - (s32(addressOf(child_82) - addressOf(object)) >> 4), &local);
                self->field_8.address = addressOf(advance(self->field_8.get(), value5));
                exe::named_row_fill(object, s32(self->field_8.address) - value5, &local);
            }
        }
        else {
            const s32 value6 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(16)) - value6) >= value ? pointer<Bad_alloc_std>(s32(value) + value6) : nullptr;
            const s32 value7 = child_4 ? s32(self->field_8.address - addressOf(child_4)) >> 4 : 0;
            if (addressOf(bad_alloc_std) < u32(value7 + s32(arg3))) {
                const s32 value8 = child_4 ? s32(self->field_8.address - addressOf(child_4)) >> 4 : 0;
                bad_alloc_std = pointer<Bad_alloc_std>(value8 + s32(arg3));
            }
            auto* result = exe::function_93A1C0(bad_alloc_std);
            auto* child_42 = self->field_4.get();
            part<u8>(local.field_10, 0) = 0;
            auto* result2 = exe::function_93B4F0(self, exe::named_row_uninit_copy(child_42, object, result, self, result, local.field_10), arg3, &local);
            auto* child_83 = self->field_8.get();
            part<u8>(local.field_10, 0) = 0;
            exe::named_row_uninit_copy(object, child_83, result2, self, result2, local.field_10);
            auto* child_43 = self->field_4.get();
            const s32 value9 = child_43 ? s32(self->field_8.address - addressOf(child_43)) >> 4 : 0;
            const s32 value10 = s32(arg3) + value9;
            if (child_43) {
                exe::function_93B300(child_43, self->field_8, self, result2);
                exe::free(self->field_4);
            }
            self->field_C.address = addressOf(advance(result, s32(addressOf(bad_alloc_std)) * 16));
            self->field_8.address = addressOf(advance(result, value10 * 16));
            self->field_4.address = addressOf(result);
        }
    }
    local.field_4.destroy();
}

// 93BA80
void function_93BA80(Object_2* self, u32 arg1, s32 arg2, s32 arg3, char* to, s32 arg5) {
    Object_5& local2 = argumentObject<Object_5>(2);
    auto* child_4 = self->field_4.get();
    const u32 value = child_4 ? u32(s32(self->field_8.address - addressOf(child_4)) >> 4) : 0u;
    if (value >= arg1) {
        if (child_4) {
            auto* child_8 = self->field_8.get();
            if (arg1 < u32(s32(addressOf(child_8) - addressOf(child_4)) >> 4)) {
                checked::checkIteratorRange(addressOf(child_4), addressOf(child_8));
                auto* child_42 = self->field_4.get();
                checked::checkIteratorRange(addressOf(child_42), at<u32>(self, 8));
                auto* object = advance(child_42, s32(arg1 * 16));
                Object_1 local{};
                local.field_4.address = addressOf(child_42);
                checked::checkIteratorPoint(self, addressOf(object));
                exe::function_93B5C0(self, &local, self, object, self, child_8);
            }
        }
    }
    else {
        const s32 value2 = !child_4 ? 0 : s32(self->field_8.address - addressOf(child_4)) >> 4;
        auto* child_82 = self->field_8.get();
        checked::checkIteratorRange(addressOf(child_4), addressOf(child_82));
        exe::insert_n_named_row(self, self, child_82, s32(arg1) - value2, &local2);
    }
    local2.field_4.destroy();
}

// 951FB0
void UnitGameObject_OnKilledClearSceneHandle(Battleship* self) {
    self->field_4A4 = 0;
    exe::MissionEntity_OnKilledPlayerUnit(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::fn_93B460), "auto_ships", "function_93B460", GAME_CDECL(function_93B460)},
    {EXE_ROW(fn::ships::fn_93B4F0), "auto_ships", "function_93B4F0", GAME_MEMBER(function_93B4F0)},
    {EXE_ROW(fn::ships::fn_93B5C0), "auto_ships", "function_93B5C0", GAME_MEMBER(function_93B5C0)},
    {EXE_ROW(fn::other::insert_n_named_row_0093b690), "auto_ships", "insert_n_named_row", GAME_MEMBER(insert_n_named_row)},
    {EXE_ROW(fn::ships::function_93BA80), "auto_ships", "function_93BA80", GAME_MEMBER(function_93BA80)},
    {EXE_ROW(fn::units::sceneHandleGone), "auto_ships", "UnitGameObject_OnKilledClearSceneHandle", GAME_MEMBER(UnitGameObject_OnKilledClearSceneHandle)},
};
extern "C" const x32::Fn k3a_0093B460 = GAME_CDECL(function_93B460); extern "C" void k3_0093B460(x32::Cpu& c) { k3a_0093B460(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0093B4F0 = GAME_MEMBER(function_93B4F0); extern "C" void k3_0093B4F0(x32::Cpu& c) { k3a_0093B4F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0093B5C0 = GAME_MEMBER(function_93B5C0); extern "C" void k3_0093B5C0(x32::Cpu& c) { k3a_0093B5C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0093B690 = GAME_MEMBER(insert_n_named_row); extern "C" void k3_0093B690(x32::Cpu& c) { k3a_0093B690(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00951FB0 = GAME_MEMBER(UnitGameObject_OnKilledClearSceneHandle); extern "C" void k3_00951FB0(x32::Cpu& c) { k3a_00951FB0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
