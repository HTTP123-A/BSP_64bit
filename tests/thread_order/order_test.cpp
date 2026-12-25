// Standalone Linux test. The backend blocks inside the first draw until the final frame is posted.
#include <cassert>
#include "../../src/x64/runtime/quit_stops.h"
#include "../../src/x64/clean/linux/native_player/native_input.cpp"
#include "../../src/x64/clean/linux/native_player/native_player.cpp"

namespace {
std::mutex gate;
std::condition_variable changed;
int draws;
bool posted;
void hook() {}
struct Slow final : native::Backend {
    const char* name() const override { return "test"; }
    std::string device() const override { return "cpu"; }
    bool start(native::Platform&, std::string&) override { return true; }
    int width() const override { return 640; }
    int height() const override { return 480; }
    bool frame(const native::Picture&, std::vector<uint32_t>*, std::string&) override {
        std::unique_lock lock(gate);
        ++draws;
        changed.notify_one();
        changed.wait(lock, [] { return posted; });
        return true;
    }
};
}
native::Backend* native::makeVulkan() { return new Slow; }

int main() {
    for (int round = 0; round < 100; ++round) {
        x32::QuitStops stops;
        auto add = [&] { for (int i = 0; i < 12; ++i) stops.add("test", hook, 123); };
        std::thread a(add), b(add);
        for (int n = 0; n < 16;) {
            n = stops.size();
            assert(n <= 16);
            for (int i = 0; i < n; ++i)
                assert(stops[i].fn == hook && stops[i].ms == 123 && stops[i].name);
            std::this_thread::yield();
        }
        a.join();
        b.join();
        assert(stops.size() == 16);
    }
    setenv("NATIVE_VIDEO", "headless", 1);
    setenv("NATIVE_RENDER", "vulkan", 1);
    setenv("NATIVE_SYNC", "0", 1);
    {
        native::Player player;
        player.hand(1, 1, nullptr, 0);
        std::unique_lock lock(gate);
        changed.wait(lock, [] { return draws == 1; });
        player.hand(2, 2, nullptr, 0);
        posted = true;
        changed.notify_one();
    } // lock released before Player joins
    assert(draws == 2);
}
