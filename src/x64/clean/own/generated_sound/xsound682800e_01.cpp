// xsound682800e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsound682800e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsound682800e {
namespace {
// 682800
void HudWarningScreen_PlayWarningSound(HudWarningScreen* self, Object_2* object) {
    Ref<Object_2> local{};
    local.address = addressOf(object);
    auto* local2 = local.get();
    const s32 value = self->sounds[s32(addressOf(local2))] ? s32(game::exe::var::data::data_E19311) : 0;
    if (value == 0) {
        String string{};
        if (!(g_E19890 & 1)) {
            global<u32>(game::exe::var::data::data_E19890) |= 1;
            exe::NativeString_Assign(&string, kText_InGameGUI);
            const s32 classByName = exe::SoundManager_FindClassByName(g_F8BBD8, &string);
            auto* characters = string.characters.get();
            g_E1988C = classByName;
            if (characters) {
                const s32 value2 = string.length + 1;
                auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value2, 1);
            }
        }
        exe::NativeString_Assign(&string, kText_Normal);
        auto* soundManager = g_F8BBD8.get();
        const s32 value_30 = self->items_30[s32(addressOf(local2))];
        const s32 typeByName = exe::SoundManager_FindTypeByName(soundManager, &string);
        auto* trackedSound = exe::SoundManager_CreateTrackedSound(soundManager, &local, value_30, g_E1988C, typeByName, 1);
        auto* trackedSound2 = (*trackedSound).get();
        auto* sounds = self->sounds[s32(addressOf(local2))].get();
        const s32 global_CE2220 = g_CE2220;
        if (sounds != trackedSound2) {
            self->sounds[s32(addressOf(local2))].address = addressOf(trackedSound2);
            hold(trackedSound2);
            if (sounds && call<s32>(u32(global_CE2220), 0, {&sounds->field_4}) == 0) callVirtual(sounds, 0);
        }
        auto* local3 = local.get();
        if (local3) {
            if (call<s32>(u32(global_CE2220), 0, {advance(local3, 4)}) == 0) callVirtual(local3, 0);
            local.address = 0;
        }
        string.destroy();
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_HudWarningScreen_PlayWarningSound), "auto_sound", "HudWarningScreen_PlayWarningSound", GAME_MEMBER(HudWarningScreen_PlayWarningSound)},
};
extern "C" const x32::Fn k3a_00682800 = GAME_MEMBER(HudWarningScreen_PlayWarningSound); extern "C" void k3_00682800(x32::Cpu& c) { k3a_00682800(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
