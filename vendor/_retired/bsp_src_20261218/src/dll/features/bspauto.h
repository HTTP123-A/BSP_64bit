// Test automation (MOD\analysis\automation, session "tu dong hoa", 07/12). TEST ONLY, off by default.
//   autostart.cpp : [autostart] go straight to a mission (no menu clicks), press-start / any-key by itself, launch and fly
//                   a unit class through the mission's Lua, keys injected into the game's DirectInput keyboard, command
//                   file bsp_cmd.txt (keys, Lua, mission, quit) read every frame on the game thread.
//   status.cpp    : [status] bsp_status.json every interval_ms (state, mission, unit, time scale, crash/exit).
// Every exe address used here was checked in the machine code (capstone on battlestationspacific.exe, 07/12); the
// evidence is next to each constant.
#pragma once
#include <cstdint>

namespace ultra::bspauto {
// shared with status.cpp (written on the game thread, read by the status thread under a lock)
struct Snapshot {
    uint32_t frames;          // app frames seen by the frame hook
    uint32_t lastFrameTick;   // GetTickCount of the last frame
    int32_t state;            // [0xE188A8]+5D4h
    float gameTime;           // [[0x1090AB0]+4]
    bool menuReady;           // front-end mission tree loaded (autostart can start a mission)
    bool luaCaptured;         // the mission's Lua state is known
    bool guiBusy;             // [[0xF8ABE8]+3E8h]
    char missionId[32];       // game+2198h
    char unit[256];           // BSPAUTO.Status() from the mission Lua: name|classId|className|type|x|y|z|dead
    char step[160];           // what autostart did last
    char luaLast[256];        // result of the last Lua command
    char cmdLast[160];        // last command line done
    uint32_t cmdDone;         // id of the last finished command file (#id n), 0 = none
    uint32_t keysPending;     // queued key steps
    double speedFactor;       // [speed] factor now (0 = speed not installed)
    int speedMode;            // 0 fixed, 1 auto, 2 max
    float frameMs;            // real ms of the last frame (smoothed)
    float gameDt;             // game+21F0h: game seconds of the last frame (clamped to 0.05 by the exe, 0 when paused)
    char benchSeg[64];        // BSPAUTO.Tick(): current benchmark / bot segment
    uint32_t benchShot;       // screenshot requests so far (the runner takes one per increment)
    bool benchDone;           // the Lua runner finished its list
    char benchMsg[160];
};
void GetSnapshot(Snapshot& out);   // copy under the lock
long ExceptionCount();             // status.cpp: fatal first-chance exceptions so far
bool Enabled();                    // [autostart] enabled
}  // namespace ultra::bspauto
