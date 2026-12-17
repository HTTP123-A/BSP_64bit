#pragma once
#include "../auto/auto_support.h"

namespace game::menu_panel_owner_destroy {
#pragma pack(push, 1)
struct PanelCharacterMap;
struct PanelPalette;
struct PanelSequenceMap;
struct PanelOwner;

struct PanelCharacterMap {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(PanelCharacterMap) == 0xC);
struct PanelPalette {
    u8 unknown_0[0x4];
    Ref<s32> node;
    s32 field_8;
};
static_assert(sizeof(PanelPalette) == 0xC);
struct PanelSequenceMap {
    u8 unknown_0[0x4];
    Ref<s32> head;
    s32 size;
};
static_assert(sizeof(PanelSequenceMap) == 0xC);
struct PanelOwner {
    s32 field_0;
    PanelCharacterMap field_4;
    PanelPalette field_10;
    PanelSequenceMap sequences;
    String current;
};
static_assert(sizeof(PanelOwner) == 0x30);
#pragma pack(pop)
}
