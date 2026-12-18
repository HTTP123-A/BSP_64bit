#include "../ultra.h"
#include "../../modules/lift_lab/bsp_lift_lab.h"
#include <cstdlib>
#include <cstring>

namespace ultra::aiplanner {
bool InstallSite(unsigned, uint32_t, const uint8_t*, size_t, unsigned);
void Report(CompStats&);

namespace {
struct Guard { unsigned id; uint32_t va; bool seh; size_t len; uint8_t bytes[16]; };
constexpr Guard guards[] = {
#include "ai_hooks.inc"
    {48, 0x00960050, 0, 8, {0x56, 0x8B, 0xF1, 0xE8, 0xF8, 0x8F, 0xDE, 0xFF}}, // ax lab BSP_VehicleClass_ConstructDummyTarget
    {28, 0x00A03510, 1, 6, {0x64, 0xA1, 0x00, 0x00, 0x00, 0x00}}, // ax lab BSP_Ai_UnitCaptureWeight
};

bool listed(const char* list, uint32_t va) {
    while (*list) {
        list += strspn(list, " ,\t");
        const size_t n = strcspn(list, " ,\t");
        if (!n) break;
        char* end;
        const unsigned long value = strtoul(list, &end, 16);
        if (end == list + n && value == va) return true;
        list += n;
    }
    return false;
}
}

void Install() {
    if (!IniInt("aiplanner", "enabled", 0) || !IniInt("aiplanner", "replace", 0)) return;
    char only[2048], skip[2048];
    IniString("aiplanner", "only", "", only, sizeof only);
    IniString("aiplanner", "skip", "", skip, sizeof skip);
    int every = IniInt("aiplanner", "check_every", 64);
    if (every < 0) every = 64;
    const bool seh = IniInt("aiplanner", "seh", 0) != 0;
    unsigned selected = 0, installed = 0, sehOff = 0;
    for (const Guard& g : guards) {
        if ((*only && !listed(only, g.va)) || listed(skip, g.va)) continue;
        if (g.seh && !seh) { ++sehOff; continue; }
        const bool labOnly = g.va == 0x00C33140 || g.va == 0x00927880 || g.va == 0x009FDF30 || g.va == 0x00960050 || g.va == 0x00A03510;
        if (labOnly && !::liftlab::Has(g.va)) continue;
        ++selected;
        installed += InstallSite(g.id, g.va, g.bytes, g.len, labOnly ? 0 : every);
    }
    Log("aiplanner: %u installed of %u selected, %u SEH sites off - seh=1 to include, check_every=%d, %zu byte guards",
        installed, selected, sehOff, every, sizeof guards / sizeof guards[0]);
    CompRegister("aiplanner", "replace", &Report);
}
}
