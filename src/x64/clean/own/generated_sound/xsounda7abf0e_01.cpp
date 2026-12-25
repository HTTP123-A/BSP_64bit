// xsounda7abf0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda7abf0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsounda7abf0e {
namespace {
// A7ABF0
SoundManager* SoundManager_SetClassLevels(SoundManager* self, u32 mask, float volume) {
    auto* child_98 = self->field_98.get();
    auto* object = advance(child_98, self->field_9C * 4);
    u32 value = 0u;
    for (; child_98 != object; child_98 = advance(child_98, 4)) {
        const u32 value2 = 1u << s32(value & 0x1Fu);
        if (mask & value2) {
            auto* child_0 = child_98->field_0.get();
            if (child_0->field_10 == volume) {
                mask = mask ^ value2;
            }
            else {
                child_0->field_10 = volume;
            }
        }
        ++value;
    }
    if (mask == 0u) return self;
    auto* dirtyClassEntries = exe::SoundManager_DirtyClassEntries(self, mask);
    return dirtyClassEntries;
}

// A7AC70
SoundManager* SoundManager_SetClassDuckLevels(SoundManager* self, u32 mask, float level) {
    auto* child_98 = self->field_98.get();
    auto* object = advance(child_98, self->field_9C * 4);
    u32 value = 0u;
    for (; child_98 != object; child_98 = advance(child_98, 4)) {
        const u32 value2 = 1u << s32(value & 0x1Fu);
        if (mask & value2) {
            auto* child_0 = child_98->field_0.get();
            if (child_0->field_14 == level) {
                mask = mask ^ value2;
            }
            else {
                child_0->field_14 = level;
            }
        }
        ++value;
    }
    if (mask == 0u) return self;
    auto* dirtyClassEntries = exe::SoundManager_DirtyClassEntries(self, mask);
    return dirtyClassEntries;
}

s32 classNumber(SoundManager* self, Object_5* name) {
    auto* child_98 = self->field_98.get();
    auto* object = advance(child_98, self->field_9C * 4);
    s32 value = 0;
    for (; child_98 != object; child_98 = advance(child_98, 4)) {
        auto* child_0 = child_98->field_0.get();
        const s32 value_0 = child_0->field_18.field_0;
        const s32 value_02 = name->field_0;
        auto* object2 = &child_0->field_18;
        if (value_0 == value_02) {
            s32 stricmp{};
            if (value_0 == 0) {
                stricmp = value_02 != 0 ? -1 : 0;
            }
            else if (value_02 == 0) {
                stricmp = value_02 + 1;
            }
            else {
                stricmp = exe::stricmp(object2->field_4, name->field_4);
            }
            if (stricmp == 0) return value;
        }
        ++value;
    }
    return -1;
}
// A7ACF0
s32 SoundManager_FindClassByName(SoundManager* self, Object_5* name) {
    const s32 found = classNumber(self, name);
    if (found != -1 || self->field_9C <= 0) return found;
    // memreview: a name that is no class (a component Sound of the Effects table without Category): nobody looks for -1, the word before the list was taken for a class
    Object_5 usual{8, s32(game::exe::var::text::n3DEffect)};
    const s32 effect = classNumber(self, &usual);
    x32::glog("sound: there is no class \"%s\" of sounds, 3DEffect is taken", name->field_0 ? x32::gp<char>(u32(name->field_4)) : "");
    return effect != -1 ? effect : 0;
}

// A7AE80
void SoundListenerTable_SelectByName(SoundListenerTable* self, u8* to) {
    auto* strings = self->strings.get();
    self->field_60.address = 0;
    auto* object = advance(strings, self->field_C * 4);
    if (strings != object) {
        s32 value = 0;
        u8* p{};
        for (;;) {
            auto* child_0 = strings->field_0.get();
            const s32 value_C = child_0->field_C;
            auto* p2 = &child_0->field_8;
            if (value_C == 0) {
                if (!to) break;
                auto* p3 = to + 1;
                auto* p4 = to;
                for (;;) {
                    p = p4 + 1;
                    if (*p4 == 0) break;
                    p4 = p;
                }
                if (p == p3) break;
            }
            else if (!to) {
                if ((*p2).get() == to) break;
            }
            else if (exe::stricmp(value_C, to) == 0) break;
            ++value;
            strings = advance(strings, 4);
            if (strings == object) return;
        }
        self->field_60.address = strings->field_0.address;
        self->field_64 = value;
    }
}

// A7B0A0
s32 SoundManager_FindTypeByName(SoundManager* self, Object_9* name) {
    auto* child_38 = self->field_38.get();
    auto* object = advance(child_38, self->field_3C * 20);
    s32 value = 0;
    for (; child_38 != object; child_38 = advance(child_38, 20)) {
        const s32 value_0 = child_38->field_0;
        const s32 value_02 = name->field_0;
        if (value_0 == value_02) {
            s32 stricmp{};
            if (value_0 == 0) {
                stricmp = value_02 != 0 ? -1 : 0;
            }
            else if (value_02 == 0) {
                stricmp = 1;
            }
            else {
                stricmp = exe::stricmp(child_38->field_4, name->field_4);
            }
            if (stricmp == 0) return value;
        }
        ++value;
    }
    return 0;
}

// A7B120
s32 SoundSystem_FindChannelGroup(SoundSystem* self, Object_12* object) {
    auto* child_128 = self->field_128.get();
    auto* object2 = advance(child_128, self->field_12C * 24);
    for (; child_128 != object2; child_128 += 2) {
        const s32 value_0 = child_128->field_0;
        const s32 value_02 = object->field_0;
        if (value_0 == value_02) {
            s32 stricmp{};
            if (value_0 == 0) {
                stricmp = value_02 != 0 ? -1 : 0;
            }
            else if (value_02 == 0) {
                stricmp = 1;
            }
            else {
                stricmp = exe::stricmp(child_128->field_4, object->field_4);
            }
            if (stricmp == 0) return child_128->field_8;
        }
    }
    return 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::SoundManager_SetClassLevels), "auto_sound", "SoundManager_SetClassLevels", GAME_MEMBER(SoundManager_SetClassLevels)},
    {EXE_ROW(fn::sound::SoundManager_SetClassDuckLevels), "auto_sound", "SoundManager_SetClassDuckLevels", GAME_MEMBER(SoundManager_SetClassDuckLevels)},
    {EXE_ROW(fn::mission::findSoundClass), "auto_sound", "SoundManager_FindClassByName", GAME_MEMBER(SoundManager_FindClassByName)},
    {EXE_ROW(fn::sound::BSP_SoundListenerTable_SelectByName), "auto_sound", "SoundListenerTable_SelectByName", GAME_MEMBER(SoundListenerTable_SelectByName)},
    {EXE_ROW(fn::sound::BSP_SoundManager_FindTypeByName), "auto_sound", "SoundManager_FindTypeByName", GAME_MEMBER(SoundManager_FindTypeByName)},
    {EXE_ROW(fn::sound::BSP_SoundSystem_FindChannelGroup), "auto_sound", "SoundSystem_FindChannelGroup", GAME_MEMBER(SoundSystem_FindChannelGroup)},
};
extern "C" const x32::Fn k3a_00A7ACF0 = GAME_MEMBER(SoundManager_FindClassByName); extern "C" void k3_00A7ACF0(x32::Cpu& c) { k3a_00A7ACF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A7B0A0 = GAME_MEMBER(SoundManager_FindTypeByName); extern "C" void k3_00A7B0A0(x32::Cpu& c) { k3a_00A7B0A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
