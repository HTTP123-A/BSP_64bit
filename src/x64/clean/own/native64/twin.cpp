// twin.cpp - the list of twin rows (marshal.h): rows whose object lives in a 64-bit owner and that the judge runs as import -> row -> export.
// The game never asks for it; the judge finds a row's marshaller here (extern "C" fs_twin_find, judge/eps/patch_twin.py).
#include "own/native64/marshal.h"
#include "own/shared/game.h"

namespace game::native64 {
namespace {
FsTwinRow* first = nullptr;                                          // constant-initialized: rows register from other files' static initializers
constexpr int kMostExporters = 256;                                      // one per type with an owner
void (*exporters[kMostExporters])();
int exporterCount = 0;
TwinExtension* pending = nullptr;
struct Meeting { void (*leave)(), (*comeBack)(); } meetings[kMostExporters];
int meetingCount = 0;
}
void extendTwinRow(TwinExtension* extension) {
    for (auto* row = first; row; row = const_cast<FsTwinRow*>(row->next))
        if (row->va == extension->va) return extension->attach(*row);
    extension->next = pending;
    pending = extension;
}
void addTwinRow(FsTwinRow* row) {
    for (auto* extra = pending; extra; extra = extra->next)
        if (extra->va == row->va) extra->attach(*row);
    row->next = first;
    first = row;
}
void addExporter(void (*exportAll)()) {
    if (exporterCount == kMostExporters) ownerStop("more types with twins than native64/twin.cpp has room for", nullptr);
    exporters[exporterCount++] = exportAll;
}
void addMeeting(void (*leave)(), void (*comeBack)()) {
    if (meetingCount == kMostExporters) ownerStop("more types that meet their callees than native64/twin.cpp has room for", nullptr);
    meetings[meetingCount++] = {leave, comeBack};
}
void exportEverything() {                                             // the row's answer lies in the registers: the game's allocator, which an export may call, must not change it
    const x32::Cpu answer = cpu();
    for (int i = 0; i < exporterCount; ++i) exporters[i]();
    cpu() = answer;
}
}  // namespace game::native64

extern "C" void fs_twin_export_all() { game::native64::exportEverything(); }
extern "C" void fs_owner_sink(void (*sink)(const char*, bool)) { game::ownerSink() = sink; }   // the judge's: why ownerStop ends a run
extern "C" void fs_twin_leave() { for (int i = 0; i < game::native64::meetingCount; ++i) game::native64::meetings[i].leave(); }
extern "C" void fs_twin_return() { for (int i = 0; i < game::native64::meetingCount; ++i) game::native64::meetings[i].comeBack(); }
extern "C" const FsTwinRow* fs_twin_find(std::uint32_t va) {
    for (const FsTwinRow* row = game::native64::first; row; row = row->next)
        if (row->va == va) return row;
    return nullptr;
}
