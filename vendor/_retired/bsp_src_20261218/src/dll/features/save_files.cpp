// save_files.cpp - profile, options and checkpoints (<Documents>\Battlestations-Pacific) shown to BSP.exe, or read and written by it. CHUA THU in game.
//   [save_files] read   0 = off | 1 = compare: the exe reads, BSP.exe reads the same file again and checks it | 2 = BSP.exe reads: save files as decoded
//                       text, options.txt as finished settings
//                write  0 = off | 1 = compare: the exe writes, BSP.exe checks in memory that it would write the same bytes | 2 = BSP.exe writes (safely:
//                       whole new file, then one rename, the old file kept in save_previous)
//                slots  0 = off | 1 = compare: both look for the newest slot, files and markers | 2 = BSP.exe does it (marker `valid`, folders)
// Whatever BSP.exe does not answer is done by the exe's own function, counted. BSP.exe not there = nothing is hooked.
// Hooked in the exe:
//   vtable 0xD68C10 of the storage manager [0x109CECC]: +28h 0xBEABA0 ReadFile(slot*, kind, void** data, u32* size), +2Ch 0xBEACB0
//   WriteFile(slot*, kind, const void* data, u32 size); thiscall, ret 10h, both only ever called through the vtable. Folder = [manager+534h]
//   (ANSI), a failure = byte manager+20h = 1. slot = NativeString {u32 length, char* text}.
//   0xBD3470 (thiscall, ret): manager+30h / +34h = the decoded text, just before Lua runs it
//   +10h newest slot, +1Ch file there, +20h marker there, +24h make the folder, +38h clear, +3Ch stamp the marker: the same vtable
//   0x8D6170 (thiscall settings 0xF88980, ret) writes options.txt; 0x8D8190 (the same) reads it at the start
#include "save_files.h"
#include <stdio.h>
#include <string.h>
#include <string>
#include <type_traits>
#include "../ultra.h"
#include "../../entry_x64/common/save_link.h"
#include "../../modules/save/include/save_files.h"

namespace ultra::savefiles {
namespace {
using namespace slink;
using u32 = uint32_t;
template <class T> T& At(u32 a) { return *reinterpret_cast<T*>(static_cast<uintptr_t>(a)); }
struct NativeString { u32 length; const char* text; };

constexpr u32 kSlotRead = 0xD68C38, kSlotWrite = 0xD68C3C, kReadFile = 0xBEABA0, kWriteFile = 0xBEACB0, kOpenText = 0xBD3470, kWriteOptions = 0x8D6170,
              kReadOptions = 0x8D8190, kNew = 0xBF55BE, kFolderImport = 0xCE22F0, kLanguages = 0xF88974,
              kSlotNewest = 0xD68C20, kSlotHasFile = 0xD68C2C, kSlotHasMarker = 0xD68C30, kSlotMakeSlot = 0xD68C34, kSlotClear = 0xD68C48, kSlotStamp = 0xD68C4C,
              kNewest = 0xBEB630, kHasFile = 0xBEB1E0, kHasMarker = 0xBEB1C0, kMakeSlot = 0xBEAB50, kClearMarker = 0xBEAF00, kStampMarker = 0xBEAF70,
              kMakeString = 0x41E870;                          // thiscall (out, const char*), ret 4: makes a NativeString
// options.txt: the lists of the renderer [0xF8D394] (count behind the pointer) and the exe's functions that fill them
constexpr u32 kRenderer = 0xF8D394, kResolutions = 0xF8895C, kSamples = 0xF88968, kBuildLanguages = 0x8D7BC0, kCopyPairs = 0x8D4EA0, kCopyInts = 0x8D4DF0,
              kFindSamples = 0xB295C0, kUseShaderModel = 0xB200C0;
using ReadFn = void(__fastcall*)(u32 manager, u32, const NativeString* slot, u32 kind, void** data, u32* size);
using WriteFn = void(__fastcall*)(u32 manager, u32, const NativeString* slot, u32 kind, const void* data, u32 size);
using ThisFn = void(__fastcall*)(u32 self, u32);
ThisFn g_openText, g_writeOptions, g_readOptions;             // the exe's functions behind our jumps

int g_read, g_write, g_slots; DWORD g_waitMs;
Block* g_b; HANDLE g_ev, g_host;
volatile LONG g_late, g_dead, g_shown, g_full, g_big, g_asked, g_answered, g_exeInstead, g_usMax, g_checked, g_unchecked, g_badFit, g_badSlots;

// ---- messages
Message* Take() {
    if (g_dead) return nullptr;
    for (Message& m : g_b->m) if (Swap(&m.state, kFree, kFilling)) { m.result = 0; m.us = 0; m.recovered = 0; m.bytes = 0; return &m; }
    InterlockedIncrement(&g_full);
    return nullptr;
}
void Send(Message& m, u32 op, u32 kind, const wchar_t* path, const void* data, u32 bytes) {
    m.op = op; m.kind = kind; m.bytes = bytes; m.seq = static_cast<u32>(InterlockedIncrement(&g_b->h.nextSeq));
    wcsncpy_s(m.path, path, _TRUNCATE);
    if (bytes) memcpy(m.data, data, bytes);
    InterlockedExchange(&m.state, kAsked);
    SetEvent(g_ev);
}
void Show(u32 op, u32 kind, const wchar_t* path, const void* data, u32 bytes) {
    if (bytes > kDataBytes) { InterlockedIncrement(&g_big); return; }
    if (Message* m = Take()) { Send(*m, op, kind, path, data, bytes); InterlockedIncrement(&g_shown); }
}
// null = not answered: the exe's function does it. Otherwise the caller frees the message (state = kFree).
Message* Ask(u32 op, u32 kind, const wchar_t* path, const void* data, u32 bytes, bool compare = false) {
    if (bytes > kDataBytes) { InterlockedIncrement(&g_big); return nullptr; }
    Message* m = Take();
    if (!m) return nullptr;
    if (!compare) InterlockedIncrement(&g_asked);
    LARGE_INTEGER f, t0, t1; QueryPerformanceFrequency(&f); QueryPerformanceCounter(&t0);
    Send(*m, op, kind, path, data, bytes);
    const ULONGLONG start = GetTickCount64();
    for (;;) {
        if (LoadState(&m->state) == kDone) break;
        const ULONGLONG ms = GetTickCount64() - start;
        if (ms > g_waitMs && Swap(&m->state, kAsked, kFree)) {
            Log("save_files: BSP.exe did not begin within %lu ms: the exe does it", g_waitMs);
            if (InterlockedIncrement(&g_late) >= 3) { InterlockedExchange(&g_dead, 1); Log("ERROR save_files: BSP.exe is late again and again: not asked any more"); }
            return nullptr;
        }
        // begun: wait for the end, unless BSP.exe is gone or hangs (then the message stays taken and nothing is asked any more)
        if (ms > g_waitMs && (ms > 15000 || (g_host && WaitForSingleObject(g_host, 0) == WAIT_OBJECT_0))) {
            if (LoadState(&m->state) == kDone) break;
            InterlockedExchange(&g_dead, 1);
            Log("ERROR save_files: BSP.exe gone or stuck in op %u: the exe reads and writes its files itself from now on", op);
            return nullptr;
        }
        Sleep(ms < 2 ? 0 : 1);
    }
    QueryPerformanceCounter(&t1);
    InterlockedExchange(&g_late, 0);
    const LONG us = static_cast<LONG>((t1.QuadPart - t0.QuadPart) * 1000000 / f.QuadPart);
    if (us > g_usMax) g_usMax = us;
    return m;
}
void Free(Message* m) { InterlockedExchange(&m->state, kFree); }

// Before the exe opens a file for writing: BSP.exe must not have it open, because the exe allows no reader beside it (share mode) and its save would
// fail. A check that has not begun is dropped, one under way takes a few ms.
void LetGo(u32 kind) {
    const ULONGLONG start = GetTickCount64();
    for (Message& m : g_b->m)
        while (!g_dead && m.kind == kind && (m.op == kOpExeRead || m.op == kOpExeWrite || m.op == kOpExeOptions)) {
            const long s = LoadState(&m.state);
            if (s == kAsked && Swap(&m.state, kAsked, kFree)) { InterlockedIncrement(&g_b->h.dropped); break; }
            if (s != kTaken || GetTickCount64() - start > 2000) break;
            Sleep(0);
        }
}

// ---- paths, as the exe makes them
bool Widen(const char* a, wchar_t (&w)[kPathChars]) { return MultiByteToWideChar(CP_ACP, 0, a, -1, w, kPathChars) > 0; }
const char* Text(const NativeString* s) { return s && s->text ? s->text : ""; }
bool FilePath(u32 manager, const NativeString* slot, u32 kind, wchar_t (&w)[kPathChars]) {
    const char* root = At<const char*>(manager + 0x534);
    if (!root || kind > 2) return false;
    char a[MAX_PATH];                                         // the exe's own buffer is 256 bytes
    static const char* const leaf[] = {"quick", "player", "game"};
    return _snprintf_s(a, _TRUNCATE, "%s\\%s\\%s", root, Text(slot), leaf[kind]) > 0 && Widen(a, w);
}
bool MarkerPath(u32 manager, const NativeString* slot, wchar_t (&w)[kPathChars]) {
    const char* root = At<const char*>(manager + 0x534);
    char a[MAX_PATH];
    return root && _snprintf_s(a, _TRUNCATE, "%s\\%s\\valid", root, Text(slot)) > 0 && Widen(a, w);
}
bool OptionsPath(wchar_t (&w)[kPathChars]) {
    using FolderFn = BOOL(__stdcall*)(HWND, char*, int, BOOL);
    char a[MAX_PATH + 64] = {};
    if (!At<FolderFn>(kFolderImport)(nullptr, a, 5, TRUE) || !a[0]) return false;   // 5 = Documents; the import slot, so [exefix] docs_path counts
    strcat_s(a, "\\Battlestations-Pacific");
    CreateDirectoryA(a, nullptr);
    strcat_s(a, "\\options.txt");
    return Widen(a, w);
}

// ---- the save slots and their marker `valid`. Every function: BSP.exe's answer with slots=2, the exe's own function without an answer
using NewestFn = void*(__fastcall*)(u32 manager, u32, NativeString* out);
using HasMarkerFn = u32(__fastcall*)(u32 manager, u32, const NativeString* slot);
using HasFileFn = u32(__fastcall*)(u32 manager, u32, const NativeString* slot, u32 kind);
using SlotFn = void(__fastcall*)(u32 manager, u32, const NativeString* slot);
enum Answer { kNone, kYes, kNo };
// kNone = no answer, or it did not work
Answer AskSlot(u32 op, u32 kind, const wchar_t* path, bool compare) {
    Message* m = Ask(op, kind, path, nullptr, 0, compare);
    const u32 r = m ? m->result : 0;
    if (m) Free(m);
    const Answer a = r == kOk ? kYes : r == kMissing ? kNo : kNone;
    InterlockedIncrement(compare ? (a ? &g_checked : &g_unchecked) : (a ? &g_answered : &g_exeInstead));
    return a;
}
void Same(const char* what, const NativeString* slot, bool exe, Answer host) {
    if (host == kNone || exe == (host == kYes)) return;
    if (InterlockedIncrement(&g_badSlots) <= 20) Log("ERROR save_files: %s of slot '%s': the exe says %d, BSP.exe %d", what, Text(slot), exe, host == kYes);
}
// Name of the newest slot in the game's characters. false = no answer, or a name these characters cannot show
bool AskNewest(u32 manager, bool compare, char (&name)[MAX_PATH]) {
    const char* root = At<const char*>(manager + 0x534);
    wchar_t w[kPathChars]; name[0] = 0;
    if (!root || !Widen(root, w)) return false;
    Message* m = Ask(kOpNewest, 0, w, nullptr, 0, compare);
    if (!m) return false;
    BOOL lost = FALSE;
    const bool ok = m->result == kMissing || (m->result == kOk && WideCharToMultiByte(CP_ACP, 0, reinterpret_cast<const wchar_t*>(m->data), -1, name, MAX_PATH, nullptr, &lost) && !lost);
    Free(m);
    return ok;
}
void* __fastcall NewestHook(u32 manager, u32 edx, NativeString* out) {
    char name[MAX_PATH];
    if (g_slots == 2) {
        if (AskNewest(manager, false, name)) {
            InterlockedIncrement(&g_answered);
            return reinterpret_cast<void*(__fastcall*)(NativeString*, u32, const char*)>(static_cast<uintptr_t>(kMakeString))(out, 0, name);
        }
        InterlockedIncrement(&g_exeInstead);
    }
    void* r = reinterpret_cast<NewestFn>(static_cast<uintptr_t>(kNewest))(manager, edx, out);
    if (g_slots == 1) {
        const bool ok = AskNewest(manager, true, name);
        InterlockedIncrement(ok ? &g_checked : &g_unchecked);
        if (ok && strcmp(name, Text(out)) && InterlockedIncrement(&g_badSlots) <= 20) Log("ERROR save_files: newest slot: the exe says '%s', BSP.exe '%s'", Text(out), name);
    }
    return r;
}
u32 __fastcall HasMarkerHook(u32 manager, u32 edx, const NativeString* slot) {
    wchar_t path[kPathChars];
    const bool known = MarkerPath(manager, slot, path);
    if (g_slots == 2 && known) if (const Answer a = AskSlot(kOpHasMarker, 0, path, false)) return a == kYes;
    const u32 r = reinterpret_cast<HasMarkerFn>(static_cast<uintptr_t>(kHasMarker))(manager, edx, slot);
    if (g_slots == 1 && known) Same("marker", slot, (r & 0xFF) != 0, AskSlot(kOpHasMarker, 0, path, true));
    return r;
}
u32 __fastcall HasFileHook(u32 manager, u32 edx, const NativeString* slot, u32 kind) {
    wchar_t path[kPathChars];
    const bool known = FilePath(manager, slot, kind, path);
    if (g_slots == 2 && known) if (const Answer a = AskSlot(kOpHasFile, kind, path, false)) return a == kYes;
    const u32 r = reinterpret_cast<HasFileFn>(static_cast<uintptr_t>(kHasFile))(manager, edx, slot, kind);
    if (g_slots == 1 && known) Same("file", slot, (r & 0xFF) != 0, AskSlot(kOpHasFile, kind, path, true));
    return r;
}
// clear, stamp, make the folder: these change the disk. Compare: the exe does it, BSP.exe looks whether the marker is there now
void Change(u32 manager, u32 edx, const NativeString* slot, u32 op, u32 exe, const char* what) {
    wchar_t path[kPathChars];
    const bool known = MarkerPath(manager, slot, path);
    if (g_slots == 2 && known && AskSlot(op, 0, path, false) == kYes) return;
    const bool before = At<uint8_t>(manager + 0x20) != 0;
    reinterpret_cast<SlotFn>(static_cast<uintptr_t>(exe))(manager, edx, slot);
    const bool failed = !before && At<uint8_t>(manager + 0x20) != 0;
    if (g_slots == 1 && known && op != kOpMakeSlot && !failed && !before) Same(what, slot, op == kOpStamp, AskSlot(kOpHasMarker, 0, path, true));
}
void __fastcall ClearHook(u32 manager, u32 edx, const NativeString* slot) {
    // BSP.exe replaces each file in one step, so the slot never needs to be hidden: a power cut or a failed save leaves the old one usable
    if (g_slots == 2 && g_write == 2 && !g_dead) return;
    Change(manager, edx, slot, kOpClear, kClearMarker, "cleared marker");
}
void __fastcall StampHook(u32 manager, u32 edx, const NativeString* slot) { Change(manager, edx, slot, kOpStamp, kStampMarker, "stamped marker"); }
void __fastcall MakeSlotHook(u32 manager, u32 edx, const NativeString* slot) { Change(manager, edx, slot, kOpMakeSlot, kMakeSlot, "folder"); }
void ExeClearMarker(u32 manager, const NativeString* slot) {
    const uint8_t before = At<uint8_t>(manager + 0x20);
    reinterpret_cast<SlotFn>(static_cast<uintptr_t>(kClearMarker))(manager, 0, slot);
    At<uint8_t>(manager + 0x20) = before;
}

// ---- quick / player / game
void __fastcall ReadHook(u32 manager, u32 edx, const NativeString* slot, u32 kind, void** data, u32* size) {
    wchar_t path[kPathChars];
    const bool known = FilePath(manager, slot, kind, path);
    if (g_read == 2 && known) {
        if (Message* m = Ask(kOpRead, kind, path, nullptr, 0)) {
            const u32 result = m->result;
            void* p = nullptr;
            if (result == kOk) {
                p = reinterpret_cast<void*(__cdecl*)(size_t)>(static_cast<uintptr_t>(kNew))(m->bytes);   // the exe frees it with its own free
                if (p) { memcpy(p, m->data, m->bytes); *size = m->bytes; *data = p; }
            }
            Free(m);
            if (p) { InterlockedIncrement(&g_answered); return; }
            if (result == kMissing) { InterlockedIncrement(&g_answered); At<uint8_t>(manager + 0x20) = 1; *data = nullptr; return; }
        }
        InterlockedIncrement(&g_exeInstead);
    }
    reinterpret_cast<ReadFn>(static_cast<uintptr_t>(kReadFile))(manager, edx, slot, kind, data, size);
    if (g_read == 1 && known && *data) Show(kOpExeRead, kind, path, *data, *size);
}
void __fastcall WriteHook(u32 manager, u32 edx, const NativeString* slot, u32 kind, const void* data, u32 size) {
    wchar_t path[kPathChars];
    const bool known = FilePath(manager, slot, kind, path);
    if (g_write == 2 && known) {
        if (Message* m = Ask(kOpWrite, kind, path, data, size)) {
            const u32 result = m->result;
            Free(m);
            if (result == kOk) { InterlockedIncrement(&g_answered); return; }
        }
        InterlockedIncrement(&g_exeInstead);
    }
    LetGo(kind);
    if (g_slots == 2 && g_write == 2 && known) ExeClearMarker(manager, slot);   // the exe's write is not safe: no marker while it runs, as ever
    const uint8_t before = At<uint8_t>(manager + 0x20);
    At<uint8_t>(manager + 0x20) = 0;
    reinterpret_cast<WriteFn>(static_cast<uintptr_t>(kWriteFile))(manager, edx, slot, kind, data, size);
    const bool failed = At<uint8_t>(manager + 0x20) != 0;
    if (!failed) At<uint8_t>(manager + 0x20) = before;        // the exe's function only ever sets it
    if (g_write == 1 && known && !failed) Show(kOpExeWrite, kind, path, data, size);
}
void __fastcall OpenTextHook(u32 manager, u32 edx) {
    const void* text = At<const void*>(manager + 0x30); const u32 n = At<u32>(manager + 0x34);
    if (text || !n) Show(kOpExeText, 0, L"", text, n);
    g_openText(manager, edx);
}

// ---- options.txt. The settings the exe writes, at the same places as 0x8D6170 reads them
save::OptionsTxt FromSettings(u32 s) {
    save::OptionsTxt o;
    const char* lang = At<const char*>(At<u32>(kLanguages) + At<u32>(s + 4) * 32 + 4);
    o.language = lang ? lang : "";
    o.fullscreen = At<uint8_t>(s + 0x1E); o.width = At<int>(s + 0x14); o.height = At<int>(s + 0x18); o.vsync = At<uint8_t>(s + 0x60);
    o.shaderModel = At<int>(s + 0x88); o.antialias = At<int>(s + 0x58); o.clouds = At<uint8_t>(s + 0x74); o.foliage = At<uint8_t>(s + 0x86);
    o.shadow = At<uint8_t>(s + 0x84); o.reflection = At<uint8_t>(s + 0x6C); o.textureDetail = At<int>(s + 0x68); o.objectDetail = At<int>(s + 0x54);
    o.soundEnabled = At<uint8_t>(s + 0x24); o.firewall = At<uint8_t>(s + 0x94); o.hardwareReported = At<uint8_t>(s + 0x95);
    return o;
}
constexpr u32 kOptionsKind = static_cast<u32>(save::FileKind::Options);
void __fastcall WriteOptionsHook(u32 settings, u32 edx) {
    wchar_t path[kPathChars];
    const std::string text = save::WriteOptionsTxt(FromSettings(settings));
    const bool known = OptionsPath(path);
    if (g_write == 2 && known) {
        if (Message* m = Ask(kOpWrite, kOptionsKind, path, text.data(), static_cast<u32>(text.size()))) {
            const u32 result = m->result;
            Free(m);
            if (result == kOk) { InterlockedIncrement(&g_answered); return; }
        }
        InterlockedIncrement(&g_exeInstead);
    }
    LetGo(kOptionsKind);
    g_writeOptions(settings, edx);
    if (g_write == 1 && known) Show(kOpExeWrite, kOptionsKind, path, text.data(), static_cast<u32>(text.size()));   // BSP.exe compares it with the file the exe wrote
}
template <class R, class... A> R Call(u32 fn, u32 self, A... a) { return reinterpret_cast<R(__fastcall*)(u32, u32, A...)>(static_cast<uintptr_t>(fn))(self, 0, a...); }
// What the card offers, from the lists as they are now. false = a list does not fit
bool Limits(OptionsAsk& q) {
    const u32 r = At<u32>(kRenderer);
    q = {};
    q.resolutions = At<u32>(kResolutions + 4); q.samples = At<u32>(kSamples + 4); q.languages = At<u32>(kLanguages + 4);
    if (!r || q.resolutions > q.kResolutions || !q.samples || q.samples > q.kSamples || !q.languages || q.languages > q.kLanguages) return false;
    memcpy(q.resolution, At<const void*>(kResolutions), q.resolutions * 8);
    memcpy(q.sample, At<const void*>(kSamples), q.samples * 4);
    for (u32 i = 0; i < q.languages; ++i) {
        const char* name = At<const char*>(At<u32>(kLanguages) + i * 32 + 4);
        if (strcpy_s(q.language[i], name ? name : "")) return false;
    }
    q.shaderCeiling = At<int>(r + 0x1B48);                    // 0xB200B0
    q.maxTexture = At<u32>(Call<u32>(At<u32>(At<u32>(r) + 0x104), r) + 0x28);
    return true;
}
bool AskOptions(const wchar_t* path, bool compare, OptionsAnswer& a) {
    static OptionsAsk q;                                      // 6 KB, start of the game, one thread
    if (!Limits(q)) return false;
    Message* m = Ask(kOpOptions, kOptionsKind, path, &q, sizeof q, compare);
    if (!m) return false;
    const bool ok = m->result == kOk && m->bytes == sizeof a;
    if (ok) memcpy(&a, m->data, sizeof a);
    Free(m);
    return ok;
}
// The places of the settings. Every one is compared (read=1) or set (read=2) by the same list
template <class F> void EachSetting(u32 s, const OptionsAnswer& a, F f) {
    f("language", At<int>(s + 4), a.language); f("width", At<int>(s + 0x14), a.width); f("height", At<int>(s + 0x18), a.height);
    if (a.resolutionIndex >= 0) f("resolution index", At<int>(s + 0x78), a.resolutionIndex);
    f("shader model", At<int>(s + 0x88), a.shaderModel); f("antialias", At<int>(s + 0x58), a.antialias); f("antialias index", At<int>(s + 0x5C), a.antialiasIndex);
    f("texture detail", At<int>(s + 0x68), a.textureDetail); f("object detail", At<int>(s + 0x54), a.objectDetail);
    f("fullscreen", At<uint8_t>(s + 0x1E), a.fullscreen); f("vsync", At<uint8_t>(s + 0x60), a.vsync); f("clouds", At<uint8_t>(s + 0x74), a.clouds);
    f("foliage", At<uint8_t>(s + 0x86), a.foliage); f("shadow", At<uint8_t>(s + 0x84), a.shadow); f("second shadow switch", At<uint8_t>(s + 0x85), a.shadowSecond);
    f("reflection", At<uint8_t>(s + 0x6C), a.reflection); f("firewall", At<uint8_t>(s + 0x94), a.firewall); f("HiResShadow", At<uint8_t>(s + 0x1D), a.hiResShadow);
    f("NoLOD", At<uint8_t>(s + 0x1C), a.noLod);
    if (a.weakCard) f("old film effect", At<int>(s + 0x90), 0);
}
// 0x8D8190 with BSP.exe. false = nothing is set: the exe's function does all of it (also on the first start, when there is no options.txt)
bool OptionsByHost(u32 s, const wchar_t* path) {
    const u32 r = At<u32>(kRenderer);
    if (!r) return false;
    Call<void>(kBuildLanguages, s);
    Call<u32>(kCopyPairs, kResolutions, r + 0x1C);
    Call<void>(kFindSamples, r, static_cast<u32>(At<uint8_t>(s + 0x8C) ? 0x71 : 0x15));   // D3DFMT_A16B16G16R16F / A8R8G8B8: which sample counts work
    Call<u32>(kCopyInts, kSamples, r + 0x28);
    OptionsAnswer a;
    if (!AskOptions(path, false, a)) return false;
    EachSetting(s, a, [](const char*, auto& place, int value) { place = static_cast<std::remove_reference_t<decltype(place)>>(value); });
    Call<void>(kUseShaderModel, r, static_cast<u32>(a.shaderModel));
    return true;
}
void __fastcall ReadOptionsHook(u32 settings, u32 edx) {
    wchar_t path[kPathChars];
    const bool known = OptionsPath(path);
    if (g_read == 2 && known) {
        if (OptionsByHost(settings, path)) { InterlockedIncrement(&g_answered); return; }
        InterlockedIncrement(&g_exeInstead);
    }
    g_readOptions(settings, edx);
    if (g_read != 1 || !known) return;
    OptionsAnswer a;
    if (AskOptions(path, true, a)) {
        InterlockedIncrement(&g_checked);
        EachSetting(settings, a, [](const char* name, const auto& place, int value) {
            if (static_cast<int>(place) != value) { InterlockedIncrement(&g_badFit); Log("ERROR save_files: options.txt: %s: the exe takes %d, BSP.exe %d", name, static_cast<int>(place), value); }
        });
    } else InterlockedIncrement(&g_unchecked);
    const std::string text = save::WriteOptionsTxt(FromSettings(settings));
    Show(kOpExeOptions, kOptionsKind, path, text.data(), static_cast<u32>(text.size()));
}

// ---- install
bool SetSlot(u32 slot, u32 expected, const void* target) {
    if (At<u32>(slot) != expected) { Log("ERROR save_files: vtable slot %08X holds %08X, not %08X: not hooked", slot, At<u32>(slot), expected); return false; }
    DWORD old;
    if (!VirtualProtect(reinterpret_cast<void*>(static_cast<uintptr_t>(slot)), 4, PAGE_READWRITE, &old)) return false;
    At<u32>(slot) = static_cast<u32>(reinterpret_cast<uintptr_t>(target));
    VirtualProtect(reinterpret_cast<void*>(static_cast<uintptr_t>(slot)), 4, old, &old);
    return true;
}
// All three functions begin with 7 bytes of whole instructions without a relative address: they are copied in front of a jump to the rest
ThisFn HookAround(const char* name, u32 at, const uint8_t (&first)[7], const void* target) {
    auto* t = static_cast<uint8_t*>(VirtualAlloc(nullptr, 16, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!t) return nullptr;
    memcpy(t, first, 7);
    t[7] = 0xE9;
    const int32_t rel = static_cast<int32_t>(at + 7 - (reinterpret_cast<uintptr_t>(t) + 12));
    memcpy(t + 8, &rel, 4);
    return HookJmp(name, at, first, 7, target) ? reinterpret_cast<ThisFn>(t) : nullptr;
}
void Report() {
    const Header& h = g_b->h;
    Log("BSPCHECK save_files read=%d write=%d slots=%d shown=%ld exe_reads=%u exe_texts=%u exe_writes=%u exe_options=%u | bad_disk=%u bad_bytes=%u bad_text=%u bad_options=%u bad_typed=%u bad_fit=%ld bad_slots=%ld (must be 0) "
        "| compared=%ld not_compared=%ld | broken=%u | asked=%ld answered=%ld exe_instead=%ld previous_used=%u longest_us=%ld | full=%ld dropped=%ld too_big=%ld dead=%ld", g_read, g_write, g_slots, g_shown, h.reads, h.texts,
        h.writes, h.options, h.badDisk, h.badRebuild, h.badText, h.badOptions, h.badTyped, g_badFit, g_badSlots, g_checked, g_unchecked, h.broken, g_asked, g_answered, g_exeInstead, h.recoveredCount, g_usMax, g_full, h.dropped, g_big, g_dead);
}
Block* Open(const char* name) {
    HANDLE m = OpenFileMappingA(FILE_MAP_READ | FILE_MAP_WRITE, FALSE, name);
    auto* b = m ? static_cast<Block*>(MapViewOfFile(m, FILE_MAP_READ | FILE_MAP_WRITE, 0, 0, sizeof(Block))) : nullptr;
    if (b && b->h.magic == kMagic && b->h.version == kVersion && b->h.totalBytes == sizeof(Block)) return b;
    Log("ERROR save_files: section %s not usable (error %lu)", name, b ? 0 : GetLastError());
    if (b) UnmapViewOfFile(b);
    if (m) CloseHandle(m);
    return nullptr;
}
int Mode(const char* key) { const int v = IniInt("save_files", key, 0); return v < 0 || v > 2 ? 0 : v; }
}  // namespace

void Install() {
    char name[64];
    const DWORD n = GetEnvironmentVariableA(kEnvName, name, sizeof name);
    const bool offered = n && n < sizeof name;
    if (offered) SetEnvironmentVariableA(kEnvName, nullptr);   // helpers must not inherit it
    g_read = Mode("read"); g_write = Mode("write"); g_slots = Mode("slots");
    const int wait = IniInt("save_files", "wait_ms", 2000);
    g_waitMs = wait < 50 ? 50 : static_cast<DWORD>(wait);
    if (!g_read && !g_write && !g_slots) return;
    if (!offered) { Log("save_files: BSP.exe does not offer it (game started without BSP.exe, or bsp_entry.ini save_files=0): the exe's own way"); return; }
    if (!(g_b = Open(name))) return;
    char ev[80]; sprintf_s(ev, "%s_ask", name);
    g_ev = OpenEventA(EVENT_MODIFY_STATE, FALSE, ev);
    g_host = OpenProcess(SYNCHRONIZE, FALSE, g_b->h.hostPid);
    if (!g_ev) { Log("ERROR save_files: event %s not there (%lu): the exe's own way", ev, GetLastError()); return; }
    const bool r = g_read && SetSlot(kSlotRead, kReadFile, reinterpret_cast<const void*>(&ReadHook));
    const bool w = g_write && SetSlot(kSlotWrite, kWriteFile, reinterpret_cast<const void*>(&WriteHook));
    int slots = 0;
    if (g_slots) {
        const struct { u32 slot, exe; const void* ours; } places[] = {
            {kSlotNewest, kNewest, reinterpret_cast<const void*>(&NewestHook)}, {kSlotHasFile, kHasFile, reinterpret_cast<const void*>(&HasFileHook)},
            {kSlotHasMarker, kHasMarker, reinterpret_cast<const void*>(&HasMarkerHook)}, {kSlotMakeSlot, kMakeSlot, reinterpret_cast<const void*>(&MakeSlotHook)},
            {kSlotClear, kClearMarker, reinterpret_cast<const void*>(&ClearHook)}, {kSlotStamp, kStampMarker, reinterpret_cast<const void*>(&StampHook)}};
        for (const auto& p : places) slots += SetSlot(p.slot, p.exe, p.ours);
    }
    static const uint8_t kText[7] = {0x56, 0x8B, 0xF1, 0x57, 0x8D, 0x7E, 0x38}, kWriteO[7] = {0x6A, 0xFF, 0x68, 0x20, 0x31, 0xCA, 0x00},
                         kReadO[7] = {0x6A, 0xFF, 0x68, 0xE4, 0x32, 0xCA, 0x00};
    if (g_read == 1) g_openText = HookAround("save_files text", kOpenText, kText, reinterpret_cast<const void*>(&OpenTextHook));
    if (g_read) g_readOptions = HookAround("save_files options read", kReadOptions, kReadO, reinterpret_cast<const void*>(&ReadOptionsHook));
    if (g_write) g_writeOptions = HookAround("save_files options write", kWriteOptions, kWriteO, reinterpret_cast<const void*>(&WriteOptionsHook));
    AddFlush(&Report);
    Log("save_files: read=%d write=%d slots=%d (1 compare, 2 BSP.exe) | hooked: files %s %s, text %s, options.txt %s %s, slot functions %d of 6", g_read, g_write, g_slots, r ? "read" : "-", w ? "write" : "-",
        g_openText ? "yes" : "-", g_readOptions ? "read" : "-", g_writeOptions ? "write" : "-", slots);
}

}  // namespace ultra::savefiles
