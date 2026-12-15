// vtables.h - made by tools/build/exe_names.py from exe.tsv: do not edit, change exe.tsv.
// Class tables of the game (the first word of an object) and the places of functions in them (vcall<void, exe::slot::unit::afterPlacing>).
#pragma once
#include "call_conv.h"

namespace exe::vtable {
constexpr u32 RunwayBreaksNote = 0xCF8B40;
constexpr u32 RunwayIsMendedNote = 0xCF8B54;
constexpr u32 HangarBreaksNote = 0xCF8B68;
constexpr u32 HangarIsMendedNote = 0xCF8B7C;
constexpr u32 Lift = 0xCFB9F4;
constexpr u32 LiftOwner = 0xCFB9C8;
constexpr u32 NoOwner = 0xCF88F8;
constexpr u32 Watcher = 0xCF89B4;
}  // namespace exe::vtable
namespace exe::slot {
namespace object {
constexpr u32 destruct = 0x0;   // argument 1 = free the memory too
}  // namespace object
namespace node {
constexpr u32 setPose = 0x38;   // a scene node, the matrix
}  // namespace node
namespace deck {
constexpr u32 planeArrived = 0x50;   // DeckTraffic: (slot, plane, late seconds)
}  // namespace deck
namespace unit {
constexpr u32 afterPlacing = 0xD8;
}  // namespace unit
namespace ship {
constexpr u32 startFromMessage = 0x220;   // the failure functions
constexpr u32 endFromMessage = 0x224;
}  // namespace ship
}  // namespace exe::slot
