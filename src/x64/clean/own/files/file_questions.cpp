// file_questions.cpp - questions to all places of files at once: is it there, how old is it, what is it called, which names are there.
// A question is an object that walks over the mounts whose name fits (visitMatchingMounts): ask() is called for each place, highest priority first, until isAnswered() says yes.
#include "own/files/file_system.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace files {
namespace {
constexpr char kModule[] = "files_file_questions";
struct IsThere { u32 table; u8 found; };
struct HowOld { u32 table; FileDate date; };
struct NameInside { u32 table; u8 found; String name; };                  // name: what the place calls the file
struct WhichDevice { u32 table; u8 found; String name; s32 device; };
struct WhichNames { u32 table; String ending; u8 below; Ref<List<String>> names; };                                             // below: look into the folders inside, too
struct OpenLater { u32 table; String file, askedAs; u8 started; u32 how, whenReady; };                                          // whenReady(content, file, askedAs) is called when it is in memory; how = Opening of streams.h
static_assert(sizeof(HowOld) == 0x18 && sizeof(NameInside) == 0x10 && sizeof(WhichDevice) == 0x14 && sizeof(WhichNames) == 0x14 && sizeof(OpenLater) == 0x20);
AT_OFFSET(OpenLater, how, 0x18);

void askAll(FileSystem* files, const String* name, void* question) { call(exe::fn::files::BSP_VFS_VisitMatchingMounts, files, {name, question}); }
struct CleanName : String {                                               // one kind of slash, and what else the file system wants
    explicit CleanName(const String* from) { construct(*from); call(exe::fn::effects::normalizePath, this); }
    ~CleanName() { destroy(); }
};

// ---- is it there? Only the marked places are asked
void askIsThere(IsThere* q, const Mount* mount, const String* name) { if (mount->unknown0C) q->found = callVirtual<bool>(mount->place.get(), kContainsFile, {name}); }
bool existsInMarked(FileSystem* files, const String* rawName) {
    const CleanName name(rawName);
    IsThere question{exe::var::rdata::rdata_D683A4, false};
    askAll(files, &name, &question);
    return question.found;
}

// ---- how old is it?
void askHowOld(HowOld* q, const Mount* mount, const String* name) {
    FileDate date;
    q->date = *callVirtual<FileDate*>(mount->place.get(), kDateOf, {&date, name});
}
FileDate* dateOf(FileSystem* files, FileDate* to, const String* rawName) {   // all 0 = there is no such file
    HowOld question{exe::var::rdata::rdata_D683B0, {}};
    const CleanName name(rawName);
    askAll(files, &name, &question);
    *to = question.date;
    return to;
}

// ---- what is it called where it lies?
bool nameIsFound(const NameInside* q) { return q->found; }
void endNameInside(NameInside* q) { q->name.destroy(); q->table = exe::vtable::EndedQuestion; }
bool replaceByNameInside(FileSystem* files, String* name) {               // false = it is nowhere; the name is cleaned all the same
    call(exe::fn::effects::normalizePath, name);
    NameInside question{exe::var::rdata::rdata_D683E8, false, {}};
    askAll(files, name, &question);
    const bool found = question.found;
    if (found) name->assign(question.name);
    endNameInside(&question);
    return found;
}

// ---- on which device?
bool deviceIsFound(const WhichDevice* q) { return q->found; }
void endWhichDevice(WhichDevice* q) { q->name.destroy(); q->table = exe::vtable::EndedQuestion; }
s32 deviceOf(FileSystem* files, const String* rawName, u32 /*unused*/) {  // -1 = nowhere
    WhichDevice question{exe::var::rdata::rdata_D683F4, false, {}, -1};
    {
        const CleanName name(rawName);
        askAll(files, &name, &question);
    }
    const s32 device = question.found ? question.device : -1;
    endWhichDevice(&question);
    return device;
}

// ---- which names are there?
WhichNames* beginWhichNames(WhichNames* q, const String* ending, u8 below, List<String>* names, u32 /*unused*/) {
    q->table = exe::var::rdata::rdata_D6846C;
    q->ending.construct(*ending);
    q->below = below;
    setRef(q->names, names);
    return q;
}
void endWhichNames(WhichNames* q) { q->ending.destroy(); q->table = exe::vtable::EndedQuestion; }
void askWhichNames(WhichNames* q, const Mount* mount, const String* beginning) {   // a name that another place gave already is not added again
    Array<String> found{};
    callVirtual(mount->place.get(), kList, {beginning, &q->ending, q->below, &found});
    for (s32 i = 0; i < found.count; ++i) {
        String copy;                                                      // goes over by value, the list frees it
        copy.construct(found[i]);
        call(exe::fn::files::BSP_VfsEnumerationResults_AppendUniqueName, q->names, {copy.length, copy.characters.address});
    }
    call(exe::fn::stringArray::resize, &found, {0});
    release(found.items.get());
}
bool allNamesAreFound(const WhichNames*) { return false; }                // every place is asked
void list(FileSystem* files, const String* beginning, const String* ending, u8 below, List<String>* names) {
    WhichNames question;
    beginWhichNames(&question, ending, below, names, 0);
    askAll(files, beginning, &question);
    endWhichNames(&question);
}

// ---- open it, the answer comes later: the disk reads while the game goes on
OpenLater* beginOpenLater(OpenLater* q, const String* file, const String* askedAs, u32 whenReady, u32 how) {
    q->table = exe::var::rdata::rdata_D68478;
    q->file.construct(*file);
    q->askedAs.construct(*askedAs);
    q->how = how;
    q->started = false;
    q->whenReady = whenReady;
    return q;
}
void endOpenLater(OpenLater* q) { q->askedAs.destroy(); q->file.destroy(); q->table = exe::vtable::EndedQuestion; }
bool isStarted(const OpenLater* q) { return q->started; }
void askOpenLater(OpenLater* q, const Mount* mount, const String* /*name below the mount*/) { q->started = callVirtual<bool>(mount->place.get(), kOpenLater, {&q->file, &q->askedAs, q->whenReady, q->how}); }
bool openLater(FileSystem* files, const String* file, const String* askedAs, u32 whenReady, u32 how) {
    OpenLater question;
    beginOpenLater(&question, file, askedAs, whenReady, how);
    askAll(files, askedAs, &question);
    const bool started = question.started;
    endOpenLater(&question);
    return started;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::VFS_FlaggedExistsMountCallback), kModule, "askIsThere", GAME_MEMBER(askIsThere)},
    {EXE_ROW(fn::scene::VFS_ExistsInFlaggedMounts), kModule, "existsInMarked", GAME_MEMBER(existsInMarked)},
    {EXE_ROW(fn::scene::VfsFileDateVisitor_ReadProvider), kModule, "askHowOld", GAME_MEMBER(askHowOld)},
    {EXE_ROW(fn::effects::fileDate), kModule, "dateOf", GAME_MEMBER(dateOf)},
    {EXE_ROW(fn::scene::VfsNameProbeVisitor_ReadResultByte), kModule, "nameIsFound", GAME_MEMBER(nameIsFound)},
    {EXE_ROW(fn::files::BSP_VfsNameProbeVisitor_Destruct), kModule, "endNameInside", GAME_MEMBER(endNameInside)},
    {EXE_ROW(fn::files::BSP_VFS_ProbeAndReplaceFileName), kModule, "replaceByNameInside", GAME_MEMBER(replaceByNameInside)},
    {EXE_ROW(fn::scene::VfsDeviceRouteVisitor_Result), kModule, "deviceIsFound", GAME_MEMBER(deviceIsFound)},
    {EXE_ROW(fn::files::BSP_VfsDeviceRouteVisitor_Destroy), kModule, "endWhichDevice", GAME_MEMBER(endWhichDevice)},
    {EXE_ROW(fn::files::BSP_VFS_SelectDeviceInMounts), kModule, "deviceOf", GAME_MEMBER(deviceOf)},
    {EXE_ROW(fn::files::BSP_VfsEnumerationVisitor_Construct), kModule, "beginWhichNames", GAME_MEMBER(beginWhichNames)},
    {EXE_ROW(fn::files::BSP_VfsEnumerationVisitor_Destroy), kModule, "endWhichNames", GAME_MEMBER(endWhichNames)},
    {EXE_ROW(fn::scene::VfsEnumerationVisitor_CollectMount), kModule, "askWhichNames", GAME_MEMBER(askWhichNames)},
    {EXE_ROW(fn::scene::VfsEnumerationVisitor_ContinueFalse), kModule, "allNamesAreFound", GAME_MEMBER(allNamesAreFound)},
    {EXE_ROW(fn::files::BSP_VFS_EnumerateResources), kModule, "list", GAME_MEMBER(list)},
    {EXE_ROW(fn::files::BSP_VFS_OverlappedVisitor_Construct), kModule, "beginOpenLater", GAME_MEMBER(beginOpenLater)},
    {EXE_ROW(fn::files::BSP_VFS_OverlappedVisitor_Destroy), kModule, "endOpenLater", GAME_MEMBER(endOpenLater)},
    {EXE_ROW(fn::scene::VFS_OverlappedVisitor_IsAccepted), kModule, "isStarted", GAME_MEMBER(isStarted)},
    {EXE_ROW(fn::scene::VFS_OverlappedVisitor_VisitMount), kModule, "askOpenLater", GAME_MEMBER(askOpenLater)},
    {EXE_ROW(fn::scene::VFS_OpenFileOverlapped), kModule, "openLater", GAME_MEMBER(openLater)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace files
extern "C" const x32::Fn k3a_00BDD340 = GAME_MEMBER(::files::dateOf); extern "C" void k3_00BDD340(x32::Cpu& c) { k3a_00BDD340(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDB5E0 = GAME_MEMBER(::files::endNameInside); extern "C" void k3_00BDB5E0(x32::Cpu& c) { k3a_00BDB5E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDD600 = GAME_MEMBER(::files::replaceByNameInside); extern "C" void k3_00BDD600(x32::Cpu& c) { k3a_00BDD600(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDB680 = GAME_MEMBER(::files::endWhichDevice); extern "C" void k3_00BDB680(x32::Cpu& c) { k3a_00BDB680(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDD850 = GAME_MEMBER(::files::deviceOf); extern "C" void k3_00BDD850(x32::Cpu& c) { k3a_00BDD850(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDBE20 = GAME_MEMBER(::files::beginWhichNames); extern "C" void k3_00BDBE20(x32::Cpu& c) { k3a_00BDBE20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDB6E0 = GAME_MEMBER(::files::endWhichNames); extern "C" void k3_00BDB6E0(x32::Cpu& c) { k3a_00BDB6E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDD990 = GAME_MEMBER(::files::list); extern "C" void k3_00BDD990(x32::Cpu& c) { k3a_00BDD990(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDC100 = GAME_MEMBER(::files::beginOpenLater); extern "C" void k3_00BDC100(x32::Cpu& c) { k3a_00BDC100(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDB740 = GAME_MEMBER(::files::endOpenLater); extern "C" void k3_00BDB740(x32::Cpu& c) { k3a_00BDB740(c); }   // K3 direct target
