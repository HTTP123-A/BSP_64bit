// [shipphys] mode=replace with HEEL2: water forces 0x9329C0, steering 0x92E8C0, engine speed 0x92D300. The older heel term of the patched exe
// (0xCE1220, called from inside 0x9329C0) does not run while this is on: the whole function is ours. Settings: [shipphys], [heel], as in the 32-bit game.
#include "x64/reg_common.inc"
namespace ultra::shipphys {
static const bool g_at = (x32::at_install([] { if (::x32::rep_switched_off("shipphys")) { Log("install: shipphys=0 in replace.ini, its Install() is not run"); return; } if (IniInt("shipphys", "enabled", 0)) Install(); }, 253), true);   // 16/12: replace.ini shipphys=0 wins over [shipphys] enabled
}
