// snapshot.h - a world snapshot of the game loaded into the oracle's guest space (linux/snapshot.cpp, LINUX_TEST_HOST.md §6)
#pragma once
#include <map>
#include <string>
#include <vector>
namespace linuxhost {
struct SnapshotInfo {
    float missionClock = 0; unsigned pid = 0, regions = 0, granules = 0;
    unsigned long long imageData = 0, heap = 0, skipped = 0, lost = 0;     // bytes: image .data/.bss, other pages taken, image code skipped, not placeable
    std::map<std::string, unsigned long long> lostIn;                      // lost bytes by the oracle area they fell on
};
bool loadSnapshot(const std::string& path, SnapshotInfo& info, std::string& error);   // after ori::load; before the first case
void backToSnapshot();                                                     // first thing of every case: what the last case wrote is put back
std::vector<unsigned> findObjects(unsigned table, unsigned offset = 0, unsigned tableThere = 0);
bool inSnapshot(unsigned address);
}
