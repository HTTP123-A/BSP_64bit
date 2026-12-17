#pragma once
#include "../auto/auto_support.h"

namespace game::scene_entity_id_table_save_used {
#pragma pack(push, 1)
struct IdRecord;
struct EntityIdTable;
struct Writer;
struct Entity;
struct EntityRegistry;
struct Game;

struct IdRecord {
    u8 unknown_0[0x4];
    Ref<IdRecord> next;
    u16 id;
    u8 unknown_A[0x2];
};
static_assert(sizeof(IdRecord) == 0xC);
struct EntityIdTable {
    u8 unknown_0[0x4];
    s32 bank0Base;
    s32 bank0Records;
    u8 unknown_C[0x4];
    Ref<IdRecord> bank1Records;
};
static_assert(sizeof(EntityIdTable) == 0x14);
struct Writer {
    u32 table;
};
static_assert(sizeof(Writer) == 0x4);
struct Entity {
    u8 unknown_0[0x38];
    Ref<Entity> next;
    u8 unknown_3C[0x22];
    u8 field_5E;
    u8 unknown_5F[0x115];
    u16 id;
};
static_assert(sizeof(Entity) == 0x176);
struct EntityRegistry {
    u8 unknown_0[0x4];
    Ref<Ref<Entity>> first;
};
static_assert(sizeof(EntityRegistry) == 0x8);
struct Game {
    u8 unknown_0[0x19CC];
    Ref<EntityRegistry> entityRegistry;
};
static_assert(sizeof(Game) == 0x19D0);
#pragma pack(pop)
}
