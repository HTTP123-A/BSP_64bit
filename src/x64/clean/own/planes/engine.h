#pragma once
#include "own/shared/containers.h"

namespace game::planes {
struct Engine {                                                              // table: 0 begin, 1 restart, 2 reset, 3 stop, 4 step, 5 turn, 6 blend
    u32 table;
    Counted<CountedObject> fire;
    u8 burns, isOff, unknown0A[2];
};
}
