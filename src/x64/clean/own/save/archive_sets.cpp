// archive_sets.cpp - sets of numbers in a saved mission: what a script listens for (which units, which kinds of event, which zones). A set is a part with one numbered line per member.
#include "own/mission/archive.h"
#include "own/shared/containers.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace save {
namespace {
using namespace game;
namespace exe = ::game::exe;
using mission::Archive; using mission::ArchivePart;
constexpr char kModule[] = "save_archive_sets";
template <class T> struct MemberSet { u32 unknown00; Tree<T> members; };  // unknown00: ? the set is a member of a listener object
static_assert(sizeof(MemberSet<s32>) == 0x10);

// archive [key] = { [0] = first member, [1] = the next one, ... }
template <class T> void saveSet(const Archive* archive, const MemberSet<T>* set, u32 keyKind, u32 key) {
    const ArchivePart part(*archive, {keyKind, key});
    s32 line = 0;
    for (const T member : set->members) {
        if constexpr (sizeof(T) == sizeof(u8)) archive->writeByte(line++, member);
        else archive->write(line++, static_cast<s32>(member));
    }
}
// The members come on top of those that are in the set. The names of the lines do not matter
template <class T, u32 kInsert> void loadSet(const Archive* archive, MemberSet<T>* set, u32 keyKind, u32 key) {
    struct Place { u32 tree, node; u8 isNew; } place;                     // answer of an insertion, not looked at
    const ArchivePart part(*archive, {keyKind, key});
    T member = 0;
    for (const Archive::Names::Entry& line : Archive::Names(*archive, true)) {                                                         // all: saveSet numbers its lines, they have no names
        archive->read(line.key(), member);
        call(kInsert, &set->members, {&place, &member});
    }
}

void saveUnits(const Archive* archive, const MemberSet<u16>* set, u32 keyKind, u32 key) { saveSet(archive, set, keyKind, key); }
void saveNumbers(const Archive* archive, const MemberSet<s32>* set, u32 keyKind, u32 key) { saveSet(archive, set, keyKind, key); }
void saveAnswers(const Archive* archive, const MemberSet<u8>* set, u32 keyKind, u32 key) { saveSet(archive, set, keyKind, key); }             // yes or no
void loadNumbers(const Archive* archive, MemberSet<s32>* set, u32 keyKind, u32 key) { loadSet<s32, exe::fn::other::fn_971250>(archive, set, keyKind, key); }
void loadAnswers(const Archive* archive, MemberSet<u8>* set, u32 keyKind, u32 key) { loadSet<u8, exe::fn::save::fn_971310>(archive, set, keyKind, key); }

x32::Rep rows[] = {
    {EXE_ROW(fn::files::BSP_ArchiveWriter_SaveEntitySet), kModule, "saveUnits", GAME_REGISTERS(saveUnits)},
    {EXE_ROW(fn::files::BSP_ArchiveWriter_SaveIntSet), kModule, "saveNumbers", GAME_REGISTERS(saveNumbers)},
    {EXE_ROW(fn::files::BSP_ArchiveWriter_SaveBoolSet), kModule, "saveAnswers", GAME_REGISTERS(saveAnswers)},
    {EXE_ROW(fn::saved::loadNumbers), kModule, "loadNumbers", GAME_REGISTERS(loadNumbers)},
    {EXE_ROW(fn::files::BSP_ArchiveReader_LoadBoolSet), kModule, "loadAnswers", GAME_REGISTERS(loadAnswers)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace save
extern "C" const x32::Fn k3a_0096E3A0 = GAME_REGISTERS(::save::saveUnits); extern "C" void k3_0096E3A0(x32::Cpu& c) { k3a_0096E3A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0096E460 = GAME_REGISTERS(::save::saveNumbers); extern "C" void k3_0096E460(x32::Cpu& c) { k3a_0096E460(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0096E520 = GAME_REGISTERS(::save::saveAnswers); extern "C" void k3_0096E520(x32::Cpu& c) { k3a_0096E520(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009722D0 = GAME_REGISTERS(::save::loadNumbers); extern "C" void k3_009722D0(x32::Cpu& c) { k3a_009722D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00972390 = GAME_REGISTERS(::save::loadAnswers); extern "C" void k3_00972390(x32::Cpu& c) { k3a_00972390(c); }   // K3 direct target
