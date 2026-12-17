// by hand: fix_rest, 15.12.2026; the judge: proven
#include "function_acb550_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_function_acb550 {
namespace {
// ACB550
void function_ACB550(Object_1* self, u32, Object_2* object, u32 arg3, Object_3* object2) {
    Object_4 local{};
    local.field_0 = object2->field_0;
    exe::STL_PointerVector_CopyConstruct(&local.field_4, &object2->field_4);
    auto* child_4 = self->field_4.get();
    u32 value{};
    if (!child_4) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_C - s32(addressOf(child_4))) / 20;
        value = value2;
    }
    if (arg3 != 0u) {
        s32 value3{};
        if (!child_4) {
            value3 = 0;
        }
        else {
            const s32 value4 = s32(self->field_8.address - addressOf(child_4)) / 20;
            value3 = value4;
        }
        if (u32(s32(maxItems(20)) - value3) < arg3) exe::function_ACA6C0();
        s32 value5{};
        if (!child_4) {
            value5 = 0;
        }
        else {
            const s32 value6 = s32(self->field_8.address - addressOf(child_4)) / 20;
            value5 = value6;
        }
        if (value >= u32(value5 + s32(arg3))) {
            auto* child_8 = self->field_8.get();
            const u32 value7 = s32(addressOf(child_8) - addressOf(object)) / 20;
            if (value7 >= arg3) {
                const s32 value8 = arg3 * 20;
                Object_2* object3 = pointer<Object_2>(s32(addressOf(child_8)) - value8);
                self->field_8.address = addressOf(exe::function_ACB520(self, object3, child_8, child_8));
                exe::function_ACB200(object, object3, child_8);
                Object_2* object4 = pointer<Object_2>(value8 + s32(addressOf(object)));
                for (; object != object4; object = advance(object, 20)) {
                    object->field_0 = local.field_0;
                    exe::function_ACA7E0(&object->field_4, &local.field_4);
                }
            }
            else {
                const s32 value9 = arg3 * 20;
                exe::function_ACB520(self, object, child_8, value9 + s32(addressOf(object)));
                auto* child_82 = self->field_8.get();
                const s32 value10 = s32(addressOf(child_82) - addressOf(object)) / 20;
                exe::function_ACB380(self, child_82, s32(arg3) - value10, &local);
                self->field_8.address = addressOf(advance(self->field_8.get(), value9));
                Object_2* object5 = pointer<Object_2>(s32(self->field_8.address) - value9);
                for (; object != object5; object = advance(object, 20)) {
                    object->field_0 = local.field_0;
                    exe::function_ACA7E0(&object->field_4, &local.field_4);
                }
            }
        }
        else {
            const s32 value11 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(20)) - value11) >= value ? pointer<Bad_alloc_std>(s32(value) + value11) : nullptr;
            s32 value12{};
            if (!child_4) {
                value12 = 0;
            }
            else {
                const s32 value13 = s32(self->field_8.address - addressOf(child_4)) / 20;
                value12 = value13;
            }
            if (addressOf(bad_alloc_std) < u32(value12 + s32(arg3))) {
                bad_alloc_std = pointer<Bad_alloc_std>(exe::function_AC9050(self) + s32(arg3));
            }
            auto* result = exe::function_AC92C0(bad_alloc_std);
            auto* result2 = exe::function_ACB380(self, exe::function_ACACA0(self->field_4, object, result, self, result, 0), arg3, &local);
            exe::function_ACACA0(object, self->field_8, result2, self, result2, 0);
            auto* child_42 = self->field_4.get();
            s32 value14{};
            if (!child_42) {
                value14 = 0;
            }
            else {
                const s32 value15 = s32(self->field_8.address - addressOf(child_42)) / 20;
                value14 = value15;
            }
            const s32 value16 = s32(arg3) + value14;
            if (child_42) {
                exe::STL_DwordVectorRecordRange_Destroy(child_42, self->field_8, self, result2);
                exe::free(self->field_4);
            }
            self->field_C = addressOf(advance(result, s32(addressOf(bad_alloc_std)) * 20));
            self->field_8.address = addressOf(advance(result, value16 * 20));
            self->field_4.address = addressOf(result);
        }
    }
    const s32 value_8 = local.field_8;
    if (value_8 != 0) exe::free(value_8);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::fn_ACB550), "menu_function_acb550", "function_ACB550", GAME_MEMBER(function_ACB550)},
};
extern "C" const x32::Fn k3a_00ACB550 = GAME_MEMBER(function_ACB550); extern "C" void k3_00ACB550(x32::Cpu& c) { k3a_00ACB550(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
