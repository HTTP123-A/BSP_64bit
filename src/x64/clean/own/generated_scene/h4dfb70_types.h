#pragma once
#include "../auto/auto_support.h"

namespace game::h4dfb70 {
#pragma pack(push, 1)
struct TreeNode;
struct Tree;
struct Player;
struct PartySlot;
struct Mission;
struct ScriptHost;
struct LuaMachine;
struct LuaObject;
struct FileBlock;
struct CharacterString;
struct CharacterStringList;
struct StringList;
struct SessionMessage;
struct ReloadName;
struct Game;
struct SoundManager;
struct MissionRecords;
struct RecordHolder;
struct InGameInterface;
struct Hints;
struct InputOwner;
struct ReconView;
struct ModeHolder;
struct Deletable;

struct TreeNode {
    Ref<TreeNode> left;
    Ref<TreeNode> parent;
    Ref<TreeNode> right;
    u8 unknown_C[0x9];
    u8 isNil;
};
static_assert(sizeof(TreeNode) == 0x16);
struct Tree {
    u32 unknown_0;
    Ref<TreeNode> head;
    s32 count;
};
static_assert(sizeof(Tree) == 0xC);
struct Player {
    u8 unknown_0[0x8];
    u8 used;
    u8 field_9;
    u8 field_A;
    u8 unknown_B[0x3];
    u8 field_E;
    u8 unknown_F;
    u16 field_10;
    u8 unknown_12[0x6];
    u8 field_18;
    u8 field_19;
    u8 unknown_1A[0x6];
    s32 field_20;
    s32 field_24;
    s32 team;
    u8 unknown_2C[0x4];
    Ref<void> recon;
};
static_assert(sizeof(Player) == 0x34);
struct PartySlot {
    u8 unknown_0[0xE];
    u8 field_E;
    u8 unknown_F;
    u16 field_10;
    u8 unknown_12[0x6];
    u8 field_18;
    u8 unknown_19[0xF];
    s32 team;
    u8 unknown_2C[0xE4];
    s32 vehicleClass;
    u8 unknown_114[0x4];
};
static_assert(sizeof(PartySlot) == 0x118);
struct Mission {
    u8 unknown_0[0x90C];
    String fileName;
    u8 unknown_914[0x14];
    String scripts[9];
    u8 unknown_970[0x10];
    String textTables;
    u8 unknown_988[0x710];
    s32 field_1098;
};
static_assert(sizeof(Mission) == 0x109C);
struct LuaMachine {
    u32 table;
};
static_assert(sizeof(LuaMachine) == 0x4);
struct ScriptHost {
    u8 unknown_0[0x4];
    Ref<LuaMachine> luaMachine;
};
static_assert(sizeof(ScriptHost) == 0x8);
struct LuaObject {
    u32 words[5];
};
static_assert(sizeof(LuaObject) == 0x14);
struct FileBlock {
    u32 words[7];
};
static_assert(sizeof(FileBlock) == 0x1C);
struct CharacterString {
    u32 unknown_0;
    union {
        char inside[16];
        Ref<char> outside;
    };
    u32 length;
    u32 capacity;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct CharacterStringList {
    u32 unknown_0;
    Ref<CharacterString> first;
    Ref<CharacterString> last;
    u32 unknown_C;
};
static_assert(sizeof(CharacterStringList) == 0x10);
struct StringList {
    Ref<String> items;
    s32 count;
    s32 capacity;
};
static_assert(sizeof(StringList) == 0xC);
struct SessionMessage {
    u32 table;
    s32 kind;
    u8 unknown_8[0x10];
};
static_assert(sizeof(SessionMessage) == 0x18);
struct ReloadName {
    u8 unknown_0[0x14];
    String name;
};
static_assert(sizeof(ReloadName) == 0x1C);
struct Game {
    u8 unknown_0[0x5C8];
    Tree field_5C8;
    s32 state;
    u8 unknown_5D8[0x24];
    Ref<Mission> mission;
    u8 unknown_600[0x4];
    Ref<char> field_604;
    u8 unknown_608[0x4];
    s32 entryKind;
    u8 field_610;
    u8 unknown_611[0x3];
    s32 gameMode;
    u8 unknown_618[0x4];
    u8 oneSlotAlways;
    u8 unknown_61D[0x27];
    s32 field_644;
    s32 siteRevision;
    float clock;
    u8 profile_650[0x3C];
    String field_68C;
    u8 unknown_694[0xC];
    String field_6A0;
    u8 unknown_6A8[0xA0];
    PartySlot partySlots[8];
    u8 unknown_1008[0x24];
    s32 field_102C;
    s32 field_1030;
    u8 unknown_1034[0x898];
    Ref<Player> players[8];
    s32 localPlayer;
    u8 unknown_18F0[0x20];
    s32 partyClasses[8];
    u8 unknown_1930[0xC];
    u8 controlsUnit;
    u8 unknown_193D[0xCB];
    Ref<ScriptHost> scriptHost;
    u8 lua[0x4DB];
    u8 field_1EE7;
    u8 unknown_1EE8[0x8];
    u8 session[0xF4];
    s32 sessionMode;
    u8 unknown_1FE8[0x1F0];
    s32 field_21D8;
    s32 messageManager;
    u8 unknown_21E0[0x4FA8];
    Ref<ReloadName> reloadName;
};
static_assert(sizeof(Game) == 0x718C);
struct SoundManager {
    u8 unknown_0[0x4C];
    float level;
    u8 unknown_50[0x1C];
    float field_6C;
};
static_assert(sizeof(SoundManager) == 0x70);
struct MissionRecords {
    u8 unknown_0[0x28];
    u32 first;
};
static_assert(sizeof(MissionRecords) == 0x2C);
struct RecordHolder {
    u8 unknown_0[0x5C];
    Ref<MissionRecords> records;
};
static_assert(sizeof(RecordHolder) == 0x60);
struct InGameInterface {
    u8 unknown_0[0x40];
    s32 hudRoot;
    u8 unknown_44[0xC4];
};
static_assert(sizeof(InGameInterface) == 0x108);
struct Hints {
    u8 unknown_0[0x8];
    s32 field_8;
    u8 unknown_C[0x8];
    u8 warningsLoaded[4];
};
static_assert(sizeof(Hints) == 0x18);
struct InputOwner {
    u8 unknown_0[0x64];
    u8 loading;
};
static_assert(sizeof(InputOwner) == 0x65);
struct ReconView {
    u8 unknown_0[0x210];
    s32 team;
};
static_assert(sizeof(ReconView) == 0x214);
struct ModeHolder {
    u8 unknown_0[0x48];
    s32 field_48;
};
static_assert(sizeof(ModeHolder) == 0x4C);
struct Deletable {
    u32 table;
};
static_assert(sizeof(Deletable) == 0x4);
#pragma pack(pop)
}
