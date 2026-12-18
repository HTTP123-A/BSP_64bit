// save_link.h - the section through which the game's DLL shows its save files (profile, options, checkpoints) to BSP.exe or lets BSP.exe
// read and write them. Shared by x64 BSP.exe (host\save_files_host.cpp) and the x86 DLL (dll\features\save_files.cpp). CHUA THU in game.
//
// 8 messages of up to 1 MB. The DLL takes a free one, fills it, sets state = kAsked and rings the event; BSP.exe handles them in the order of `seq`.
//   shown (kOpExe...): what the exe itself read or wrote. Nobody waits; BSP.exe checks it and frees the message.
//   asked (kOpRead, kOpWrite): BSP.exe does it and sets state = kDone; the DLL takes the answer and frees the message. A question that BSP.exe has
//   not begun after the DLL's wait is taken back (kAsked -> kFree) and the game's own function does the work. One that has begun is waited for:
//   two writers on one file would be worse than a pause.
#pragma once
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

namespace slink {

constexpr uint32_t kMagic = 0x56415342u, kVersion = 3, kMessages = 8, kDataBytes = 1u << 20, kPathChars = 520;
constexpr const char* kEnvName = "BSP_SAVE";              // mapping name, set by BSP.exe; the event is "<name>_ask"

enum State : long { kFree = 0, kFilling = 1, kAsked = 2, kTaken = 3, kDone = 4 };
enum Op : uint32_t {
    kOpExeRead = 1,    // data = the bytes the exe read from `path`
    kOpExeText = 2,    // data = the text the exe made of the last kOpExeRead
    kOpExeWrite = 3,   // data = the bytes the exe has just written to `path`
    kOpExeOptions = 4, // data = the values the exe took from options.txt, written again as an options.txt
    // questions (IsQuestion): BSP.exe answers with result
    kOpRead = 5,       // answer: data = the decoded Lua text (the exe takes that as a save file too); the file as it is when the text is too big
    kOpWrite = 6,      // write data to `path`
    kOpOptions = 7,    // data = OptionsAsk; answer: data = OptionsAnswer. kMissing = no options.txt
    kOpNewest = 8,     // path = the save folder; answer: data = name of the newest slot (wchar_t, with its end). kMissing = none
    kOpHasMarker = 9,  // path = <slot>\valid; kOk or kMissing, as kOpHasFile
    kOpHasFile = 10,   // path = <slot>\<file>; kOk when the file and the marker are there
    kOpClear = 11,     // path = <slot>\valid: delete it
    kOpStamp = 12,     // path = <slot>\valid: make it, time = now
    kOpMakeSlot = 13,  // path = <slot>\valid: make its folder
};
enum Result : uint32_t { kOk = 1, kMissing = 2, kFailed = 3 };

// What the graphics card and the installation offer, for kOpOptions (save::CardLimits)
struct OptionsAsk {
    static constexpr uint32_t kResolutions = 512, kSamples = 32, kLanguages = 32, kNameBytes = 64;
    int32_t shaderCeiling; uint32_t maxTexture, resolutions, samples, languages;
    int32_t resolution[kResolutions][2], sample[kSamples];
    char language[kLanguages][kNameBytes];
};
struct OptionsAnswer {                                    // save::GameSettings
    int32_t language, width, height, resolutionIndex, shaderModel, antialias, antialiasIndex, textureDetail, objectDetail;
    uint8_t fullscreen, vsync, clouds, foliage, shadow, shadowSecond, reflection, firewall, hiResShadow, noLod, weakCard, pad;
};
static_assert(sizeof(OptionsAsk) == 20 + 4096 + 128 + 2048 && sizeof(OptionsAnswer) == 48, "save link: same layout x86 / x64");
inline bool IsQuestion(uint32_t op) { return op >= kOpRead; }

struct Message {
    volatile long state; uint32_t seq, op, kind;          // kind = save::FileKind
    uint32_t bytes, result, us, recovered;                // recovered: the file was broken, data = the previous good copy
    wchar_t path[kPathChars];
    uint8_t data[kDataBytes];
};
struct Header {
    uint32_t magic, version, totalBytes, hostPid;         // BSP.exe, magic last
    volatile long nextSeq, dropped; uint32_t pad[10];     // DLL. dropped = shown files not checked, because the exe wanted to write that file
    // counters of BSP.exe. A "bad" one must stay 0
    volatile uint32_t reads, texts, writes, options;                          // what the exe showed
    volatile uint32_t badDisk, badRebuild, badText, badOptions;               // file on disk differs | not rebuilt byte for byte | other text | other values
    volatile uint32_t broken, ownReads, ownWrites, ownFailed, recoveredCount; // files nobody can read | questions answered
    volatile uint32_t usMax;
    volatile uint32_t badTyped;                           // must stay 0: something in quick / player / game that save_profile.h does not know
};
struct Block { Header h; uint8_t pad[4096 - sizeof(Header)]; Message m[kMessages]; };
static_assert(sizeof(Header) == 124 && sizeof(Message) == 32 + 2 * kPathChars + kDataBytes && offsetof(Block, m) == 4096, "save link: same layout x86 / x64");

inline long LoadState(const volatile long* p) { const long v = *p; _ReadWriteBarrier(); return v; }
inline bool Swap(volatile long* p, long from, long to) { return _InterlockedCompareExchange(p, to, from) == from; }

}  // namespace slink
