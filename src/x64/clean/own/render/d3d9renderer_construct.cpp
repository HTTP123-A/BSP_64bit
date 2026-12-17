// by hand: fix_network, 15.12.2026; the judge: proven
#include "d3d9renderer_construct_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::render_d3d9renderer_construct {
namespace {
// B32410
// to polish: long
D3D9Renderer* D3D9Renderer_Construct(D3D9Renderer* self) {
    exe::RendererBase_Construct(self);
    self->field_0 = game::exe::var::rdata::rdata_D5F0A8;
    self->field_C = game::exe::var::rdata::rdata_D5F0A4;
    self->field_1C = 0;
    self->field_20 = 0;
    self->field_24 = 0;
    self->field_28 = 0;
    self->field_2C = 0;
    self->field_30 = 0;
    exe::RenderCache_Construct(&self->field_34);
    self->field_1970 = 0;
    self->field_1990.address = addressOf(exe::function_CE18C0(0, 32));
    self->field_1994 = 0;
    self->field_1998 = 0;
    self->field_199C = 0;
    self->field_19A0 = 0;
    self->field_19A4 = 0;
    self->field_19A8 = 0;
    self->field_19AC = 0;
    self->field_19B0 = 0;
    self->field_19B4 = 0;
    self->field_19B8 = 0;
    self->field_19C4 = 0;
    self->field_19C8 = 0;
    self->field_19CC = 0;
    auto* object = &self->field_19F4;
    self->field_19D8 = 0;
    self->field_19DC = 0;
    self->field_19E0 = 0;
    self->field_19E4 = 0;
    self->field_19E8 = 0;
    self->field_19EC = 0;
    self->field_19F0 = 0;
    call(imported(game::exe::var::scene::startLock), 0, {object});
    object->field_18 = 0;
    self->field_1A10 = 0;
    self->field_1A14 = 0;
    self->field_1A18 = 3;
    self->field_1A1C = 0;
    self->field_1A20 = 0;
    self->field_1A24 = 0;
    self->field_1A64 = 0;
    self->field_1A68 = 0;
    self->field_1A6C = 0;
    self->field_1A70 = 0;
    self->field_1A60 = game::exe::var::rdata::rdata_D5F060;
    self->field_1A78 = 0;
    self->field_1A7C = 0;
    self->field_1A80 = 0;
    self->field_1A84 = 0;
    self->field_1A74 = game::exe::vtable::D3D9Renderer;
    self->field_1A88 = 0;
    self->field_1A8C = 0;
    self->field_1A90 = 0;
    self->field_1A94 = 0;
    self->field_1A9C = 0;
    self->field_1AA0 = 0;
    self->field_1AA4 = 0;
    self->field_1AA8 = 0;
    self->field_1A98 = game::exe::var::rdata::rdata_D5F074;
    self->field_1AAC = 0;
    self->field_1AB0 = 0;
    self->field_1AB4 = 0;
    self->field_1AB8 = 0;
    self->field_1ABC = 0;
    self->field_1AC0 = 0;
    self->field_1AC4 = 0;
    self->field_1AC8 = 0;
    self->field_1ACC = 0;
    self->field_1AD0 = 0;
    self->field_1AD4 = 0;
    self->field_1AD8 = 0;
    self->field_1ADC = 0;
    self->field_1AE0 = 0;
    self->field_1AE4 = 0;
    self->field_1AE8 = 0;
    self->field_1AEC = 0;
    self->field_1AF0 = 0;
    self->field_1AF4 = 0;
    self->field_1AF8 = 0;
    self->field_1AFC = 0;
    self->field_1B00 = 0;
    self->field_1B04 = 0;
    self->field_1B08 = 0;
    self->field_1B0C = 0;
    self->field_1B10 = 0;
    self->field_1B14 = 0;
    self->field_1B5C = 0;
    self->field_1B60 = 0;
    self->field_1B64 = 0;
    self->field_1B68 = 0;
    self->field_1B6C = 0;
    self->field_1B70 = 0;
    self->field_1B18 = 0;
    self->field_1B1C = 0;
    self->field_1B24 = 0;
    self->field_1B28 = 0;
    self->field_1B2C = 0;
    self->field_1B30 = 0;
    self->field_1B20 = 0;
    self->field_1B40 = 0;
    self->field_1B44 = 0;
    self->field_1B50 = 0;
    self->field_1B34 = 0.0f;
    self->field_1B38 = 0.0f;
    self->field_1B3C = 1.0f;
    self->field_1B4C = 0;
    self->field_1B51 = 0;
    self->field_1B53 = 0;
    self->field_1B54 = 0;
    self->field_1B55 = 0;
    self->field_1B74 = 0;
    exe::RenderFrameCounters_Construct(&self->field_1B78);
    self->field_1CF4 = 0;
    self->field_1CF8 = 0;
    self->field_1CFC = 0;
    self->field_1D00 = 0;
    self->field_1D04 = 0;
    self->field_1D08 = 0;
    self->field_1D0C = 0;
    self->field_1D10 = 0;
    self->field_1D14 = 0;
    self->field_1D18 = 0;
    self->field_1D1C = 0;
    self->field_1D20 = 0;
    exe::RendererWorkerRecord_Construct(&self->field_1D2C);
    self->field_1D84 = 0;
    self->field_1D80 = 1;
    self->field_1D8A = 1;
    self->field_1D8B = 0;
    self->field_1D8C = 0;
    self->field_1D90 = 0;
    self->field_197C = 0;
    self->field_1980 = 0;
    self->field_1984 = 0;
    self->field_1988 = 0;
    g_108D4B8 = 0;
    g_108D4B9 = 0;
    self->field_198C = 0;
    self->field_1974 = 0;
    self->field_1978 = 0;
    self->field_1D24 = 0;
    self->field_1D28 = 0;
    auto* allocate2 = as<RendererLuaOwner>(allocate(1228u));
    if (allocate2) exe::RendererLuaOwner_Construct(allocate2);
    auto* allocate3 = as<ShaderStateDefinitions>(allocate(44u));
    if (allocate3) exe::ShaderStateDefinitions_Initialize(allocate3);
    auto* allocate4 = as<SystemConstants>(allocate(16u));
    if (allocate4) exe::SystemConstants_ConstructRegistry(allocate4);
    exe::D3D9Renderer_EnumerateResolutionPairs(self);
    AdapterIdentifier adapter{};
    callInterface(self->field_1990.get(), 5 /* GetAdapterIdentifier */, {0, 0, &adapter});
    self->field_1D88 = exe::strstr(adapter.description, game::exe::var::text::NVIDIA) != 0;
    self->field_14 = 0;
    exe::D3D9Renderer_GatherCapabilities(self);
    auto* allocate5 = as<RendererControlWorker>(allocate(36u));
    s32 construct{};
    if (!allocate5) {
        construct = 0;
    }
    else {
        construct = exe::RendererControlWorker_Construct(allocate5);
    }
    self->field_1970 = construct;
    self->field_199C = exe::CriticalSection_Create();
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_D3D9Renderer_Construct), "render_d3d9renderer_construct", "D3D9Renderer_Construct", GAME_MEMBER(D3D9Renderer_Construct)},
};
extern "C" const x32::Fn k3a_00B32410 = GAME_MEMBER(D3D9Renderer_Construct); extern "C" void k3_00B32410(x32::Cpu& c) { k3a_00B32410(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
