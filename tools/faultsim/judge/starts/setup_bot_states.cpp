#include "ship_parts.h"
// 21/12: a bot task keeps the names of its states in a registry {table, allocator, first, last, room} of pairs {name, state} (own/ai/bot_states.h, 64-bit owner).
// In the game the registry is built by its task (BotStateRegistry_Add 411E70) and its words always agree; made-up words make the owner refuse the whole task
// ("invalid state vector bounds") in about 600 of 723 cases, so the rows below were not judged. Here the registry is one the game could have: 0..5 pairs in a block
// of the game's heap with some room behind, and the current state (+310) is one of them, none, or an object that is not in the list.
// The registry's place in each task: the ecx of the registry call in the row (lea ecx/edi, [esi + X]).
namespace ori {
namespace botStates {
struct Many { Many(std::initializer_list<u32> vas, Setup fn) { for (u32 v : vas) g_hand = new HandSetup{v, fn, g_hand}; } };
static const char* const kNames[] = {"Idle", "Approach", "Attack", "Evade", "ReturnToBase", "Land"};
static u32 registry(u32 at) {
    const u32 count = random(6), room = count + random(3);
    const u32 first = room ? exe_new(8 * room) : 0;
    keep(at + 8, 12); if (room) keep(first, 8 * room); set(at + 8, first); set(at + 12, first + 8 * count); set(at + 16, first + 8 * room);
    u32 pick = 0; const u32 which = count ? random(count + 2) : count + random(2);
    for (u32 i = 0; i < count; ++i) { const u32 state = object(0x40); set(first + 8 * i, text(kNames[i])); set(first + 8 * i + 4, state); if (i == which) pick = state; }
    return which == count ? 0 : which == count + 1 ? object(0x40) : pick;
}
template <u32 Off, bool Current> static void task(x32::Cpu&, u32 self) { const u32 state = registry(self + Off); if (Current) set(self + 0x310, state); }
static Many b01({0x007B7F20}, task<0x4D0, true>), b02({0x009A2CF0}, task<0x448, true>), b03({0x009A68C0}, task<0x4F4, true>), b04({0x009AB220}, task<0x4FC, true>),
            b05({0x009AF670}, task<0x4D4, true>), b06({0x009AF890}, task<0x4BC, true>), b07({0x009B3FF0}, task<0x4B0, true>), b08({0x009B87B0}, task<0x4D4, true>),
            b09({0x009BDB00}, task<0x438, true>), b10({0x009C3A60}, task<0x468, true>), b11({0x009C8BC0}, task<0x4DC, true>), b12({0x009CA200}, task<0x464, true>),
            b13({0x009CD250}, task<0x4CC, true>), b14({0x009CFDD0}, task<0x434, true>), b15({0x009D4C90}, task<0x530, true>),
            b16({0x009AF9A0}, task<0xB8, false>), b17({0x009B42D0}, task<0xDC, false>);   // RegisterStates: the registry of a task being built, its current state not asked
}
}
