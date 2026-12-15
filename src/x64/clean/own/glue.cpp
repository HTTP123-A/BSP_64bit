// own/glue.cpp - the few functions the ported files ask for that belonged to the 32-bit game <-> 64-bit helper link (gone in one program).
#include "entry.h"
namespace ultra {
namespace ai64 { bool MirrorDist(uint32_t, uint32_t, int, float&) { return false; } }                                    // false = the caller computes the distance itself
namespace world::reader { bool Ready(const char*& why) { why = "x64 program"; return false; } bool FrameNow(uint32_t&, const char*& why) { why = "x64 program"; return false; } }
namespace wpn { bool OwnsAimSite() { return false; } x32::u32 RoleName(x32::u32) { return 0; } }                         // [wpn]: see MOD_CHANGES.tsv, open
}
