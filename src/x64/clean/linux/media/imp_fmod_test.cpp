// imp_fmod_test.cpp - plan L6: the game's FMOD Ex calls go through the import entry points of imports/imp_fmod.cpp (on the test runtime
// media_rt.cpp), the way the exe calls them, with sound=3: the mixer runs on this thread, every EventSystem::update mixes 1024 frames into the
// file of x32::sound_record (raw float stereo). The mix is hashed and compared with the golden of the Windows build of this same test.
//   imp_fmod_test BANKDIR OUT.f32 [--golden G.f32] [--expect-fail]
// Lines: IMPAU CHECK ... (only a failed check), IMPAU MIX frames F hash H rms R peak P, IMPAU SECOND n hash h, then with --golden
//   IMPAU PASS bit-equal | IMPAU PASS within T ... | IMPAU FAIL why; --expect-fail turns a FAIL into "IMPAU PLANT CAUGHT" (exit 0).
// Without --golden: IMPAU WROTE path. Every call checks the stdcall pop (mrt::bad_pops must stay 0).
// Plants (env IMPAU_PLANT): sample = add 0.001 to one sample of the mix after it was made; pop = one import called with one stack word too many.
#include "media_rt.h"
#include "../../../imports/live.h"
#include "../../../imports/fmod_abi.h"
#ifdef _WIN32
#include <windows.h>
#endif
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

using x32::u32;
namespace {
constexpr u32 kRate = 48000, kCh = 2, kFrames = 1024, kUpdates = 480;   // 1024 frames per update (sound=3), about 10 s
constexpr float kTol = 1e-5f;
const char* const X = "fmodex";
std::string g_dir;
std::vector<std::string> g_fails;
void check(bool ok, const char* what, long long v = 0) {
    if (ok) return;
    char b[256]; std::snprintf(b, sizeof b, "%s (value %lld)", what, v); g_fails.push_back(b);
    std::printf("IMPAU CHECK failed: %s\n", b);
}
u32 F(float v) { u32 u; std::memcpy(&u, &v, 4); return u; }
float Fl(u32 u) { float v; std::memcpy(&v, &u, 4); return v; }
u32 fx(const char* start, std::initializer_list<u32> a) { return mrt::call_prefix(X, start, a); }
u32* W(u32 a) { return x32::gp<u32>(a); }

std::vector<unsigned char> read_all(const std::string& p) {
    std::vector<unsigned char> d; FILE* f = std::fopen(p.c_str(), "rb"); if (!f) return d;
    std::fseek(f, 0, SEEK_END); const long n = std::ftell(f); std::fseek(f, 0, SEEK_SET); d.resize(size_t(n > 0 ? n : 0));
    if (n > 0 && std::fread(d.data(), 1, size_t(n), f) != size_t(n)) d.clear();
    std::fclose(f); return d;
}
unsigned long long fnv(const void* p, size_t n) {
    const unsigned char* b = static_cast<const unsigned char*>(p); unsigned long long h = 1469598103934665603ull;
    for (size_t i = 0; i < n; ++i) { h ^= b[i]; h *= 1099511628211ull; }
    return h;
}

// ---- FMOD file callbacks (host functions called by the shim through gcall): open, close, read, seek. Handle = index + 1 into g_files
std::vector<FILE*> g_files; int g_opens, g_closes;
void cb_open(x32::Cpu& c) {   // (name, unicode, &filesize, &handle, &userdata)
    const char* name = AP(char, 0); FILE* f = name ? std::fopen((g_dir + "/" + name).c_str(), "rb") : nullptr;
    if (!f) { c.eax = fm::ERR_FILE_NOTFOUND; return; }
    std::fseek(f, 0, SEEK_END); const long n = std::ftell(f); std::fseek(f, 0, SEEK_SET);
    g_files.push_back(f); ++g_opens;
    if (A(2)) *AP(u32, 2) = (u32)n;
    if (A(3)) *AP(u32, 3) = (u32)g_files.size();
    if (A(4)) *AP(u32, 4) = 0x5EED;
    c.eax = 0;
}
FILE* file_of(u32 h) { return h && h <= g_files.size() ? g_files[h - 1] : nullptr; }
void cb_close(x32::Cpu& c) {  // (handle, userdata)
    FILE* f = file_of(A(0)); if (!f || A(1) != 0x5EED) { c.eax = fm::ERR_INVALID_PARAM; return; }
    std::fclose(f); g_files[A(0) - 1] = nullptr; ++g_closes; c.eax = 0;
}
void cb_read(x32::Cpu& c) {   // (handle, buffer, size, &bytesread, userdata) -> 0, or 16 at the end of the file
    FILE* f = file_of(A(0)); if (!f) { c.eax = fm::ERR_INVALID_PARAM; return; }
    const u32 want = A(2); const u32 got = (u32)std::fread(AP(void, 1), 1, want, f);
    if (A(3)) *AP(u32, 3) = got;
    c.eax = got == want ? 0 : 16;
}
void cb_seek(x32::Cpu& c) {   // (handle, pos, userdata)
    FILE* f = file_of(A(0)); if (!f) { c.eax = fm::ERR_INVALID_PARAM; return; }
    c.eax = std::fseek(f, long(A(1)), SEEK_SET) ? fm::ERR_FILE_BAD : 0;
}

// a bank read by the test into guest memory, created with MODE_OPENMEMORY and exinfo (as the game loads its FSB banks)
u32 from_memory(u32 sys, const char* file, u32 mode, u32 out) {
    const std::vector<unsigned char> d = read_all(g_dir + "/" + file);
    if (d.empty()) { check(false, file); return 0; }
    const u32 g = mrt::mem((u32)d.size()); std::memcpy(x32::gp(g), d.data(), d.size());
    const u32 ex = mrt::mem(112); W(ex)[0] = 112; W(ex)[1] = (u32)d.size();
    const u32 r = fx("?createSound@System@", {sys, g, mode | fm::MODE_OPENMEMORY, ex, out});
    check(r == 0, "createSound from memory", r);
    return r ? 0 : W(out)[0];
}

// the whole scenario; the mix is the file of sound_record
bool run(const std::string& out, bool plant_pop) {
    const u32 o = mrt::mem(64); u32* q = W(o);
    mrt::set_live("sound", 3);
    u32 r = mrt::call("fmod_event", "_FMOD_EventSystem_Create@4", {o}); check(r == 0, "EventSystem_Create", r);
    const u32 es = q[0]; if (!es) return false;
    r = mrt::vcall(es, fm::EVS_GETSYSTEM, {o}); check(r == 0, "getSystemObject", r);
    const u32 sys = q[0];
    r = fx("?getNumDrivers@System@", {sys, o}); check(r == 0 && q[0] == 1, "getNumDrivers = 1", q[0]);
    r = fx("?getDriverCaps@System@", {sys, 0, o, o + 4, o + 8, o + 12}); check(r == 0 && q[3] == 2, "getDriverCaps: stereo", q[3]);
    const u32 speakers = q[3];
    r = fx("?setSpeakerMode@System@", {sys, speakers}); check(r == 0, "setSpeakerMode", r);
    r = mrt::vcall(es, fm::EVS_INIT, {512, 0, 0, 0}); check(r == 0, "EventSystem init", r);
    r = fx("?setFileSystem@System@", {sys, mrt::callback(cb_open), mrt::callback(cb_close), mrt::callback(cb_read), mrt::callback(cb_seek), 0});
    check(r == 0, "setFileSystem", r);
    r = fx("?set3DSettings@System@", {sys, F(1), F(1), F(1)}); check(r == 0, "set3DSettings", r);
    if (!x32::sound_record(out.c_str())) { check(false, "sound_record"); return false; }

    // banks from memory: 3D one-shot, 3D loop, 2D one-shot; and one stream from memory
    const u32 m2d = 0x200 | 0x40 | fm::MODE_2D, m3d = 0x200 | 0x40 | fm::MODE_3D;
    const u32 bExpl = from_memory(sys, "explosion_big_ship.fsb", m3d, o);
    const u32 bEng = from_memory(sys, "engine_def_ptboat.fsb", m3d | fm::MODE_LOOP_NORMAL, o);
    const u32 bBoat = from_memory(sys, "small_boat_engine_02_false_start.fsb", m2d, o);
    const u32 sPlane = from_memory(sys, "JAP_plane_action.fsb", 0x40 | fm::MODE_2D | fm::MODE_CREATESTREAM, o);
    if (!bExpl || !bEng || !bBoat || !sPlane) return false;
    // streams through the file callbacks (blocking)
    const u32 smode = 0x40 | fm::MODE_2D | fm::MODE_CREATESTREAM;
    r = fx("?createStream@System@", {sys, mrt::str("JAP_defeat.fsb"), smode, 0, o}); check(r == 0, "createStream JAP_defeat", r); const u32 sDef = q[0];
    r = fx("?createStream@System@", {sys, mrt::str("oh_the_misery.mp3"), smode, 0, o}); check(r == 0, "createStream mp3", r); const u32 sMis = q[0];
    r = fx("?createStream@System@", {sys, mrt::str("PearlHarbour.fsb"), smode, 0, o}); check(r == 0, "createStream PearlHarbour", r); const u32 sPh = q[0];
    r = fx("?createStream@System@", {sys, mrt::str("no_such_file.fsb"), smode, 0, o}); check(r == fm::ERR_FILE_NOTFOUND, "createStream of a missing file: 23", r);
    if (!sDef || !sMis || !sPh) return false;
    check(g_opens == 3 && g_closes == 3, "file callbacks: 3 opens, 3 closes", g_opens * 10 + g_closes);

    // answer-only calls
    r = fx("?getNumSubSounds@Sound@", {bExpl, o}); check(r == 0 && q[0] >= 1, "getNumSubSounds explosion", q[0]);
    r = fx("?getSubSound@Sound@", {bExpl, 0, o}); check(r == 0, "getSubSound explosion"); const u32 expl = q[0];
    r = fx("?getSubSound@Sound@", {bEng, 0, o}); check(r == 0, "getSubSound engine"); const u32 eng = q[0];
    r = fx("?getSubSound@Sound@", {bBoat, 0, o}); check(r == 0, "getSubSound boat"); const u32 boat = q[0];
    r = fx("?getSubSound@Sound@", {sDef, 0, o}); check(r == 0, "getSubSound JAP_defeat"); const u32 def = q[0];
    r = fx("?getSubSound@Sound@", {bBoat, 999, o}); check(r == fm::ERR_INVALID_PARAM, "getSubSound out of range: 37", r);
    r = fx("?getLength@Sound@", {boat, o, fm::TIMEUNIT_MS}); const u32 boatMs = q[0]; check(r == 0 && boatMs > 100 && boatMs < 6000, "getLength boat ms", boatMs);
    r = fx("?getLength@Sound@", {boat, o, fm::TIMEUNIT_PCM}); const u32 boatPcm = q[0];
    r = fx("?getDefaults@Sound@", {boat, o, o + 4, o + 8, o + 12}); const float boatHz = Fl(q[0]);
    check(r == 0 && boatHz > 8000 && std::fabs(boatPcm * 1000.0 / boatHz - boatMs) < 2, "getLength PCM agrees with ms", boatPcm);
    r = fx("?getLength@Sound@", {expl, o, fm::TIMEUNIT_MS}); const u32 explMs = q[0]; check(r == 0 && explMs > 100, "getLength explosion ms", explMs);
    r = fx("?getFormat@Sound@", {def, o, o + 4, o + 8, o + 12}); check(r == 0 && q[1] == fm::SOUND_FORMAT_IMAADPCM && q[2] == 2, "getFormat JAP_defeat: IMA stereo", q[1] * 100 + q[2]);
    r = fx("?getFormat@Sound@", {sPh, o, o + 4, o + 8, o + 12}); check(r == 0 && q[2] == 4, "getFormat PearlHarbour: 4 channels", q[2]);
    r = fx("?getFormat@Sound@", {sMis, o, o + 4, o + 8, o + 12}); check(r == 0 && q[0] == fm::SOUND_TYPE_MPEG && q[2] == 2, "getFormat mp3", q[0] * 100 + q[2]);
    r = fx("?getFormat@Sound@", {sPlane, o, o + 4, o + 8, o + 12}); check(r == 0 && q[1] == fm::SOUND_FORMAT_MPEG, "getFormat JAP_plane_action: mpeg", q[1]);
    r = fx("?getLength@Sound@", {sMis, o, fm::TIMEUNIT_MS}); const u32 misMs = q[0]; check(r == 0 && misMs > 20000, "getLength mp3 ms", misMs);
    r = fx("?getOpenState@Sound@", {sPh, o, o + 4, o + 8}); check(r == 0 && q[0] == fm::OPENSTATE_READY && q[1] == 100, "getOpenState PearlHarbour ready", q[0]);
    r = fx("?getDefaults@Sound@", {sPlane, o, o + 4, o + 8, o + 12}); const float planeHz = Fl(q[0]); check(r == 0 && planeHz > 8000, "getDefaults plane rate", (long long)planeHz);
    r = fx("?set3DMinMaxDistance@Sound@", {expl, F(10), F(2000)}); check(r == 0, "Sound::set3DMinMaxDistance", r);

    // groups and DSPs: sfx (lowpass) and music under the master group, a reverb on the system
    r = fx("?getMasterChannelGroup@System@", {sys, o}); check(r == 0, "getMasterChannelGroup"); const u32 master = q[0];
    r = fx("?createChannelGroup@System@", {sys, mrt::str("sfx"), o}); check(r == 0, "createChannelGroup sfx"); const u32 sfx = q[0];
    r = fx("?createChannelGroup@System@", {sys, mrt::str("music"), o}); check(r == 0, "createChannelGroup music"); const u32 music = q[0];
    check(fx("?addGroup@ChannelGroup@", {master, sfx}) == 0, "addGroup sfx");
    check(fx("?addGroup@ChannelGroup@", {master, music}) == 0, "addGroup music");
    r = fx("?getNumGroups@ChannelGroup@", {master, o}); check(r == 0 && q[0] == 2, "getNumGroups master = 2", q[0]);
    check(fx("?setVolume@ChannelGroup@", {music, F(0.5f)}) == 0, "music volume");
    r = fx("?createDSPByType@System@", {sys, fm::DSP_LOWPASS, o}); check(r == 0, "createDSPByType lowpass"); const u32 lpf = q[0];
    check(fx("?setParameter@DSP@", {lpf, 0, F(2000)}) == 0, "lowpass cutoff");
    check(fx("?addDSP@ChannelGroup@", {sfx, lpf, o}) == 0, "addDSP on sfx");
    r = fx("?createDSPByType@System@", {sys, fm::DSP_SFXREVERB, o}); check(r == 0, "createDSPByType reverb"); const u32 rev = q[0];
    check(fx("?setParameter@DSP@", {rev, 1, F(-1200)}) == 0, "reverb room");
    check(fx("?addDSP@System@", {sys, rev, o}) == 0, "addDSP on system");

    // listener and 3D vectors in guest memory
    const u32 lp = mrt::mem(48); W(lp)[8] = F(1); W(lp)[10] = F(1);   // pos (0,0,0) at +0, vel at +12, fwd (0,0,1) at +24, up (0,1,0) at +36
    const u32 pos = mrt::mem(12), vel = mrt::mem(12);
    const u32 lvl = mrt::mem(32);
    auto play = [&](u32 snd, bool paused) { const u32 rr = fx("?playSound@System@", {sys, (u32)fm::CHANNEL_FREE, snd, paused ? 1u : 0u, o}); check(rr == 0, "playSound", rr); return rr ? 0u : q[0]; };
    auto vec = [&](u32 v, float a, float b, float cc) { W(v)[0] = F(a); W(v)[1] = F(b); W(v)[2] = F(cc); };

    u32 chBoat = 0, chEng = 0, chExpl = 0, chDef = 0, chPlane = 0, chMis = 0, chPh = 0, chExpl2 = 0;
    const u32 boatEnd = (u32)(boatMs / (1000.0 * kFrames / kRate)) + 20;   // the update after which the boat one-shot has surely ended
    check(boatEnd < 300, "boat one-shot ends inside the run", boatEnd);
    for (u32 t = 0; t < kUpdates; ++t) {
        if (t == 0) {
            check(mrt::vcall(es, fm::EVS_LISTENER, {0, lp, lp + 12, lp + 24, lp + 36}) == 0, "listener");
            chBoat = play(boat, true);   // 2D one-shot: paused, set up, let go
            if (plant_pop) { fx("?setVolume@Channel@", {chBoat, F(0.8f), 0}); std::printf("IMPAU PLANT pop: setVolume with one word too many\n"); }
            else check(fx("?setVolume@Channel@", {chBoat, F(0.8f)}) == 0, "setVolume boat");
            check(fx("?setPaused@Channel@", {chBoat, 0}) == 0, "unpause boat");
            chEng = play(eng, true);     // 3D loop in sfx
            check(fx("?setChannelGroup@Channel@", {chEng, sfx}) == 0, "engine to sfx");
            vec(pos, 10, 0, 20); vec(vel, 0, 0, 0);
            check(fx("?set3DAttributes@Channel@", {chEng, pos, vel}) == 0, "engine 3D");
            check(fx("?set3DMinMaxDistance@Channel@", {chEng, F(5), F(500)}) == 0, "engine min max");
            check(fx("?setPaused@Channel@", {chEng, 0}) == 0, "unpause engine");
        }
        if (t > 0 && t < 300 && chEng) { vec(pos, 10.f - 0.05f * t, 0, 20.f - 0.02f * t); vec(vel, -5, 0, 0); fx("?set3DAttributes@Channel@", {chEng, pos, vel}); }
        if (t == 10) {
            r = fx("?getPosition@Channel@", {chBoat, o, fm::TIMEUNIT_MS});   // 10 updates of 21.3 ms
            check(r == 0 && q[0] > 150 && q[0] < 300, "getPosition boat after 10 updates (ms)", q[0]);
            r = fx("?isPlaying@Channel@", {chBoat, o}); check(r == 0 && (q[0] & 0xFF) == 1, "isPlaying boat while it plays", r);
        }
        if (t == 25) {
            chExpl = play(expl, true);
            check(fx("?setChannelGroup@Channel@", {chExpl, sfx}) == 0, "explosion to sfx");
            vec(pos, -30, 0, 5); check(fx("?set3DAttributes@Channel@", {chExpl, pos, 0}) == 0, "explosion 3D");
            check(fx("?setPaused@Channel@", {chExpl, 0}) == 0, "unpause explosion");
        }
        if (t == 50) {   // stereo stream in music, levels per output speaker
            chDef = play(def, true);
            check(fx("?setChannelGroup@Channel@", {chDef, music}) == 0, "JAP_defeat to music");
            W(lvl)[0] = F(1); W(lvl)[1] = F(0.2f); check(fx("?setSpeakerLevels@Channel@", {chDef, 0, lvl, 2}) == 0, "levels left");
            W(lvl)[0] = F(0.2f); W(lvl)[1] = F(1); check(fx("?setSpeakerLevels@Channel@", {chDef, 1, lvl, 2}) == 0, "levels right");
            check(fx("?setPaused@Channel@", {chDef, 0}) == 0, "unpause JAP_defeat");
        }
        if (t == 75) { chPlane = play(sPlane, false); check(fx("?setChannelGroup@Channel@", {chPlane, music}) == 0, "plane to music"); }
        if (t == 100) check(fx("?setFrequency@Channel@", {chPlane, F(planeHz * 1.2f)}) == 0, "setFrequency plane");
        if (t == 125) {
            chMis = play(sMis, true);
            check(fx("?setVolume@Channel@", {chMis, F(0.6f)}) == 0, "mp3 volume");
            check(fx("?setPaused@Channel@", {chMis, 0}) == 0, "unpause mp3");
        }
        if (t == 150) {   // a 4 channel stream folded by speaker levels
            check(fx("?stop@Channel@", {chDef}) == 0, "stop JAP_defeat");
            r = fx("?stop@Channel@", {chDef}); check(r == fm::ERR_INVALID_HANDLE, "stop twice: 36", r);
            chPh = play(sPh, true);
            check(fx("?setChannelGroup@Channel@", {chPh, music}) == 0, "PearlHarbour to music");
            const float l[4] = {1.f, 0.f, 0.7f, 0.f}, rr[4] = {0.f, 1.f, 0.f, 0.7f};
            for (int i = 0; i < 4; ++i) W(lvl)[i] = F(l[i]);
            check(fx("?setSpeakerLevels@Channel@", {chPh, 0, lvl, 4}) == 0, "PearlHarbour levels left");
            for (int i = 0; i < 4; ++i) W(lvl)[i] = F(rr[i]);
            check(fx("?setSpeakerLevels@Channel@", {chPh, 1, lvl, 4}) == 0, "PearlHarbour levels right");
            check(fx("?setPaused@Channel@", {chPh, 0}) == 0, "unpause PearlHarbour");
        }
        if (t == 175) check(fx("?setPaused@Channel@", {chEng, 1}) == 0, "pause engine");
        if (t == 200) {
            check(fx("?setPaused@Channel@", {chEng, 0}) == 0, "unpause engine again");
            chExpl2 = play(expl, false); check(fx("?setChannelGroup@Channel@", {chExpl2, sfx}) == 0, "explosion 2 to sfx");
        }
        if (t == 225) {
            check(fx("?setParameter@DSP@", {lpf, 0, F(800)}) == 0, "lowpass 800");
            check(fx("?setVolume@ChannelGroup@", {music, F(0.3f)}) == 0, "music volume 0.3");
            check(fx("?setPitch@ChannelGroup@", {music, F(1.1f)}) == 0, "music pitch 1.1");
        }
        if (t == 250) check(fx("?setPosition@Channel@", {chMis, 10000, fm::TIMEUNIT_MS}) == 0, "setPosition mp3 10 s");
        if (t == 290) {   // 40 updates of 21.3 ms after 10 s
            r = fx("?getPosition@Channel@", {chMis, o, fm::TIMEUNIT_MS});
            check(r == 0 && q[0] > 10650 && q[0] < 11050, "getPosition mp3 after setPosition (ms)", q[0]);
        }
        if (t == boatEnd) {
            r = fx("?isPlaying@Channel@", {chBoat, o}); check(r == fm::ERR_INVALID_HANDLE && (q[0] & 0xFF) == 0, "isPlaying after the one-shot ended: 36", r);
            r = fx("?getPosition@Channel@", {chBoat, o, fm::TIMEUNIT_MS}); check(r == fm::ERR_INVALID_HANDLE, "getPosition after the end: 36", r);
        }
        if (t == 275) { vec(lp, 5, 0, 5); W(lp)[6] = F(1); W(lp)[8] = 0; check(mrt::vcall(es, fm::EVS_LISTENER, {0, lp, lp + 12, lp + 24, lp + 36}) == 0, "listener move"); }
        if (t == 325) check(fx("?remove@DSP@", {rev}) == 0, "remove reverb");
        if (t == 350) check(fx("?stop@Channel@", {chPlane}) == 0, "stop plane");
        if (t == 400) {
            r = fx("?getChannelsPlaying@System@", {sys, o}); check(r == 0 && q[0] >= 3 && q[0] <= 4, "getChannelsPlaying", q[0]);   // engine, mp3, PearlHarbour (+ explosion 2 if long)
        }
        r = mrt::vcall(es, fm::EVS_UPDATE, {}); if (r) check(false, "update", r);
    }
    x32::sound_record(nullptr);
    check(fx("?stop@Channel@", {chEng}) == 0, "stop engine");
    for (u32 s : {bExpl, bEng, bBoat, sPlane, sDef, sMis, sPh}) check(fx("?release@Sound@", {s}) == 0, "release sound");
    r = fx("?isPlaying@Channel@", {chPh, o}); check(r == fm::ERR_INVALID_HANDLE, "a channel of a released sound: 36", r);
    check(fx("?release@DSP@", {lpf}) == 0 && fx("?release@DSP@", {rev}) == 0, "release DSPs");
    check(fx("?release@ChannelGroup@", {sfx}) == 0 && fx("?release@ChannelGroup@", {music}) == 0, "release groups");
    mrt::vcall(es, fm::EVS_RELEASE, {});
    check(x32::sound_stop(5000), "sound_stop in time");
    (void)chExpl;
    return true;
}
}  // namespace

int main(int argc, char** argv) {
#ifdef _WIN32
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
#endif
    if (argc < 3) { std::fprintf(stderr, "usage: imp_fmod_test BANKDIR OUT.f32 [--golden G.f32] [--expect-fail]\n"); return 2; }
    g_dir = argv[1]; const std::string out = argv[2];
    std::string golden; bool expectFail = false;
    for (int i = 3; i < argc; ++i) {
        if (!std::strcmp(argv[i], "--golden") && i + 1 < argc) golden = argv[++i];
        else if (!std::strcmp(argv[i], "--expect-fail")) expectFail = true;
    }
    auto fail = [&](const std::string& why) {
        std::printf("IMPAU FAIL %s\n", why.c_str()); std::fflush(stdout);
        if (expectFail) { std::printf("IMPAU PLANT CAUGHT\n"); return 0; }
        return 1;
    };
    const char* plant = std::getenv("IMPAU_PLANT");
    const bool plantPop = plant && !std::strcmp(plant, "pop"), plantSample = plant && !std::strcmp(plant, "sample");
    std::string home = argv[0]; const size_t cut = home.find_last_of("/\\"); home = cut == std::string::npos ? std::string(".") : home.substr(0, cut);
    mrt::init(home);
    const bool ran = run(out, plantPop);
    std::vector<unsigned char> raw = read_all(out);
    std::vector<float> a(raw.size() / 4); if (!a.empty()) std::memcpy(a.data(), raw.data(), a.size() * 4);
    if (plantSample && a.size() > size_t(100000) * kCh) { a[size_t(100000) * kCh] += 0.001f; std::printf("IMPAU PLANT sample: frame 100000 left +0.001\n"); }
    double ss = 0; float pk = 0;
    for (float v : a) { ss += double(v) * v; const float m = std::fabs(v); if (m > pk) pk = m; }
    const size_t frames = a.size() / kCh; const double rms = a.empty() ? 0 : std::sqrt(ss / a.size());
    std::printf("IMPAU MIX frames %zu hash %016llx rms %.6f peak %.6f\n", frames, fnv(a.data(), a.size() * 4), rms, pk);
    for (size_t s = 0; s * kRate < frames; ++s) {
        const size_t left = frames - s * kRate, n = (left < kRate ? left : kRate) * kCh;
        std::printf("IMPAU SECOND %zu hash %016llx\n", s, fnv(a.data() + s * kRate * kCh, n * 4));
    }
    std::fflush(stdout);
    if (!ran) return fail("the scenario did not run to its end");
    if (mrt::bad_pops()) return fail(std::to_string(mrt::bad_pops()) + " calls popped a wrong number of stack words");
    if (!g_fails.empty()) return fail(std::to_string(g_fails.size()) + " checks failed, first: " + g_fails[0]);
    if (frames != size_t(kUpdates) * kFrames) return fail("mix has " + std::to_string(frames) + " frames, not " + std::to_string(kUpdates * kFrames));
    if (rms < 1e-3) return fail("the mix is silent");
    if (plantSample) {   // the mix file holds the planted mix, as the compare saw it
        FILE* f = std::fopen(out.c_str(), "wb"); if (!f) return fail("cannot write " + out);
        std::fwrite(a.data(), 4, a.size(), f); std::fclose(f);
    }
    if (golden.empty()) { std::printf("IMPAU WROTE %s\n", out.c_str()); return 0; }
    const std::vector<unsigned char> g = read_all(golden);
    if (g.size() != a.size() * 4) return fail("golden size " + std::to_string(g.size()) + " != " + std::to_string(a.size() * 4));
    if (!std::memcmp(g.data(), a.data(), g.size())) { std::printf("IMPAU PASS bit-equal to the golden\n"); return 0; }
    std::vector<float> gv(a.size()); std::memcpy(gv.data(), g.data(), g.size());
    float worst = 0; size_t at = 0, off = 0;
    for (size_t i = 0; i < a.size(); ++i) {
        const float d = std::fabs(a[i] - gv[i]);
        if (d != 0) ++off;
        if (!(d <= worst)) { worst = d; at = i; }
    }
    std::printf("IMPAU DIFF %zu of %zu samples differ, max %.3g at frame %zu ch %zu\n", off, a.size(), worst, at / kCh, at % kCh);
    if (worst > kTol || std::isnan(worst)) return fail("max difference " + std::to_string(worst) + " > " + std::to_string(kTol));
    std::printf("IMPAU PASS within %.0e of the golden (max diff %.3g at frame %zu)\n", kTol, worst, at / kCh);
    return 0;
}
