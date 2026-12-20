// by hand: fix_menu, 15.12.2026; the judge: weak
#include "h992180_calls.h"
#include "own/auto/checked_iterators.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h992180 {
namespace {
// 992180
bool Hardware_QueryProcessorInfo(Hardware* self) {
    u32 key{};
    if (call<s32>(imported(kImport_RegOpenKeyExA), 0, {kLocalMachine, kText_HARDWARE_DESCRIPTION_System_CentralProce, 0, 0x20019, &key}) != 0) return false;
    u32 type{};
    u32 speed[2]{};
    u32 size = sizeof(speed);
    if (call<s32>(imported(kImport_RegQueryValueExA), 0, {key, kText_MHz, 0, &type, speed, &size}) != 0) {
        call(imported(kImport_RegCloseKey), 0, {key});
        return false;
    }
    size = 0;
    call(imported(kImport_RegQueryValueExA), 0, {key, kText_ProcessorNameString, 0, &type, 0, &size});
    if (size == 0) return false;
    const u8 zero = 0;
    CharVector name{};
    exe::function_991910(&name, size, &zero);
    checked::checkIndex<1>(&name, 0);
    const bool known = call<s32>(imported(kImport_RegQueryValueExA), 0, {key, kText_ProcessorNameString, 0, &type, name.first, &size}) == 0;
    exe::sprintf(self->processorName, kText_s, name.first);
    call(imported(kImport_RegCloseKey), 0, {key});
    if (known) {
        self->processorSpeed = speed[0];
        if (exe::strstr(name.first, kText_AMD_Athlon_tm_64) != 0) {
            self->processorSpeed = u32(int64_t(double(self->processorSpeed) * 1.5));          // it does more in a cycle than its rivals
        }
    }
    exe::function_54AA40(&name);
    return known;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_Hardware_QueryProcessorInfo), "auto_menu", "Hardware_QueryProcessorInfo", GAME_MEMBER(Hardware_QueryProcessorInfo)},
};
extern "C" const x32::Fn k3a_00992180 = GAME_MEMBER(Hardware_QueryProcessorInfo); extern "C" void k3_00992180(x32::Cpu& c) { k3a_00992180(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
