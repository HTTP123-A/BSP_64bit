// vfs_name_probe.cpp - a visitor of the file system that asks each provider whether it has a name.
#include "own/shared/game.h"
#include "own/shared/strings.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace scene_vfs_name_probe {
namespace {
using namespace ::game;

struct NameProbe { u32 table; u8 found; u8 unknown5[3]; String name; };
static_assert(offsetof(NameProbe, found) == 0x4 && offsetof(NameProbe, name) == 0x8);
struct ProviderEntry { u8 unknown0[8]; Ref<void> provider; };
static_assert(offsetof(ProviderEntry, provider) == 0x8);
constexpr int kHasName = 6;                            // table slot of a provider: has(const String* name)

// BDBC00
// the name is taken over (as the game assigns strings), then the provider answers; the answer stays in eax
u32 readProvider(NameProbe* self, ProviderEntry* entry, const String* name) {
    if (&self->name != name) {
        call(::game::exe::fn::other::BSP_NativeString_Resize, &self->name, {name->length, 1});
        if (name->length != 0) call(::game::exe::fn::other::memcpy, 0, {self->name.characters, name->characters, self->name.length});
    }
    const u32 eax = callVirtual(entry->provider.get(), kHasName, {&self->name});
    self->found = static_cast<u8>(eax);
    return eax;
}

x32::Rep rows[] = {
    {0xBDBC00, "scene_vfs_name_probe", "readProvider", GAME_MEMBER(readProvider)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace scene_vfs_name_probe
