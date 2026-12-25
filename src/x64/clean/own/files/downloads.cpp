// downloads.cpp - packages of files that a player has bought and downloaded: which ones the service of the shop knows, which ones are active. The service is gone; its functions
// find nothing, so in the game of today the lists stay empty.
#include "own/files/file_system.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace files {
namespace {
constexpr char kModule[] = "files_downloads";

struct Package {
    String title;                                                         // as the shop calls it
    String name;                                                          // in the list of packages of the file system
    u8 unknown10, isActive, unknown12, unknown13;
    s32 unknown14;                                                        // -1 = not known yet?
};
AT_OFFSET(Package, unknown14, 0x14); static_assert(sizeof(Package) == 0x18);

struct Offer { u8 unknown00[0x20]; };                                     // of the shop
constexpr s32 kMostOffers = 64;
struct Downloads {
    u32 table;
    Array<Package> packages, before;                                      // before: while the list is made again
    u8 unknown1C;
    Array<String> folders, archives;                                      // of the packages that are mounted, one of each; "" = none
    Offer offers[kMostOffers];
    u32 offerCount, unknown83C, unknown840;                               // unknown83C: a number below offerCount
};
AT_OFFSET(Downloads, before, 0x10); AT_OFFSET(Downloads, folders, 0x20); AT_OFFSET(Downloads, offers, 0x38); AT_OFFSET(Downloads, offerCount, 0x838); static_assert(sizeof(Downloads) == 0x844);
}  // namespace
}  // namespace files
template <> struct game::Element<files::Package> {
    using Package = files::Package;
    static void begin(Package& package) { package = {}; package.unknown14 = -1; }
    static void copy(Package& to, const Package& from) {
        to.title.construct(from.title);
        to.name.construct(from.name);
        to.unknown10 = from.unknown10;
        to.isActive = from.isActive;
        to.unknown12 = from.unknown12;
        to.unknown13 = from.unknown13;
        to.unknown14 = from.unknown14;
    }
    static void end(Package& package) { package.name.destroy(); package.title.destroy(); }
};
namespace files {
namespace {
// ---- lists of packages
Package* copyPackage(Package* to, const Package* from) { Element<Package>::copy(*to, *from); return to; }
void reservePackages(Array<Package>* packages, s32 wanted) { packages->reserve(wanted); }
void appendPackage(Array<Package>* packages, const Package* package) { packages->append(*package); }
void resizePackages(Array<Package>* packages, s32 wanted) { packages->resize(wanted); }
Array<Package>* assignPackages(Array<Package>* to, const Array<Package>* from) {
    to->resize(0);
    to->reserve(from->count);
    for (s32 i = 0; i < from->count; ++i) to->append((*from)[i]);
    return to;
}
bool isTitle(const Package& package, const String& wanted) { return package.title.characters && package.title.view().starts_with(wanted.view()); }                                     // the start is enough
void keepKnown(const Downloads* downloads, Array<String>* titles) {       // of the titles only those that a package has; the last one takes the place of one that goes
    for (s32 i = 0; i < titles->count;) {
        bool isKnown = false;
        for (const Package& package : downloads->packages) if ((isKnown = isTitle(package, (*titles)[i]))) break;
        if (isKnown) {
            ++i;
            continue;
        }
        String& last = (*titles)[titles->count - 1];
        if (&last != &(*titles)[i]) (*titles)[i].assign(last);
        last.destroy();
        --titles->count;
    }
}

// ---- the shop. Its functions give 0 or an error
constexpr u32 kFailedBit = 0x80000000, kWindowsBits = 7 << 16;            // an error of Windows as the online library tells it
constexpr u32 kNoMoreFiles = kFailedBit | kWindowsBits | 18, kTooSmall = kFailedBit | kWindowsBits | 122;
void askForOffers(Downloads* downloads) {
    downloads->offerCount = downloads->unknown83C = downloads->unknown840 = 0;
    struct { u32 unknown00, unknown04, rest[12]; } what{1, 2, {}};        // ? which kind of content
    u32 size = 0, search;
    if (call(exe::fn::save::fn_A4D4AC, 0, {64, &what, &size, &search}) != 0) return;
    downloads->offerCount = 0;
    if (call(exe::fn::mission::fn_A4D3F8, 0, {search, downloads->offers, sizeof downloads->offers, &downloads->offerCount, 0}) == kNoMoreFiles) downloads->offerCount = 0;
    if (downloads->unknown83C >= downloads->offerCount) downloads->unknown83C = 0;
    call(exe::fn::network::fn_A4D4A6, 0, {search});
}
void refresh(Downloads* downloads) {                                      // one package for each offer; those that were there keep what is known of them
    if (!call<bool>(exe::fn::users::hasSelectedUser, global<u32>(exe::var::users))) return;
    assignPackages(&downloads->before, &downloads->packages);
    downloads->packages.resize(0);
    for (u32 i = 0; i < downloads->offerCount; ++i) {
        constexpr u32 kMostLetters = 256;
        const auto titleOf = [&](u16* to, u32* length) { return call(exe::fn::shared::fn_A4D4B2, 0, {0, &downloads->offers[i], to, length}); };
        Package fresh;
        Element<Package>::begin(fresh);
        u32 length = 0;
        if (titleOf(nullptr, &length) == kTooSmall && length <= kMostLetters) {
            u16 wide[kMostLetters];
            wide[0] = 0;
            titleOf(wide, &length);
            String title;
            call(exe::fn::other::BSP_NativeString_ConstructFromWideLowBytes, &title, {wide});
            fresh.title.assign(title);
            title.destroy();
            const Package* known = &fresh;
            for (const Package& package : downloads->before) if (isTitle(package, fresh.title)) { known = &package; break; }
            downloads->packages.append(*known);
        }
        Element<Package>::end(fresh);
    }
    downloads->before.resize(0);
}

// ---- beginning, end, questions
Downloads* construct(Downloads* downloads) {
    call(exe::fn::other::BSP_DownloadManagerBase_Construct, downloads);
    downloads->packages = {};
    downloads->before = {};
    downloads->table = exe::var::rdata::rdata_D1D7D8;
    downloads->folders = {};
    downloads->archives = {};
    downloads->packages.resize(0);
    askForOffers(downloads);
    downloads->unknown1C = 1;
    return downloads;
}
void destroyLists(Downloads* downloads) {                                 // the end of the class below it: only the two lists of packages
    downloads->table = exe::var::rdata::rdata_D1D75C;
    downloads->before.destroy();
    downloads->packages.destroy();
    call(exe::fn::other::BSP_DownloadManagerBase_Destruct, downloads);
}
void unmount(const String& name) {
    String dot;                                                           // it was mounted at "."
    dot.construct(".");
    call(exe::fn::files::BSP_UnmountNativeVfsName, theFileSystem(), {&name, &dot});
    dot.destroy();
}
void destroy(Downloads* downloads) {
    downloads->table = exe::var::rdata::rdata_D1D7D8;
    for (s32 i = 0; i < downloads->folders.count; ++i) {
        OwnedString folder, archive;
        folder.construct(downloads->folders[i]);
        archive.construct(downloads->archives[i]);
        if (folder.isEmpty()) continue;
        String dot, handedOver, whole;                                    // whole: where the packages are and the folder. The function that puts it together ends the name it is given
        dot.construct(".");
        handedOver.construct(folder);
        call(exe::fn::other::BSP_ContentPath_Compose, downloads, {&whole, handedOver.length, handedOver.characters.address});
        call(exe::fn::files::BSP_UnmountNativeVfsName, theFileSystem(), {&whole, &dot});
        whole.destroy();
        dot.destroy();
        if (!archive.isEmpty()) unmount(archive);
    }
    for (s32 i = 0; i < downloads->packages.count; ++i) if (downloads->packages[i].isActive) call(exe::fn::files::BSP_VFS_RemoveContentPackageName, theFileSystem(), {&downloads->packages[i].name});
    downloads->archives.destroy();
    downloads->folders.destroy();
    destroyLists(downloads);
}
void listMounted(const Downloads* downloads, List<String>* names) {       // the active packages with a folder; it asks for as many folders as there are packages
    for (s32 i = 0; i < downloads->packages.count; ++i) {
        OwnedString folder;
        folder.construct(downloads->folders[i]);
        if (!folder.isEmpty() && downloads->packages[i].isActive) names->append(downloads->packages[i].name);
    }
}
void nothing(Downloads*) {}                                               // what the class below does for "ask for offers", "look through the folders", "refresh" ..
void nothingFor(Downloads*, u32) {}                                       // .. and "list the mounted ones"

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_ContentPackageRecord_CopyConstruct), kModule, "copyPackage", GAME_MEMBER(copyPackage)},
    {EXE_ROW(fn::other::BSP_ContentPackageArray_Reserve), kModule, "reservePackages", GAME_MEMBER(reservePackages)},
    {EXE_ROW(fn::other::BSP_ContentPackageArray_PushBack), kModule, "appendPackage", GAME_MEMBER(appendPackage)},
    {EXE_ROW(fn::other::BSP_ContentPackageArray_Resize), kModule, "resizePackages", GAME_MEMBER(resizePackages)},
    {EXE_ROW(fn::other::BSP_ContentPackageArray_Assign), kModule, "assignPackages", GAME_MEMBER(assignPackages)},
    {EXE_ROW(fn::other::BSP_DownloadManager_FilterKnownNames), kModule, "keepKnown", GAME_MEMBER(keepKnown)},
    {EXE_ROW(fn::other::BSP_DownloadManager_ResetEnumeration), kModule, "askForOffers", GAME_MEMBER(askForOffers)},
    {EXE_ROW(fn::save::DownloadManager_RefreshLicenses), kModule, "refresh", GAME_MEMBER(refresh)},
    {EXE_ROW(fn::other::BSP_DownloadManager_Construct), kModule, "construct", GAME_MEMBER(construct)},
    {EXE_ROW(fn::other::BSP_ContentPackageList_Destruct), kModule, "destroyLists", GAME_MEMBER(destroyLists)},
    {EXE_ROW(fn::save::DownloadManager_Destruct), kModule, "destroy", GAME_MEMBER(destroy)},
    {EXE_ROW(fn::save::DownloadManager_UnmountPackage), kModule, "listMounted", GAME_MEMBER(listMounted)},
    {EXE_ROW(fn::save::ContentPackageList_Slot7Noop), kModule, "nothing", GAME_MEMBER(nothing)},
    {EXE_ROW(fn::save::ContentPackageList_Slot8Noop), kModule, "nothing", GAME_MEMBER(nothing)},
    {EXE_ROW(fn::save::ContentPackageList_Slot9Noop), kModule, "nothing", GAME_MEMBER(nothing)},
    {EXE_ROW(fn::save::ContentPackageList_Slot10Noop), kModule, "nothingFor", GAME_MEMBER(nothingFor)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace files
extern "C" const x32::Fn k3a_00994850 = GAME_MEMBER(::files::copyPackage); extern "C" void k3_00994850(x32::Cpu& c) { k3a_00994850(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00994920 = GAME_MEMBER(::files::reservePackages); extern "C" void k3_00994920(x32::Cpu& c) { k3a_00994920(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00994A00 = GAME_MEMBER(::files::appendPackage); extern "C" void k3_00994A00(x32::Cpu& c) { k3a_00994A00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00994A80 = GAME_MEMBER(::files::resizePackages); extern "C" void k3_00994A80(x32::Cpu& c) { k3a_00994A80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00994DC0 = GAME_MEMBER(::files::assignPackages); extern "C" void k3_00994DC0(x32::Cpu& c) { k3a_00994DC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0043EA80 = GAME_MEMBER(::files::keepKnown); extern "C" void k3_0043EA80(x32::Cpu& c) { k3a_0043EA80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00994450 = GAME_MEMBER(::files::askForOffers); extern "C" void k3_00994450(x32::Cpu& c) { k3a_00994450(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009955F0 = GAME_MEMBER(::files::construct); extern "C" void k3_009955F0(x32::Cpu& c) { k3a_009955F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00994E10 = GAME_MEMBER(::files::destroyLists); extern "C" void k3_00994E10(x32::Cpu& c) { k3a_00994E10(c); }   // K3 direct target
