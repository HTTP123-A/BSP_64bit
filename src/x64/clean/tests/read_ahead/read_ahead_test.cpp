// read_ahead_test.cpp - fposix::ReadAhead (imports/linux/file_posix.cpp) against plain read / lseek on another descriptor of the same file: every result, byte, count, position and error.
//   read_ahead_test same SEED | shared | time FILE
#include FILE_POSIX_CPP
#include <atomic>
#include <chrono>
#include <cstdio>
#include <random>
#include <thread>
namespace {
std::string g_file;
std::vector<char> makeFile(size_t n, uint32_t seed) {
    char name[] = "/tmp/read_ahead_XXXXXX"; const int fd = mkstemp(name); g_file = name; std::mt19937 r(seed); std::vector<char> v(n); for (char& c : v) c = static_cast<char>(r());
    uint32_t put, err; fposix::writeAll(fd, v.data(), static_cast<uint32_t>(n), &put, &err); ::close(fd); return v;
}
int fault(const char* what, long long a, long long b) { std::printf("FAULT %s: plain %lld, ahead %lld\n", what, a, b); ::unlink(g_file.c_str()); return 1; }
int same(uint32_t seed) {
    std::mt19937 r(seed); const auto below = [&](uint32_t n) { return static_cast<uint32_t>(r() % n); };
    const size_t sizes[] = {0, 1, 4095, 4096, 4097, 70000, 400000}; makeFile(sizes[seed % 7], seed);
    const int a = ::open(g_file.c_str(), O_RDONLY), b = ::open(g_file.c_str(), O_RDONLY); fposix::ReadAhead ahead(b); std::vector<char> x(300000), y(300000);
    for (int i = 0; i < 60000; ++i) {
        uint32_t e = 77, f = 77;
        if (below(12)) {
            const uint32_t n = below(20) ? below(2) ? 4 : below(300) : below(8) ? below(20000) : 60000 + below(200000); uint32_t g = 77, h = 77; std::fill_n(x.begin(), n + 4, 'x'); std::fill_n(y.begin(), n + 4, 'x');
            const bool p = fposix::readAll(a, x.data(), n, &g, &e), q = ahead.read(y.data(), n, &h, &f);
            if (p != q) return fault("result of a read", p, q); if (g != h) return fault("bytes read", g, h); if (e != f) return fault("error of a read", e, f); if (memcmp(x.data(), y.data(), n + 4)) return fault("the bytes", i, n);
        } else {
            const uint32_t how = below(16) ? below(3) : 3 + below(3); const int64_t size = static_cast<int64_t>(sizes[seed % 7]);
            const int64_t d = how == 0 ? static_cast<int64_t>(below(static_cast<uint32_t>(size) + 100)) - (below(10) ? 0 : 50) : how == 1 ? (below(3) ? static_cast<int64_t>(below(200)) - 100 : 0) : -static_cast<int64_t>(below(static_cast<uint32_t>(size) + 20)) + (below(9) ? 0 : 60);
            uint64_t before = 0; fposix::seek(a, 0, 1, &before, &e); uint64_t g = 77, h = 77; const bool p = fposix::seek(a, d, how, &g, &e), q = ahead.seek(d, how, &h, &f);
            if (p != q) return fault("result of a seek", p, q); if (g != h) return fault("position", static_cast<long long>(g), static_cast<long long>(h)); if (e != f) return fault("error of a seek", e, f);
            if (!p) fposix::seek(a, static_cast<int64_t>(before), 0, nullptr, &e);   // the plain one is at the end after a refused seek from the end; Windows and ReadAhead stay where they were
        }
    }
    ::close(a); ::close(b); ::unlink(g_file.c_str());
    uint32_t got = 5, e = 0, got2 = 5, e2 = 0; fposix::ReadAhead shut(b);              // a closed descriptor: the same error
    if (fposix::readAll(b, x.data(), 4, &got, &e) != shut.read(y.data(), 4, &got2, &e2) || got != got2 || e != e2) return fault("a closed file", e, e2);
    std::printf("same %u\n", seed); return 0;
}
// one handle, four readers: every number of the file comes to exactly one of them
int shared() {
    const uint32_t n = 200000; { std::vector<uint32_t> v(n); for (uint32_t i = 0; i < n; ++i) v[i] = i; makeFile(0, 1); const int fd = ::open(g_file.c_str(), O_WRONLY); uint32_t p, e; fposix::writeAll(fd, v.data(), 4 * n, &p, &e); ::close(fd); }
    const int fd = ::open(g_file.c_str(), O_RDONLY); fposix::ReadAhead ahead(fd); std::vector<std::atomic<int>> seen(n); std::vector<std::thread> t; std::atomic<int> wrong{0};
    for (int k = 0; k < 4; ++k) t.emplace_back([&] { for (;;) { uint32_t v[3], got = 0, e; uint64_t pos; ahead.seek(0, 1, &pos, &e); if (!ahead.read(v, sizeof v, &got, &e) || !got) return; for (uint32_t i = 0; i < got / 4; ++i) if (v[i] >= n) ++wrong; else ++seen[v[i]]; } });
    for (auto& x : t) x.join(); for (auto& s : seen) wrong += s != 1; ::close(fd); ::unlink(g_file.c_str());
    if (wrong) { std::printf("FAULT %d numbers came to nobody or twice\n", wrong.load()); return 1; } std::printf("shared: %u numbers, each came once\n", n); return 0;
}
int timeIt(const char* name) {
    for (int k = 0; k < 2; ++k) {
        const int fd = ::open(name, O_RDONLY); fposix::ReadAhead ahead(fd); const auto a = std::chrono::steady_clock::now(); uint32_t v, got, e; size_t n = 0;
        while ((k ? ahead.read(&v, 4, &got, &e) : fposix::readAll(fd, &v, 4, &got, &e)) && got) ++n;
        const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - a).count(); std::printf("time %s: %zu reads of 4 bytes, %.1f ms, %.0f ns each\n", k ? "ahead" : "plain", n, ms, ms * 1e6 / static_cast<double>(n ? n : 1)); ::close(fd);
    }
    return 0;
}
}  // namespace
int main(int n, char** a) { return n > 2 && !strcmp(a[1], "time") ? timeIt(a[2]) : n > 1 && !strcmp(a[1], "shared") ? shared() : same(n > 2 ? static_cast<uint32_t>(atoi(a[2])) : 1); }
