// archive.h - the tree of named values in which profiles, checkpoints and settings are kept. The same calls serve text, binary and memory files.
#pragma once
#include "mission_game.h"

namespace mission { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace mission {
// Names are passed as text (kind 0) or as a number (kind 1); values as a number (1) or a float (2), for reading as a pointer to it.
class Archive {
public:
    enum Kind : u32 { kText = 0, kName = 0, kWhole = 1, kFloat = 2, kYesNo = 3 };
    struct Key {
        u32 kind, value;
        Key(const char* name) : kind(kName), value(addressOf(name)) {}
        Key(const Ref<char>& name) : kind(kName), value(name.address) {}
        Key(const String& name) : Key(name.text()) {}
        Key(s32 index) : kind(kWhole), value(static_cast<u32>(index)) {}
        Key(u32 kind, u32 value) : kind(kind), value(value) {}
    };
    // the names in the part that is open; the game gives at most 250. An entry without a name has its number in the place of the name (address 1, 2, ...):
    // it is left out, unless the reader asks for all
    class Names {
    public:
        explicit Names(const Archive& archive, bool all = false) {
            for (Entry& entry : entries_) entry.kind = ~0u;
            count_ = 0;
            callVirtual(&archive, kListSlot, {this});
            if (all) return;
            const s32 found = count_;
            count_ = static_cast<s32>(std::remove_if(entries_, entries_ + found, [](const Entry& entry) { return entry.kind != kName || !entry.name; }) - entries_);
            if (count_ != found) x32::glog("saved game: %d entries without a name are left out", found - count_);
        }
        struct Entry {
            u32 kind;
            Ref<char> name;
            Key key() const { return {kind, name.address}; }
        };
        const Entry* begin() const { return entries_; }
        const Entry* end() const { return entries_ + count_; }
    private:
        Entry entries_[250];
        s32 count_;
    };

    void open(Key key) const { callVirtual(this, kOpenSlot, {key.kind, key.value}); }
    void close() const { callVirtual(this, kCloseSlot); }

    void write(Key key, s32 value) const { callVirtual(this, kWriteSlot, {key.kind, key.value, kWhole, value}); }
    void write(Key key, float value) const { callVirtual(this, kWriteSlot, {key.kind, key.value, kFloat, value}); }
    void write(Key key, bool value) const { callVirtual(this, kWriteSlot, {key.kind, key.value, kYesNo, value}); }
    void writeByte(Key key, u8 value) const { callVirtual(this, kWriteSlot, {key.kind, key.value, kYesNo, value}); }              // a yes / no as it is in memory
    void write(Key key, const String& value) const { callVirtual(this, kWriteSlot, {key.kind, key.value, kText, value.text()}); }
    void writeText(Key key, const char* value) const { callVirtual(this, kWriteSlot, {key.kind, key.value, kText, value}); }                   // in the memory of the game
    template <class T> void writeUnlessZero(Key key, T value) const { if (value != 0) write(key, value); }

    bool has(Key key) const { return callVirtual<bool>(this, kHasSlot, {key.kind, key.value}); }
    void read(Key key, s32& to) const { callVirtual(this, kReadSlot, {key.kind, key.value, kWhole, &to}); }
    void read(Key key, float& to) const { callVirtual(this, kReadSlot, {key.kind, key.value, kFloat, &to}); }
    void read(Key key, u8& to) const { callVirtual(this, kReadSlot, {key.kind, key.value, kYesNo, &to}); }
    void read(Key key, String& to) const { callVirtual(this, kReadSlot, {key.kind, key.value, kText, &to}); }
    template <class T> void readIfThere(Key key, T& to) const { if (has(key)) read(key, to); }
    void readOr(Key key, s32& to, s32 otherwise) const { callVirtual(this, kReadOrSlot, {key.kind, key.value, kWhole, &to, kWhole, otherwise}); }
    void readOr(Key key, u8& to, bool otherwise) const { callVirtual(this, kReadOrSlot, {key.kind, key.value, kYesNo, &to, kYesNo, otherwise}); }
    void readOr(Key key, float& to, float otherwise) const { callVirtual(this, kReadOrSlot, {key.kind, key.value, kFloat, &to, kFloat, otherwise}); }
    void readOrZero(Key key, s32& to) const { readOr(key, to, 0); }
    void readOrZero(Key key, float& to) const { readOr(key, to, 0.0f); }
private:
    enum Slot { kOpenSlot = 1, kCloseSlot = 2, kWriteSlot = 3, kReadOrSlot = 3, kReadSlot = 4, kHasSlot = 5, kListSlot = 6 };       // writing and reading archives have tables of their own
    u32 table_;
};
// makes the file: the writer of the game behind the storage that is open now
struct FileWriter {
    u32 table = exe::vtable::FileWriter, state = 0;
    const Archive& archive() const { return *reinterpret_cast<const Archive*>(this); }
};
// a part of the archive, open until the end of the block
class ArchivePart {
public:
    ArchivePart(const Archive& archive, Archive::Key key) : archive_(archive) { archive.open(key); }
    ~ArchivePart() { archive_.close(); }
    ArchivePart(const ArchivePart&) = delete;
    ArchivePart& operator=(const ArchivePart&) = delete;
private:
    const Archive& archive_;
};
}  // namespace mission
