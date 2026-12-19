// gui_rows.h - one row per readable C++ function: its adapter f(Cpu&) with the registers the game's callers expect back (gui_gen.py writes the rows)
#pragma once
#pragma init_seg(".CRT$XCV")     // these rows register after the older ports of the same addresses (audio_port ...): the newest counts
namespace x32 {
// ecx and edx come back as at entry from every adapter; eax (functions without a result) and xmm registers only where a caller reads them
template <Conv CC, auto F, int EAX, u32 XMM> void gui_entry(Cpu& c) {
    const u32 eax = c.eax;
    if constexpr (XMM != 0) {
        const auto saved = [&] { std::array<Xmm, 8> x; for (int i = 0; i < 8; ++i) x[i] = c.x[i]; return x; }();
        FnT<decltype(F)>::template adapt<CC, F>(c);
        for (int i = 0; i < 8; ++i) if (XMM >> i & 1) c.x[i] = saved[i];
    } else FnT<decltype(F)>::template adapt<CC, F>(c);
    if constexpr (EAX != 0) c.eax = eax;
}
struct GuiRow { u32 va; Fn fn; const char* name; u32 pop; };
#define X64_GUI_ROW(VA, CC, F, NAME, EAX, XMM) {VA, &x32::gui_entry<x32::CC, &F, EAX, XMM>, NAME, x32::CC == x32::CC_CDECL ? 0u : x32::FnT<decltype(&F)>::stack_bytes<x32::CC>()}
inline void gui_pops(const GuiRow* rows, size_t n) { if (FILE* f = getenv("GUI_POPS") ? fopen(getenv("GUI_POPS"), "a") : nullptr) { for (size_t i = 0; i < n; ++i) fprintf(f, "%06X\t%u\t%s\n", rows[i].va, rows[i].pop, rows[i].name); fclose(f); } }      // tests\gui_pops.py
inline bool gui_register(const char* module, const GuiRow* rows, size_t n) { gui_pops(rows, n); 
    const bool first = !strcmp(module, "weapon_cpp");                          // before the older weapon / guns hooks, which register later than any row here
    for (size_t i = 0; i < n; ++i) if (first) rep_own(new Rep(rows[i].va, module, rows[i].name, rows[i].fn)); else reg_fn(module, rows[i].va, rows[i].fn, rows[i].name);
    return true;
}
}
