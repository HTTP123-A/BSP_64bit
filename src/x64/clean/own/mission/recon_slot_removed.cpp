// by hand: W1 fix, 22.12.2026 (B20.0 judge: a World twin row whose body was a port that the judge cannot see); from the machine code of 806F00
// recon_slot_removed.cpp - a unit leaves the recon of a side: nothing while the world is stopped (world::State.active, not the shell byte +4AC); else, for
// every class id that Recon_ScanClassIds (806480) lists and the unit is of (its function 0x17), its node in the class lists (seen +34, B +4C0, C +94C:
// one list per class each) goes, with its entries in the summary lists (seen: DD8, E08; B: DE4, DFC, E08; C: DF0, DFC, E08); the record is deleted and
// the node freed. The class table is asked again at every turn of the loop, as the exe does.
#include "own/scene/world_state.h"
#include "own/shared/owners.h"
#include "own/auto/auto_support.h"
#include <cstddef>

namespace game::mission_recon_slot_removed {
namespace {
constexpr int kClasses = 97, kKinds = 3;
#pragma pack(push, 1)
struct Record { u32 table; u32 entity; };                                   // a record of the recon: the entity it is about
struct Node { Ref<Node> before, next; Ref<Record> record; };
struct List { s32 count; Ref<Node> first, last; };
struct Recon {
    u8 unknown00[0x28];
    u32 side;
    u8 unknown2C[8];
    List classes[kKinds][kClasses];                                          // seen, B, C
    List seen, b, c, bc, all;                                                // the summary lists
};
struct ClassIds { u8 unknown00[0x10]; Ref<u32> ids; s32 count; };
struct Player { u8 unknown00[0x28]; u32 side; };
struct Game {
    u8 unknown0000[0x18CC];
    Ref<Player> players[8];
    s32 localPlayer;
    u8 unknown18F0[0x193C - 0x18F0];
    u8 reconChanged;                                                         // 0: the recon of the own side changed
    u8 unknown193D[0x19CC - 0x193D];
    u32 world;
};
#pragma pack(pop)
static_assert(offsetof(Recon, classes) == 0x34 && offsetof(Recon, classes[1]) == 0x4C0 && offsetof(Recon, classes[2]) == 0x94C && offsetof(Recon, seen) == 0xDD8 && offsetof(Recon, all) == 0xE08);
static_assert(offsetof(Game, localPlayer) == 0x18EC && offsetof(Game, reconChanged) == 0x193C && offsetof(Game, world) == 0x19CC);

Game* theGame() { return ::owners::game<Ref<Game>>().get(); }
ClassIds* classIds() { return call<ClassIds*>(::game::exe::fn::other::BSP_Recon_ScanClassIds, 0); }
void release(Node* node) { call(::game::exe::fn::ship::deleteSlot, 0, {node}); }
void unlink(List& list, Node* node) {
    if (node->before) node->before->next = node->next; else list.first = node->next;
    if (node->next) node->next->before = node->before; else list.last = node->before;
    --list.count;
}
void erase(List& list, const Record* record) {                              // the first node of the list with this record
    for (Node* node = list.first.get(); node; node = node->next.get()) {
        if (node->record.get() != record) continue;
        unlink(list, node);
        release(node);
        return;
    }
}
// 806F00
void ReconSlot_OnUnitRemoved(Recon* self, void* unit) {
    if (::world::stateOf(theGame()->world).active == 0) return;
    const u32 entity = callVirtual(unit, 1);
    if (classIds()->count <= 0) return;
    s32 i = 0;
    do {
        const u32 id = classIds()->ids.get()[i];
        if (callVirtual<u32>(pointer<void>(entity), 0x17, {id}) & 0xFF) {
            int kind = -1;
            Node* node = nullptr;
            for (int k = 0; k < kKinds && kind < 0; ++k)
                for (node = self->classes[k][id].first.get(); node; node = node->next.get())
                    if (node->record->entity == entity) {
                        kind = k;
                        break;
                    }
            if (kind >= 0) {
                const Record* record = node->record.get();
                if (kind == 0) erase(self->seen, record);
                else {
                    erase(kind == 1 ? self->b : self->c, record);
                    erase(self->bc, record);
                }
                erase(self->all, record);
                unlink(self->classes[kind][id], node);
                if (node->record) callVirtual(node->record.get(), 0, {1});     // deleting destructor
                release(node);
                Game* game = theGame();                                      // the own side's recon changed
                if (game->localPlayer >= 0 && game->localPlayer <= 7 && self->side == game->players[game->localPlayer]->side) game->reconChanged = 0;
            }
        }
        ++i;
    } while (i < classIds()->count);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_ReconSlot_OnUnitRemoved), "mission_recon_slot_removed", "ReconSlot_OnUnitRemoved", GAME_MEMBER(ReconSlot_OnUnitRemoved)},
};
const bool installed = install(rows);
}  // namespace
}
