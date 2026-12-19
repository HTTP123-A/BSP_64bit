// copy of BSP_Source src/xlive/svc/offline_service.cpp: no network, one local player
#include "online_service.h"
#include <cstring>
#include <map>
#include <mutex>

namespace {
class OfflineService final : public IOnlineService {
    ServiceConfig config;
    bool signedIn;
    OnlineEvents events;
    std::map<uint32_t, int32_t> settings[4];
    std::mutex lock;
    uint64_t sequence = 0;
    OnlineResult finish(OnlineTicket& ticket, OnlineResult result) {
        ticket = {++sequence, result, 1};
        return result;
    }
public:
    // PLACEHOLDER(online): registerKey uses the offline result.
    OnlineResult registerKey(const void*, const void*, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        return finish(ticket, OnlineResult::ok);
    }

    // PLACEHOLDER(online): unregisterKey uses the offline result.
    OnlineResult unregisterKey(const void*, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        return finish(ticket, OnlineResult::ok);
    }

    // PLACEHOLDER(online): resolvePeer uses the offline result.
    OnlineResult resolvePeer(const void*, const void*, uint32_t* address, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        if (address) *address = 0;
        return finish(ticket, OnlineResult::networkDown);
    }

    // PLACEHOLDER(online): resolveServer uses the offline result.
    OnlineResult resolveServer(uint32_t, uint32_t, uint32_t* address, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        if (address) *address = 0;
        return finish(ticket, OnlineResult::networkDown);
    }

    // PLACEHOLDER(online): resolveAddress uses the offline result.
    OnlineResult resolveAddress(uint32_t, void* peer, void* kid, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        if (peer) std::memset(peer, 0, 36);
        if (kid) std::memset(kid, 0, 8);
        return finish(ticket, OnlineResult::networkDown);
    }

    // PLACEHOLDER(online): connectPeer uses the offline result.
    OnlineResult connectPeer(uint32_t, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        return finish(ticket, OnlineResult::networkDown);
    }

    // PLACEHOLDER(online): connectionStatus uses the offline result.
    OnlineResult connectionStatus(uint32_t, uint32_t& value, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        value = 3;
        return finish(ticket, OnlineResult::ok);
    }

    // PLACEHOLDER(online): networkOption uses the offline result.
    OnlineResult networkOption(uint32_t, uint8_t*, uint32_t* size, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        if (size) *size = 0;
        return finish(ticket, OnlineResult::networkDown);
    }

    // PLACEHOLDER(online): addressPlatform uses the offline result.
    OnlineResult addressPlatform(const void*, uint32_t* platform, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        if (platform) *platform = 1;
        return finish(ticket, OnlineResult::ok);
    }

    // PLACEHOLDER(online): setLinkPort uses the offline result.
    OnlineResult setLinkPort(uint16_t, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        return finish(ticket, OnlineResult::ok);
    }

    // PLACEHOLDER(online): listenQos uses the offline result.
    OnlineResult listenQos(const void*, const uint8_t*, uint32_t, uint32_t, uint32_t, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        return finish(ticket, OnlineResult::ok);
    }

    // PLACEHOLDER(online): lookupDns uses the offline result.
    OnlineResult lookupDns(const char*, uint64_t, void** response, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        if (response) *response = nullptr;
        return finish(ticket, OnlineResult::networkDown);
    }

    // PLACEHOLDER(online): releaseDns uses the offline result.
    OnlineResult releaseDns(void*, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        return finish(ticket, OnlineResult::ok);
    }

    // PLACEHOLDER(online): releaseQos uses the offline result.
    OnlineResult releaseQos(void*, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        return finish(ticket, OnlineResult::ok);
    }

    // PLACEHOLDER(online): isMuted uses the offline result.
    OnlineResult isMuted(uint32_t, uint64_t, int32_t* muted, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        if (muted) *muted = 0;
        return finish(ticket, OnlineResult::ok);
    }

    // PLACEHOLDER(online): acceptedInvite uses the offline result.
    OnlineResult acceptedInvite(uint32_t, void*, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        return finish(ticket, OnlineResult::unavailable);
    }

    // PLACEHOLDER(online): upload uses the offline result.
    OnlineResult upload(uint32_t, const char16_t*, uint32_t, const uint8_t*, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        return finish(ticket, OnlineResult::unavailable);
    }

    // PLACEHOLDER(online): download uses the offline result.
    OnlineResult download(uint32_t, const char16_t*, uint32_t, const uint8_t*, uint32_t, void*, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        return finish(ticket, OnlineResult::unavailable);
    }

    // PLACEHOLDER(online): storagePath uses the offline result.
    OnlineResult storagePath(uint32_t, uint32_t, const void*, uint32_t, const char16_t*, char16_t* path, uint32_t* size, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        if (path && size && *size) *path = 0;
        if (size) *size = 0;
        return finish(ticket, OnlineResult::unavailable);
    }

    // PLACEHOLDER(online): contentPath uses the offline result.
    OnlineResult contentPath(uint32_t, void*, char16_t* path, uint32_t* size, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        if (path && size && *size) *path = 0;
        return finish(ticket, OnlineResult::notFound);
    }

    // PLACEHOLDER(online): contentName uses the offline result.
    OnlineResult contentName(uint32_t, void*, char16_t* name, uint32_t* size, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        if (name && size && *size) *name = 0;
        return finish(ticket, OnlineResult::notFound);
    }

    // PLACEHOLDER(online): verifyContent uses the offline result.
    OnlineResult verifyContent(void*, void*, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        return finish(ticket, OnlineResult::notFound);
    }

    // PLACEHOLDER(online): enumerateServers has no remote records offline.
    OnlineResult enumerateServers(const char*, uint32_t, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        return finish(ticket, OnlineResult::unavailable);
    }

    // PLACEHOLDER(online): nextItem has no remote records offline.
    OnlineResult nextItem(uint32_t& count, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        count = 0;
        return finish(ticket, OnlineResult::end);
    }

    explicit OfflineService(const ServiceConfig& initial) : config(initial), signedIn(initial.autoSignin != 0) {
        config.identity.onlineXuid = 0;
        constexpr uint32_t ids[] = {0x10040015,0x10040024,0x10040002,0x10040003};
        for (auto& profile : settings)
            for (unsigned i=0; i<4; ++i) profile[ids[i]] = initial.profile[i];
    }

    // PLACEHOLDER(online): offline implementation of signIn.
    OnlineResult signIn(const Identity& who, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        config.identity = who;   // onlineXuid = the profile's id: the game's save folder save\<id hex>
        signedIn = true;
        events.push({10, 1});
        return finish(ticket, OnlineResult::ok);
    }

    // PLACEHOLDER(online): offline implementation of identity.
    OnlineResult identity(uint32_t user, Identity& value, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        value = {};
        if (user || !signedIn) return finish(ticket, OnlineResult::noUser);
        value = config.identity;
        return finish(ticket, OnlineResult::ok);
    }

    // PLACEHOLDER(online): offline implementation of privilege.
    // Allowed for the signed-in local user 0, as AlterBSP (DIFF_ALTERBSP.md): RefreshCachedLocalUser 0xA3EBD0 reads it
    // right after sign-in; signed out or another user = not allowed.
    OnlineResult privilege(uint32_t user, uint32_t, uint32_t& allowed, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        allowed = user == 0 && signedIn;
        if (user >= 4) return finish(ticket, OnlineResult::noUser);
        return finish(ticket, OnlineResult::ok);
    }

    // PLACEHOLDER(online): offline implementation of nextEvent.
    OnlineResult nextEvent(OnlineEvent& event, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        if (!events.pop(event)) return finish(ticket, OnlineResult::end);
        return finish(ticket, OnlineResult::ok);
    }

    // PLACEHOLDER(online): offline implementation of readSetting.
    OnlineResult readSetting(uint32_t user, uint32_t id, int32_t& value, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        value = 0;
        if (user >= 4) return finish(ticket, OnlineResult::noUser);
        for (const auto& entry : settings[user]) if (entry.first == id) value = entry.second;
        return finish(ticket, OnlineResult::ok);
    }

    // PLACEHOLDER(online): offline implementation of writeSetting.
    OnlineResult writeSetting(uint32_t user, uint32_t id, int32_t value, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        if (user >= 4) return finish(ticket, OnlineResult::noUser);
        settings[user][id] = value;
        return finish(ticket, OnlineResult::ok);
    }

    // PLACEHOLDER(online): offline implementation of saveRoot.
    OnlineResult saveRoot(SaveRoot& root, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        root = {"save\\0"};
        return finish(ticket, OnlineResult::ok);
    }

    // PLACEHOLDER(online): offline implementation of linkStatus.
    OnlineResult linkStatus(uint32_t& flags, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        flags = 0xB;
        return finish(ticket, OnlineResult::ok);
    }

    // PLACEHOLDER(online): offline implementation of titleAddress.
    OnlineResult titleAddress(TitleAddress& address, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        address = {};
        address.status = 1;
        return finish(ticket, OnlineResult::ok);
    }

    // PLACEHOLDER(online): socketCreate requires a network transport.
    OnlineResult socketCreate(int32_t, int32_t, int32_t, int32_t& valueOut, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        valueOut = -1;
        return finish(ticket, OnlineResult::networkDown);
    }

    // PLACEHOLDER(online): socketClose requires a network transport.
    OnlineResult socketClose(uint32_t, int32_t& valueOut, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        valueOut = -1;
        return finish(ticket, OnlineResult::invalidSocket);
    }

    // PLACEHOLDER(online): socketShutdown requires a network transport.
    OnlineResult socketShutdown(uint32_t, int32_t, int32_t& valueOut, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        valueOut = -1;
        return finish(ticket, OnlineResult::invalidSocket);
    }

    // PLACEHOLDER(online): socketIOCTLSocket requires a network transport.
    OnlineResult socketIOCTLSocket(uint32_t, int32_t, uint32_t*, int32_t& valueOut, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        valueOut = -1;
        return finish(ticket, OnlineResult::invalidSocket);
    }

    // PLACEHOLDER(online): socketSetSockOpt requires a network transport.
    OnlineResult socketSetSockOpt(uint32_t, int32_t, int32_t, const char*, int32_t, int32_t& valueOut, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        valueOut = -1;
        return finish(ticket, OnlineResult::invalidSocket);
    }

    // PLACEHOLDER(online): socketGetSockName requires a network transport.
    OnlineResult socketGetSockName(uint32_t, void*, int32_t*, int32_t& valueOut, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        valueOut = -1;
        return finish(ticket, OnlineResult::invalidSocket);
    }

    // PLACEHOLDER(online): socketBind requires a network transport.
    OnlineResult socketBind(uint32_t, const void*, int32_t, int32_t& valueOut, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        valueOut = -1;
        return finish(ticket, OnlineResult::invalidSocket);
    }

    // PLACEHOLDER(online): socketConnect requires a network transport.
    OnlineResult socketConnect(uint32_t, const void*, int32_t, int32_t& valueOut, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        valueOut = -1;
        return finish(ticket, OnlineResult::invalidSocket);
    }

    // PLACEHOLDER(online): socketListen requires a network transport.
    OnlineResult socketListen(uint32_t, int32_t, int32_t& valueOut, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        valueOut = -1;
        return finish(ticket, OnlineResult::invalidSocket);
    }

    // PLACEHOLDER(online): socketAccept requires a network transport.
    OnlineResult socketAccept(uint32_t, void*, int32_t*, int32_t& valueOut, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        valueOut = -1;
        return finish(ticket, OnlineResult::invalidSocket);
    }

    // PLACEHOLDER(online): socketSelect requires a network transport.
    OnlineResult socketSelect(int32_t, void*, void*, void*, const void*, int32_t& valueOut, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        valueOut = -1;
        return finish(ticket, OnlineResult::networkDown);
    }

    // PLACEHOLDER(online): socketRecv requires a network transport.
    OnlineResult socketRecv(uint32_t, char*, int32_t, int32_t, int32_t& valueOut, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        valueOut = -1;
        return finish(ticket, OnlineResult::invalidSocket);
    }

    // PLACEHOLDER(online): socketRecvFrom requires a network transport.
    OnlineResult socketRecvFrom(uint32_t, char*, int32_t, int32_t, void*, int32_t*, int32_t& valueOut, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        valueOut = -1;
        return finish(ticket, OnlineResult::invalidSocket);
    }

    // PLACEHOLDER(online): socketSend requires a network transport.
    OnlineResult socketSend(uint32_t, const char*, int32_t, int32_t, int32_t& valueOut, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        valueOut = -1;
        return finish(ticket, OnlineResult::invalidSocket);
    }

    // PLACEHOLDER(online): socketSendTo requires a network transport.
    OnlineResult socketSendTo(uint32_t, const char*, int32_t, int32_t, const void*, int32_t, int32_t& valueOut, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        valueOut = -1;
        return finish(ticket, OnlineResult::invalidSocket);
    }


    // PLACEHOLDER(online): offline implementation of qos.
    OnlineResult qos(const QosRequest&, void** response, OnlineTicket& ticket) override {
        if (response) *response = nullptr;
        std::lock_guard<std::mutex> guard(lock);
        return finish(ticket, OnlineResult::networkDown);
    }

    // PLACEHOLDER(online): offline implementation of createSession.
    OnlineResult createSession(const SessionRequest&, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        return finish(ticket, OnlineResult::unavailable);
    }

    // PLACEHOLDER(online): offline implementation of startSession.
    OnlineResult startSession(const SessionRequest&, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        return finish(ticket, OnlineResult::unavailable);
    }

    // PLACEHOLDER(online): offline implementation of endSession.
    OnlineResult endSession(const SessionRequest&, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        return finish(ticket, OnlineResult::unavailable);
    }

    // PLACEHOLDER(online): offline implementation of deleteSession.
    OnlineResult deleteSession(const SessionRequest&, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        return finish(ticket, OnlineResult::unavailable);
    }

    // PLACEHOLDER(online): offline implementation of joinSession.
    OnlineResult joinSession(const SessionRequest&, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        return finish(ticket, OnlineResult::unavailable);
    }

    // PLACEHOLDER(online): offline implementation of leaveSession.
    OnlineResult leaveSession(const SessionRequest&, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        return finish(ticket, OnlineResult::unavailable);
    }

    // PLACEHOLDER(online): offline implementation of searchSessions.
    OnlineResult searchSessions(const SessionRequest&, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        return finish(ticket, OnlineResult::unavailable);
    }

    // PLACEHOLDER(online): offline implementation of arbitration.
    OnlineResult arbitration(const SessionRequest&, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        return finish(ticket, OnlineResult::unavailable);
    }

    // PLACEHOLDER(online): offline implementation of writeStats.
    OnlineResult writeStats(const SessionRequest&, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        return finish(ticket, OnlineResult::unavailable);
    }

    // PLACEHOLDER(online): offline implementation of readStats.
    OnlineResult readStats(const SessionRequest&, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        return finish(ticket, OnlineResult::unavailable);
    }

    // PLACEHOLDER(online): offline implementation of enumerateStats.
    OnlineResult enumerateStats(const SessionRequest&, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        return finish(ticket, OnlineResult::unavailable);
    }

    // PLACEHOLDER(online): offline implementation of writeAchievement.
    OnlineResult writeAchievement(uint32_t, const Achievement*, uint32_t& value, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        value = 0;
        return finish(ticket, OnlineResult::ok);
    }

    // PLACEHOLDER(online): offline implementation of setPresence.
    OnlineResult setPresence(uint32_t, uint32_t, const void*, uint32_t, uint32_t& value, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        value = 0;
        return finish(ticket, OnlineResult::ok);
    }

    // PLACEHOLDER(online): offline implementation of areFriends.
    OnlineResult areFriends(uint32_t, const uint64_t*, uint32_t, uint32_t& value, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        value = 0;
        return finish(ticket, OnlineResult::ok);
    }

    // PLACEHOLDER(online): offline implementation of enumerateFriends.
    OnlineResult enumerateFriends(uint32_t, uint32_t, uint32_t, uint32_t& value, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        value = 0;
        return finish(ticket, OnlineResult::ok);
    }

    // PLACEHOLDER(online): offline implementation of enumerateContent.
    OnlineResult enumerateContent(const void*, uint32_t, uint32_t& value, OnlineTicket& ticket) override {
        std::lock_guard<std::mutex> guard(lock);
        value = 0;
        return finish(ticket, OnlineResult::ok);
    }
}; 
}
std::unique_ptr<IOnlineService> createService(const char* backend, const ServiceConfig& config) {
    if (!backend || std::strcmp(backend, "offline") != 0) return nullptr;
    return std::make_unique<OfflineService>(config);
}
