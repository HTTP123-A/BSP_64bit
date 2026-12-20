#include "pass_model.h"
// crit5_1219: MaterialPass_ApplyStateAndDraw (00B43410, hot row, was 0/28 branches): a FAKE RENDERER + DEVICE (fake_renderer.h) and a pass/packet/section/material that follow the
// C++ twin (game/render/render_core/apply_state.cpp), see pass_model.h. Made-up words made every run fault at B24491 (state index 0x06030000 into the renderer's cache) or at the
// texture/shader reads, 0 cases judged.
SETUP(0x00B43410) { const u32 pk = pass_model(self, false); arg(1) = pk; arg(3) = random(2); }
