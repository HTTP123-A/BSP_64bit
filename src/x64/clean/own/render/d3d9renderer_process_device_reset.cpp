// by hand: fix_network, 15.12.2026; the judge: proven
#include "d3d9renderer_process_device_reset_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::render_d3d9renderer_process_device_reset {
namespace {
constexpr s32 kDeviceLost = -2005530520, kDeviceNotReset = -2005530519;   // D3DERR_DEVICELOST, D3DERR_DEVICENOTRESET
// B2ABD0
// to polish: block left with break
void D3D9Renderer_ProcessDeviceReset(D3D9Renderer* self) {
    s32 value{};
    if (g_108D6DC != 0) value = exe::Renderer_EnterOptionalGuard(self);
    const s32 result = call<s32>(imported(game::exe::var::import::kernel32_GetCurrentThreadId), 0);
    if (g_108D4C8 != result) {
        if (g_108D6DC != 0) exe::Renderer_LeaveOptionalGuard(self, value);
        return;
    }
    const s32 global_108D4B9 = g_108D4B9;
    if (g_108D4B8 == 0 && u8(global_108D4B9) == 0) {
        if (g_108D6DC != 0) exe::Renderer_LeaveOptionalGuard(self, value);
        return;
    }
    s32 result2{};
    do {
        if (u8(global_108D4B9) == 0) {
            result2 = 0;
        }
        else {
            result2 = callInterface<s32>(self->field_1A10.get(), 3, {});
            if (result2 == kDeviceLost) {
                const u32 value2 = g_108D4C4 + 1;
                g_108D4C4 = value2;
                self->field_1D8A = 1;
                if (value2 <= 10u) {
                    if (g_108D6DC != 0) exe::Renderer_LeaveOptionalGuard(self, value);
                    return;
                }
                auto* platform = g_109CF04.get();
                if (platform->field_41 == 0) {
                    if (g_108D6DC != 0) exe::Renderer_LeaveOptionalGuard(self, value);
                    return;
                }
                const s32 result3 = call<s32>(imported(game::exe::var::import::user32_GetFocus), 0);
                if (result3 != platform->field_30) {
                    if (g_108D6DC != 0) exe::Renderer_LeaveOptionalGuard(self, value);
                    return;
                }
                g_108D4C4 = 0u;
                exe::D3D9Renderer_RecreateDevice(self);
                if (g_108D6DC != 0) exe::Renderer_LeaveOptionalGuard(self, value);
                return;
            }
            if (result2 == kDeviceNotReset) break;
        }
        if (g_108D4B8 == 0) {
            if (g_108D6DC != 0) exe::Renderer_LeaveOptionalGuard(self, value);
            return;
        }
    } while (false);
    auto* platform2 = g_109CF04.get();
    if (platform2->field_41 == 0) {
        if (g_108D6DC != 0) exe::Renderer_LeaveOptionalGuard(self, value);
        return;
    }
    const s32 result4 = call<s32>(imported(game::exe::var::import::user32_GetFocus), 0);
    if (result4 != platform2->field_30) {
        if (g_108D6DC != 0) exe::Renderer_LeaveOptionalGuard(self, value);
        return;
    }
    do {
        const s32 global_CE2230 = g_CE2230;
        if (result2 == kDeviceNotReset || result2 == 0) {
            self->field_1D8A = 1;
            call(u32(global_CE2230), 0, {100});
            exe::D3D9Renderer_ReleaseDynamicBuffersForReset(self);
            exe::D3D9Renderer_ReleaseResourcesForReset(self);
            call(u32(global_CE2230), 0, {100});
            self->field_1A44 = exe::Platform_GetWindow_Provisional(g_109CF04);
            if (callInterface<s32>(self->field_1A10.get(), 16, {&self->field_1A28}) == 0) {
                self->field_1D8A = 0;
                self->field_1D90 = 2;
                exe::D3D9Renderer_RestoreResourcesAfterReset(self);
                exe::D3D9Renderer_RestoreDynamicBuffers(self);
                exe::D3D9Renderer_SetRenderStateCached(self, 161, self->field_1A38 != 0);
                exe::D3D9Renderer_InitializeDefaultStates(self);
                callVirtual(self, 60 /* SetGammaRamp */, {self->field_196C});
                g_108D4B8 = 0;
                g_108D4B9 = 0;
                call(u32(global_CE2230), 0, {100});
                break;
            }
        }
        if (!exe::Platform_IsActiveAndFocused(g_109CF04)) {
            call(u32(global_CE2230), 0, {100});
        }
        else {
            exe::D3D9Renderer_RecreateDevice(self);
            call(u32(global_CE2230), 0, {100});
        }
    } while (false);
    if (g_108D6DC != 0) exe::Renderer_LeaveOptionalGuard(self, value);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::checkCard), "render_d3d9renderer_process_device_reset", "D3D9Renderer_ProcessDeviceReset", GAME_MEMBER(D3D9Renderer_ProcessDeviceReset)},
};
extern "C" const x32::Fn k3a_00B2ABD0 = GAME_MEMBER(D3D9Renderer_ProcessDeviceReset); extern "C" void k3_00B2ABD0(x32::Cpu& c) { k3a_00B2ABD0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
