// short.h - see short.cpp
#pragma once
#include "facade.h"
namespace x32::gfx {
extern bool g_short; bool short_start(); void short_draw(u32 pass, u32 entry, u32 arg, void (*longWay)(u32, u32, u32)); void short_frame(); void short_reset(); void short_report();
// every device call that a draw can make, as it arrives (only while the two ways are compared)
void capture(u8 kind, u32 a, u32 b, u32 c, u32 d, u32 e, u32 g, const void* p, u32 floats);
extern volatile u32 g_generation;                                  // goes up when an object of the device ends
}
namespace sp { struct Program; }
namespace x32::gfx { extern sp::Program* g_capture; }
