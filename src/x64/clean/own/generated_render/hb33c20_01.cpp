// by hand: read line by line against the exe, the judge cannot show it (15.12.2026)
#include "hb33c20_calls.h"

namespace game::hb33c20 {
namespace {
// B33C20
void RendererControlWorker_Thread(Object_1* object) {
    Object_2 local{};
    callVirtual(object->field_C.get(), 2);
    if (object->field_5 == 0) {
        const s32 global_CE2230 = g_CE2230;
        const s32 global_CE2144 = g_CE2144;
        float x{};
        s32 value_1C{};
        float x3{};
        do {
            while (object->field_4 != 0) {
                callVirtual(g_1090AB0.get(), 8, {&local});
                x3 = float(double(std::int64_t(local.field_0)) / double(std::int64_t(local.field_8))) * 1e+03f;
                x = x3 - g_108D6E4;
                if (!(x > 0.0f)) x = -0.0f - x;
                if (x > 1000.0 / double(u32(object->field_18))) {
                    g_108D6E4 = x3;
                    value_1C = object->field_1C;
                    if (value_1C != 0) call(u32(value_1C), object->field_20);
                    while (exe::D3D9Renderer_IsDeviceLifecycleBusy(g_F8D394)) call(u32(global_CE2230), 0, {10});
                    if (!exe::D3D9Renderer_IsDeviceLifecycleBusy(g_F8D394)) {
                        callVirtual(g_F8D394.get(), 3 /* BeginFrame */);
                        callVirtual(g_F8D394.get(), 5 /* EndFrameDefault */);
                    }
                }
                else {
                    call(u32(global_CE2144), 0);
                }
            }
            callVirtual(object->field_10.get(), 1);
            callVirtual(object->field_C.get(), 2);
        } while (object->field_5 == 0);
    }
    call(imported(kImport_ExitThread), 0, {0});
    return;
}

// ---- functions whose arguments come in registers
void enter_B33C20(Cpu& c) { enterPrivate(c, 0, [&] { return RendererControlWorker_Thread(incomingArgument<Object_1*>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::render::BSP_RendererControlWorker_Thread), "auto_render", "RendererControlWorker_Thread", enter_B33C20},
};
const bool installed = install(rows);
}  // namespace
}
