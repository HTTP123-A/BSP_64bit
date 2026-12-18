// bow_wave.cpp - the bow wave of a plane on the water: its effect copies are kept in 16-byte records, filled from one source.
#include "own/shared/game.h"
#include "own/shared/x87_copy.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace planes_bow_wave {
namespace {
using namespace ::game;

struct Counted { u32 table; u32 users; };                                 // the game's counted object (an effect definition)
struct Source { Ref<Counted> effect; float x, y, z; };
struct Record { Ref<Counted> effect; float x, y, z; };
static_assert(sizeof(Source) == 16 && sizeof(Record) == 16);
static_assert(offsetof(Source, x) == 4 && offsetof(Source, z) == 0xC && offsetof(Record, x) == 4 && offsetof(Record, z) == 0xC);

u32 windows(u32 import) { return x32::m32(import); }                       // a function of Windows, through the game's import table
void hold(Counted* c) { call(windows(::game::exe::var::imports::interlockedIncrement), 0, {&c->users}); }

// 7CD2F0
// `count` records from `first` on become copies of the source: the effect (held once more) and the three numbers. A record
// at address 0 is skipped, as the game's placement does. The three words after the source are the caller's, not read
void fillRetainedCopies(Record* first, u32 count, const Source* source, u32, u32, u32) {
    for (u32 index = 0; index != count; ++index) {
        const u32 at = addressOf(first) + index * static_cast<u32>(sizeof(Record));
        if (at == 0) continue;
        Record& record = *x32::gp<Record>(at);
        record.effect.address = 0;
        if (Counted* effect = source->effect.get()) {
            record.effect.address = addressOf(effect);
            hold(effect);
        }
        record.x = x87Copy(source->x);
        record.y = x87Copy(source->y);
        record.z = x87Copy(source->z);
    }
}

// 7CDDB0
// the records [first, first + count) are filled from the source; the answer is the place after them. The call hands
// the callee the bow wave's address with its low byte cleared as its last word
u32 fillCopiesAt(u32 self, u32 first, u32 count, u32 source) {
    callRegisters(::game::exe::fn::planes::BSP_PlaneBowWaveDefinition_FillRetainedCopies, first, count, {source, self, source, self & ~255u});
    return count * static_cast<u32>(sizeof(Record)) + first;
}

x32::Rep rows[] = {
    {0x7CD2F0, "planes_bow_wave", "fillRetainedCopies", GAME_REGISTERS(fillRetainedCopies)},
    {0x7CDDB0, "planes_bow_wave", "fillCopiesAt", GAME_MEMBER(fillCopiesAt)},
};
const bool installed = install(rows);
extern "C" const x32::Fn k3a_007CD2F0 = GAME_REGISTERS(fillRetainedCopies); extern "C" void k3_007CD2F0(x32::Cpu& c) { k3a_007CD2F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007CDDB0 = GAME_MEMBER(fillCopiesAt); extern "C" void k3_007CDDB0(x32::Cpu& c) { k3a_007CDDB0(c); }   // K3 direct target
}  // namespace
}  // namespace planes_bow_wave
