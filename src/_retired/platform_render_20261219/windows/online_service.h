// copy of BSP_Source src/xlive/svc/online_service.h (the real online service will implement the same interface)
#pragma once
#include <cstdint>
#include <memory>
#include <queue>

enum class OnlineResult : uint32_t { ok, pending, noUser, end, unavailable, networkDown, invalidSocket, notFound };
struct OnlineTicket { uint64_t id; OnlineResult result; uint32_t complete; };
struct Achievement { uint32_t user, id; };
static_assert(sizeof(Achievement) == 8);
struct Identity { uint64_t offlineXuid, onlineXuid; char name[16]; };
struct OnlineEvent { uint32_t id, param; };
struct SaveRoot { char relative[32]; };
struct TitleAddress { uint32_t status; uint8_t bytes[36]; };
// Borrowed input views are valid until the service method returns.
struct QosRequest {
    uint32_t peers, servers, probes, bandwidth, flags, serviceOnly;
    const void* addresses;
    const void* keyIds;
    const void* keys;
    const void* serverAddresses;
    const void* serviceIds;
};
static_assert(sizeof(QosRequest) == 24 + 5 * sizeof(void*));
struct SessionRequest {
    uint64_t session = 0, user = 0;
    uint32_t flags = 0, count = 0, secondaryCount = 0, query = 0;
    const void* members = nullptr;
    const void* details = nullptr;
};
struct ServiceConfig { Identity identity; int32_t profile[4]; uint32_t autoSignin, reserved; };
static_assert(sizeof(OnlineTicket)==16 && sizeof(Identity)==32 && sizeof(OnlineEvent)==8);
static_assert(sizeof(SaveRoot)==32 && sizeof(TitleAddress)==40 && sizeof(SessionRequest)==32+2*sizeof(void*));
static_assert(sizeof(ServiceConfig)==56);

class OnlineEvents {
    std::queue<OnlineEvent> queue;
public:
    void push(OnlineEvent event) { queue.push(event); }
    bool pop(OnlineEvent& event) {
        if (queue.empty()) return false;
        event = queue.front();
        queue.pop();
        return true;
    }
};
class IOnlineService {
public:
    virtual OnlineResult registerKey(const void* kid, const void* key, OnlineTicket& ticket) = 0;
    virtual OnlineResult unregisterKey(const void* kid, OnlineTicket& ticket) = 0;
    virtual OnlineResult resolvePeer(const void* peer, const void* kid, uint32_t* address, OnlineTicket& ticket) = 0;
    virtual OnlineResult resolveServer(uint32_t server, uint32_t serviceId, uint32_t* address, OnlineTicket& ticket) = 0;
    virtual OnlineResult resolveAddress(uint32_t address, void* peer, void* kid, OnlineTicket& ticket) = 0;
    virtual OnlineResult connectPeer(uint32_t address, OnlineTicket& ticket) = 0;
    virtual OnlineResult connectionStatus(uint32_t address, uint32_t& value, OnlineTicket& ticket) = 0;
    virtual OnlineResult networkOption(uint32_t option, uint8_t* buffer, uint32_t* size, OnlineTicket& ticket) = 0;
    virtual OnlineResult addressPlatform(const void* address, uint32_t* platform, OnlineTicket& ticket) = 0;
    virtual OnlineResult setLinkPort(uint16_t port, OnlineTicket& ticket) = 0;
    virtual OnlineResult listenQos(const void* kid, const uint8_t* data, uint32_t bytes, uint32_t bandwidth, uint32_t flags, OnlineTicket& ticket) = 0;
    virtual OnlineResult lookupDns(const char* host, uint64_t event, void** response, OnlineTicket& ticket) = 0;
    virtual OnlineResult releaseDns(void* response, OnlineTicket& ticket) = 0;
    virtual OnlineResult releaseQos(void* response, OnlineTicket& ticket) = 0;
    virtual OnlineResult isMuted(uint32_t user, uint64_t peer, int32_t* muted, OnlineTicket& ticket) = 0;
    virtual OnlineResult acceptedInvite(uint32_t user, void* invite, OnlineTicket& ticket) = 0;
    virtual OnlineResult upload(uint32_t user, const char16_t* path, uint32_t bytes, const uint8_t* data, OnlineTicket& ticket) = 0;
    virtual OnlineResult download(uint32_t user, const char16_t* path, uint32_t bytes, const uint8_t* data, uint32_t resultBytes, void* results, OnlineTicket& ticket) = 0;
    virtual OnlineResult storagePath(uint32_t user, uint32_t facility, const void* info, uint32_t infoBytes, const char16_t* item, char16_t* path, uint32_t* size, OnlineTicket& ticket) = 0;
    virtual OnlineResult contentPath(uint32_t user, void* item, char16_t* path, uint32_t* size, OnlineTicket& ticket) = 0;
    virtual OnlineResult contentName(uint32_t user, void* item, char16_t* name, uint32_t* size, OnlineTicket& ticket) = 0;
    virtual OnlineResult verifyContent(void* item, void* info, OnlineTicket& ticket) = 0;
    virtual OnlineResult enumerateServers(const char* filter, uint32_t capacity, OnlineTicket& ticket) = 0;
    virtual OnlineResult nextItem(uint32_t& count, OnlineTicket& ticket) = 0;
    virtual ~IOnlineService() = default;
    virtual OnlineResult signIn(const Identity& who, OnlineTicket& ticket) = 0;   // who = the profile chosen on the profile screen (picker.h)
    virtual OnlineResult identity(uint32_t user, Identity& value, OnlineTicket& ticket) = 0;
    virtual OnlineResult privilege(uint32_t user, uint32_t privilegeId, uint32_t& allowed, OnlineTicket& ticket) = 0;
    virtual OnlineResult nextEvent(OnlineEvent& event, OnlineTicket& ticket) = 0;
    virtual OnlineResult readSetting(uint32_t user, uint32_t id, int32_t& value, OnlineTicket& ticket) = 0;
    virtual OnlineResult writeSetting(uint32_t user, uint32_t id, int32_t value, OnlineTicket& ticket) = 0;
    virtual OnlineResult saveRoot(SaveRoot& root, OnlineTicket& ticket) = 0;
    virtual OnlineResult linkStatus(uint32_t& flags, OnlineTicket& ticket) = 0;
    virtual OnlineResult titleAddress(TitleAddress& address, OnlineTicket& ticket) = 0;
    virtual OnlineResult socketCreate(int32_t family, int32_t type, int32_t protocol, int32_t& valueOut, OnlineTicket& ticket) = 0;
    virtual OnlineResult socketClose(uint32_t socket, int32_t& valueOut, OnlineTicket& ticket) = 0;
    virtual OnlineResult socketShutdown(uint32_t socket, int32_t how, int32_t& valueOut, OnlineTicket& ticket) = 0;
    virtual OnlineResult socketIOCTLSocket(uint32_t socket, int32_t command, uint32_t* value, int32_t& valueOut, OnlineTicket& ticket) = 0;
    virtual OnlineResult socketSetSockOpt(uint32_t socket, int32_t level, int32_t option, const char* data, int32_t length, int32_t& valueOut, OnlineTicket& ticket) = 0;
    virtual OnlineResult socketGetSockName(uint32_t socket, void* address, int32_t* length, int32_t& valueOut, OnlineTicket& ticket) = 0;
    virtual OnlineResult socketBind(uint32_t socket, const void* address, int32_t length, int32_t& valueOut, OnlineTicket& ticket) = 0;
    virtual OnlineResult socketConnect(uint32_t socket, const void* address, int32_t length, int32_t& valueOut, OnlineTicket& ticket) = 0;
    virtual OnlineResult socketListen(uint32_t socket, int32_t backlog, int32_t& valueOut, OnlineTicket& ticket) = 0;
    virtual OnlineResult socketAccept(uint32_t socket, void* address, int32_t* length, int32_t& valueOut, OnlineTicket& ticket) = 0;
    virtual OnlineResult socketSelect(int32_t count, void* readSet, void* writeSet, void* errorSet, const void* timeout, int32_t& valueOut, OnlineTicket& ticket) = 0;
    virtual OnlineResult socketRecv(uint32_t socket, char* data, int32_t length, int32_t flags, int32_t& valueOut, OnlineTicket& ticket) = 0;
    virtual OnlineResult socketRecvFrom(uint32_t socket, char* data, int32_t length, int32_t flags, void* address, int32_t* addressLength, int32_t& valueOut, OnlineTicket& ticket) = 0;
    virtual OnlineResult socketSend(uint32_t socket, const char* data, int32_t length, int32_t flags, int32_t& valueOut, OnlineTicket& ticket) = 0;
    virtual OnlineResult socketSendTo(uint32_t socket, const char* data, int32_t length, int32_t flags, const void* address, int32_t addressLength, int32_t& valueOut, OnlineTicket& ticket) = 0;
    virtual OnlineResult qos(const QosRequest& request, void** response, OnlineTicket& ticket) = 0;
    virtual OnlineResult createSession(const SessionRequest&, OnlineTicket& ticket) = 0;
    virtual OnlineResult startSession(const SessionRequest&, OnlineTicket& ticket) = 0;
    virtual OnlineResult endSession(const SessionRequest&, OnlineTicket& ticket) = 0;
    virtual OnlineResult deleteSession(const SessionRequest&, OnlineTicket& ticket) = 0;
    virtual OnlineResult joinSession(const SessionRequest&, OnlineTicket& ticket) = 0;
    virtual OnlineResult leaveSession(const SessionRequest&, OnlineTicket& ticket) = 0;
    virtual OnlineResult searchSessions(const SessionRequest&, OnlineTicket& ticket) = 0;
    virtual OnlineResult arbitration(const SessionRequest&, OnlineTicket& ticket) = 0;
    virtual OnlineResult writeStats(const SessionRequest&, OnlineTicket& ticket) = 0;
    virtual OnlineResult readStats(const SessionRequest&, OnlineTicket& ticket) = 0;
    virtual OnlineResult enumerateStats(const SessionRequest&, OnlineTicket& ticket) = 0;
    virtual OnlineResult writeAchievement(uint32_t count, const Achievement* entries, uint32_t& value, OnlineTicket& ticket) = 0;
    virtual OnlineResult setPresence(uint32_t user, uint32_t id, const void* data, uint32_t bytes, uint32_t& value, OnlineTicket& ticket) = 0;
    virtual OnlineResult areFriends(uint32_t user, const uint64_t* peers, uint32_t count, uint32_t& value, OnlineTicket& ticket) = 0;
    virtual OnlineResult enumerateFriends(uint32_t user, uint32_t start, uint32_t count, uint32_t& value, OnlineTicket& ticket) = 0;
    virtual OnlineResult enumerateContent(const void* filter, uint32_t capacity, uint32_t& value, OnlineTicket& ticket) = 0;
};
std::unique_ptr<IOnlineService> createService(const char* backend, const ServiceConfig& config);
