// cases_unreached.cpp - the branches of the exe that no call can reach, and why.
#include "common.h"
using namespace crt_twin;
TWIN(unreached_branches) {
    if (windows.calls) return;
    const char* const sse = "asks for bits of MXCSR that are never set: the guest's MXCSR always reads 0x1F80 (runtime/x32lift.h)";
    for (u32 l : {0xC2D334u, 0xC2D33Cu, 0xC2D342u, 0xC2D362u, 0xC2D36Au, 0xC2D370u, 0xC2D401u, 0xC2D405u, 0xC2D407u, 0xC2D422u, 0xC2D42Au, 0xC2D430u}) unreached(l, sse);
    unreached(0xC0D599, "landing of an exception in _ioinit: GetStartupInfo of our host raises none"); unreached(0xC16E6D, "landing of an exception while the program's own PE header is read: it is always mapped");
    unreached(0xC27B05, "landing of an illegal instruction: every x64 processor has SSE2"); unreached(0xC27B77, "no SSE2: every x64 processor has it");
    unreached(0xC0070F, "strcpy_s into a block of the right size cannot fail"); unreached(0xC06855, "_controlfp_s of a valid setting cannot fail"); unreached(0xC1BAA2, "_get_fmode with a place for the answer cannot fail");
    unreached(0xC0688F, "only the Pentium of 1994 divides wrong"); unreached(0xBFB1F1, "asked a second time: with a stream only a count that is too big comes here"); unreached(0xC15ECE, "a stream without a file number: _read has refused it just before");
    unreached(0xC1C121, "the way to open is 5 when it is not 1 to 4");
    unreached(0xC040AE, "a length below 1 or above 2^30 from Windows"); unreached(0xC0416E, "a length below 1 or above 2^30 from Windows"); unreached(0xC04284, "a length below 1 or above 2^30 from Windows");
}
