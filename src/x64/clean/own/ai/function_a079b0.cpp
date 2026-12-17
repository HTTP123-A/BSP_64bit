// by hand: fix_network, 15.12.2026; the judge: proven
#include "function_a079b0_calls.h"

namespace game::ai_function_a079b0 {
namespace {
// A079B0
void* function_A079B0(Object_1* self, Object_2* key) {
    auto* result = exe::function_A00370(self, key);
    if (result != self->field_4.get()) {
        const u32 value_0 = key->field_0;
        const u32 value_C = result->field_C;
        if (value_0 >= value_C) {
            if (value_0 > value_C) return &result->field_1C;
            const s32 value_4 = key->field_4;
            const s32 value_10 = result->field_10;
            if (value_4 >= value_10) {
                if (value_4 > value_10) return &result->field_1C;
                const u32 value_8 = key->field_8;
                const u32 value_14 = result->field_14;
                if (value_8 >= value_14 && (value_8 > value_14 || key->field_C >= result->field_18)) return &result->field_1C;
            }
        }
    }
    const u32 value_82 = key->field_8;
    const u32 value_02 = key->field_0;
    Object_3 local2{};
    local2.field_4 = key->field_4;
    local2.field_8 = value_82;
    local2.field_0 = value_02;
    local2.field_C = key->field_C;
    local2.field_10 = 0.0f;
    u32 local[2]{};
    auto* result2 = exe::function_A063A0(self, local, self, result, &local2);
    self = result2->field_0.get();
    result = result2->field_4.get();
    return &result->field_1C;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::function_A079B0), "ai_function_a079b0", "function_A079B0", GAME_MEMBER(function_A079B0)},
};
const bool installed = install(rows);
}  // namespace
}
