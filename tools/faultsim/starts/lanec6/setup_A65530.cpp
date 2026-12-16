#include "setup.h"
// Lua io_lines (A65530) / f_lines (A654E0): vary lua_type 0xA675A0 (A65538-A65541) to take both default-input and filename normal paths with stubbed Lua C-API and fopen
SETUP(0xA65530) {
    const u32 kind = random(2) ? 4u : (random(2) ? 0u : 0xFFFFFFFFu);
    answer(0xA675A0, kind);
    answer(0xA67CD0, 0);
    const u32 fp = empty(4); set(fp, object(0x20));
    answer(0xA6A3C0, fp);
    answer(0xA6A4E0, text("test.txt"));
    answer(0xA68480, empty(8));
    answer(0xA67C40, 0);
    answer(0xA67F70, 0);
    answer(0xBF838E, object(0x20));
    answer(0xA673D0, 1 + random(4));
    answer(0xA67570, 0);
    answer(0xA67BC0, 0);
    answer(0xA67B20, 0);
}
