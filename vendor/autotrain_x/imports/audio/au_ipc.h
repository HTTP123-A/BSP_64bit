// au_ipc.h - B18 audio channel: game (x86, au_shim.dll) -> audio host (x64, bsp_audio64.exe, miniaudio).
// Built on the LOGIC64 IPC v2 framework (MOD\migrate\logic64\include\lg_ipc.h, lg_worker.h, adapter32\lg_client.h):
// same header, rings, OP_TICK_BEGIN/OP_TICK_END, OP_RESET, kill-on-close job, restarts. Ops 0x280..0x29F (free range
// in lg_ipc.h: 0x240 VFS, 0x260 flight; see MERGE.md: the keeper adds the reservation comment to lg_ipc.h).
// Rules (MIGRATE_MAP 11): fixed-width types only, no pointers/size_t/bool, same size in x86 and x64 (static_assert).
// One publish per EventSystem::update (the game's sound tick). Sound data never goes through the ring: the shim
// copies each bank/stream file into its own pagefile mapping "Local\bsp_au_<pid>_s<id>" and sends the name.
// Host -> shim answers are NOT records: the host writes the status block (mapping "Local\bsp_au_<pid>_st") that the
// shim reads without waiting (isPlaying, getPosition, getAudibility, getOpenState never block the game).
#pragma once
#include <cstddef>
#include <cstdint>
#include "lg_ipc.h"

namespace au {

enum : uint16_t {
    OP_AU_INIT = 0x280,      // AuInit (sent after every OP_RESET: host lost its state)
    OP_AU_SOUND_LOAD,        // AuSoundLoad: map a bank/stream the shim copied, decode/prepare it
    OP_AU_SOUND_RELEASE,     // AuId
    OP_AU_SOUND_PROPS,       // AuSoundProps (Sound::setMode/set3DMinMaxDistance/setVariations/setLoopPoints)
    OP_AU_GROUP,             // AuGroup (create / set / addGroup / release)
    OP_AU_DSP,               // AuDsp (create / param / attach to group or system / remove / release)
    OP_AU_PLAY,              // AuPlay (System::playSound)
    OP_AU_CHAN,              // AuChan (every changed channel of this tick, dirty mask)
    OP_AU_CHAN_LEVELS,       // AuChanLevels (Channel::setSpeakerLevels: one output speaker, input levels)
    OP_AU_STOP,              // AuId (Channel::stop)
    OP_AU_LISTENER,          // AuListener (EventSystem::set3DListenerAttributes, slot 31)
    OP_AU_LAST = 0x29F
};

constexpr uint32_t kStatusMagic = 0x53415541;   // 'AUAS'
constexpr uint32_t kChSlots = 4096;              // channel status ring (id % kChSlots)
constexpr uint32_t kSndSlots = 4096;             // sound status ring (id % kSndSlots)

#pragma pack(push, 1)
struct AuId { uint32_t id, _pad; };
#pragma pack(pop)
static_assert(offsetof(AuId, id) == 0, "AuId.id");
static_assert(offsetof(AuId, _pad) == 4, "AuId._pad");
static_assert(sizeof(AuId) == 8, "AuId");

#pragma pack(push, 1)
struct AuInit {
    uint32_t outputType, speakerMode, maxChannels, flags;   // flags bit0 = 3D left-handed (FMOD default, always 1)
    float doppler, distanceFactor, rolloffScale, _pad;
};
#pragma pack(pop)
static_assert(offsetof(AuInit, outputType) == 0, "AuInit.outputType");
static_assert(offsetof(AuInit, speakerMode) == 4, "AuInit.speakerMode");
static_assert(offsetof(AuInit, maxChannels) == 8, "AuInit.maxChannels");
static_assert(offsetof(AuInit, flags) == 12, "AuInit.flags");
static_assert(offsetof(AuInit, doppler) == 16, "AuInit.doppler");
static_assert(offsetof(AuInit, distanceFactor) == 20, "AuInit.distanceFactor");
static_assert(offsetof(AuInit, rolloffScale) == 24, "AuInit.rolloffScale");
static_assert(offsetof(AuInit, _pad) == 28, "AuInit._pad");
static_assert(sizeof(AuInit) == 32, "AuInit");

enum : uint32_t { SL_STREAM = 1, SL_MEMORY = 2 };
#pragma pack(push, 1)
struct AuSoundLoad {
    uint32_t soundId, mode, bytes, flags;   // mode = FMOD_MODE given to createSound/createStream
    char mapName[64];                       // pagefile mapping with the file bytes (bytes long)
    char srcName[128];                      // file name (streams) or "<memory>" (banks): log only
};
#pragma pack(pop)
static_assert(offsetof(AuSoundLoad, soundId) == 0, "AuSoundLoad.soundId");
static_assert(offsetof(AuSoundLoad, mode) == 4, "AuSoundLoad.mode");
static_assert(offsetof(AuSoundLoad, bytes) == 8, "AuSoundLoad.bytes");
static_assert(offsetof(AuSoundLoad, flags) == 12, "AuSoundLoad.flags");
static_assert(offsetof(AuSoundLoad, mapName) == 16, "AuSoundLoad.mapName");
static_assert(offsetof(AuSoundLoad, srcName) == 80, "AuSoundLoad.srcName");
static_assert(sizeof(AuSoundLoad) == 208, "AuSoundLoad");

enum : uint32_t { SP_MODE = 1, SP_MINMAX = 2, SP_VAR = 4, SP_LOOP = 8 };
#pragma pack(push, 1)
struct AuSoundProps {
    uint32_t soundId, sub, mask, mode;      // sub = subsound index, 0xFFFFFFFF = the sound itself (all subsounds)
    float minDist, maxDist, varFreq, varVol, varPan, _pad;
    uint32_t loopStart, loopEnd;            // PCM frames
};
#pragma pack(pop)
static_assert(offsetof(AuSoundProps, soundId) == 0, "AuSoundProps.soundId");
static_assert(offsetof(AuSoundProps, sub) == 4, "AuSoundProps.sub");
static_assert(offsetof(AuSoundProps, mask) == 8, "AuSoundProps.mask");
static_assert(offsetof(AuSoundProps, mode) == 12, "AuSoundProps.mode");
static_assert(offsetof(AuSoundProps, minDist) == 16, "AuSoundProps.minDist");
static_assert(offsetof(AuSoundProps, maxDist) == 20, "AuSoundProps.maxDist");
static_assert(offsetof(AuSoundProps, varFreq) == 24, "AuSoundProps.varFreq");
static_assert(offsetof(AuSoundProps, varVol) == 28, "AuSoundProps.varVol");
static_assert(offsetof(AuSoundProps, varPan) == 32, "AuSoundProps.varPan");
static_assert(offsetof(AuSoundProps, _pad) == 36, "AuSoundProps._pad");
static_assert(offsetof(AuSoundProps, loopStart) == 40, "AuSoundProps.loopStart");
static_assert(offsetof(AuSoundProps, loopEnd) == 44, "AuSoundProps.loopEnd");
static_assert(sizeof(AuSoundProps) == 48, "AuSoundProps");

enum : uint32_t { GR_CREATE = 1, GR_SET = 2, GR_PARENT = 3, GR_RELEASE = 4 };
constexpr uint32_t kMasterGroup = 1;
#pragma pack(push, 1)
struct AuGroup {
    uint32_t groupId, op, parentId, _pad;
    float volume, pitch;
    char name[32];
};
#pragma pack(pop)
static_assert(offsetof(AuGroup, groupId) == 0, "AuGroup.groupId");
static_assert(offsetof(AuGroup, op) == 4, "AuGroup.op");
static_assert(offsetof(AuGroup, parentId) == 8, "AuGroup.parentId");
static_assert(offsetof(AuGroup, _pad) == 12, "AuGroup._pad");
static_assert(offsetof(AuGroup, volume) == 16, "AuGroup.volume");
static_assert(offsetof(AuGroup, pitch) == 20, "AuGroup.pitch");
static_assert(offsetof(AuGroup, name) == 24, "AuGroup.name");
static_assert(sizeof(AuGroup) == 56, "AuGroup");

enum : uint32_t { DS_CREATE = 1, DS_PARAM = 2, DS_ATTACH_GROUP = 3, DS_ATTACH_SYSTEM = 4, DS_REMOVE = 5, DS_RELEASE = 6 };
#pragma pack(push, 1)
struct AuDsp {
    uint32_t dspId, op, type, index;        // type = FMOD_DSP_TYPE (create), index = parameter (param)
    float value; uint32_t targetId;         // targetId = group (attach group)
};
#pragma pack(pop)
static_assert(offsetof(AuDsp, dspId) == 0, "AuDsp.dspId");
static_assert(offsetof(AuDsp, op) == 4, "AuDsp.op");
static_assert(offsetof(AuDsp, type) == 8, "AuDsp.type");
static_assert(offsetof(AuDsp, index) == 12, "AuDsp.index");
static_assert(offsetof(AuDsp, value) == 16, "AuDsp.value");
static_assert(offsetof(AuDsp, targetId) == 20, "AuDsp.targetId");
static_assert(sizeof(AuDsp) == 24, "AuDsp");

#pragma pack(push, 1)
struct AuPlay {
    uint32_t chId, soundId, sub, groupId;   // sub: subsound index or 0xFFFFFFFF (the sound itself)
    uint32_t paused, _pad;
};
#pragma pack(pop)
static_assert(offsetof(AuPlay, chId) == 0, "AuPlay.chId");
static_assert(offsetof(AuPlay, soundId) == 4, "AuPlay.soundId");
static_assert(offsetof(AuPlay, sub) == 8, "AuPlay.sub");
static_assert(offsetof(AuPlay, groupId) == 12, "AuPlay.groupId");
static_assert(offsetof(AuPlay, paused) == 16, "AuPlay.paused");
static_assert(offsetof(AuPlay, _pad) == 20, "AuPlay._pad");
static_assert(sizeof(AuPlay) == 24, "AuPlay");

enum : uint32_t {
    CH_VOLUME = 1u << 0, CH_FREQ = 1u << 1, CH_PAUSED = 1u << 2, CH_MODE = 1u << 3, CH_GROUP = 1u << 4,
    CH_LOOPCOUNT = 1u << 5, CH_POSITION = 1u << 6, CH_PRIORITY = 1u << 7, CH_MINMAX = 1u << 8, CH_PANLEVEL = 1u << 9,
    CH_3D = 1u << 10, CH_MIX = 1u << 11, CH_LOOPPTS = 1u << 12,
};
#pragma pack(push, 1)
struct AuChan {
    uint32_t chId, dirty;
    float volume, frequency;                // frequency in Hz (FMOD Channel::setFrequency)
    uint32_t paused, mode, groupId;
    int32_t loopCount;
    uint32_t positionPcm, priority;
    float minDist, maxDist, panLevel, _pad;
    float pos[3], vel[3];                   // FMOD left-handed
    float mix[8];                           // setSpeakerMix FL FR C LFE BL BR SL SR
    uint32_t loopStart, loopEnd;            // PCM frames
};
#pragma pack(pop)
static_assert(offsetof(AuChan, chId) == 0, "AuChan.chId");
static_assert(offsetof(AuChan, dirty) == 4, "AuChan.dirty");
static_assert(offsetof(AuChan, volume) == 8, "AuChan.volume");
static_assert(offsetof(AuChan, frequency) == 12, "AuChan.frequency");
static_assert(offsetof(AuChan, paused) == 16, "AuChan.paused");
static_assert(offsetof(AuChan, mode) == 20, "AuChan.mode");
static_assert(offsetof(AuChan, groupId) == 24, "AuChan.groupId");
static_assert(offsetof(AuChan, loopCount) == 28, "AuChan.loopCount");
static_assert(offsetof(AuChan, positionPcm) == 32, "AuChan.positionPcm");
static_assert(offsetof(AuChan, priority) == 36, "AuChan.priority");
static_assert(offsetof(AuChan, minDist) == 40, "AuChan.minDist");
static_assert(offsetof(AuChan, maxDist) == 44, "AuChan.maxDist");
static_assert(offsetof(AuChan, panLevel) == 48, "AuChan.panLevel");
static_assert(offsetof(AuChan, _pad) == 52, "AuChan._pad");
static_assert(offsetof(AuChan, vel) == 68, "AuChan.vel");
static_assert(offsetof(AuChan, mix) == 80, "AuChan.mix");
static_assert(offsetof(AuChan, loopEnd) == 116, "AuChan.loopEnd");
static_assert(sizeof(AuChan) == 120 && offsetof(AuChan, pos) == 56 && offsetof(AuChan, loopStart) == 112, "AuChan");

struct AuChanLevels { uint32_t chId, speaker, count, _pad; float levels[8]; };
static_assert(offsetof(AuChanLevels, chId) == 0, "AuChanLevels.chId");
static_assert(offsetof(AuChanLevels, speaker) == 4, "AuChanLevels.speaker");
static_assert(offsetof(AuChanLevels, count) == 8, "AuChanLevels.count");
static_assert(offsetof(AuChanLevels, _pad) == 12, "AuChanLevels._pad");
static_assert(offsetof(AuChanLevels, levels) == 16, "AuChanLevels.levels");
static_assert(sizeof(AuChanLevels) == 48, "AuChanLevels");

struct AuListener { uint32_t listener, _pad; float pos[3], vel[3], fwd[3], up[3]; };
static_assert(offsetof(AuListener, listener) == 0, "AuListener.listener");
static_assert(offsetof(AuListener, _pad) == 4, "AuListener._pad");
static_assert(offsetof(AuListener, pos) == 8, "AuListener.pos");
static_assert(offsetof(AuListener, vel) == 20, "AuListener.vel");
static_assert(offsetof(AuListener, fwd) == 32, "AuListener.fwd");
static_assert(offsetof(AuListener, up) == 44, "AuListener.up");
static_assert(sizeof(AuListener) == 56, "AuListener");

// ---- status block (host writes, shim reads). Each entry: the host writes the fields, then `id` (release); the shim
// reads `id`, the fields, `id` again (acquire) and uses the fields only if both ids match.
enum : uint32_t { CS_PLAYING = 1, CS_VIRTUAL = 2, CS_PAUSED = 4, CS_ENDED = 8 };
struct AuChStatus { volatile uint32_t id, flags, positionPcm; volatile float audibility; };
static_assert(offsetof(AuChStatus, id) == 0, "AuChStatus.id");
static_assert(offsetof(AuChStatus, flags) == 4, "AuChStatus.flags");
static_assert(offsetof(AuChStatus, positionPcm) == 8, "AuChStatus.positionPcm");
static_assert(offsetof(AuChStatus, audibility) == 12, "AuChStatus.audibility");
static_assert(sizeof(AuChStatus) == 16, "AuChStatus");
enum : uint32_t { SS_LOADING = 0, SS_READY = 1, SS_ERROR = 2 };
struct AuSndStatus { volatile uint32_t id, state, lengthPcm, lengthMs; };
static_assert(offsetof(AuSndStatus, id) == 0, "AuSndStatus.id");
static_assert(offsetof(AuSndStatus, state) == 4, "AuSndStatus.state");
static_assert(offsetof(AuSndStatus, lengthPcm) == 8, "AuSndStatus.lengthPcm");
static_assert(offsetof(AuSndStatus, lengthMs) == 12, "AuSndStatus.lengthMs");
static_assert(sizeof(AuSndStatus) == 16, "AuSndStatus");
struct AuStatusHead {
    uint32_t magic, chSlots, sndSlots, hostPid;
    volatile uint32_t hostTick, channelsPlaying, cpuX100, deviceOk;     // deviceOk: 1 device, 2 null/nrt render
    volatile uint32_t framesLo, framesHi, sampleRate, loadErrors;
    volatile uint32_t loadedSounds, decodedKB, lastTickUs, maxTickUs;
};
static_assert(offsetof(AuStatusHead, magic) == 0, "AuStatusHead.magic");
static_assert(offsetof(AuStatusHead, chSlots) == 4, "AuStatusHead.chSlots");
static_assert(offsetof(AuStatusHead, sndSlots) == 8, "AuStatusHead.sndSlots");
static_assert(offsetof(AuStatusHead, hostPid) == 12, "AuStatusHead.hostPid");
static_assert(offsetof(AuStatusHead, hostTick) == 16, "AuStatusHead.hostTick");
static_assert(offsetof(AuStatusHead, channelsPlaying) == 20, "AuStatusHead.channelsPlaying");
static_assert(offsetof(AuStatusHead, cpuX100) == 24, "AuStatusHead.cpuX100");
static_assert(offsetof(AuStatusHead, deviceOk) == 28, "AuStatusHead.deviceOk");
static_assert(offsetof(AuStatusHead, framesLo) == 32, "AuStatusHead.framesLo");
static_assert(offsetof(AuStatusHead, framesHi) == 36, "AuStatusHead.framesHi");
static_assert(offsetof(AuStatusHead, sampleRate) == 40, "AuStatusHead.sampleRate");
static_assert(offsetof(AuStatusHead, loadErrors) == 44, "AuStatusHead.loadErrors");
static_assert(offsetof(AuStatusHead, loadedSounds) == 48, "AuStatusHead.loadedSounds");
static_assert(offsetof(AuStatusHead, decodedKB) == 52, "AuStatusHead.decodedKB");
static_assert(offsetof(AuStatusHead, lastTickUs) == 56, "AuStatusHead.lastTickUs");
static_assert(offsetof(AuStatusHead, maxTickUs) == 60, "AuStatusHead.maxTickUs");
static_assert(sizeof(AuStatusHead) == 64, "AuStatusHead");
constexpr uint32_t kStatusBytes = sizeof(AuStatusHead) + kChSlots * sizeof(AuChStatus) + kSndSlots * sizeof(AuSndStatus);

struct StatusView {
    AuStatusHead* head = nullptr;
    AuChStatus* ch = nullptr;
    AuSndStatus* snd = nullptr;
    void Attach(void* base) {
        head = static_cast<AuStatusHead*>(base);
        ch = reinterpret_cast<AuChStatus*>(head + 1);
        snd = reinterpret_cast<AuSndStatus*>(ch + kChSlots);
    }
};

}  // namespace au
