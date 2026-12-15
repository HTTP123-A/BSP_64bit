// by hand: fix_menu, 15.12.2026; the judge: proven
#include "h992640_calls.h"

namespace game::h992640 {
namespace {
// 992640
void HardwareInfo_Collect(HardwareInfo* self) {
    exe::HardwareInfo_DescribeOsVersion(self);
    struct { Object_2 part; u8 rest[20]; } local_{};
    Object_2& local = local_.part;
    call(imported(kImport_GlobalMemoryStatus), 0, {&local});
    self->field_2C = local.field_8 >> 20;
    if (!exe::Hardware_QueryProcessorInfo(self)) self->field_30 = exe::HardwareInfo_MeasureCpuClock();
    exe::Hardware_QueryDisplayDriverVersion(self);
    g_F8A0E0 = 0;
    g_F8A0E8 = 0;
    exe::function_A4C2A2(kFunction_HardwareInfo_DirectSoundEnumFirst, self);
}

x32::Rep rows[] = {
    {0x992640, "auto_menu", "HardwareInfo_Collect", GAME_MEMBER(HardwareInfo_Collect)},
};
const bool installed = install(rows);
}  // namespace
}
