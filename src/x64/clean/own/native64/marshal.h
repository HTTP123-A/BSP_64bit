// marshal.h - the bridge between a game object in the exe's layout (the shell, Legacy32, below 4 GB) and its 64-bit twin (an owner, shared/handles.h).
// BÃ†Â°Ã¡Â»â€ºc 2a S1 (docs/proposals/STEP2_NATIVE64_OBJECTS_1219.md Ã‚Â§2.8, docs/arch/test_tools.md "Twin judge").
//
//   tools/native64/types/<Type>.tsv  one line per exe field: offset, size, shell member, native member, rule (copy, ptr->ptr, ptr->handle(owners),
//                                    String->std::string, Array->vector(T), ignore(reason)), and the rows judged as twins
//   tools/native64/marshal_gen.py    writes own/native64/marshal_<type>.h: importFrom(shell, native, check), exportTo(native, shell), the rows
//
// The game imports a shell once (Owners<T>::adopt: an object made before its owner); the judge runs every twin row as import -> the row -> export and
// compares the shell bytes with the exe. Check decides what import may follow: in the game every pointer is taken (known == nullptr); in the judge a
// pointer that lies in no block the judge knows makes the case INVALID-INPUT (recorded, not failed).
#pragma once
#include "own/shared/handles.h"
#include <cstdio>
#include <cstring>
#include <cstdint>
#include <iterator>
#include <type_traits>
#include <vector>

// The judge's view of a twin row (judge/eps/patch_twin.py declares the same struct, field for field; test_rules compares the two).
extern "C" {
struct FsTwinRow {
    std::uint32_t va, mode, mask_off, mask_size, self_arg;          // mode: 1 import before the row, 2 export after it; self_arg 0 = ecx, k = stack argument k
    const char* type; const char* name; const char* notes; const char* mask_why;
    int (*import_shell)(std::uint32_t self, int (*known)(std::uint32_t, std::uint32_t), char* why, std::uint32_t why_n);   // 1 = imported, 0 = INVALID-INPUT
    void (*export_shell)(std::uint32_t self);
    int (*check_shell)(std::uint32_t self, int (*known)(std::uint32_t, std::uint32_t), char* why, std::uint32_t why_n);    // 1 ok, 0 INVALID-INPUT, -1 round trip differs
    const FsTwinRow* next;
};
const FsTwinRow* fs_twin_find(std::uint32_t va);                    // own/native64/twin.cpp
}

namespace game::native64 {
// A row may need a second owner. Both registrations run before the judge starts.
struct TwinExtension {
    std::uint32_t va;
    void (*attach)(FsTwinRow&);
    TwinExtension* next = nullptr;
};
void extendTwinRow(TwinExtension* extension);
void addTwinRow(FsTwinRow* row);                                   // own/native64/twin.cpp
// Export writes back EVERY owner there is, of every type, not only the one of `this`: a row may make its object itself (its address is the answer), change
// the owner of another object, or adopt one. The judge forgets all owners before each run, so the owners there are were imported or made by this run.
void addExporter(void (*exportAll)());                             // own/native64/twin.cpp
void exportEverything();
// Only in the judge: our row calls a function of the exe by its address, and the code behind it is the exe's, which reads and writes the shell (in the game that function is a row of ours and
// works on the owner). Around such a call the owners' words go into the shells, and come back from them. (judge/eps/patch_twincall.py)
void addMeeting(void (*leave)(), void (*comeBack)());              // own/native64/twin.cpp

// The judge's list of the blocks it knows, as the row's import got it; the game never sets it (nullptr). A Check made later in the same row (the
// import after an exe call in a meeting, comeBackAll) takes it too: there a made-up word (a float in a pointer, 9EB660) is refused, not followed.
using KnownBlocks = int (*)(std::uint32_t, std::uint32_t);
inline KnownBlocks& judgeKnown() { static KnownBlocks known = nullptr; return known; }
inline void rememberKnown(KnownBlocks known) { if (known) judgeKnown() = known; }
// What import may follow. known == nullptr (the game): everything.
struct Check {
    int (*known)(std::uint32_t, std::uint32_t) = judgeKnown();
    char why[240] = "";
    bool fail(const char* field, std::uint32_t address, const char* what) {
        std::snprintf(why, sizeof why, "%s = %08X %s", field, address, what);
        return false;
    }
    bool pointer(std::uint32_t address, std::uint32_t bytes, const char* field) {   // 0 = an empty pointer, always fine
        if (address == 0 || known == nullptr || known(address, bytes ? bytes : 1)) return true;
        return fail(field, address, "points into no block the judge knows");
    }
    // `count` items of `each` bytes from address: all of them must lie in a known block. The size is worked out in 64 bits: a made-up count of 2^30 pointers is 0 bytes in 32
    // (S3b 20.12: it passed the check, and the import then walked 2^30 places for ever)
    bool block(std::uint32_t address, std::int64_t count, std::uint32_t each, const char* field) {
        const std::uint64_t bytes = static_cast<std::uint64_t>(count) * each;
        if (bytes > 0xFFFFFFFFull) return fail(field, address, "is a block of 4 GB or more");
        return pointer(address, static_cast<std::uint32_t>(bytes), field);
    }
};
struct Span { std::uint32_t offset, size; };
#if defined(BSP_WORD_WATCH)
// The words of type table M that live in the owner: all of the shell but what the table ignores. Two tables may share one owner type (cameras): then only the words both name.
template <class M> const watch::Layout& movedWords(const watch::Layout* before, int (*differs)(std::uint32_t, std::uint32_t, std::uint32_t),
                                                   int (*owned)(std::uint32_t, std::uint32_t, std::uint32_t, unsigned char*)) {
    static watch::Layout layout;
    const auto shared = [before](std::uint32_t at) {
        if (!before) return true;
        for (const auto& w : before->words) if (at >= w.offset && at < w.offset + w.bytes) return true;
        return false;
    };
    layout = {M::kType, {}, differs, owned};
    for (std::uint32_t at = 0; at < M::kSize; ++at) {
        bool stays = !shared(at);
        for (int i = 0; i < M::kIgnoredCount; ++i) stays |= at - M::kIgnored[i].offset < M::kIgnored[i].size;
        if (stays) continue;
        if (!layout.words.empty() && layout.words.back().offset + layout.words.back().bytes == at) ++layout.words.back().bytes;
        else layout.words.push_back({at, 1});
    }
    return layout;
}
#endif
struct FixedWord { std::uint32_t va; const char* name; std::uint32_t size; };   // a word of the exe's fixed data that moved into a settings owner (S3a)

// A pointer to a shell, in the shell (a struct with a 32-bit `address`) or in the native object (a real pointer, or such a struct).
template <class P> std::uint32_t shellAddress(const P& from) {
    if constexpr (std::is_pointer_v<P>) {
        const auto at = reinterpret_cast<std::uintptr_t>(from);
        if (at >> 32) ownerStop("a native pointer to a shell lies above 4 GB", from);      // a shell lies in the game's memory: anything else must never be cut
        return static_cast<std::uint32_t>(at);
    } else return from.address;
}
template <class P> void setPointer(P& to, std::uint32_t address) {
    if constexpr (std::is_pointer_v<P>) to = reinterpret_cast<P>(static_cast<std::uintptr_t>(address));
    else to.address = address;
}
enum : std::uint32_t { kTwinImport = 1, kTwinExport = 2, kTwinShared = 4, kTwinStopped = 8 };   // shared: the shell is one object of the game (a pool), not the `this` of the row. stopped: export also when our run was ended in the middle (judge/eps/patch_twinstop.py)
// via: a row whose `this` is another object that holds the shells (a Cloud holds its kind): the name of the finder that lists the shells (ThroughTwin), or null
struct TwinRowSpec { std::uint32_t va; const char* name; std::uint32_t mode, maskOffset, maskSize; const char* maskWhy; const char* via = nullptr; std::uint32_t selfArg = 0; };   // selfArg: the shell is stack argument k, not ecx

// The handle of another object's owner (rule ptr->handle). An object of the game that has no owner yet gets one from its own shell by its own marshaller M,
// as in the game (Owners<T>::adopt); before 20.12 the rule only looked the owner up, and every made-up object of the judge was "no live object".
template <class L, class M, class N> bool handleFor(Owners<N>& owners, std::uint32_t address, Handle& to, Check& check, const char* field) {
    to = Handle{};
    if (address == 0) return true;
    if (!check.pointer(address, M::kSize, field)) return false;
    to = owners.handleOf(address);
    if (to) return true;
    N* made = owners.make(address);                                     // first, so that an object that points back finds this handle
    to = owners.handleOf(address);
    {
        [[maybe_unused]] const watch::Pause reading{};
        if (M::importFrom(*reinterpret_cast<const L*>(static_cast<std::uintptr_t>(address)), *made, check)) return true;
    }
    owners.drop(address);
    to = Handle{};
    return false;
}

// The owner of another object itself (rule ptr->owner): the native member is a plain N*. Only for objects that end together with, or unlinked by, the one that points.
template <class L, class M, class N> bool ownerFor(Owners<N>& owners, std::uint32_t address, N*& to, Check& check, const char* field) {
    Handle handle;
    to = nullptr;
    if (!handleFor<L, M>(owners, address, handle, check, field)) return false;
    to = owners.get(handle);
    return true;
}

// ---- fixed data of the exe whose owner is one settings object (type tables with `fixed` lines): no shell, the words lie at fixed addresses.
struct NoFixed {
    static constexpr bool kAny = false;
    static void importFixed() {}
    static int checkFixed(char*, std::uint32_t) { return 1; }
};
template <class N, class M, N& (*SETTINGS)()> struct FixedTwin {
    static constexpr bool kAny = true;
    static unsigned char* inTheExe(std::size_t i) { return reinterpret_cast<unsigned char*>(static_cast<std::uintptr_t>(M::kFixed[i].va)); }
    static inline bool taken = false;                                    // in this run: only then do the words go back (a row that never asked for the settings must leave the exe's words alone)
    static void importFixed() {
        taken = true;
        M::importFixed(SETTINGS(), [](std::size_t i) { return inTheExe(i); });
        if constexpr (requires { SETTINGS().isSet; }) SETTINGS().isSet = true;                // settings that know whether the program filled them
    }
    static void forget(void*) { taken = false; N& settings = SETTINGS(); settings = N{}; }
    static void exportFixed() { if (taken) M::exportFixed(SETTINGS(), [](std::size_t i) { return inTheExe(i); }); }
    static int checkFixed(char* why, std::uint32_t whyBytes) {           // export(import(x)) == x, into a copy that starts with every byte turned over
        constexpr std::size_t kMost = 8;
        N probe{};
        M::importFixed(probe, [](std::size_t i) { return inTheExe(i); });
        unsigned char out[std::size(M::kFixed)][kMost];
        for (std::size_t i = 0; i < std::size(M::kFixed); ++i)
            for (std::uint32_t k = 0; k < M::kFixed[i].size; ++k) out[i][k] = static_cast<unsigned char>(~inTheExe(i)[k]);
        M::exportFixed(probe, [&out](std::size_t i) { return out[i]; });
        for (std::size_t i = 0; i < std::size(M::kFixed); ++i)
            if (std::memcmp(out[i], inTheExe(i), M::kFixed[i].size) != 0) {
                if (why && whyBytes) std::snprintf(why, whyBytes, "%s fixed word %s: export(import) differs", M::kType, M::kFixed[i].name);
                return -1;
            }
        return 1;
    }
    // the rows with no object at all: only the fixed words go over and back
    static int importRow(std::uint32_t, int (*)(std::uint32_t, std::uint32_t), char*, std::uint32_t) { importFixed(); return 1; }
    static void exportRow(std::uint32_t) { exportEverything(); }
    static int checkRow(std::uint32_t, int (*)(std::uint32_t, std::uint32_t), char* why, std::uint32_t whyBytes) { return checkFixed(why, whyBytes); }
    static void comeBack() {
        if (!taken) return;
        N& settings = SETTINGS();
        M::importFixed(settings, [](std::size_t i) { return inTheExe(i); });
    }
    static bool add() {
        static FsTwinRow rows[std::size(M::kRows)];
        addExporter(&exportFixed);
        addMeeting(&exportFixed, &comeBack);
        {                                                                // the harness's "forget every owner" (bsp_owners_reset) forgets the settings, too; the game never calls it
            std::lock_guard<std::mutex> lock(ownerSetsMutex());
            ownerSets().push_back(&taken);
            ownerResetters().push_back(&forget);
        }
        for (std::size_t i = 0; i < std::size(M::kRows); ++i) {
            const TwinRowSpec& s = M::kRows[i];
            if (s.va == 0) continue;                                     // a settings type with no rows of its own
            rows[i] = FsTwinRow{s.va, kTwinImport | kTwinExport, 0, 0, 0, M::kType, s.name, M::kNotes, nullptr, &importRow, &exportRow, &checkRow, nullptr};
            addTwinRow(&rows[i]);
        }
        return true;
    }
};

// The twin rows of one type: M = the generated marshaller (marshal_<type>.h), L = the shell type, N = the owner type, OWNERS = its Owners<N>,
// FIXED = the settings owner whose words the rows touch, too (FixedTwin, or NoFixed).
template <class L, class N, class M, Owners<N>& (*OWNERS)(), class FIXED = NoFixed> struct Twin {
    static L* shell(std::uint32_t self) { return reinterpret_cast<L*>(static_cast<std::uintptr_t>(self)); }
    static bool validSelf(std::uint32_t self, Check& check) {
        if (!check.pointer(self, M::kSize, "this")) return false;
        if constexpr (requires { M::live(self, check); }) return M::live(self, check);
        return true;
    }
    static void copyWhy(const Check& check, char* why, std::uint32_t whyBytes) { if (why && whyBytes) std::snprintf(why, whyBytes, "%s", check.why); }
    static int importShell(std::uint32_t self, int (*known)(std::uint32_t, std::uint32_t), char* why, std::uint32_t whyBytes) {
        rememberKnown(known); Check check; check.known = known;
        if (!validSelf(self, check)) { copyWhy(check, why, whyBytes); return 0; }
        FIXED::importFixed();
        N* to = OWNERS().make(self);
        if (M::importFrom(*shell(self), *to, check)) return 1;
        OWNERS().drop(self);
        copyWhy(check, why, whyBytes);
        return 0;
    }
    static void exportShell(std::uint32_t) { exportEverything(); }
    static void exportAll() { OWNERS().each([](std::uint32_t address, N& from) { M::exportTo(from, *shell(address)); }); }
    // a row that makes the object: nothing to read in the shell, only the fixed words go over
    static int importMaking(std::uint32_t, int (*)(std::uint32_t, std::uint32_t), char*, std::uint32_t) { FIXED::importFixed(); return 1; }
    static int checkMaking(std::uint32_t, int (*)(std::uint32_t, std::uint32_t), char* why, std::uint32_t whyBytes) { return FIXED::checkFixed(why, whyBytes); }
    // export(import(x)) == x on every byte the table does not ignore. The copy that export writes starts with every such byte turned over, so a byte
    // that no rule writes back (a field missing from the table) differs; container fields keep their words (their export keeps an unchanged shell).
    static int checkShell(std::uint32_t self, int (*known)(std::uint32_t, std::uint32_t), char* why, std::uint32_t whyBytes) {
        rememberKnown(known); Check check; check.known = known;
        if (!validSelf(self, check)) { copyWhy(check, why, whyBytes); return 0; }
        const unsigned char* x = reinterpret_cast<const unsigned char*>(shell(self));
        N native{};
        if (!M::importFrom(*shell(self), native, check)) { copyWhy(check, why, whyBytes); return 0; }
        if (const int fixed = FIXED::checkFixed(why, whyBytes); fixed != 1) return fixed;
        alignas(L) unsigned char out[sizeof(L)];
        std::memcpy(out, x, sizeof(L));
        for (std::uint32_t i = 0; i < sizeof(L); ++i) if (!inside(M::kContainers, M::kContainerCount, i)) out[i] = static_cast<unsigned char>(~x[i]);
        M::exportTo(native, *reinterpret_cast<L*>(out));
        for (std::uint32_t i = 0; i < sizeof(L); ++i)
            if (out[i] != x[i] && !inside(M::kIgnored, M::kIgnoredCount, i)) {
                if (why && whyBytes) std::snprintf(why, whyBytes, "%s +%X: shell %02X, export(import) %02X (%s)", M::kType, i, x[i], out[i], M::kUncovered);
                return -1;
            }
        return 1;
    }
    static bool inside(const Span* spans, int count, std::uint32_t at) {
        for (int i = 0; i < count; ++i) if (at >= spans[i].offset && at < spans[i].offset + spans[i].size) return true;
        return false;
    }
    // Every type meets the exe's code that its rows call (addMeeting above). The words only: no pointer is followed, as an object may have ended in the callee.
    // A list in the shell has no rule for the way back (its export may ask the game for a new block): such a type (CloudPuffs) does not meet.
    static constexpr bool kMeets = M::kContainerCount == 0;
    static void leaveAll() { OWNERS().each([](std::uint32_t at, N& owner) { if (covers(owner)) M::exportTo(owner, *shell(at)); }); }
    static void comeBackAll() { OWNERS().each([](std::uint32_t at, N& owner) { Check all; if (covers(owner) && !M::importFrom(*shell(at), owner, all)) ownerStop(all.why, shell(at)); }); }
    // Two shells of different length may share one owner type (a camera without a mode): the longer one says which owners are its own.
    static bool covers(const N& owner) { if constexpr (requires { M::covers(owner); }) return M::covers(owner); else return (void)owner, true; }
#if defined(BSP_WORD_WATCH)
    // For the word watch: what the owner would write into the shell now, against what lies there.
    static int differs(std::uint32_t at, std::uint32_t offset, std::uint32_t bytes) {
        int answer = -1;
        if (kMeets && offset + bytes <= sizeof(L)) OWNERS().look(at, [&](N& owner) {
            if (!covers(owner)) return;
            alignas(L) unsigned char now[sizeof(L)];
            std::memcpy(now, shell(at), sizeof(L));
            M::exportTo(owner, *reinterpret_cast<L*>(now));
            answer = std::memcmp(now + offset, reinterpret_cast<const unsigned char*>(shell(at)) + offset, bytes) != 0;
        });
        return answer;
    }
    // The bytes the owner would write there now: the watch keeps them at a write to the old place, to see later whether the owner moved on since.
    static int owned(std::uint32_t at, std::uint32_t offset, std::uint32_t bytes, unsigned char* out) {
        int answer = -1;
        if (kMeets && offset + bytes <= sizeof(L) && bytes <= 16) OWNERS().look(at, [&](N& owner) {
            if (!covers(owner)) return;
            alignas(L) unsigned char now[sizeof(L)];
            std::memcpy(now, shell(at), sizeof(L));
            M::exportTo(owner, *reinterpret_cast<L*>(now));
            std::memcpy(out, now + offset, bytes);
            answer = 1;
        });
        return answer;
    }
#endif
    static bool add() {
        static FsTwinRow rows[std::size(M::kRows)];
#if defined(BSP_WORD_WATCH)
        OWNERS().watched = &movedWords<M>(OWNERS().watched, &differs, &owned);
#endif
        addExporter(&exportAll);
        if constexpr (kMeets) addMeeting(&leaveAll, &comeBackAll);
        for (std::size_t i = 0; i < std::size(M::kRows); ++i) {
            const TwinRowSpec& s = M::kRows[i];
            if (s.via) continue;                                         // a row of ThroughTwin
            const bool making = (s.mode & kTwinImport) == 0;
            const std::uint32_t mode = kTwinExport | (making && !FIXED::kAny ? 0u : static_cast<std::uint32_t>(kTwinImport));   // a destructor row exports, too: other owners and fixed words
            rows[i] = FsTwinRow{s.va, mode, s.maskOffset, s.maskSize, s.selfArg, M::kType, s.name, M::kNotes, s.maskWhy, making ? &importMaking : &importShell, &exportShell,
                                making ? &checkMaking : &checkShell, nullptr};
            addTwinRow(&rows[i]);
        }
        return true;
    }
};
// The rows of type M whose `this` is NOT the shell but an object that holds shells (S3b: a Cloud holds its kind, a Sky holds clouds that hold kinds). WHERE lists the
// shells of this object (every pointer it follows must lie in a known block, or it says why not: INVALID-INPUT); import makes and imports an owner for each one the
// run has none for yet, export is the same as for every twin row (every owner there is). The rows are the lines of the type table with `through(NAME)`.
template <class L, class N, class M, Owners<N>& (*OWNERS)(), bool (*WHERE)(std::uint32_t self, Check& check, std::vector<std::uint32_t>& shells)> struct ThroughTwin {
    using Plain = Twin<L, N, M, OWNERS>;
    static int importShell(std::uint32_t self, int (*known)(std::uint32_t, std::uint32_t), char* why, std::uint32_t whyBytes) {
        rememberKnown(known); Check check; check.known = known;
        std::vector<std::uint32_t> shells;
        if (!WHERE(self, check, shells)) { Plain::copyWhy(check, why, whyBytes); return 0; }
        std::vector<std::uint32_t> made;
        for (const std::uint32_t at : shells) {
            if (OWNERS().of(at)) continue;
            N* to = OWNERS().make(at);
            made.push_back(at);
            if (!M::importFrom(*Plain::shell(at), *to, check)) {
                for (const std::uint32_t gone : made) OWNERS().drop(gone);
                Plain::copyWhy(check, why, whyBytes);
                return 0;
            }
        }
        return 1;
    }
    static int checkShell(std::uint32_t self, int (*known)(std::uint32_t, std::uint32_t), char* why, std::uint32_t whyBytes) {
        rememberKnown(known); Check check; check.known = known;
        std::vector<std::uint32_t> shells;
        if (!WHERE(self, check, shells)) { Plain::copyWhy(check, why, whyBytes); return 0; }
        for (const std::uint32_t at : shells) if (const int one = Plain::checkShell(at, known, why, whyBytes); one != 1) return one;
        return 1;
    }
    static bool add(const char* finder) {
        static FsTwinRow rows[std::size(M::kRows)];
        for (std::size_t i = 0; i < std::size(M::kRows); ++i) {
            const TwinRowSpec& s = M::kRows[i];
            if (!s.via || std::strcmp(s.via, finder) != 0) continue;
            rows[i] = FsTwinRow{s.va, kTwinImport | kTwinExport, s.maskOffset, s.maskSize, s.selfArg, M::kType, s.name, M::kNotes, s.maskWhy, &importShell, &Plain::exportShell, &checkShell, nullptr};
            addTwinRow(&rows[i]);
        }
        return true;
    }
};
template <class L, class N, class M, Owners<N>& (*OWNERS)(), bool (*WHERE)(std::uint32_t, Check&, std::vector<std::uint32_t>&)> bool registerThrough(const char* finder) { return ThroughTwin<L, N, M, OWNERS, WHERE>::add(finder); }
template <class L, class N, class M, Owners<N>& (*OWNERS)(), class FIXED = NoFixed> bool registerTwin() { return Twin<L, N, M, OWNERS, FIXED>::add(); }
template <class N, class M, N& (*SETTINGS)()> bool registerFixed() { return FixedTwin<N, M, SETTINGS>::add(); }
}  // namespace game::native64
