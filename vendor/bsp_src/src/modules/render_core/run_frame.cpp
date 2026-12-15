#include "run_frame.h"
#include <cstring>

namespace render_core {
void RunFrame(const RunFrameHost& h, Word self) {
    auto read = [&](Word obj, unsigned offset, unsigned size = 4) {
        return h.read(h.context, obj, offset, size);
    };
    auto write = [&](Word obj, unsigned offset, Word value, unsigned size = 4) {
        h.write(h.context, obj, offset, size, value);
    };
    auto call = [&](unsigned fn, Word obj = 0, Word arg = 0) {
        return h.invoke(h.context, fn, obj, arg);
    };
    auto singleton = [&](unsigned global, unsigned constructorPath) {
        const Word object = read(0, global);
        return object ? object : call(constructorPath);
    };
    auto profiler = [&] { return singleton(0x109db50, 0x4c1dd0); };
    auto positive = [&](Word obj, unsigned offset) {
        const auto bits = static_cast<std::uint32_t>(read(obj, offset));
        float value;
        std::memcpy(&value, &bits, sizeof(value));
        return value > 0;
    };
    const auto flags = read(0, 0xe1ae98);
    if (!(flags & 1)) {
        write(0, 0xe1ae98, flags | 1);
        write(0, 0xe1ae94, 0xff000000);
    }
    const unsigned slot = static_cast<unsigned>(read(0, 0x109d014));
    const Word colors = read(profiler(), 0x24);
    write(colors, slot * 4, read(0, 0xe1ae94));
    call(0xbe3640, profiler(), slot);
    if (read(self, 0x19, 1)) write(self, 0x19, 0, 1);
    const Word game = read(0, 0xe188a8);
    const Word mode = read(game, 0x5d4);
    if (mode != 1 && mode != 2 && mode != 4) {
        const Word input = singleton(0xf8bbf8, 0x4bec00);
        const Word bindings = read(input, 4);
        constexpr unsigned key = 14 * 48;
        if (read(bindings, key + 40, 1) && positive(bindings, key + 36) &&
            (!read(bindings, key + 32, 1) || !positive(bindings, key + 28)))
            write(self, 0x19, 1, 1);
    }
    auto clockMethod = [&](unsigned offset) {
        const Word clock = read(0, 0x1090ab0);
        return call(static_cast<unsigned>(read(read(clock, 0), offset)), clock);
    };
    clockMethod(8);
    const Word pair = clockMethod(0x1c);
    const double ticks = static_cast<double>(h.counter(h.context, pair, 0));
    const double frequency = static_cast<double>(h.counter(h.context, pair, 1));
    h.update(h.context, read(self, 0x14), static_cast<float>(ticks / frequency));
    if (read(self, 0x18, 1)) write(self, 0x18, 0, 1);
    if (read(0, 0xe1ae75, 1)) write(read(0, 0x109cf04), 0x181, 1, 1);
    const Word manager = read(0, 0x109ceec);
    Word node = read(read(manager, 0x40), 0);
    while (node != read(manager, 0x40)) {
        const Word object = read(node, 0x18);
        call(static_cast<unsigned>(read(read(object, 0), 0x28)), object);
        Word next = read(node, 8);
        if (!read(next, 0x21, 1)) {
            node = next;
            next = read(node, 0);
            while (!read(next, 0x21, 1)) {
                node = next;
                next = read(node, 0);
            }
        } else {
            next = read(node, 4);
            while (!read(next, 0x21, 1) && node == read(next, 8)) {
                node = next;
                next = read(node, 4);
            }
            node = next;
        }
    }
    call(0x509190, singleton(0xe18d4c, 0x4fde20));
    call(0xbe3660, profiler(), slot);
    call(0xbe34d0, profiler());
}
}


