// by hand: fix_network, 15.12.2026; the judge: proven
#include "ha063a0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ha063a0 {
namespace {
// A063A0
Object_2* function_A063A0(Length_error_std* self, Object_2* object, s32 arg2, Object_3* object2, void* to) {
    Object_5& local2 = argumentObject<Object_5>(2);
    if (self->field_8 == 0) {
        exe::function_A050A0(self, object, 1, self->field_4, local2.field_8);
        return object;
    }
    auto* child_0 = self->field_4->field_0.get();
    const s32 value_0 = local2.field_0;
    auto* child_4 = local2.field_4.get();
    struct { Object_4 part; u8 rest[1]; } local_{};
    Object_4& local = local_.part;
    void* child_8{};
    if (child_4 == child_0) {
        child_8 = local2.field_8.get();
        if (exe::AiKey4_Less(child_8, &child_4->field_C)) {
            exe::function_A050A0(self, object, 1, child_4, child_8);
            return object;
        }
    }
    else {
        auto* child_42 = self->field_4.get();
        child_8 = local2.field_8.get();
        if (child_4 == child_42) {
            auto* child_82 = self->field_4->field_8.get();
            if (exe::AiKey4_Less(&child_82->field_C, child_8)) {
                exe::function_A050A0(self, object, 0, child_82, child_8);
                return object;
            }
        }
        else {
            if (exe::AiKey4_Less(child_8, &child_4->field_C)) {
                local2.field_0 = value_0;
                local2.field_4.address = addressOf(child_4);
                exe::function_9FF140(&local2);
                if (exe::AiKey4_Less(&local2.field_4->field_C, child_8)) {
                    auto* child_43 = local2.field_4.get();
                    if (child_43->field_8->field_21 == 0) {
                        exe::function_A050A0(self, object, 1, child_4, child_8);
                        return object;
                    }
                    exe::function_A050A0(self, object, 0, child_43, child_8);
                    return object;
                }
            }
            if (exe::AiKey4_Less(&child_4->field_C, child_8)) {
                auto* child_44 = self->field_4.get();
                local2.field_0 = value_0;
                local2.field_4.address = addressOf(child_4);
                local.field_4.address = addressOf(child_44);
                local.length_error_std_0.address = addressOf(self);
                exe::function_9FEF90(&local2);
                const bool result = exe::function_9FEC90(&local2, &local);
                auto* child_45 = local2.field_4.get();
                if (result || exe::AiKey4_Less(child_8, &child_45->field_C)) {
                    if (child_4->field_8->field_21 == 0) {
                        exe::function_A050A0(self, object, 1, child_45, child_8);
                        return object;
                    }
                    exe::function_A050A0(self, object, 0, child_4, child_8);
                    return object;
                }
            }
        }
    }
    auto* result2 = exe::function_A05870(self, &local, child_8);
    object->field_0 = result2->field_0;
    object->field_4 = result2->field_4;
    return object;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::AI::fn_A063A0), "auto_ai", "function_A063A0", GAME_MEMBER(function_A063A0)},
};
extern "C" const x32::Fn k3a_00A063A0 = GAME_MEMBER(function_A063A0); extern "C" void k3_00A063A0(x32::Cpu& c) { k3a_00A063A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
