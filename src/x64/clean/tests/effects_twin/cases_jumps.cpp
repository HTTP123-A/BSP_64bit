// cases_jumps.cpp - own/shared/import_jumps.cpp against the frozen translation: the library function gets every register and the stack untouched
// modules: own/shared/import_jumps.cpp
// lifted: A4D404 A4D40A A4D410 A4D548 C1B87C C2DDD0 C2DDD6 C2DDDC C2DDE8 C2DDEE C2DDF4 C2DDFA C2DE00 C2DE06 C2DE0C C2DE12 C2DE18 C2DE1E C2DE24 C2DE2A C2DE30 C2DE36 C2DE3C C2DE42 C2DE48 C2DE4E C2DE54 C2DE5A C2DE60 C2DE66 C2DE6C C2DE72 C2DE78 C2DE7E C2DE84 C2DE8A C2DE90 C2DE96 C2DE9C C2DEA2 C2DEA8 C2DEAE C2DEB4 C2DEBA C2DEC0 C2DEC6 C2DECC C2DED2 C2DED8 C2DEDE C2DEE4 C2DEEA C2DEF0 C2DEF6 C2DEFC C2DF02 C2DF08 C2DF0E C2DF14 C2DF1A C2DF20 C2DF26 C2DF2C C2DF32 C2DF38 C2DF3E C2DF44 C2DF4A C2DF50 C2DF56 C2DF5C C2DF68 C2DF6E C2DF74 C2DF7A C2DF80 C2DF86 C2DF8C C2DF92 C2DF98 C2DF9E C2DFA4 C2DFAA C2DFB0 C2DFB6 C2DFBC C2DFC2 C2DFCE C2DFD4 C2DFDA C2DFE0 C2DFE6 C2DFEC C2DFF2 C2DFF8 C2DFFE C2E004 C2E00A C2E016 C2F166 C2F16C C2F172 C2F178 C2F17E C2F19C C2F1A2 C2F1A8 C2F1AE C2F1B4 C2F1BA C2F1C0 C2F1C6 C2F1CC C2F1D2 C2F25C
#include "twin.h"
using namespace twin;
struct TwinLift { u32 va; x32::Fn fn; };
extern const TwinLift twin_lifts[]; extern const int twin_lift_count;      // the addresses above
TWIN(everyJump) {
    for (int i = 0; i < twin_lift_count; ++i) {
        const u32 va = twin_lifts[i].va, slot = m32(va + 2);               // FF 25 slot
        const int words = static_cast<int>(number(4)); const bool isStdcall = chance(); const Gives gives = oneOf({Gives::Nothing, Gives::Eax, Gives::Float});
        static const char* const kWords[] = {"i i", "i i i", "i i i i", "i i i i i"};
        const Pops pops = isStdcall ? Pops::All : Pops::None;
        for (int k = 0; k < twin_lift_count; ++k) if (k != i) m32(m32(twin_lifts[k].va + 2)) = 0;                                  // a wrong slot calls nothing
        m32(slot) = madeUp({"library function", kWords[words], words, gives, {}, pops});
        if (words == 0) both({va, "import jump", 0, pops, gives}, number(100000), number(100000), {});
        else if (words == 1) both({va, "import jump", 1, pops, gives}, number(100000), number(100000), {number(100000)});
        else if (words == 2) both({va, "import jump", 2, pops, gives}, number(100000), number(100000), {number(100000), number(100000)});
        else both({va, "import jump", 3, pops, gives}, number(100000), number(100000), {number(100000), number(100000), number(100000)});
    }
}
