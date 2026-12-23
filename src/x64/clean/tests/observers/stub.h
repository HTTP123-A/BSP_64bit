// stub.h - the few names own/shared/observers.cpp takes from the game, for its offline test (observers_test.cpp): guest addresses are plain numbers,
// a virtual call is written down instead of made, the lock is nothing, a registration row is kept and not installed.
#pragma once
#include <cstdint>
#include <cstdio>
#include <initializer_list>
#include <vector>
using u32 = std::uint32_t; using s32 = std::int32_t;
namespace x32 { struct Cpu {}; using Fn = void (*)(Cpu&); struct Rep { u32 va; const char* module; const char* name; Fn fn; }; }
#define GAME_REGISTERS(f) (::x32::Fn)nullptr
#define GAME_MEMBER(f) (::x32::Fn)nullptr
#define EXE_ROW(name) ::game::exe::name
namespace game {
struct Lock {};
struct Guard { explicit Guard(Lock*) {} };
template <class T> struct Ref { u32 address = 0; T* get() const { return reinterpret_cast<T*>(std::uintptr_t(address)); } };
inline u32 addressOf(const void* p) { return u32(std::uintptr_t(p)); }
template <class R> R call(u32, int) { static unsigned char zero[64] = {}; return reinterpret_cast<R>(zero); }
struct Word { u32 v; template <class T> Word(T* p) : v(u32(std::uintptr_t(p))) {} Word(u32 x) : v(x) {} Word(int x) : v(u32(x)) {} };
struct Heard { u32 watcher; int slot; std::vector<u32> words; };
inline std::vector<Heard>& heard() { static std::vector<Heard> h; return h; }
inline void (*onHeard)(const Heard&) = nullptr;                          // a test may act while a message is on its way
template <class R = u32> R callVirtual(const void* object, int slot, std::initializer_list<Word> words = {}) {
    Heard h{addressOf(object), slot, {}}; for (const Word& w : words) h.words.push_back(w.v);
    heard().push_back(h); if (onHeard) onHeard(h); return R();
}
template <size_t N> bool install(x32::Rep (&)[N]) { return true; }
namespace exe { namespace fn { namespace shared { inline constexpr u32 lockOfLinks = 0x694280; }
    namespace other { inline constexpr u32 BSP_ObserverEndpoint_NotifySlot04IfAny = 0x925C40, BSP_ObserverEndpoint_HasWatchers = 0x9255F0; } } namespace vtable { inline constexpr u32 Observer = 0xCE3CD4, ObserversWatched = 0xCECCC8; } }
}  // namespace game
