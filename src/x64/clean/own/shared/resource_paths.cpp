// resource_paths.cpp - at the start of the program the game tells its file system where the files of each kind lie.
#include "strings.h"
#include "own/shared/owners.h"

namespace game::shared_resource_paths {
namespace {
enum Kind : u8 {
    kEnding,                                                              // files with this ending belong to the group
    kFolder,                                                              // a file of the group is looked for in this folder. The folders are tried in this order
    kPrefix,                                                              // files with this ending (no group) get this folder put before their name
};
struct Entry { Kind kind; const char* groupOrEnding; const char* text; };
constexpr Entry kEntries[] = {
    {kEnding, "textures", "dds"},
    {kEnding, "textures", "tga"},
    {kFolder, "textures", "textures\\"},
    {kFolder, "textures", "models\\textures\\"},
    {kFolder, "textures", "models\\textures\\noseart\\"},
    {kFolder, "textures", "models\\gui\\map\\units\\"},
    {kFolder, "textures", "models\\gui\\map\\icons\\"},
    {kFolder, "textures", "interface\\textures\\mainmenu\\"},
    {kFolder, "textures", "interface\\textures\\"},
    {kFolder, "textures", "Particles\\Textures\\"},
    {kFolder, "textures", "Particles\\Textures\\anims\\fragments\\"},
    {kFolder, "textures", "Effects\\Flares\\Textures\\"},
    {kFolder, "textures", "Fonts\\"},
    {kFolder, "textures", "Weather\\"},
    {kFolder, "textures", "Terrain\\"},
    {kFolder, "textures", "Effects\\"},
    {kFolder, "textures", "Effects\\Coast\\"},
    {kFolder, "textures", "Effects\\WaterTracer\\"},
    {kFolder, "textures", "Effects\\Foam\\"},
    {kFolder, "textures", "Effects\\Caustics\\"},
    {kFolder, "textures", "Effects\\Lightning\\"},
    {kFolder, "textures", "Effects\\Traceline\\"},
    {kFolder, "textures", "Effects\\Foliage\\"},
    {kFolder, "textures", "Effects\\postprocess\\"},
    {kFolder, "textures", "interface\\textures\\terkep\\"},
    {kPrefix, "lua", "interface\\"},
    {kPrefix, "mmod", "models\\"},
    {kPrefix, "dat", "fonts\\"},
    {kPrefix, "dat", "textures\\"},
    {kPrefix, "shbin", "shaderfx\\bin\\"},
    {kEnding, "shaderfx", "shfx"},
    {kFolder, "shaderfx", "shaderfx\\"},
    {kFolder, "shaderfx", "shaderfx\\plane\\"},
    {kFolder, "shaderfx", "shaderfx\\ship\\"},
    {kFolder, "shaderfx", "shaderfx\\common\\"},
    {kFolder, "shaderfx", "shaderfx\\particles\\"},
    {kFolder, "shaderfx", "shaderfx\\terrain\\"},
    {kFolder, "shaderfx", "shaderfx\\ocean\\"},
    {kFolder, "shaderfx", "shaderfx\\lights\\"},
    {kFolder, "shaderfx", "shaderfx\\postprocess\\"},
    {kFolder, "shaderfx", "shaderfx\\gui\\"},
    {kPrefix, "pso", "shaders\\"},
    {kPrefix, "vso", "shaders\\"},
    {kEnding, "fshaders", "mshd"},
    {kFolder, "fshaders", "fshaders\\"},
    {kFolder, "fshaders", "fshaders\\plane\\"},
    {kFolder, "fshaders", "fshaders\\ship\\"},
    {kFolder, "fshaders", "fshaders\\common\\"},
    {kFolder, "fshaders", "fshaders\\particles\\"},
    {kFolder, "fshaders", "fshaders\\terrain\\"},
    {kFolder, "fshaders", "fshaders\\ocean\\"},
    {kPrefix, "pel", "effects\\postprocess\\"},
    {kPrefix, "pfx", "effects\\postprocess\\"},
    {kPrefix, "pfv", "effects\\postprocess\\"},
    {kPrefix, "raw", "Weather\\"},
    {kPrefix, "pes", "particles\\"},
    {kEnding, "sound", "fsb"},
    {kFolder, "sound", "sound\\events\\"},
    {kFolder, "sound", "sound\\engines\\"},
    {kFolder, "sound", "sound\\explosions\\"},
    {kFolder, "sound", "sound\\weapons\\"},
    {kFolder, "sound", "sound\\messages\\"},
    {kFolder, "sound", "sound\\messages\\warning"},
    {kFolder, "sound", "sound\\environment\\"},
    {kFolder, "sound", "sound\\music\\"},
    {kFolder, "sound", "sound\\muzzle\\"},
    {kFolder, "sound", "sound\\impact\\"},
    {kFolder, "sound", "sound\\splash\\"},
    {kEnding, "events", "fev"},
    {kFolder, "events", "sound\\events\\"},
    {kPrefix, "bik", "movies"},
    {kEnding, "mpaks", "mpak"},
    {kFolder, "mpaks", "mpak\\classes\\"},
    {kFolder, "mpaks", "mpak\\scenes\\"},
    {kFolder, "mpaks", "mpak\\global\\"},
    {kFolder, "mpaks", "mpak_pc\\classes\\"},
    {kFolder, "mpaks", "mpak_pc\\scenes\\"},
    {kFolder, "mpaks", "mpak_pc\\global\\"},
};
constexpr u32 kRegister[] = {
    ::game::exe::fn::scene::VFS_RegisterSearchExtension, ::game::exe::fn::scene::VFS_RegisterSearchDirectory, ::game::exe::fn::scene::VFS_RegisterExtensionPrefix,
};

// 738360
void registerResourcePaths() {
    for (const Entry& entry : kEntries) {
        const OwnedString text{entry.text}, groupOrEnding{entry.groupOrEnding};
        call(kRegister[entry.kind], owners::fileSystem<u32>(), {&groupOrEnding, &text});
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::files::BSP_Application_RegisterResourceSearchPaths), "shared_resource_paths", "registerResourcePaths", GAME_STDCALL(registerResourcePaths)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::shared_resource_paths
