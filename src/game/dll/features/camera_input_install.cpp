#include "../ultra.h"
#include "cam_sites.h"
#include "../../modules/lift_lab/bsp_lift_lab.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace ultra::camlift { void Install(); }

namespace ultra::camport {
extern volatile long cam_checks;   // cam_game32.cpp (k_lift_entry_cost 12/12)
namespace {
struct Guard { int id; uint32_t address; size_t length; uint8_t bytes[16]; bool seh; bool lua_group; };
const Guard guards[] = {
#include "cam_hooks.inc"
};
// 13/12 (cam_ui_unlock_1213): skipped sites with a hookable entry (gen_cam_hooks.py). Installed only when the lift lab lists the
// address (tools/lift_lab/*_lift*.txt -> lift_lab_passed.inc, [lift_lab] passed=1, or lift_lab.txt); id -1 ends the list.
const Guard lab_guards[] = {
#include "cam_lab_hooks.inc"
    {-1, 0u, 0, {}, false, false}};

bool listed(const char* list, uint32_t address) {
    while (*list) {
        list += strspn(list, " ,\t");
        if (!*list) break;
        const size_t length = strcspn(list, " ,\t");
        char* end;
        unsigned long value = strtoul(list, &end, 16);
        if (end == list + length && value == address) return true;
        list += length;
    }
    return false;
}

void report(CompStats& stats) {
    int used = 0;
    for (volatile long& counter : calls) {
        unsigned long count = static_cast<unsigned long>(InterlockedCompareExchange(&counter, 0, 0));
        stats.calls += count;
        used += count != 0;
    }
    stats.mode = "replace";
    Log("BSPCHECK camport_calls=%lld camport_used=%d", stats.calls, used);
}
}  // namespace

void Install() {
    camlift::Install();
    if (!IniInt("camera_input", "replace", 0)) return;
    // k_lift_entry_cost 12/12 (CHUA THU trong game): plain counter adds unless [hook] lift_checks=1 / [camera_input] checks=1
    cam_checks = (IniInt("hook", "lift_checks", 0) != 0 || IniInt("camera_input", "checks", 0) != 0) ? 1 : 0;
    const bool allow_seh = IniInt("camera_input", "seh", 0) == 1;
    const bool allow_lua = allow_seh && IniInt("camera_input", "lua_group", 0) == 1;
    char only[2048], skip[2048];
    IniString("camera_input", "only", "", only, sizeof only);
    IniString("camera_input", "skip", "", skip, sizeof skip);
    int installed = 0, failed = 0, lab = 0;
    auto install = [&](const Guard& guard, const char* kind) {
        if ((guard.seh && !allow_seh) || (guard.lua_group && !allow_lua && !::liftlab::Force(guard.address))) return false;
        const Site& site = sites[guard.id];
        if ((*only && !listed(only, site.address)) || listed(skip, site.address)) return false;
        char label[96];
        snprintf(label, sizeof label, "camera_input%s %s", kind, site.name);
        if (site.address == guard.address &&
            HookJmpCounted(label, site.address, guard.bytes, guard.length, site.entry, &calls[guard.id])) { ++installed; return true; }
        ++failed;
        return false;
    };
    for (const Guard& guard : guards) install(guard, "");
    for (const Guard& guard : lab_guards)
        if (guard.id >= 0 && ::liftlab::Has(guard.address) && install(guard, " LAB")) ++lab;
    Log("camera_input: %d installed (%d of them lift lab), %d failed", installed, lab, failed);
    CompRegister("camport", "replace", &report);
}
}  // namespace ultra::camport
