// by hand: like, 15.12.2026; the judge: proven
#include "native_system_constants_resize_records_provision_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::render_native_system_constants_resize_records_provision {
namespace {
// B38490
void NativeSystemConstants_ResizeRecords_Provisional(Object_1* self, s32 arg1) {
    if (arg1 > self->field_8) exe::NativeSystemConstants_ReserveRecords_Provisional(self, arg1);
    for (s32 i = self->field_4; i < arg1; ++i) {
        const s32 value = i * 32 + self->field_0;
        if (value != 0) exe::NativeShaderConstantRecord_DefaultConstruct_Provisional(value);
    }
    while (arg1 < self->field_4) {
        --self->field_4;
        String* string = pointer<String>(self->field_4 * 32 + self->field_0 + 20);
        string->destroy();
    }
    self->field_4 = arg1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_NativeShaderConstantArray_Resize_Provisional), "render_native_system_constants_resize_records_provision", "NativeSystemConstants_ResizeRecords_Provisional", GAME_MEMBER(NativeSystemConstants_ResizeRecords_Provisional)},
};
extern "C" const x32::Fn k3a_00B38490 = GAME_MEMBER(NativeSystemConstants_ResizeRecords_Provisional); extern "C" void k3_00B38490(x32::Cpu& c) { k3a_00B38490(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
