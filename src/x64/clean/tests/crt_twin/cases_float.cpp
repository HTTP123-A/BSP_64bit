// cases_float.cpp - float_unit.cpp.
#include "common.h"
using namespace crt_twin;
namespace {
Registers anyWord() { Registers r; r.cw = static_cast<u16>(oneOf<u32>({0x27F, 0x7F, 0x37F, 0x17F, number(0x2000), number(0x2000), number(0x2000)})); return r; }
u32 anyControl() { u32 v = 0; for (u32 bit : {1u, 2u, 4u, 8u, 16u, 0x80000u, 0x100u, 0x200u, 0x10000u, 0x20000u, 0x40000u}) if (chance(0.5)) v |= bit; if (chance(0.1)) v |= 1u << number(32); return v; }
u32 anyMask() { return oneOf<u32>({0, 0x8001F, 0x300, 0x30000, 0x40000, 0xFFFFFFFF, 0xFFFFF, anyControl()}); }
}
TWIN(float_control) {
    word(var::data::data_109EEA4) = chance(0.7);
    for (int i = 0; i < 20; ++i) { compare({0xC2D14E, "floatControl"}, {anyControl(), anyMask()}, anyWord()); compare({0xC273F8, "setFloatControl"}, {chance(0.7) ? arena(4) : 0, anyControl(), anyMask()}, anyWord()); compare({0xC0682E, "useDoublePrecision", Pops::None, Gives::Nothing}, {}, anyWord()); }
}
TWIN(float_start) {
    windows.kernel = chance(0.7); if (chance(0.3)) failNext("GetProcAddress"); if (chance(0.5)) compare({0xC06893, "dividesWrong"}, {}); else compare({0xBF6A58, "startFloatUnit", Pops::None, Gives::Nothing, true}, {number(2)}, anyWord());
    std::memset(&m8(var::data::data_E15BC8), 0, 40); compare({0xBF69E8, "startFloatFormats", Pops::None, Gives::Nothing}, {});
}
TWIN(sse2) { compare({0xC27ACC, "hasSse2"}, {}); compare({0xC27B1C, "hasSse2"}, {}); compare({0xC27B7C, "noteSse2ForFloats"}, {}); compare({0xC0AC8F, "noteSse2ForMemory"}, {}); }
