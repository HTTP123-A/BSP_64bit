// scene_rain_test.cpp - the rain of a scene (weather_fx_packet.h g_sceneRain, sent to the sea as rings) ends with the scene: a dry one after a rainy one.
#include "guest_test.h"
#include "../../own/generated_scene/xscene7fd1c0e_01.cpp"
#include "../../../renderer/src/host_dx11/weather_fx_packet.h"
static void applyPreset(bool rains) {
    const u32 atmosphere = block(0x3C), preset = block(0x300);
    x32::m8(preset + 0x60) = rains;
    stub(::game::exe::fn::effects::BSP_RainEmitter_Build, [](Cpu& c) { weatherfx::g_sceneRain = weatherfx::sceneRain(700.0f); answer(c, block(16)); });
    Cpu& c = *x32::cur();
    c.esp -= 8; word(c.esp + 4) = preset; c.ecx = atmosphere;
    x32::call(c, 0x865900);
}
TEST("a dry scene after a rainy one has no rain on the sea") {
    applyPreset(true);
    CHECK(weatherfx::g_sceneRain > 0.5f);                                 // its own rain stays
    applyPreset(false);
    CHECK(weatherfx::g_sceneRain == 0.0f);
}
