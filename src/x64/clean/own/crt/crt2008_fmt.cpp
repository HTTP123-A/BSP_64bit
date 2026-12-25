// crt2008_fmt.cpp (B17 CRT review, claude2 09/12/2026): printf / scanf family of the exe's MSVC 2008 CRT ("C" locale).
// Transcribed from the behaviour of _output_l 0xC08748 / _output_s_l 0xC0917D / _input_l 0xC0AD78, checked against
// those functions on the real CPU by tools\crt_check.cpp. Float digits / parsing: crt2008_num.c.
// Not reproduced: invalid format strings given to the _s functions (_invalid_parameter), %n in printf (disabled in the
// 2008 CRT), %a (forwarded to the host), precision above 200 for floating point (clamped).
#include "crt2008_shim.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#endif

extern "C" {
int vm64_fmtnum(char* buf, size_t size, const char* form, double x);
int crt2008_parse_num(const char* s, double* d, float* f);
double vm64_strtod(const char* s, char** endptr);
double vm64_frexp(double x, int* e);
}

namespace crt2008 {

#include "crt2008_tables_fmt.inc"

// ------------------------------------------------------------------ atof 0xBFA66C
double atof(const char* s) {
    if (!On(kConv)) return std::atof(s);
    while (*s == ' ' || (*s >= 9 && *s <= 13)) ++s;
    double d; float f;
    return crt2008_parse_num(s, &d, &f) ? d : 0.0;
}
// 0xC0373C strtod (vm64_num.c port); errno ERANGE (34) on overflow and when a non-zero number underflows to 0
double strtod(const char* s, char** end, int* errnoOut) {
    char* e = nullptr;
    const double v = vm64_strtod(s, &e);
    if (end) *end = e;
    if (errnoOut && e != s) {
        bool nonZero = false;
        for (const char* p = s; p < e && *p != 'e' && *p != 'E' && *p != 'd' && *p != 'D'; ++p)
            if (*p >= '1' && *p <= '9') { nonZero = true; break; }
        if (!std::isfinite(v) || (v == 0.0 && nonZero)) *errnoOut = 34;
    }
    return v;
}
double frexp(double x, int* e) { return vm64_frexp(x, e); }   // 0xBFEF3B

// ------------------------------------------------------------------ _output_l
namespace {

struct Sink {
    char* p; size_t cap; size_t used = 0; int out = 0;   // out = the CRT's charsout (-1 after a failed write)
    void put(char c) {
        if (used < cap) { p[used++] = c; ++out; }
        else { ++used; out = -1; }
    }
    void str(const char* s, size_t n) { for (size_t i = 0; i < n && out != -1; ++i) put(s[i]); }
    void fill(char c, int n) { for (int i = 0; i < n; ++i) { put(c); if (out == -1) break; } }
};

enum : unsigned { FL_SIGN = 1, FL_SIGNSP = 2, FL_LEFT = 4, FL_LEADZERO = 8, FL_LONG = 16, FL_SHORT = 32, FL_SIGNED = 64,
                  FL_ALT = 128, FL_NEG = 256, FL_OCT = 512, FL_I64 = 1024, FL_WIDE = 2048 };

int Format(Sink& o, const char* fmt, va_list ap) {
    const char* f = fmt;
    while (*f && o.out >= 0) {
        if (*f != '%') { o.put(*f++); continue; }
        ++f;
        unsigned fl = 0; int width = 0, prec = -1;
        for (;; ++f) {
            if (*f == '-') fl |= FL_LEFT; else if (*f == '+') fl |= FL_SIGN; else if (*f == ' ') fl |= FL_SIGNSP;
            else if (*f == '#') fl |= FL_ALT; else if (*f == '0') fl |= FL_LEADZERO; else break;
        }
        if (*f == '*') { ++f; width = va_arg(ap, int); if (width < 0) { fl |= FL_LEFT; width = -width; } }
        else while (*f >= '0' && *f <= '9') width = width * 10 + (*f++ - '0');
        if (*f == '.') {
            ++f; prec = 0;
            if (*f == '*') { ++f; prec = va_arg(ap, int); if (prec < 0) prec = -1; }
            else while (*f >= '0' && *f <= '9') prec = prec * 10 + (*f++ - '0');
        }
        bool literalI = false;
        for (;;) {
            if (*f == 'l') { ++f; if (*f == 'l') { ++f; fl |= FL_I64; } else fl |= FL_LONG; }
            else if (*f == 'h') { ++f; fl |= FL_SHORT; }
            else if (*f == 'w') { ++f; fl |= FL_WIDE; }
            else if (*f == 'L') { ++f; }
            else if (*f == 'I') {
                if (f[1] == '6' && f[2] == '4') { f += 3; fl |= FL_I64; }
                else if (f[1] == '3' && f[2] == '2') { f += 3; fl &= ~FL_I64; }
                else if (f[1] && std::strchr("diouxX", f[1])) { ++f; }   // pointer-sized: 32 bits in the exe
                else { literalI = true; break; }
            } else break;
        }
        if (literalI) { o.put(*f++); continue; }
        const char type = *f;
        if (!type) break;
        ++f;

        char buf[800];
        const char* text = buf;
        const wchar_t* wtext = nullptr;
        int len = 0, radix = 10;
        char hexAdd = 0;
        char prefix[2]; int prefixLen = 0;
        bool noOutput = false;

        switch (type) {
        case 'C': if (!(fl & (FL_SHORT | FL_LONG | FL_WIDE))) fl |= FL_WIDE; [[fallthrough]];
        case 'c':
            if (fl & (FL_LONG | FL_WIDE)) {
                const unsigned w = static_cast<unsigned short>(va_arg(ap, int));
                if (w > 255) noOutput = true; else { buf[0] = static_cast<char>(w); len = 1; }
            } else { buf[0] = static_cast<char>(va_arg(ap, int)); len = 1; }
            break;
        case 'S': if (!(fl & (FL_SHORT | FL_LONG | FL_WIDE))) fl |= FL_WIDE; [[fallthrough]];
        case 's': {
            const int max = prec == -1 ? 0x7FFFFFFF : prec;
            const void* a = va_arg(ap, const void*);
            if (fl & (FL_LONG | FL_WIDE)) {
                wtext = a ? static_cast<const wchar_t*>(a) : L"(null)";
                while (len < max && wtext[len]) ++len;
            } else {
                text = a ? static_cast<const char*>(a) : "(null)";
                while (len < max && text[len]) ++len;
            }
            break;
        }
        case 'e': case 'f': case 'g': case 'E': case 'G': case 'a': case 'A': {
            fl |= FL_SIGNED;
            if (prec < 0) prec = 6;
            else if (prec == 0 && type == 'g') prec = 1;
            if (prec > 200) prec = 200;
            const double v = va_arg(ap, double);
            char spec[16];
            std::snprintf(spec, sizeof spec, "%%%s.%d%c", (fl & FL_ALT) ? "#" : "", prec, type);
            if (type == 'a' || type == 'A') std::snprintf(buf, sizeof buf, spec, v);
            else if (g_mut == 9) std::snprintf(buf, sizeof buf, spec, v);
            else vm64_fmtnum(buf, sizeof buf, spec, v);
            len = static_cast<int>(std::strlen(buf));
            if (buf[0] == '-') { fl |= FL_NEG; text = buf + 1; --len; }
            break;
        }
        case 'd': case 'i': case 'u': case 'o': case 'x': case 'X': case 'p': {
            uint64_t v;
            if (type == 'p') {
                const uintptr_t a = reinterpret_cast<uintptr_t>(va_arg(ap, void*));
                v = a; prec = static_cast<uint64_t>(a) > 0xFFFFFFFFull ? 16 : 8;
                radix = 16; hexAdd = 'A' - '9' - 1;
                if (fl & FL_ALT) { prefix[0] = '0'; prefix[1] = 'X'; prefixLen = 2; }
            } else {
                if (type == 'd' || type == 'i') fl |= FL_SIGNED;
                if (type == 'o') { radix = 8; if (fl & FL_ALT) fl |= FL_OCT; }
                if (type == 'x' || type == 'X') {
                    radix = 16; hexAdd = static_cast<char>((type == 'x' ? 'a' : 'A') - '9' - 1);
                    if (fl & FL_ALT) { prefix[0] = '0'; prefix[1] = type; prefixLen = 2; }
                }
                if (fl & FL_I64) v = static_cast<uint64_t>(va_arg(ap, long long));
                else {
                    const int a = va_arg(ap, int);
                    if (fl & FL_SHORT) v = (fl & FL_SIGNED) ? static_cast<uint64_t>(static_cast<int64_t>(static_cast<short>(a)))
                                                            : static_cast<uint64_t>(static_cast<unsigned short>(a));
                    else v = (fl & FL_SIGNED) ? static_cast<uint64_t>(static_cast<int64_t>(a)) : static_cast<uint64_t>(static_cast<unsigned>(a));
                }
            }
            if ((fl & FL_SIGNED) && static_cast<int64_t>(v) < 0) { v = 0ull - v; fl |= FL_NEG; }
            if (prec < 0) prec = 1;
            else { fl &= ~FL_LEADZERO; if (prec > 512) prec = 512; }
            if (v == 0) prefixLen = 0;
            char* end = buf + sizeof buf;
            char* d = end;
            while (prec-- > 0 || v != 0) {
                int digit = static_cast<int>(v % static_cast<unsigned>(radix)) + '0';
                v /= static_cast<unsigned>(radix);
                if (digit > '9') digit += hexAdd;
                *--d = static_cast<char>(digit);
            }
            len = static_cast<int>(end - d);
            if ((fl & FL_OCT) && (len == 0 || *d != '0')) { *--d = '0'; ++len; }
            text = d;
            break;
        }
        case 'n': (void)va_arg(ap, void*); continue;
        default: o.put(type); continue;   // "%%" and unknown conversion characters: the character itself
        }
        if (noOutput) continue;
        if (fl & FL_SIGNED) {
            if (fl & FL_NEG) { prefix[0] = '-'; prefixLen = 1; }
            else if (fl & FL_SIGN) { prefix[0] = '+'; prefixLen = 1; }
            else if (fl & FL_SIGNSP) { prefix[0] = ' '; prefixLen = 1; }
        }
        const int pad = width - len - prefixLen;
        if (!(fl & (FL_LEFT | FL_LEADZERO))) o.fill(' ', pad);
        o.str(prefix, static_cast<size_t>(prefixLen));
        if ((fl & FL_LEADZERO) && !(fl & FL_LEFT)) o.fill('0', pad);
        if (wtext) {
            for (int i = 0; i < len; ++i) {
                const unsigned w = static_cast<unsigned short>(wtext[i]);
                if (w > 255) { o.out = -1; break; }   // wctomb fails in the "C" locale
                const char c = static_cast<char>(w);
                o.str(&c, 1);
            }
        } else o.str(text, static_cast<size_t>(len));
        if (o.out >= 0 && (fl & FL_LEFT)) o.fill(' ', pad);
    }
    return o.out;
}

}  // namespace

int vsprintf(char* buf, const char* fmt, va_list ap) {
    if (!On(kFmt)) return std::vsprintf(buf, fmt, ap);
    Sink o{buf, static_cast<size_t>(0x7FFFFFFF)};
    const int r = Format(o, fmt, ap);
    buf[o.used] = 0;
    return r;
}
int sprintf(char* buf, const char* fmt, ...) {
    va_list ap; va_start(ap, fmt);
    const int r = crt2008::vsprintf(buf, fmt, ap);
    va_end(ap);
    return r;
}
// 0xBF7289 vsprintf_s: overflow -> buf[0] = 0, errno ERANGE, return -1 (the exe then calls _invalid_parameter)
int vsprintf_s(char* buf, size_t size, const char* fmt, va_list ap) {
    if (!buf || !size || !fmt) return -1;
    if (!On(kFmt)) return ::vsnprintf_s(buf, size, _TRUNCATE, fmt, ap);
    Sink o{buf, size};
    const int r = Format(o, fmt, ap);
    if (r >= 0 && o.used < size) { buf[o.used] = 0; return r; }
    if (g_mut != 11) { buf[size - 1] = 0; buf[0] = 0; }
    return -1;
}
int sprintf_s(char* buf, size_t size, const char* fmt, ...) {
    va_list ap; va_start(ap, fmt);
    const int r = crt2008::vsprintf_s(buf, size, fmt, ap);
    va_end(ap);
    return r;
}

// ------------------------------------------------------------------ _input_l
namespace {

struct In {
    const unsigned char* s; size_t pos = 0, len; int count = 0;   // count = characters consumed (%n)
    int get() { ++count; if (pos < len) return s[pos++]; ++pos; return -1; }
    void unget(int c) { --count; if (c != -1 && pos) --pos; else if (c == -1 && pos > len) --pos; }
};
inline bool Space(int c) { return c == ' ' || (c >= 9 && c <= 13); }
inline bool Digit(int c) { return c >= '0' && c <= '9'; }
inline bool XDigit(int c) { return Digit(c) || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F'); }

int Scan(const char* input, const char* fmt, va_list ap, bool secure) {
    In in{reinterpret_cast<const unsigned char*>(input), 0, std::strlen(input)};
    const unsigned char* f = reinterpret_cast<const unsigned char*>(fmt);
    int assigned = 0, matched = 0, ch = 0;
    auto eatWhite = [&] { int c; do c = in.get(); while (Space(c)); return c; };
    while (*f) {
        if (Space(*f)) {
            in.unget(eatWhite());
            do ++f; while (Space(*f));
            continue;
        }
        if (*f == '%') {   // "%%" too: it is a conversion in the exe (skips white space first)
            ++f;
            bool suppress = false, widthSet = false, is64 = false;
            int width = 0, longness = 1;   // 0 = short, 1 = int/long/float, 2 = l / L (double)
            for (;; ++f) {
                if (Digit(*f)) { widthSet = true; width = width * 10 + (*f - '0'); }
                else if (*f == '*') suppress = true;
                else if (*f == 'h') --longness;
                else if (*f == 'l') { if (f[1] == 'l') { ++f; is64 = true; } else ++longness; }
                else if (*f == 'L') ++longness;
                else if (*f == 'I' && f[1] == '6' && f[2] == '4') { f += 2; is64 = true; }
                else if (*f == 'I' && f[1] == '3' && f[2] == '2') f += 2;
                else if (*f == 'F' || *f == 'N') {}
                else break;
            }
            int type = *f;
            if (!type) break;
            if (type != 'n') {
                if (type != 'c' && type != '[') ch = eatWhite(); else ch = in.get();
                if (ch == -1) goto fail;
            }
            if (widthSet && width == 0) { in.unget(ch); goto fail; }
            switch (type) {
            case 'c': case 's': case '[': {
                unsigned char set[32] = {0};
                bool negate = false;
                if (type == '[') {
                    ++f;
                    if (*f == '^') { negate = true; ++f; }
                    int last = 0;
                    if (*f == ']') { last = ']'; ++f; set[']' >> 3] |= static_cast<unsigned char>(1 << (']' & 7)); }
                    while (*f && *f != ']') {
                        int c = *f++;
                        if (c != '-' || !last || *f == ']') { last = c; set[c >> 3] |= static_cast<unsigned char>(1 << (c & 7)); }
                        else {
                            int hi = *f++;
                            int lo = last;
                            if (lo > hi) { const int t = lo; lo = hi; hi = t; }
                            for (int k = lo; k <= hi; ++k) set[k >> 3] |= static_cast<unsigned char>(1 << (k & 7));
                            last = 0;
                        }
                    }
                    if (!*f) goto fail;
                }
                if (type == 'c' && !widthSet) { widthSet = true; width = 1; }
                char* out = nullptr; unsigned room = 0;
                if (!suppress) { out = va_arg(ap, char*); if (secure) room = va_arg(ap, unsigned); }
                if (secure && !suppress && !room) { *out = 0; goto fail; }
                if (room && type != 'c') --room;   // _s: one place is kept for the terminating NUL
                char* w = out;
                in.unget(ch);
                int started = 0;
                while (!widthSet || width-- != 0) {
                    ch = in.get();
                    bool ok = ch != -1;
                    if (ok && type == 's') ok = !Space(ch);
                    if (ok && type == '[') ok = (((set[ch >> 3] >> (ch & 7)) & 1) != 0) != negate;
                    if (!ok) { in.unget(ch); break; }
                    if (!suppress) {
                        if (secure) { if (!room) { if (out) *out = 0; goto fail; } --room; }
                        *w++ = static_cast<char>(ch);
                    }
                    ++started;
                }
                if (!started) goto fail;
                if (!suppress) {
                    if (type != 'c') *w = 0;
                    ++assigned;
                }
                break;
            }
            case 'i': case 'x': case 'X': case 'p': case 'd': case 'u': case 'o': {
                uint64_t v = 0;
                bool neg = false, done = false;
                int started = 0;
                int comp = type == 'X' || type == 'p' ? 'x' : (type == 'i' || type == 'u' ? 'd' : type);
                if (ch == '-' || ch == '+') {
                    neg = ch == '-';
                    if (--width == 0 && widthSet) done = true; else ch = in.get();
                }
                if ((type == 'i' || comp == 'x') && ch == '0') {
                    ch = in.get();
                    if (ch == 'x' || ch == 'X') {
                        ch = in.get();
                        if (widthSet) { width -= 2; if (width < 1) done = true; }
                        comp = 'x';
                    } else {
                        ++started;
                        if (comp != 'x') {
                            if (widthSet && --width == 0) done = true;
                            comp = 'o';
                        } else { in.unget(ch); ch = '0'; }
                    }
                }
                while (!done) {
                    if (comp == 'x') {
                        if (XDigit(ch)) { v <<= 4; if (!Digit(ch)) ch = (ch & ~0x20) - 'A' + 10 + '0'; }
                        else done = true;
                    } else if (Digit(ch)) {
                        if (comp == 'o') { if (ch < '8') v <<= 3; else done = true; }
                        else v *= 10;
                    } else done = true;
                    if (!done) {
                        ++started;
                        v += static_cast<uint64_t>(ch - '0');
                        if (widthSet && --width == 0) done = true; else ch = in.get();
                    } else in.unget(ch);
                }
                if (neg) v = 0ull - v;
                if (!started) goto fail;
                if (!suppress) {
                    void* out = va_arg(ap, void*);
                    if (is64) { std::memcpy(out, &v, 8); }
                    else if (longness > 0) { const uint32_t u = static_cast<uint32_t>(v); std::memcpy(out, &u, 4); }
                    else { const uint16_t u = static_cast<uint16_t>(v); std::memcpy(out, &u, 2); }
                    ++assigned;
                }
                break;
            }
            case 'n': {
                if (!suppress) {
                    void* out = va_arg(ap, void*);
                    const int n = in.count;
                    if (is64) { const int64_t q = n; std::memcpy(out, &q, 8); }
                    else if (longness > 0) std::memcpy(out, &n, 4);
                    else { const int16_t s = static_cast<int16_t>(n); std::memcpy(out, &s, 2); }
                }
                break;
            }
            case 'e': case 'f': case 'g': case 'E': case 'G': {
                char num[1100]; size_t k = 0;
                int started = 0;
                auto add = [&](int c) { if (k + 1 < sizeof num) num[k++] = static_cast<char>(c); };
                if (ch == '-') { add('-'); --width; ch = in.get(); }
                else if (ch == '+') { --width; ch = in.get(); }
                if (!widthSet) width = -1;
                while (Digit(ch) && width-- != 0) { ++started; add(ch); ch = in.get(); }
                if (ch == '.' && width-- != 0) {
                    add('.'); ch = in.get();
                    while (Digit(ch) && width-- != 0) { ++started; add(ch); ch = in.get(); }
                }
                if (started && (ch == 'e' || ch == 'E') && width-- != 0) {
                    add('e'); ch = in.get();
                    if (ch == '-' || ch == '+') {
                        if (ch == '-') add('-');
                        if (width-- == 0) ++width; else ch = in.get();
                    }
                    while (Digit(ch) && width-- != 0) { ++started; add(ch); ch = in.get(); }
                }
                in.unget(ch);
                if (!started) goto fail;
                if (!suppress) {
                    num[k] = 0;
                    double d; float fl;
                    crt2008_parse_num(num, &d, &fl);
                    void* out = va_arg(ap, void*);
                    if (g_mut == 10) fl = static_cast<float>(d);
                    if (longness >= 2) std::memcpy(out, &d, 8); else std::memcpy(out, &fl, 4);
                    ++assigned;
                }
                break;
            }
            default:   // "%%" (and "%y"): the format character must match the input; not a matched field
                if (type != ch) { in.unget(ch); goto fail; }
                --matched;
                break;
            }
            ++matched;
            ++f;
        } else {
            ch = in.get();
            if (*f++ != ch) { in.unget(ch); goto fail; }
        }
        if (ch == -1 && (*f != '%' || f[1] != 'n')) break;
    }
fail:
    if (ch == -1) return (assigned || matched) ? assigned : -1;
    return assigned;
}

}  // namespace

int vsscanf(const char* input, const char* fmt, va_list ap, bool secure) {
    return Scan(input, fmt, ap, secure);
}
int sscanf(const char* input, const char* fmt, ...) {
    va_list ap; va_start(ap, fmt);
    const int r = On(kFmt) ? Scan(input, fmt, ap, false) : std::vsscanf(input, fmt, ap);
    va_end(ap);
    return r;
}
int sscanf_s(const char* input, const char* fmt, ...) {
    va_list ap; va_start(ap, fmt);
    const int r = Scan(input, fmt, ap, true);
    va_end(ap);
    return r;
}

// ------------------------------------------------------------------ strings 0xBF93A4 / 0xBF97CB / 0xBFB7B0 / 0xBFAE6B
int strcpy_s(char* d, size_t n, const char* s) {
    if (!d || !n) return 22;
    if (!s) { d[0] = 0; return 22; }
    char* w = d;
    while ((*w++ = *s++) != 0 && --n > 0) {}
    if (!n) { d[0] = 0; return 34; }
    return 0;
}
int strcat_s(char* d, size_t n, const char* s) {
    if (!d || !n) return 22;
    if (!s) { d[0] = 0; return 22; }
    char* w = d;
    while (n > 0 && *w) { ++w; --n; }
    if (!n) { d[0] = 0; return 22; }
    while ((*w++ = *s++) != 0 && --n > 0) {}
    if (!n) { d[0] = 0; return 34; }
    return 0;
}
char* strncat(char* d, const char* s, size_t n) {
    char* w = d + std::strlen(d);
    while (n && *s) { *w++ = *s++; --n; }
    *w = 0;
    return d;
}
int strnicmp(const char* a, const char* b, size_t n) {   // __ascii_strnicmp 0xC15700: returns -1 / 0 / 1
    unsigned char x = 0, y = 0;
    for (; n; --n) {
        x = static_cast<unsigned char>(*a); y = static_cast<unsigned char>(*b);
        if (!x || !y) break;
        ++a; ++b;
        if (x >= 'A' && x <= 'Z') x += 'a' - 'A';
        if (y >= 'A' && y <= 'Z') y += 'a' - 'A';
        if (x != y) break;
    }
    if (!n) return 0;
    if (x == y) return 0;
    if (g_mut == 12) return x - y;
    return x < y ? -1 : 1;
}
const wchar16* wcsstr(const wchar16* s, const wchar16* k) {
    if (!*k) return s;
    for (; *s; ++s) {
        const wchar16* p = s; const wchar16* q = k;
        while (*p && *q && *p == *q) { ++p; ++q; }
        if (!*q) return s;
    }
    return nullptr;
}
const char* strerror(int e) {   // 0xBFFA8A: per-thread copy of the exe's _sys_errlist entry
    static thread_local char buf[134];
    const int n = static_cast<int>(sizeof kSysErrList / sizeof kSysErrList[0]) - 1;
    crt2008::strcpy_s(buf, sizeof buf, kSysErrList[(e < 0 || e >= n) ? n : e]);
    return buf;
}

// ------------------------------------------------------------------ wide ctype 0xBFD51A iswdigit / 0xBFD562 iswspace
[[maybe_unused]] static constexpr bool BlankAbove255(unsigned short c) {   // C1_SPACE of GetStringTypeW above U+00FF
    return c == 0x1680 || c == 0x180E || (c >= 0x2000 && c <= 0x200A) || c == 0x2028 || c == 0x2029 || c == 0x202F || c == 0x205F || c == 0x3000;
}
static_assert(BlankAbove255(0x3000) && BlankAbove255(0x2009) && !BlankAbove255(0x200B) && !BlankAbove255(0x4E00) && !BlankAbove255(0x0416));
static int WideType(unsigned short c, unsigned short mask) {
    if (c == 0xFFFF) return 0;
    if (c < 256) return kWctypeC[c] & mask;
#ifdef _WIN32
    const wchar_t w = static_cast<wchar_t>(c);
    WORD t = 0;
    return GetStringTypeW(CT_CTYPE1, &w, 1, &t) ? (t & mask) : 0;   // the exe asks the OS too
#else
    return BlankAbove255(c) ? (mask & 0x08) : 0;   // Linux has no such table to ask: the blanks of Windows' own (the only class the game asks up there)
#endif
}
int iswdigit(wchar_t c) { return WideType(static_cast<unsigned short>(c), 0x04); }
int iswspace(wchar_t c) { return WideType(static_cast<unsigned short>(c), 0x08); }

// ------------------------------------------------------------------ 0xBFE980 modf (SSE2 path), 0xBFF210 _difftime64
double modf(double x, double* ip) {
    uint64_t u; std::memcpy(&u, &x, 8);
    const int e = static_cast<int>((u >> 52) & 0x7FF);
    const uint64_t sign = u & 0x8000000000000000ull;
    auto from = [](uint64_t b) { double d; std::memcpy(&d, &b, 8); return d; };
    if (e < 0x3FF) { *ip = from(sign); return x; }
    if (e <= 0x432) {
        const uint64_t t = u & ~((1ull << (0x433 - e)) - 1);
        *ip = from(t);
        double r = x - from(t);
        uint64_t rb; std::memcpy(&rb, &r, 8);
        return from(rb | sign);
    }
    if (e != 0x7FF) { *ip = x; return from(sign); }
    if (!(u & 0x000FFFFFFFFFFFFFull)) { *ip = x; return from(sign); }   // infinity
    *ip = x + x;                                                         // NaN
    return x + x;
}
double difftime64(int64_t a, int64_t b) {
    if (a < 0 || b < 0) return 0.0;   // exe: errno EINVAL
    return static_cast<double>(a - b);
}

}  // namespace crt2008
