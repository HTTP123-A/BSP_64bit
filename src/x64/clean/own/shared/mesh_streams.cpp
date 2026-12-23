// mesh_streams.cpp - see mesh_streams.h. Streams kInlineVertexStreams and above live in `extra`, keyed by the mesh's address;
// releaseAll (the mesh's destructor, scene/mesh.cpp) removes the entry before the game's pool gives the memory to the next mesh.
#include "mesh_streams.h"
#include <array>
#include <atomic>
#include <mutex>
#include <unordered_map>

namespace game::mesh_streams {
namespace {
Slots* slotsOf(const void* mesh) { return const_cast<Slots*>(static_cast<const Slots*>(mesh)); }
constexpr s32 kExtra = kMaxVertexStreams - kInlineVertexStreams;
struct Extra { std::array<Counted<CountedObject>, (kExtra > 0 ? kExtra : 1)> slots{}; };
std::mutex lock;
std::unordered_map<u32, Extra> extra;                                     // empty while kMaxVertexStreams == kInlineVertexStreams
thread_local const char* reading = nullptr;
std::atomic<int> logged{0};
void complain(const char* what, const void* mesh, s32 index, s32 count) {
    constexpr int kMostLines = 64;
    if (logged.fetch_add(1) < kMostLines)
        x32::glog("mesh streams: %s: file %s, mesh %08X, stream %d, the mesh has %d, limit %d; the stream is left out", what,
                  reading ? reading : "(not known)", addressOf(mesh), index, count, kMaxVertexStreams);
}
Counted<CountedObject>* slot(void* mesh, s32 index, bool make) {        // index already checked against the limit
    if (index < kInlineVertexStreams) return &slotsOf(mesh)->inside[index];
    if constexpr (kExtra > 0) {
        std::lock_guard<std::mutex> hold(lock);
        auto found = extra.find(addressOf(mesh));
        if (found == extra.end()) {
            if (!make) return nullptr;
            found = extra.emplace(addressOf(mesh), Extra{}).first;
        }
        return &found->second.slots[index - kInlineVertexStreams];        // unordered_map keeps its elements in place
    }
    return nullptr;
}
}  // namespace

s32 count(const void* mesh) { return slotsOf(mesh)->count; }
CountedObject* at(const void* mesh, s32 index) {
    const s32 n = count(mesh);
    if (index < 0 || index >= n || index >= kMaxVertexStreams) {
        complain("no such stream", mesh, index, n);
        return nullptr;
    }
    auto* place = slot(const_cast<void*>(mesh), index, false);
    return place ? place->get() : nullptr;
}
bool put(void* mesh, s32 index, CountedObject* stream) {                 // as the game's 0xB73BB0: the slots up to index are made (empty) first
    Slots* const s = slotsOf(mesh);
    if (index < 0 || index >= kMaxVertexStreams) {
        complain("too many streams", mesh, index, s->count);
        return false;
    }
    for (; s->count <= index; ++s->count) slot(mesh, s->count, true)->address = 0;
    slot(mesh, index, true)->set(stream);
    return true;
}
void releaseAll(void* mesh) {                                             // as the game's 0xB73E60: lets go, the count stays (the object ends)
    Slots* const s = slotsOf(mesh);
    const s32 n = std::min(s->count, kMaxVertexStreams);
    for (s32 i = 0; i < std::min(n, kInlineVertexStreams); ++i) {        // B73EC0: one user less, the slot keeps its word (the object ends)
        auto* stream = s->inside[i].get();
        if (stream && _InterlockedDecrement(reinterpret_cast<WinLong*>(&stream->users)) == 0) callVirtual(stream, 0);
    }
    if constexpr (kExtra > 0) {
        Extra mine;
        {
            std::lock_guard<std::mutex> hold(lock);
            auto found = extra.find(addressOf(mesh));
            if (found == extra.end()) return;
            mine = found->second;
            extra.erase(found);
        }
        for (auto& place : mine.slots) place.set(nullptr);                // outside the lock: deleting a stream may run game code
    }
}
s32 overflowMeshes() { std::lock_guard<std::mutex> hold(lock); return static_cast<s32>(extra.size()); }

ReadingFile::ReadingFile(const char* name) : before_(reading) { reading = name; }
ReadingFile::~ReadingFile() { reading = before_; }
const char* ReadingFile::name() { return reading; }
}  // namespace game::mesh_streams
