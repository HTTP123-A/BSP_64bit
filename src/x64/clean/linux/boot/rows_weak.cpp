// rows_weak.cpp - plan L1, bsp_boot_rows: what boot.exe gets from MSVC's /alternatename lines (clean/replace.cpp: ship_wake_none, ...) and
// a Win32 call of the row code, for the Linux boot. Weak: a unit that has the real one wins.
#include <cstddef>
#include <string>
#include <execinfo.h>
namespace x32 {
__attribute__((weak)) void ship_wake_install() {}
__attribute__((weak)) void ai_tactics_install() {}         // aitactics: own/ai/tactics.cpp (rows.mk BOOT_EXTRA)
__attribute__((weak)) void time_compression_install() {}   // own/script/time_compression.cpp (rows.mk BOOT_EXTRA)
__attribute__((weak)) void missile_map_install() {}
__attribute__((weak)) void aam_lock_install() {}
__attribute__((weak)) void hud_readouts_install() {}
__attribute__((weak)) void bomb_sight_install() {}
__attribute__((weak)) void aa_layers_install() {}
__attribute__((weak)) void ceilings_install() {}
__attribute__((weak)) void bomb_dodge_install() {}
__attribute__((weak)) void aa_aids_install() {}
__attribute__((weak)) void torpedo_sight_install() {}
__attribute__((weak)) void airgroup_install() {}           // L20.10: own/planes/airgroup.cpp (rows.mk BOOT_EXTRA); no-op if it does not compile here
__attribute__((weak)) void airgroup_panel_install() {}     // own/menu/airgroup_panel.cpp
__attribute__((weak)) void support_double_click_install() {}   // own/menu/support_double_click.cpp
__attribute__((weak)) void loadout_line_install() {}   // own/menu/loadout_line.cpp
__attribute__((weak)) void screenshot_key_install() {}     // own/menu/screenshot_key.cpp (the screenshot key)
__attribute__((weak)) void lua_scan_install() {}
__attribute__((weak)) void capture_calls_install() {}
__attribute__((weak)) void time_calls_install() {}             // clean/time_calls.cpp: an instrument, not on Linux yet; count_calls.cpp: rows.mk BOOT_EXTRA
__attribute__((weak)) void count_calls_install() {}
__attribute__((weak)) void k3_check() {}
__attribute__((weak)) bool k3_counting = false;                         // clean/count_calls.cpp's K3 call counter (an instrument)
__attribute__((weak)) void k3_count(unsigned) {}
// runtime/paths.cpp (guest path -> real path) is L3's job (plan). Until it lands: the guest's path as it is; the stops of a run name the file.
__attribute__((weak)) std::wstring path_map(const std::wstring& guest, bool) { return guest; }
}
extern "C" __attribute__((weak)) unsigned short RtlCaptureStackBackTrace(uint32_t skip, uint32_t n, void** out, uint32_t* hash) {   // ULONG: 32 bits as on Windows
    void* b[128]; const int k = backtrace(b, 128); uint32_t m = 0;
    for (int i = static_cast<int>(skip) + 1; i < k && m < n; ++i) out[m++] = b[i];
    if (hash) *hash = 0; return static_cast<unsigned short>(m);
}
