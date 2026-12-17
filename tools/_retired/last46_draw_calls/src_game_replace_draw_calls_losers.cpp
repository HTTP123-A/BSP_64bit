// Retired 17/12 (lane E, one-path rule) from src/game/replace/draw_calls.cpp: the draw_calls texts at B21C20 BindPixelShader, B21D10 BindVertexShader,
// B24A40 SetStreamFrequency (and shader(), used only by the first two). render_states (own/render/batches.cpp) runs there and is equal on the judge.
void shader(Cpu& c, HRESULT (*set)(gfx::Dev*, gfx::Shader*), u32 slot, u32 calls) {   // the cache compares the Direct3D shader at +8, not the wrapper
    const u32 self = c.ecx, s = A(0); c.esp += 8; Guard g(c, self); const u32 old = m32(self + slot); if (old && s && m32(old + 8) == m32(s + 8)) return; m32(self + slot) = s; if (!s && !old) return;
    { gfx::Lock l; set(device_at(m32(self + 0x1A10)), host<gfx::Shader>(s ? m32(s + 8) : 0)); } m32(self + calls) += 1;
}
REPLACE(0x00B21C20, draw_calls, BindPixelShader) { shader(c, gfx::set_ps, 0x176C, 0x1BBC); }
REPLACE(0x00B21D10, draw_calls, BindVertexShader) { shader(c, gfx::set_vs, 0x1770, 0x1BC0); }
REPLACE(0x00B24A40, draw_calls, SetStreamFrequency) {
    const u32 self = c.ecx, i = A(0), v = A(1); c.esp += 12; Guard g(c, self); u32& old = m32(self + 0x1780 + 16 * i); if (old == v) return; old = v; gfx::Lock l; gfx::freq(device_at(m32(self + 0x1A10)), i, v);
}
