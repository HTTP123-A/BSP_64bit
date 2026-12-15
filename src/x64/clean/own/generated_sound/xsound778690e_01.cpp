// xsound778690e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsound778690e_calls.h"

namespace game::xsound778690e {
namespace {
// 778690
// to polish: 3 places without a name
void VoiceMuteTable_Remove(VoiceMuteTable* self, s32 arg1, s32 arg2) {
    const s32 find = exe::VoiceMuteTable_Find(self, arg1, arg2);
    if (find >= 0) {
        auto* object = as<Object_2>(&self->muted[find]);
        at<s32>(self, find * 8 + 64) = 0;
        at<s32>(self, find * 8 + 68) = 0;
        object->field_80 = 0;
        auto* p = as<u8>(advance(self, find * 8));
        s32 value = 0;
        do {
            object->field_0 = 0;
            p[value] = 0;
            ++value;
            object = advance(object, 8);
        } while (value < 8);
    }
}

// 7786E0
// to polish: 2 places without a name
bool VoiceMuteTable_IsMuted(VoiceMuteTable* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    const s32 find = exe::VoiceMuteTable_Find(self, arg1, arg2);
    const s32 find2 = exe::VoiceMuteTable_Find(self, arg3, arg4);
    if (find >= 0 && find2 >= 0 && find != find2 && (at<u8>(self, find * 8 + find2) != 0 || at<u8>(self, find2 * 8 + find) != 0)) {
        return true;
    }
    return false;
}

// 778740
u8 VoiceMuteTable_IsMutedOneWay(VoiceMuteTable* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    const s32 find = exe::VoiceMuteTable_Find(self, arg1, arg2);
    const s32 find2 = exe::VoiceMuteTable_Find(self, arg3, arg4);
    if (find >= 0 && find2 >= 0 && find != find2) return at<u8>(self, find * 8 + find2);
    return 0;
}

x32::Rep rows[] = {
    {0x778690, "auto_sound", "VoiceMuteTable_Remove", GAME_MEMBER(VoiceMuteTable_Remove)},
    {0x7786E0, "auto_sound", "VoiceMuteTable_IsMuted", GAME_MEMBER(VoiceMuteTable_IsMuted)},
    {0x778740, "auto_sound", "VoiceMuteTable_IsMutedOneWay", GAME_MEMBER(VoiceMuteTable_IsMutedOneWay)},
};
const bool installed = install(rows);
}  // namespace
}
