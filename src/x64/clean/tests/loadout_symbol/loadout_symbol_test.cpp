// loadout_symbol_test.cpp - runs the real own/planes/loadout_symbol.h over weapon sets laid out in memory as the game has them.
// In: one line per set, "name count platform shotKind vehicle ..." (run.py makes them from the game's tables; vehicle 0 = none, shotKind 0 = the
// platform has no weapon). Out: "name platform" of the picture, 0 = none. LOADOUT_SYMBOL_PLANTED: the first platform, as the game took it.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include "../../own/planes/loadout_symbol.h"
#ifdef _WIN32
#include <windows.h>
static char* lowMemory(size_t n) { return static_cast<char*>(VirtualAlloc(reinterpret_cast<void*>(0x20000000), n, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE)); }
#else
#include <sys/mman.h>
static char* lowMemory(size_t n) { void* p = mmap(nullptr, n, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_32BIT, -1, 0); return p == MAP_FAILED ? nullptr : static_cast<char*>(p); }
#endif
using u32 = uint32_t;
static char* g_memory;
static u32 g_used;
static u32 room(u32 bytes) { const u32 at = static_cast<u32>(reinterpret_cast<uintptr_t>(g_memory)) + g_used; std::memset(g_memory + g_used, 0, bytes); g_used += (bytes + 15) & ~15u; return at; }
static u32& word(u32 address) { return *reinterpret_cast<u32*>(static_cast<uintptr_t>(address)); }

int main() {
    constexpr size_t kBytes = 1 << 20;
    g_memory = lowMemory(kBytes);
    if (!g_memory || reinterpret_cast<uintptr_t>(g_memory) + kBytes > 0xFFFFFFFFull) return std::puts("no memory below 4 GB"), 2;
    char name[64];
    int count;
    while (std::scanf("%63s %d", name, &count) == 2) {
        g_used = 0;
        std::map<u32, u32> classes, platformOf;                            // platform number -> class, shot class -> platform number
        const u32 record = room(12);
        u32 last = 0;
        for (int i = 0; i < count; ++i) {
            u32 platform, kind, vehicle;
            if (std::scanf("%u %u %u", &platform, &kind, &vehicle) != 3) return 2;
            const u32 node = room(12), item = room(16);
            word(node) = last, word(node + 8) = item, word(item) = static_cast<u32>(50 + i), word(item + 4) = platform;
            word(last ? last + 4 : record + 4) = node;
            word(record) = static_cast<u32>(i + 1), last = node;
            if (classes.count(platform)) continue;
            const u32 cls = classes[platform] = room(0x80);
            if (!kind) continue;
            const u32 ammunition = room(0x40), shot = room(0x100);
            word(cls + 0x74) = ammunition, word(ammunition + 0x34) = shot, word(shot + 8) = kind, platformOf[shot] = platform;
            const int64_t field = weapons::missile::vehicleFieldOf(static_cast<int32_t>(kind));
            if (field >= 0 && vehicle) { const u32 v = room(0x80); word(v + 0x70) = vehicle; word(shot + static_cast<u32>(field)) = v; }
        }
        const auto classOf = [&](u32 platform) { const auto at = classes.find(platform); return at == classes.end() ? 0u : at->second; };
#ifdef LOADOUT_SYMBOL_PLANTED
        const u32 first = word(record + 4), cls = first ? classOf(word(word(first + 8) + 4)) : 0, ammo = cls ? word(cls + 0x74) : 0, shot = ammo ? word(ammo + 0x34) : 0;
#else
        const u32 shot = planes_loadout::symbolShot(record, classOf);
#endif
        std::printf("%s %u\n", name, shot ? platformOf[shot] : 0u);
    }
    return planes_loadout::symbolShot(0, [](u32) { return 0u; }) == 0 ? 0 : 3;   // a class without Equipments
}
