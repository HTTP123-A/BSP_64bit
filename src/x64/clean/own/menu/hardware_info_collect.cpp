// by hand: fix_menu, 15.12.2026; the judge: proven
#include "hardware_info_collect_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_hardware_info_collect {
namespace {
// 992640
void HardwareInfo_Collect(HardwareInfo* self) {
    exe::HardwareInfo_DescribeOsVersion(self);
    struct { Object_2 part; u8 rest[20]; } local_{};
    Object_2& local = local_.part;
    call(imported(game::exe::var::import::kernel32_GlobalMemoryStatus), 0, {&local});
    self->field_2C = local.field_8 >> 20;
    if (!exe::Hardware_QueryProcessorInfo(self)) self->field_30 = exe::HardwareInfo_MeasureCpuClock();
    exe::Hardware_QueryDisplayDriverVersion(self);
    g_F8A0E0 = 0;
    g_F8A0E8 = 0;
    exe::function_A4C2A2(game::exe::fn::sound::BSP_HardwareInfo_DirectSoundEnumFirst, self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_HardwareInfo_Collect), "menu_hardware_info_collect", "HardwareInfo_Collect", GAME_MEMBER(HardwareInfo_Collect)},
};
extern "C" const x32::Fn k3a_00992640 = GAME_MEMBER(HardwareInfo_Collect); extern "C" void k3_00992640(x32::Cpu& c) { k3a_00992640(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
