// mesh_streams_test.cpp - shared/mesh_streams.cpp alone, on fake meshes and streams in memory below 4 GB (as the game's).
// Build and run with both limits (tests/limits/run.py does it):  6 = the game's layout only, 16 = streams 6..15 in our table.
//   a read outside 0 .. count-1 gives nullptr and a log line, never the count as a pointer (the crash at 0000000A, 16/12)
//   a write at kMaxVertexStreams or above is refused and the mesh is unchanged; below it, the count grows as the game's 0xB73BB0 does
//   every stream put in has one user more while the mesh holds it, and none after releaseAll; our table is empty again
#define NOMINMAX
#include <windows.h>
#include "../../own/shared/mesh_streams.h"
#include <cstdarg>
#include <cstdio>

namespace x32 {
int logged = 0;
void glog(const char* format, ...) { ++logged; va_list a; va_start(a, format); vprintf(format, a); va_end(a); printf("\n"); }
int gameCalls = 0;                                                         // the test keeps a user of every stream: the game is never asked to delete one
Cpu* cur() { static Cpu cpu{}; return &cpu; }
void call(Cpu&, u32) { ++gameCalls; }
}
namespace {
using namespace game;
using game::limits::kInlineVertexStreams; using game::limits::kMaxVertexStreams;
int bad = 0;
void expect(bool ok, const char* what) { if (!ok) { ++bad; printf("FAIL %s\n", what); } }
struct FakeMesh { u8 bytes[0xBC]; };
u8* low = nullptr;
template <class T> T* lowObject(size_t& used) { T* t = reinterpret_cast<T*>(low + used); used += (sizeof(T) + 15) & ~size_t(15); std::memset(t, 0, sizeof(T)); return t; }
}  // namespace

int main() {
    low = static_cast<u8*>(VirtualAlloc(reinterpret_cast<void*>(0x30000000), 1 << 20, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE));
    if (!low) { printf("no memory below 4 GB\n"); return 2; }
    size_t used = 0;
    printf("kMaxVertexStreams %d, kInlineVertexStreams %d\n", kMaxVertexStreams, kInlineVertexStreams);
    constexpr int kStreams = 20;
    CountedObject* streams[kStreams];
    for (auto& s : streams) { s = lowObject<CountedObject>(used); s->table = 0x1234; s->users = 1; }                     // our own user: never deleted
    for (int round = 0; round < 3; ++round) {                             // the same memory again: the pool gives it to the next mesh
        auto* mesh = lowObject<FakeMesh>(used);
        auto* slots = reinterpret_cast<mesh_streams::Slots*>(mesh);
        expect(mesh_streams::count(mesh) == 0, "new mesh has no streams");
        const int before = x32::logged;
        expect(mesh_streams::at(mesh, 0) == nullptr && x32::logged == before + 1, "read of stream 0 of an empty mesh: nullptr, logged");
        for (int i = 0; i < kMaxVertexStreams; ++i) expect(mesh_streams::put(mesh, i, streams[i]), "put below the limit");
        expect(mesh_streams::count(mesh) == kMaxVertexStreams && slots->count == kMaxVertexStreams, "count = limit");
        for (int i = 0; i < kMaxVertexStreams; ++i) expect(mesh_streams::at(mesh, i) == streams[i] && streams[i]->users == 2, "each stream read back, one user more");
        const int logs = x32::logged;
        expect(!mesh_streams::put(mesh, kMaxVertexStreams, streams[kStreams - 1]) && x32::logged == logs + 1, "put at the limit refused, logged");
        expect(streams[kStreams - 1]->users == 1 && mesh_streams::count(mesh) == kMaxVertexStreams, "refused stream untouched, count unchanged");
        expect(mesh_streams::at(mesh, kMaxVertexStreams) == nullptr, "read at the count: nullptr (was: the count as a pointer)");
        expect(mesh_streams::at(mesh, -1) == nullptr, "read at -1: nullptr");
        expect(reinterpret_cast<u8*>(&slots->count) - mesh->bytes == 0x7C && slots->count == kMaxVertexStreams, "the count field is still the count");
        expect(mesh_streams::overflowMeshes() == (kMaxVertexStreams > kInlineVertexStreams ? 1 : 0), "our table holds the mesh only above the inline slots");
        mesh_streams::put(mesh, 1, streams[kStreams - 2]);                 // replace one: the old one loses its user
        expect(streams[1]->users == 1 && streams[kStreams - 2]->users == 2, "replacing a stream moves the user");
        mesh_streams::releaseAll(mesh);
        bool none = true;
        for (auto* s : streams) none &= s->users == 1;
        expect(none, "after releaseAll no stream has our user");
        expect(mesh_streams::overflowMeshes() == 0, "our table is empty after releaseAll");
        used -= (sizeof(FakeMesh) + 15) & ~size_t(15);                     // the next round gets the same address
    }
    {                                                                      // growing by a last index, as 0xB73BB0: the slots between are empty
        auto* mesh = lowObject<FakeMesh>(used);
        const int last = kMaxVertexStreams - 1;
        expect(mesh_streams::put(mesh, last, streams[0]), "put last below the limit");
        expect(mesh_streams::count(mesh) == last + 1 && mesh_streams::at(mesh, 0) == nullptr && mesh_streams::at(mesh, last) == streams[0], "slots before are empty");
        mesh_streams::releaseAll(mesh);
        expect(streams[0]->users == 1 && mesh_streams::overflowMeshes() == 0, "released");
    }
    expect(x32::gameCalls == 0, "no call into the game");
    printf("mesh_streams_test (limit %d): %s, %d failed\n", kMaxVertexStreams, bad ? "FAIL" : "PASS", bad);
    return bad ? 1 : 0;
}
