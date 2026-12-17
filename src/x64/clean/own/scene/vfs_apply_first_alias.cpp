// by hand: fix_scene, 15.12.2026; the judge: proven
#include "vfs_apply_first_alias_calls.h"

namespace game::scene_vfs_apply_first_alias {
namespace {
// BDCA80
// a name that is the short form of another one is replaced by that
void VFS_ApplyFirstAlias(VFS* self, String* name) {
    for (s32 i = 0; i < self->aliasCount; ++i) {
        const String& alias = self->aliases[i].name;
        if (alias.length != name->length) continue;
        if (alias.length != 0 && exe::stricmp(alias.characters, name->characters) != 0) continue;
        name->assign(self->aliases[i].meaning);
        return;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::VFS_ApplyFirstAlias), "scene_vfs_apply_first_alias", "VFS_ApplyFirstAlias", GAME_MEMBER(VFS_ApplyFirstAlias)},
};
const bool installed = install(rows);
}  // namespace
}
